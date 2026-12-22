# Linux build

The ARM64 and x86-64 Linux builds provide `hakux-lr_libretro.so` for RetroArch
and the diagnostic tools `xboxrun`, `vulkan-probe` and `kms-grab`. PortareOS uses the
RetroArch core; the untested standalone app was removed in 0.4.0.
See [TESTING.md](../TESTING.md) for installation and device testing.

## Build and check

Install Clang 19, CMake, Ninja, Git, Python 3, Rust 1.99.1, zlib development
files and Linux UAPI headers on an ARM64 Linux host. The supplied container
includes these tools. Dependencies are pinned in
[linux-deps.json](../tools/native/linux-deps.json), including FEX's required
submodules. The fetcher rejects modified or mismatched checkouts.

From the repository root:

```sh
python3 tools/native/linux-deps.py
CC=clang-19 CXX=clang++-19 sh tools/native/linux-build.sh
```

Dependencies go in `build/deps`; the Android `external/fex` checkout is
not needed.

On macOS with Apple's `container`, build the supplied image and run:

```sh
container build --tag hakux-lr-linux --file tools/native/Dockerfile.linux tools/native
container run --rm --cpus 6 --memory 8g --volume "$PWD:/src" --workdir /src \
  hakux-lr-linux sh -c 'python3 tools/native/linux-deps.py && sh tools/native/linux-build.sh'
```

Set `HAKUX_BUILD` to use another build directory, `HAKUX_DEPS` to select
dependencies fetched with `linux-deps.py --dest <directory>`, and `JOBS` to
set parallelism. Extra `linux-build.sh` arguments pass through to CMake,
including a sysroot or toolchain file.

### x86-64

