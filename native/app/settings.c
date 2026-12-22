/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * hakuX native core, standalone front end — the libretro core's options.
 *
 * native/libretro's options.c, net.c and mic.c are built into hakux as they
 * are, and this is the frontend they talk to in RetroArch's place (nc_lr_env)
 * with the front end's parts of them (nc_lr_video_set_*, nc_lr_input_set_*):
 * an option added there is one here too, by the same name.
 */
#include "native/app/settings.h"
#include "native/app/app.h"
#include "native/core/cheats.h"
#include "native/core/online.h"
#include "native/core/xbe_patch.h"
#include "native/libretro/libretro_int.h"
#include "native/net/net.h"

#include <SDL3/SDL.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SETTINGS 64

static const struct retro_core_option_v2_definition *g_defs;    /* options.c's */
static const char *g_value[MAX_SETTINGS];       /* one of the option's own strings */
static bool g_given[MAX_SETTINGS];
static const char *g_save = "";
static bool g_dash, g_rumble = true;

/* Where hakux's default is not the libretro core's: what it did before it had
 * these options (the title's own resolution, the whole picture, rumble), and
 * no network unless asked for. */
static const struct {
    const char *key, *value;
} k_defaults[] = {
    {"hakux_render_scale", "1"},
    {"hakux_crop_overscan", "disabled"},
    {"hakux_rumble", "enabled"},
    {"hakux_network", "disabled"},
};

static int find(const char *key, size_t n)
{
    for (int i = 0; g_defs && i < MAX_SETTINGS && g_defs[i].key; i++) {
        if (strlen(g_defs[i].key) == n && !strncmp(g_defs[i].key, key, n)) {
            return i;
        }
    }
    return -1;
}

static bool set(int i, const char *value)
{
    for (const struct retro_core_option_value *v = g_defs[i].values; v->value; v++) {
        if (!strcmp(v->value, value)) {
            g_value[i] = v->value;
            return true;
        }
    }
    return false;
}

void nc_settings_init(void)
{
    nc_lr_options_declare(nc_lr_env);
    for (int i = 0; i < MAX_SETTINGS && g_defs[i].key; i++) {
        g_value[i] = g_defs[i].default_value;
        for (unsigned k = 0; k < sizeof(k_defaults) / sizeof(k_defaults[0]); k++) {
            if (!strcmp(g_defs[i].key, k_defaults[k].key)) {
                set(i, k_defaults[k].value);
            }
        }
    }
}

bool nc_settings_arg(const char *arg, const char **bad)
{
    const char *eq = strchr(arg, '=');
    *bad = NULL;
    if (strncmp(arg, "hakux_", 6) || !eq) {
        return false;
    }
    const int i = find(arg, (size_t)(eq - arg));
    if (i < 0) {
        *bad = "no such setting";
    } else if (!set(i, eq + 1)) {
        *bad = "not one of its values";
    } else {
        g_given[i] = true;
    }
    return true;
}

/* A line of RetroArch's config format, key = "value": split in place. */
static bool config_line(char *line, char **key, char **value)
{
    char *eq = strchr(line, '=');
    line += strspn(line, " \t");
    if (*line == '#' || !eq || eq < line) {
        return false;
    }
    char *end = eq;
    while (end > line && (end[-1] == ' ' || end[-1] == '\t')) {
        end--;
    }
    *end = 0;
    char *v = eq + 1 + strspn(eq + 1, " \t");
    if (*v == '"') {
        v++;
        char *q = strrchr(v, '"');
        if (q) {
            *q = 0;
        }
    } else {
        v[strcspn(v, " \t\r\n")] = 0;
    }
    *key = line;
    *value = v;
    return **key != 0;
}

bool nc_settings_file(const char *path)
{
    FILE *f = fopen(path, "r");
    if (!f) {
        return false;
    }
    char *line = NULL, *key, *value;
    size_t cap = 0;
    unsigned n = 0;
    while (getline(&line, &cap, f) >= 0) {
        if (!config_line(line, &key, &value) || strncmp(key, "hakux_", 6)) {
            continue;
        }
        const int i = find(key, strlen(key));
        if (i < 0 || !set(i, value)) {
            nc_log("hakuX-linux", "settings: %s: %s = \"%s\" ignored: %s", path, key, value,
                   i < 0 ? "no such setting" : "not one of its values");
            continue;
        }
        g_given[i] = true;
        n++;
    }
    free(line);
    fclose(f);
    nc_log("hakuX-linux", "settings: %u from %s", n, path);
    return true;
}

