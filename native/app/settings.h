/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * hakuX native core, standalone front end — the libretro core's options
 * (settings.c): the same names, values and effects as in RetroArch.
 */
#ifndef NATIVE_APP_SETTINGS_H
#define NATIVE_APP_SETTINGS_H

#include <stdbool.h>
#include <stdio.h>

/* The options and their defaults here. Before the calls below. */
void nc_settings_init(void);
/* "hakux_...=value": true if arg is one (its name is). *bad: why it can't be
 * used (an unknown name or value), else NULL. */
bool nc_settings_arg(const char *arg, const char **bad);
/* A RetroArch .opt file (key = "value"). Other cores' options are passed
 * over; a value or a hakux_ option not known here is logged and left at its
 * default. False: it can't be read. */
bool nc_settings_file(const char *path);
/* Set by nc_settings_arg or nc_settings_file. */
bool nc_settings_given(const char *key);
/* Every option, its values and its default here. */
void nc_settings_list(FILE *out);
/* Before the console boots, SDL's video up: the options to the core. save:
 * the folder of lan-peers.txt and insignia-dns.txt. dash: no disc, the
 * dashboard boots. */
void nc_settings_apply(const char *save, bool dash);
/* The Rumble option. */
bool nc_settings_rumble(void);
/* A RetroArch .cht file's cheats that are on (the Cheats option allows
 * them). False: it can't be read. */
bool nc_settings_cheats(const char *path);
/* Each pass of the window's loop: the Communicator's microphone, the
 * network's and the cheats' notices (logged). stop: before the core halts. */
void nc_settings_run(void);
void nc_settings_stop(void);

#endif