On x86-64, the emulator uses KVM instead of FEX (`HAKUX_CPU=kvm`,
issue #56). Build and test in the amd64 image with
`sh tools/native/linux-ci-x86_64.sh 0.17.0` (`container run --arch amd64`).
For host builds, set `HAKUX_SYSROOT=` to use host libraries and separate
build directories; this skips release packaging. The guest code runs on the host CPU, at CPL 3 with IOPL 3, and
its system instructions come to the kernel as they do from FEX. It needs
`/dev/kvm` with UMIP (`container run` on a Mac has neither:
build there, run on an x86-64 Linux machine or in CI, which hands the
container its runner's `/dev/kvm`). `kvm-smoke` checks the backend itself;
the other tests run as on ARM64. The audio is ARM64's: the DSP JIT
(Cranelift emits x86-64 code) and Full DSP by default, and the sinc
resampler and the HRTF filter through AVX2 with FMA where the CPU has them
(x86-64-v3: Haswell, Zen and later; the same samples as NEON's), SSE2
otherwise, chosen at run time; `NC_APU_SIMD=sse2|scalar` caps the level.
Releases include an experimental x86-64 archive; see the
[installation guide](../README.md#play-on-amd64-x86-64-linux-systems).

ARM64 and x86-64 Linux builds enable `HAKUX_DSP_JIT` by default. The
pinned dsp56300 sources are patched in the build directory and built with
Cargo's locked dependencies. Release archives retain license notices and
Rust toolchain details.
`-DHAKUX_DSP_JIT=OFF` builds the C interpreter without requiring Rust.

### Software TSC scaling

On hosts without hardware TSC scaling, the KVM backend traps guest RDTSC
instructions using CR4.TSD and scales the pause-adjusted host counter to
733.333 MHz. Other guest execution continues through KVM as before.

Hardware scaling remains the default where available.
`NC_KVM_SOFT_TSC=1` forces the software path for testing.
`kvm-smoke-soft-tsc` runs the existing KVM smoke tests on this path.
The overhead depends on how frequently a title reads the TSC.

### Device registers read in the guest

Under KVM every access to a device register leaves the guest (an exit),
which costs microseconds where the Xbox paid nothing. A device can name
pages of its window whose reads are plain memory (`nc_mmio_direct`,
`native/core/mmio.h`); the backend maps each read-only into the guest, so a
read runs in the guest and only a write exits. A page's quiet register is
one whose writes need nothing done: KVM keeps those and returns to the
guest without coming back to the core.

The NV2A's PFB page is the first: D3D's push-buffer kick writes a
write-combine flush bit there and reads the register until it is clear,
then writes the channel's PUT, thousands of times a second in a game. That
was four exits to the core per kick and is now one. In Halo's opening scene
on a Ryzen 7 9800X3D, the guest CPU thread's time outside the guest fell
from 24% to 17% of a core.

`NC_KVM_DIRECT=0` turns it off. The startup log names each page mapped.
`kvm-smoke` checks that a read doesn't reach the device, a write does and a
quiet register's write doesn't.

The USB controller's register page is the second. A title's USB driver takes
an interrupt about every other millisecond and reads the interrupt status
and enable registers in it: about 1,000 reads a second, each an exit before.
The controller keeps the page current under its lock, before the lock is
given up and before the interrupt line changes, so the handler reads what
raised the interrupt. One register can't be kept exactly: HcFmRemaining, the
time left in the 1 ms frame, holds its value at the page's last update. None
of eight titles from 2001 to 2005 read it (Halo, Dead or Alive 3, Panzer
Dragoon Orta, Project Gotham Racing 2, Crimson Skies, Burnout 3, Ninja
Gaiden, Forza Motorsport); a Communicator's isochronous transfers were not
part of that check. The writes (four per interrupt) exit as before.

### Lazy host views of guest memory

The core protects pages of guest memory to notice the title's stores and to
keep it off memory an image is newer than. Each change was an `mprotect` of
the host's mappings of the page (its "views"), which FEX's guest runs
through. Under KVM the guest runs on page tables of the backend's own, and
those calls only cost: about 10 us each, with a TLB shootdown for every
thread, and a page a render target shares with data the title rewrites is
opened and closed thousands of times a second (28,000 calls a second in
Halo's opening scene).

With lazy views (`nc_vm_views_lazy`, `native/core/vm.h`), a view that gains
access while the guest CPU's own fault is handled changes the guest's page
tables only. The host's mapping keeps the protection it has, so it may allow
less than the guest has, never more, and it catches up when host code needs
it: on a host fault there, or before a system call reads or writes guest
memory. Taking the access away again then needs no call either.

In that scene on a Ryzen 7 9800X3D, the guest CPU thread's time outside the
guest fell from 16% to 10.5% of a core. `NC_KVM_LAZY_VIEWS=0` turns it off.

### Page-fault work in the guest

When the core takes write access to a page away again (the renderer has read
it and wants to see the next store), the guest's TLB may still hold the old
entry. The backend used to throw the whole TLB away for that, by moving CR3
to a second, identical page directory: two calls into KVM, and every
translation the title had refilled afterwards. In Halo's opening scene that
happened about 7,000 times a second.

Now the pages that lost access are listed for a small NMI handler in the
backend's own guest pages (`native/cpu/kvm_fault_guest.h`), which drops each
with `INVLPG`. The NMI is queued before the entry (`KVM_NMI`), so the handler
has run before the title's next instruction. When KVM's events say it would
not be taken at once (an NMI on its way or in progress, or an interrupt
shadow after `STI` or `MOV SS`), and for more than 32 pages at a time, the
whole TLB goes as before. The title's own `INT 2` stays a software interrupt
(the gate's DPL is 0, like the vectors with an error code).

A page fault's address also comes from the guest: the `#PF` entry stores CR2
in the backend's page before it stops for the host, which saves reading the
vCPU's system registers on every fault.

In that scene on a Ryzen 7 9800X3D, the guest CPU thread's time outside the
guest fell from 10.7% to 8.7% of a core, and a protect-and-fault cycle in
`kvm-smoke`'s program from 16.0 to 13.5 us. `NC_KVM_GUEST_FAULT=0` turns
both off; the startup log says which is in use, and the line at shutdown
counts the pages dropped in the guest and the whole-TLB flushes left.
`kvm-smoke` checks that no store lands on a page once it is protected,
between two entries and under the running guest.

### Experimental Intel RSQRT results on AMD

AMD CPUs return different low bits from `RSQRTSS` and `RSQRTPS` than the
Xbox's Pentium III. On an AMD host the KVM backend scans the booted XBE for
those instructions and corrects each one to the Intel result. Intel hosts
are unaffected and skip the scan.

The scan (`native/cpu/kvm_rsqrt_scan.c`) decodes only code that control flow
reaches, starting from the entry point and from pointers to code, and never
matches bytes in mixed code and data. A site is used only when a linear
sweep of the section decodes the same instruction at the same address.
Instructions in functions that nothing refers to are left uncorrected.

`NC_KVM_RSQRT=0` turns the correction off. For A/B testing,
`NC_KVM_RSQRT_SITES` replaces the scan with explicit guest instruction
addresses, separated by commas and written in hexadecimal:

```sh
NC_KVM_RSQRT_SITES=0x00123456,0x001234AB retroarch -L hakux-lr_libretro.so Game.iso
```

Those example addresses are placeholders. Each address must point to the
start of a `RSQRTSS` or `RSQRTPS` instruction, including its prefixes.

The startup log reports the scan's result. The instructions are corrected
inside the guest, by a handler the backend installs for the breakpoint
each one is replaced with (about 80 ns each on a Ryzen 7 9800X3D). A
memory source is read there as the title's instruction reads it; a page
fault on it is handled as the title's own and the instruction runs again.
With `NC_KVM_RSQRT_INGUEST=0` every one causes a KVM exit instead (about
5.5 µs each), as do those the guest's table has no room for, memory
sources with a segment or address-size prefix, and sources the title's own
instruction faults on: a packed one that isn't aligned (its #GP) and the
backend's pages (its page fault). A device's register is read once a lane.

When the core is closed, the log reports how many instructions were
corrected in the guest and how many through the host.

`RCPSS` and `RCPPS` differ on AMD in the same way and are corrected with
the others: from the same scan, in the guest's handler, with Intel's table
(`native/cpu/intel_rcp_table.inc`, the one FEX uses). `NC_KVM_RSQRT=0`
turns both off. The guest's table holds 2047 register forms, RSQRT's
first; a memory form takes the room of three. An RCP register form without
room keeps the host CPU's result, which the log counts.
`NC_KVM_RSQRT_SITES` takes the addresses of RCP instructions as well.

`kvm-rsqrt-test` checks the Intel reference and the operand decoder without
`/dev/kvm`; `kvm-rsqrt-test --exhaustive` compares the reference with the
host's own `RSQRTSS` for all 2^32 input bit patterns, which must match on a
host that isn't AMD (an AMD host reports how many differ). `kvm-rsqrt-backend-test` exercises the patch/trap path with
synthetic RAM, `kvm-rsqrt-lane-test` runs the guest handler's arithmetic
against the Intel reference (`--exhaustive` for all inputs),
`kvm-rsqrt-scan-test` runs the scan and its instruction
decoder on a synthetic XBE, and `kvm-smoke` runs scalar and packed
instructions under KVM (`kvm-smoke-rsqrt-host` with the exit path).
`kvm-rsqrt-bench ss|ps|rcpss|rcpps[m] N` times a guest loop on either path (`m`: a memory source). The standalone checks can also be built directly:

```sh
cc -O2 -I. tests/native/kvm/rsqrt_test.c native/cpu/kvm_rsqrt.c -o /tmp/rsqrt-test
/tmp/rsqrt-test --exhaustive
cc -O2 -D_GNU_SOURCE -ffunction-sections -fdata-sections -I. \
  tests/native/kvm/rsqrt_backend_test.c native/cpu/kvm_rsqrt.c \
  native/cpu/kvm_rsqrt_scan.c native/cpu/x86_decode.c \
  -Wl,--gc-sections -pthread -o /tmp/rsqrt-backend-test
/tmp/rsqrt-backend-test
cc -O2 -I. tests/native/kvm/rsqrt_scan_test.c native/cpu/kvm_rsqrt_scan.c \
  native/cpu/x86_decode.c -o /tmp/rsqrt-scan-test
/tmp/rsqrt-scan-test
```

References: [Intel measurements](https://gist.github.com/rygorous/ba9a5bfbfc3555d7242b8a47c522b093),
[Bochs source](https://github.com/bochs-emu/Bochs/blob/master/bochs/cpu/sse_rcp.cc),
[O'Callahan on the AMD and Intel results](https://robert.ocallahan.org/2021/09/emulating-amd-rsqrtss-etc-on-intel.html).

### Build regression checks

The build produces the core, diagnostic tools, `libretro-harness` and smoke
tests. CTest checks CPU/memory, audio, error handling and libretro behavior
using synthetic XBE/XISO files; no game dump or BIOS is needed. The separate
HLE tests below use Khronos headers from SDL3.

Run the pure HLE regression suite separately:

```sh
cmake -S tests/hle -B build/hle-tests -G Ninja -DCMAKE_C_COMPILER=clang-19 \
  -DNC_DEPS="$PWD/build/deps"
cmake --build build/hle-tests -j 4
ctest --test-dir build/hle-tests --output-on-failure
python3 tools/native/statelock.py
python3 tools/native/statelock.py --sizes --build build/linux
```

## Diagnostics on the Nova

Copy the executables and `tests/native/linux/check.py` to a dedicated
temporary directory on the device. Stripping copies with `llvm-strip-19`
reduces each core diagnostic from approximately 47 MiB to 6 MiB. Keep the
unstripped build on the development host for debugging.

Within the device's diagnostic directory:

```sh
timeout 60 python3 check.py .
timeout 15 ./vulkan-probe
ldd ./xboxrun
```

The suite checks guest arithmetic, branches, system-operation exits, kernel
initialization, shared RAM aliases and dirty-page/MMIO fault recovery. It
also checks expected failures: incorrect results, an unhandled host fault,
missing or invalid discs, and an infinite guest loop. A synthetic HLT title
boots in headless and render modes. The render test can pass without Vulkan;
verify actual drawing with a real game.

For a developer-supplied ISO/XISO, explicitly select headless mode and a
temporary data directory:

```sh
NC_TIMEOUT=30 ./xboxrun --headless /path/to/game.iso /tmp/hakux-diagnostic-data
```

Use a positive `NC_TIMEOUT`. Headless mode disables graphics and audio
output and stores the emulated disk and caches in the supplied directory.
Use `--render` to render without a display and capture frames to
`<data directory>/frames/` every 2 seconds (`NC_CAPTURE_EVERY`, limited by
`NC_CAPTURE_MAX`). `NC_AUDIO_DUMP=<file>` writes the audio output there
as well, raw 48 kHz 16-bit stereo (`ffmpeg -f s16le -ar 48000 -ac 2 -i
<file> out.wav`); `NC_APU_DSP=1` selects the full DSP, 0 the fast dry mix.
Accepts XISO/full-dump `.iso` files and DVD CHDs.

`vulkan-probe` checks renderer requirements and creates a device. It does
not render, create a surface or verify shared-memory imports.

`kms-grab out.png` captures linear framebuffers, such as the launcher's.
For Turnip's UBWC-compressed swapchain images, it reports the size and
modifier without saving an image.

## The standalone front end (hakux)

`hakux` runs a game without RetroArch: a fullscreen SDL3 window through the
HLE GPU's swapchain, SDL audio, and every gamepad as player 1. It loads the
system's `libSDL3.so.0` (3.2 or newer) and the Vulkan loader at run time.

```sh
hakux [option...] <disc image> <data directory>
hakux none <data directory> dash      # the dashboard, if installed
```

The data directory holds `hdd/` (the emulated hard disk: `Partition1` is the
E: drive with the game saves), `cache/` (shader and pipeline caches) and
`hakux.log`: the core's log goes there, the previous run's kept as
`hakux.log.1`, unless stderr is a terminal or `HAKUX_LOG=stderr`. Options are the core's
(`native/core/options.h`) plus `aspect=`, `fxaa=`, `upscale=`, `scale720=`
(1-3, a 720p title's render scale; else `scale=`, if given), `states=DIR`
(the quick savestate, `DIR/<disc name>/quick.hxs`) and `exitafter=`. F5 loads
the quick state, Shift+F5 saves it, Ctrl+Q leaves; SIGTERM leaves after the
core halts and the hard disk is synced. A title's relaunch or a state load
runs hakux again in the same process. Releases carry it as
`hakux-<version>-standalone-<arch>`.

### Settings

Every core option of the libretro core (the table below) is a setting here,
by the same name and values:

```sh
hakux hakux_render_scale=2 hakux_screen_format=widescreen game.iso data
hakux --list-settings                 # the names, values and defaults
```

They can also be in `hakuX-lr.opt` in the data directory, or in the file
`options=FILE` names. Both are RetroArch's core options format, so its own
`hakuX-lr.opt` works as it is. The command line wins over `options=`, which
wins over the data directory's file. The core's own options (`scale=`,
`video=`, `lang=`, `net=`, `cheats=`, ...) win over the settings.

Defaults are the libretro core's except four: `hakux_render_scale=1`,
`hakux_crop_overscan=disabled`, `hakux_rumble=enabled` and
`hakux_network=disabled`. A setting takes effect when hakux starts.
`lan-peers.txt` and `insignia-dns.txt` go in the data directory, and the
Communicator hears SDL's default microphone. With `hakux_cheats=enabled`,
`cht=FILE` loads a RetroArch cheat file's cheats and XBE patches that are on.

## The libretro core

Load `hakux-lr_libretro.so` in RetroArch with its Vulkan video driver and open
an Xbox `.iso` or DVD `.chd` ([TESTING.md](../TESTING.md) has the steps). The
renderer shares RetroArch's Vulkan device and copies frames on the GPU; the
diagnostic harness uses CPU readback.

Ports 1–4 map to Xbox players 1–4. Setting a port's **Device Type** to
**None** disconnects it; changing it back reconnects it during play. Rumble
is available but off by default. Save states are a beta (see CHANGELOG.md: the Network option off, Console Memory at 64 MB, saved and loaded by hand); leave
run-ahead off. Closing, loading, resetting and switching game executables
work within the same RetroArch process. A video driver rebuild restarts
the game.

The PortareOS build (`HAKUX_LR_END_PROCESS`) exits RetroArch if shutdown
takes longer than 10 seconds. Set `HAKUX_LR_STOP=0` for the legacy behavior:
closing a game exits RetroArch, and switching game executables relaunches it.

The **Cheats** core option is off by default. Enable it to apply RetroArch
cheats and XBE patches. Applied cheats, patches and uncapped frame rates
disable Xbox Live for the rest of the session. System link remains
available. To reconnect to Insignia, disable the change that triggered the
block and restart the game.

Cheats come from RetroArch's **Cheats** menu or a `.cht` file. A cheat's
code is one or more codes joined by `+`, spaces or newlines: the code lines
of [hakux-lr-patches](https://github.com/portare-ch/hakux-lr-patches#memory-cheats) (`w32 0x0034A5C8 99`,
`if16 0x00ABCDE0 != 0 + w16 [0x00456700]+0x1C 0x00C8 + end`), or
`AAAAAAAA VVVVVVVV`, which writes the 32-bit hex value V at the hex address
A. Cheats apply from the next frame, also when applied before the game has
started, and stay through a reset. A code the core can't read is logged once
and that cheat stays off.

XBE patches (including widescreen hacks) use RetroArch's Cheats menu.
An emulator-handled `.cht` entry contains an `xbe-patch-v1` code:

```ini
cheats = 1
cheat0_desc = "Widescreen (16:9) [restart]"
cheat0_handler = 0
cheat0_code = "xbe-patch-v1 DF0DB6D8:00157000+0004E163:70+0004E18E:70"
cheat0_enable = false
```

The code identifies the stock XBE by CRC-32 and size, followed by up
to 128 sorted, non-overlapping `+OFFSET:BYTES` runs of 1–64 bytes each.
CRC-32, size and offsets use eight hex digits; offsets start at byte 4 to
preserve the XBE signature. All matching runs apply together at boot or
relaunch, including to sections loaded later. Mismatches, invalid codes
or multiple matching patches leave the XBE unchanged and are logged.
ISO and CHD copies of the same XBE use the same patch. Memory cheats
continue to work alongside XBE patches.

Load the `.cht` from **Quick Menu → Cheats**, enable it, select
**Apply Changes**, then **Restart**. A reminder appears if the enabled
patches differ from the running game. For widescreen patches, set
**Screen Format** to **Widescreen** and the aspect ratio to
**Core provided**. To undo a patch, disable it, apply changes and restart.

Convert an IPS/BPS patch (requires Floating IPS, `flips`) or a
patched XBE with `tools/mods/xbe-to-cht.py`:

```sh
python3 tools/mods/xbe-to-cht.py stock.xbe widescreen.ips > "Game (USA).cht"
```

Core options (`native/libretro/options.c`) apply on the next game start,
except Crop Overscan, Rumble and Frame Pacing, which update immediately:

| Key | Values | Default |
| --- | --- | --- |
| `hakux_render_scale` | `1`–`4` times the game's native resolution | `2` |
| `hakux_crop_overscan` | `enabled` (crop TV borders), `disabled` (full frame) | `enabled` |
| `hakux_screen_format` | `normal`, `widescreen` (shown 16:9), `letterbox` | `normal` |
| `hakux_video_480p` | `enabled`, `disabled` | `enabled` |
| `hakux_video_720p` | `enabled`, `disabled` | `disabled` |
| `hakux_render_scale_720p` | `1`–`3` times 1280x720, for a game running in 720p | `1` |
| `hakux_language` | `auto` (RetroArch's), `english`, `japanese`, `german`, `french`, `spanish`, `italian`, `korean`, `chinese`, `portuguese` | `auto` |
| `hakux_video_region` | `auto` (the game's region), `ntsc-m`, `ntsc-j`, `pal` | `auto` |
| `hakux_rumble` | `disabled`, `enabled` (controller vibration) | `disabled` |
| `hakux_network` | `disabled` (no cable), `lan` (system link), `insignia` (Xbox Live through Insignia via NAT), `all` (both at once) | `disabled` |
| `hakux_communicator` | `disabled`, `enabled` (an Xbox Live Communicator in player 1's controller; experimental) | `disabled` |
| `hakux_mic_sensitivity` | `medium`, `low`, `high`, `off` (the Communicator's noise gate: -38, -30 or -46 dBFS, or none) | `medium` |
| `hakux_audio_resampler` | `sinc` (higher quality, 32-tap filter; NEON on ARM64, AVX2+FMA or SSE2 on x86-64), `linear` (less CPU, softer high frequencies) | `sinc` |
| `hakux_audio_processing` | `fast` (dry mix), `dsp` (Xbox effects and stereo downmix; experimental) | `dsp` with JIT, otherwise `fast`; `fast` on a Steam Deck |
| `hakux_frame_pace` | `disabled`, `2` (after each frame the decoder waits for the GPU to finish the frame two before it), `1` (one before it) | `disabled` |

Full DSP uses the DSP56300 JIT and is the default when compiled in. `NC_APU_DSP=0|1`
overrides the audio processing option; `NC_APU_DSP_JIT=0` selects the C
interpreter for debugging. Fast mode does not create JIT instances.

LAN mode (`native/net/lan.c`) sends Ethernet frames over UDP port 3075.
Discovery broadcasts on the default-route interface, or the first
broadcast-capable interface if needed. Add peers beyond broadcast range to
`lan-peers.txt` in the save directory: `IP` or `IP:PORT`, separated by
commas, spaces or newlines; `#` starts a comment. If two devices share a
console identity, RetroArch warns and generates a new serial number and
MAC address on the next game start. Existing saves remain valid.

The Xbox Live Communicator (`native/dev/xblc.c`, from rfandango/hakuX#28) is
the controller headset for voice chat over Insignia or system link. It sits
in expansion slot A of player 1's controller (slot B stays empty: there are
no memory units). Its microphone is RetroArch's (**Settings → Audio →
Microphone**), opened only while a game's voice chat reads the Communicator's
microphone (`native/libretro/mic.c`); without one the game hears silence. A noise gate
mutes sounds that aren't a voice, such as buttons and sticks; **Communicator
Microphone Sensitivity** sets its threshold. The headset's sound is mixed into the game's
output, 3 dB down in each channel. Voice with another player is untested.
`NC_TRACE_MIC=1` logs the gate's decisions, and `NC_MIC_DUMP=<file>` saves the
microphone's first 60 seconds as raw 16-bit mono.

With **Network** on, the console has upstream's NAT backend
(`native/net/nat.c`, libslirp) for Xbox Live and the LAN backend for system link
at once (`native/net/all.c`), as one cable on a home network. DHCP gives the
console an address from its MAC, 10.0.2.16-215, one no other console on the
network keeps (`native/net/lan.c`), and Insignia's DNS server,
46.101.64.175. If your provider blocks that server, put an insigniaDNS
server's address in `insignia-dns.txt` in the save directory, using the same
format as `lan-peers.txt`. Only the first address is used.

**Load Core → Microsoft - Xbox (hakuX-lr) → Start Core** opens
[hakux-lr-dash](https://github.com/portare-ch/hakux-lr-dash) without a game.
At boot the core installs it at `C:\xboxdash.xbe` and
`C:\xodash\xonlinedash.xbe`, replacing any dashboard executables at those
paths. It keeps the other files on C:.

Under **Xbox Live**, select **Register this console**, then
**Create an Insignia account** with the subscription code Insignia emails
you. **Network** is on by default. Account recovery from this dashboard is
still pending.

The default video flags for a 4:3 NTSC console are `00080000` (480p).
Enabling 720p adds `00020000`. PAL consoles also get PAL60. Use RetroArch's
shaders for filters such as FXAA and **Core provided** for the core's 4:3 or
16:9 aspect ratio.

The remaining design targets are in [LIBRETRO_SPEC.md](../LIBRETRO_SPEC.md).

The core skips unchanged frames by default so RetroArch and MangoHud
show the game's frame rate. Early calls wait for the next Xbox frame
period. Enable **Repeat Frames** for RetroArch recording, streaming or
black-frame insertion. FPS counters then include repeats.

`HAKUX_LR_STATS=1` logs time spent in `retro_run` and the frames handed to
RetroArch each second. `HAKUX_DISP_STATS=1` logs new frames per second, frame
age and gaps between frames in any frontend.

Frame Pacing (from rfandango/hakuX#14) holds a game whose GPU work falls
behind its simulation to the render pace, so frames don't queue up as input
lag. Each second a game draws, the renderer logs a `frame pace` line
(`hakuX-lr-hle-pb`), pacing on or off: the frames, how often and how long the
decoder was held, how many frames the decoder was ahead of the GPU, and the
time from the decoder's frame to RetroArch taking it (`HAKUX_HLE_HITCH=0`
leaves that last part out). `HAKUX_PROP_DEBUG_HAKUX_PACE=0`–`3` overrides the
option's depth for a run (xboxrun takes `pace=1`).

## Insignia NAT

This backend forwards the
console's UDP 3074 through the device's UDP 3074 and asks the router to
forward that port through UPnP. For Open NAT, enable UPnP on the router or
forward UDP 3074 to the device manually. If a device firewall is enabled,
allow inbound UDP 3074 so peers can reach the console. Only one console
behind the same router can own external UDP 3074.

Timed leases renew halfway through; failed renewals retry with backoff.
Routers that require permanent leases are retried with a lease of zero.
At shutdown, the core checks ownership before removing its UPnP forward.
If ownership is unknown, it removes the forward only if the last mapping
request succeeded. A forward identified as another device's is left alone.

`NC_NET` accepts space-separated overrides before boot, such as
`NC_NET="natport=43074 upnp=off"`. These are native environment options,
not RetroArch core options:

| Option | Behavior |
| --- | --- |
| `natport=N` | Device UDP port for the console's 3074; default `3074`, `0` disables the forward. UPnP requests the same external port. |
| `upnp=on\|off\|A.B.C.D[:PORT]` | Default `on`. An address sends discovery directly to that SSDP endpoint instead of multicast; its default port is `1900`. |
| `upnplease=S` | Lease in seconds, `0`–`604800`; default `3600`, `0` requests a permanent lease. |

The `nat:` log lines explain common failures:

- **UDP port unavailable:** another program holds the device port. Outgoing
  traffic uses a free port; no local forward or UPnP request is created.
- **No router answered:** configure a manual router forward.
- **UPnP error 718:** another device owns the external port.
- **Router behind another NAT:** a private or carrier-grade external
  address means an upstream NAT, possibly the provider's, may still block peers.

## Release packages

PortareOS's `hakux-lr` package installs the release tarball. Make it from a
clean checkout of the release commit, in the same image:

```sh
HAKUX_VERSION=0.17.0 CC=clang-19 CXX=clang++-19 sh tools/native/linux-build.sh
CC=clang-19 sh tools/native/linux-package.sh 0.17.0
```

For x86-64 releases, use `sh tools/native/linux-ci-x86_64.sh 0.17.0`
or pass `-DCMAKE_SYSROOT=/opt/sysroot-jammy` to `linux-build.sh`. This
links against Ubuntu 22.04's runtimes. Without the sysroot, a build may
require newer host libraries. `BUILD-INFO` records the actual glibc
requirement from the core's symbol versions.

This writes `build/package/hakux-lr-0.17.0-aarch64.tar.gz` on ARM64 or
`build/package/hakux-lr-0.17.0-x86_64.tar.gz` on x86-64, and prints its
SHA-256. The archive contains the stripped core and info file in
`lib/libretro/`, licenses in `share/licenses/hakux-lr/`, and `BUILD-INFO` with
the source revision, compiler and dependency manifest. Sorted names, root
ownership and commit timestamps make packaging reproducible. Set the
PortareOS package's `PKG_VERSION` and `PKG_SHA256` to match the release.

`tools/native/linux-ci.sh <version>` fetches pinned sources, builds, runs
tests, packages and verifies the archive, checks generated shaders with
glslang, and validates the save-state schema. `linux-verify.py` also writes
the `.sha256` file. CI runs this in the pinned image on an ARM64 runner for
every push and keeps the package as an artifact. The x86-64 job runs
`linux-ci-x86_64.sh <version>` with `/dev/kvm`, testing the KVM backend,
core and HLE code, packaging and verifying its archive, and checking the
save-state schema. It also keeps the package and checksum as an artifact.

To release, add a `## linux-v<version>` section to `CHANGELOG.md` on
`master` and push the tag `linux-v<version>` on that commit. CI builds the
tag and publishes both archives and their checksums after both builds
pass, with the section as its notes. A version with
a suffix, such as `0.12.0-exp.1`, is a pre-release that doesn't become the
latest release. The PortareOS bump (`PKG_VERSION`, `PKG_SHA256` from the
`.sha256` asset) is still a pull request there.

On PortareOS, console data is stored under `/storage/saves/xbox/`.

## Properties

Linux startup properties use names such as
`HAKUX_PROP_DEBUG_HAKUX_APUSPIN=0`. Existing `NC_*`/`HAKUX_*` environment
options remain available. Android properties still use the Android API.
Environment configuration does not provide live control of another process.

See [PORTAREOS_HANDOFF.md](../PORTAREOS_HANDOFF.md) for measured results,
outstanding validation and the next implementation steps.