bool nc_settings_given(const char *key)
{
    const int i = find(key, strlen(key));
    return i >= 0 && g_given[i];
}

void nc_settings_list(FILE *out)
{
    for (int i = 0; i < MAX_SETTINGS && g_defs[i].key; i++) {
        fprintf(out, "%s=", g_defs[i].key);
        for (const struct retro_core_option_value *v = g_defs[i].values; v->value; v++) {
            fprintf(out, "%s%s", v == g_defs[i].values ? "" : "|", v->value);
        }
        fprintf(out, "  (default %s)  %s\n", g_value[i], g_defs[i].desc);
    }
}

void nc_settings_apply(const char *save, bool dash)
{
    g_save = save;
    g_dash = dash;
    nc_lr_options_apply();
}

bool nc_settings_rumble(void)
{
    return g_rumble;
}

bool nc_settings_cheats(const char *path)
{
    static struct {
        char *code;
        bool on, other;         /* other: RetroArch's own kind of cheat (handler 1) */
    } c[NC_CHEATS_MAX];
    FILE *f = fopen(path, "r");
    if (!f) {
        return false;
    }
    char *line = NULL, *key, *value;
    size_t cap = 0;
    while (getline(&line, &cap, f) >= 0) {
        unsigned i;
        int at = 0;
        if (!config_line(line, &key, &value) || sscanf(key, "cheat%u_%n", &i, &at) != 1 || !at || i >= NC_CHEATS_MAX) {
            continue;
        }
        if (!strcmp(key + at, "code")) {
            free(c[i].code);
            c[i].code = strdup(value);
        } else if (!strcmp(key + at, "enable")) {
            c[i].on = !strcmp(value, "true");
        } else if (!strcmp(key + at, "handler")) {
            c[i].other = atoi(value) != 0;
        }
    }
    free(line);
    fclose(f);
    unsigned n = 0;
    for (unsigned i = 0; i < NC_CHEATS_MAX; i++) {
        char err[96] = "RetroArch's own kind of cheat";
        if (c[i].on && c[i].code && *c[i].code) {
            const bool ok = !c[i].other && (nc_xbe_patch_is(c[i].code)
                                                ? nc_xbe_patch_front_set(i, true, c[i].code, err, sizeof(err))
                                                : nc_cheat_front_set(i, true, c[i].code, err, sizeof(err)));
            n += ok;
            if (!ok) {
                nc_log("hakuX-linux", "cheat %u: %s; it stays off", i, err);
            }
        }
        free(c[i].code);
        c[i].code = NULL;
    }
    nc_log("hakuX-linux", "cheats: %u on from %s%s", n, path,
           n && !nc_online_cheats() ? ", but not used: hakux_cheats is disabled" : "");
    return true;
}

void nc_settings_run(void)
{
    nc_lr_mic_run();
    nc_lr_net_run();
    const char *what = nc_online_take_notice();
    if (what && nc_net_mode() != NC_NET_OFF) {
        nc_log("hakuX-linux", "Xbox Live is off until the game restarts: %s changed it", what);
    }
}

void nc_settings_stop(void)
{
    nc_lr_mic_stop();
}

/* ---- the Communicator's microphone (mic.c), SDL's ---- */

struct retro_microphone {
    SDL_AudioStream *s;
    unsigned rate;
};

static retro_microphone_t *mic_open(const retro_microphone_params_t *want)
{
    const SDL_AudioSpec spec = {SDL_AUDIO_S16, 1, (int)want->rate};
    SDL_AudioStream *s = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_RECORDING, &spec, NULL, NULL);
    retro_microphone_t *m = s ? calloc(1, sizeof(*m)) : NULL;
    if (!m) {
        nc_log("hakuX-linux", "microphone: %s", s ? "out of memory" : SDL_GetError());
        SDL_DestroyAudioStream(s);
        return NULL;
    }
    m->s = s;
    m->rate = want->rate;
    return m;
}

static void mic_close(retro_microphone_t *m)
{
    SDL_DestroyAudioStream(m->s);
    free(m);
}

static bool mic_params(const retro_microphone_t *m, retro_microphone_params_t *p)
{
    p->rate = m->rate;
    return true;
}

static bool mic_set(retro_microphone_t *m, bool on)
{
    return on ? SDL_ResumeAudioStreamDevice(m->s) : SDL_PauseAudioStreamDevice(m->s);
}

static bool mic_get(const retro_microphone_t *m)
{
    return !SDL_AudioStreamDevicePaused(m->s);
}

static int mic_read(retro_microphone_t *m, int16_t *out, size_t n)
{
    /* read late (a stall): what is over a fifth of a second old is dropped */
    if (SDL_GetAudioStreamAvailable(m->s) > (int)(m->rate / 5 * sizeof(*out) + n * sizeof(*out))) {
        SDL_ClearAudioStream(m->s);
    }
    const int got = SDL_GetAudioStreamData(m->s, out, (int)(n * sizeof(*out)));
    return got < 0 ? -1 : got / (int)sizeof(*out);
}

/* ---- what native/libretro asks of its frontend ---- */

static unsigned language(void)
{
    static const struct {
        const char *code;
        unsigned lang;
    } k[] = {
        {"ja", RETRO_LANGUAGE_JAPANESE}, {"de", RETRO_LANGUAGE_GERMAN},  {"fr", RETRO_LANGUAGE_FRENCH},
        {"es", RETRO_LANGUAGE_SPANISH},  {"it", RETRO_LANGUAGE_ITALIAN}, {"ko", RETRO_LANGUAGE_KOREAN},
        {"zh", RETRO_LANGUAGE_CHINESE_TRADITIONAL}, {"pt", RETRO_LANGUAGE_PORTUGUESE_PORTUGAL},
    };
    unsigned lang = RETRO_LANGUAGE_ENGLISH;
    int n = 0;
    SDL_Locale **l = SDL_GetPreferredLocales(&n);
    for (unsigned i = 0; l && n > 0 && i < sizeof(k) / sizeof(k[0]); i++) {
        lang = !strcmp(l[0]->language, k[i].code) ? k[i].lang : lang;
    }
    SDL_free(l);
    return lang;
}

bool nc_lr_env(unsigned cmd, void *data)
{
    switch (cmd) {
    case RETRO_ENVIRONMENT_GET_CORE_OPTIONS_VERSION:
        *(unsigned *)data = 2;
        return true;
    case RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2:
        g_defs = ((const struct retro_core_options_v2 *)data)->definitions;
        return true;
    case RETRO_ENVIRONMENT_GET_VARIABLE: {
        struct retro_variable *v = data;
        const int i = find(v->key, strlen(v->key));
        v->value = i < 0 ? NULL : g_value[i];
        return i >= 0;
    }
    case RETRO_ENVIRONMENT_GET_LANGUAGE:
        *(unsigned *)data = language();
        return true;
    case RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY:
        *(const char **)data = g_save;
        return true;
    case RETRO_ENVIRONMENT_GET_DISPLAY_METADATA: {
        struct retro_display_metadata *m = data;
        const SDL_DisplayMode *dm = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay());
        if (!dm) {
            return false;
        }
        m->geo.native_width = (unsigned)dm->w;
        m->geo.native_height = (unsigned)dm->h;
        return true;
    }
    case RETRO_ENVIRONMENT_GET_MICROPHONE_INTERFACE: {
        struct retro_microphone_interface *m = data;
        *m = (struct retro_microphone_interface){
            .interface_version = RETRO_MICROPHONE_INTERFACE_VERSION, .open_mic = mic_open, .close_mic = mic_close,
            .get_params = mic_params, .set_mic_state = mic_set, .get_mic_state = mic_get, .read_mic = mic_read};
        return true;
    }
    default:
        return false;           /* (SET_MESSAGE too: each message is logged where it is sent) */
    }
}

bool nc_lr_dashboard(void)
{
    return g_dash;
}

void nc_lr_video_set_crop(bool on)
{
    nc_present_set_crop(on);
}

void nc_lr_video_set_widescreen(bool on)
{
    nc_present_set_widescreen(on);
}

void nc_lr_video_set_repeat(bool on)
{
    nc_present_set_repeat(on);
}

void nc_lr_input_set_rumble(bool on)
{
    g_rumble = on;
}
