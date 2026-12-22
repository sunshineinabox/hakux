# Changelog

## linux-v0.39.1-rf.1 (RetroForge)

hakuX-lr 0.39.1 with the standalone Linux front end back,
for RetroForge.

### What's new

- **Standalone `hakux`** — Play without RetroArch: fullscreen through SDL3 and
  Vulkan, sound through SDL audio, every gamepad as player 1, the title's
  rumble on all of them. Options are the core's plus the picture's shape,
  FXAA, upscaling and a render scale for 720p titles (`scale720=`, else
  `scale=`). Released as `hakux-0.39.1-rf.1-standalone-aarch64`.
- **The core's settings** — Every core option RetroArch shows works here by the
  same name (`hakux_render_scale=2`), on the command line or in RetroArch's own
  `hakuX-lr.opt` in the data directory. `cht=FILE` loads a RetroArch cheat file.
  `hakux --list-settings` lists them. Without `video=`, 480p, Screen Format's
  Auto and console drive timing are on now, as in RetroArch.
- **Quick savestate** — `states=DIR` keeps one state per game; F5 loads it,
  Shift+F5 saves it. A state is checked in full before the running game stops.
- **Clean exit** — SIGTERM and Ctrl+Q stop the core and sync the hard disk
  before the process ends. A title's relaunch and a state load start hakux
  again in the same process.
- **Its own log file** — The core's statistics (about 17 lines a second in a
  game) go to `hakux.log` in the data directory, not the caller's stderr (a
  session's journal); `HAKUX_LOG=stderr` keeps them there.

## linux-v0.39.1 (Linux ARM64, Linux x86-64, and Android ARM64)

- **Older Intel hosts.** Linux x86-64 now falls back to software timestamp-counter scaling when KVM cannot scale the guest clock in hardware. Hardware scaling remains the default when available. [#325](https://github.com/portare-ch/hakuX-lr/pull/325) · [Updated hardware requirements](https://github.com/portare-ch/hakuX-lr/pull/326)
- **Superman: The Man of Steel.** Fewer KVM exits for NV2A register reads raised in-game performance from 25.6 to 30.0 fps in the reported Ryzen 7 9800X3D test. [#321](https://github.com/portare-ch/hakuX-lr/pull/321)
- **Star Wars front-end performance.** NV2A FIFO changes reduce vertex-buffer write faults and improve menu performance in Jedi Starfighter and Starfighter Special Edition in x86-64 KVM tests. The menus do not yet sustain 60 fps. [#322](https://github.com/portare-ch/hakuX-lr/pull/322)
- **Optional low-latency Linux setup.** `setup-hakux-lr.sh --low-latency` opts into lower buffering and exact-content frame timing. Direct KMS launches can enable VRR on a compatible display. Default setup behavior is unchanged. [#318](https://github.com/portare-ch/hakuX-lr/pull/318)
- **Nightly builds.** CI now skips publishing another nightly when the source commit has not changed. [Workflow change](https://github.com/portare-ch/hakuX-lr/commit/45dac40c9d258175383b32fcebbb6bcb17c88251)

## linux-v0.39.0 (Linux ARM64, Linux x86-64, and Android ARM64)

- **Vulkan 1.1 support.** hakuX-lr now runs with Vulkan 1.1 loaders that support timeline semaphores. RetroArch and the core negotiate the highest Vulkan version the loader supports, up to 1.4. [#314](https://github.com/portare-ch/hakuX-lr/pull/314)
- **AMD KVM CPU accuracy.** Use the Intel reciprocal estimates for `RCPSS` and `RCPPS` on Linux x86-64, including memory operands. The correction is enabled by default on AMD. Set `NC_KVM_RSQRT=0` to turn off both RCP and RSQRT correction. [#316](https://github.com/portare-ch/hakuX-lr/pull/316) · [#317](https://github.com/portare-ch/hakuX-lr/pull/317)
- **AMD KVM performance.** Correct common memory forms of RCP and RSQRT inside the guest, avoiding a KVM exit. In the tested gameplay segment of RalliSport Challenge 2 on a Ryzen 7 9800X3D, frame rate rose from 44–48 to 60 fps with correction enabled. [Test results](https://github.com/portare-ch/hakuX-lr/pull/317#issuecomment-7176501872)
- **RetroArch core info.** Linux and Android packages now use the same core metadata.

## linux-v0.38.0 (Linux ARM64, Linux x86-64, and Android ARM64)

- **Native 720p.** Games can select 480p (on by default) or 720p (off by default). The new **Render Scale (720p)** option supports 1×, 2× and 3×, independently of the standard render scale. Output is capped at 3840×2160. Amped 2 was verified at native 720p and 4K (3×). [#310](https://github.com/portare-ch/hakuX-lr/pull/310)
- **Dead or Alive 3.** A new [720p widescreen patch](https://github.com/portare-ch/hakux-lr-patches/pull/5) preserves menu, HUD and video layout. Set console memory to 128 MB, enable the RAM limit patch and 720p, and apply both cheat entries. Tested at 1× and 3× at 59.9 fps on Linux x86-64.
- **NV2A accuracy.** Correct vertex-program NaN colours, reflection and sphere-map texture coordinates, invalid depth functions, out-of-range point sizes, polygon stipple, zero-direction cube map lookups and 16-bit floating-point depth underflow. Improve texture borders for swizzled 2D and volume textures. The 1× NV2A test run increased from 3,053 to 3,108 matching images out of 3,576. [#310](https://github.com/portare-ch/hakuX-lr/pull/310)
- **Texture handling.** Synchronize texture writes following draws so that the GPU reads the correct texels. Apply signed texture offsets outside the write-combined upload arena, eliminating a slow readback. [#310](https://github.com/portare-ch/hakuX-lr/pull/310)
- **RetroArch-only.** Remove the unused upstream standalone Android application and legacy mods submodule. Linux and Android continue to use the same Libretro core and [RetroArch cheat files](https://github.com/portare-ch/hakux-lr-patches). [#312](https://github.com/portare-ch/hakuX-lr/pull/312) · [#313](https://github.com/portare-ch/hakuX-lr/pull/313)

## linux-v0.37.5 (Linux ARM64, Linux x86-64, and Android ARM64)

- **Xbox Live game updates.** A game's updater ("Get Update" in Halo 2) no longer crashes on a console without the original dashboard. It draws with the dashboard's system fonts on C:, which a hakuX-lr hard disk did not have. The core now installs an open font (Roboto Mono, SIL Open Font License) as `C:\\Xbox.xtf` and `C:\\XBox Book.xtf` when the disk has neither, and the updater accepts it. Original fonts already on C: are left alone and still used. [#309](https://github.com/portare-ch/hakuX-lr/pull/309)

## linux-v0.37.4 (Linux ARM64, Linux x86-64, and Android ARM64)

- **Linux x86-64 KVM performance.** Read the USB controller's registers in the guest. A title's USB interrupt handler no longer exits to the core for its two register reads, about 1,000 exits a second in Halo and seven other titles checked. vCPU time outside the guest did not change measurably on a Ryzen 7 9800X3D (10.6% of one core against 10.7–10.8%). `NC_KVM_DIRECT=0` disables it together with the NV2A page. [#307](https://github.com/portare-ch/hakuX-lr/pull/307)

- **Linux x86-64 KVM performance.** When a page of guest memory is write-protected again, drop only that page from the guest's TLB instead of the whole TLB, and take a page fault's address from the guest. In Halo's opening scene on a Ryzen 7 9800X3D, vCPU time outside the guest fell from 10.7–10.8% to 8.4–8.9% of one core across two runs per configuration. Steam Deck measurements are pending. Set `NC_KVM_GUEST_FAULT=0` to disable the change. [#306](https://github.com/portare-ch/hakuX-lr/pull/306)

## linux-v0.37.3 (Linux ARM64, Linux x86-64, and Android ARM64)

- **Steam Deck installer.** Restore missing icons in RetroArch's AppImage menu, including sidebar icons, button hints and the battery indicator. Rerun the installer once to repair an existing installation. [#303](https://github.com/portare-ch/hakuX-lr/pull/303)
- **Linux x86-64 KVM performance.** Defer host memory permission updates when a guest page fault grants access. In Halo's opening scene on a Ryzen 7 9800X3D, vCPU time outside the guest fell from 15.9–16.5% to 10.1–10.9% of one core across four runs per configuration. Steam Deck measurements are pending. Set `NC_KVM_LAZY_VIEWS=0` to disable the change. [#304](https://github.com/portare-ch/hakuX-lr/pull/304)

## linux-v0.37.2 (Linux ARM64, Linux x86-64, and Android ARM64)

- **Linux x86-64 KVM performance.** D3D push-buffer kicks now make one exit to userspace instead of four when direct MMIO is available. In Halo on a Ryzen 7 9800X3D, device exits fell from about 36,000 to 12,600 per second, and vCPU time outside the guest dropped from 24.1–24.3% to 16.8% of one core. The scene held 30 fps before and after. Performance on Steam Deck still needs a retest. `NC_KVM_DIRECT=0` disables the optimization. [#300](https://github.com/portare-ch/hakuX-lr/pull/300)
- **Fewer KVM system calls.** Synchronize general registers through the shared KVM run structure where supported and complete MMIO accesses on the next guest entry. [#301](https://github.com/portare-ch/hakuX-lr/pull/301) · [#302](https://github.com/portare-ch/hakuX-lr/pull/302)
- **Hitch diagnostics.** Label host CPU samples accurately in KVM logs. [#299](https://github.com/portare-ch/hakuX-lr/pull/299)

## linux-v0.37.1 (Linux ARM64, Linux x86-64, and Android ARM64)

- **Linux setup script: RetroArch's AppImage, no Flatpak.** On SteamOS, and on AMD64 systems without a package manager, the setup script now installs RetroArch's AppImage into its own folder. Flatpak support is removed, and `--retroarch flatpak` is refused. The AppImage runs as an ordinary program of the host: it uses the host's graphics driver, `/dev/kvm` and controllers directly, and Steam sees its process and window as the game it started. Run the installer again to switch an existing Steam Deck installation; it says how to remove the Flatpak if nothing else needs it. Tested on CachyOS (install, and Halo at 30 fps through the launcher); not yet on a Steam Deck.
- **Steam Deck automatic core updates.** The launcher checks for stable core releases in the background at most once every 24 hours. It verifies the download and activates it on the next launch. Pinned releases and local builds stay on the selected version. Run the installer once to get the updater. Use `--no-auto-update` to opt out. [#297](https://github.com/portare-ch/hakuX-lr/pull/297)

## linux-v0.37.0 (Linux ARM64, Linux x86-64, and Android ARM64)

- **Save states (beta).** Save and load manually with RetroArch’s slots and hotkeys. Set **Network** to **Off (no cable)** before starting the game, use the standard **64 MB** memory setting, and load the same disc dump (ISO or its CHD). Save states include the game’s disc cache and can load in a fresh session. The game’s own save files stay separate. Rewind, run-ahead, netplay, and states from older builds are unsupported. Tested on Linux x86-64 with AMD KVM in Dead or Alive 3, Halo, and Burnout 3. [#295](https://github.com/portare-ch/hakuX-lr/pull/295)
- **Prince of Persia: The Sands of Time.** Fix a green strip on the right edge by keeping each glow pass within its texture bounds. Verified in the opening scene and first playable room on Linux x86-64 with RADV. [#294](https://github.com/portare-ch/hakuX-lr/pull/294)
- **Steam Deck Desktop Mode.** The application menu launcher uses the signed-in account’s Steam shortcut to enable controller input. If Steam cannot launch the shortcut, RetroArch starts directly and shows a notification with recovery instructions. [#296](https://github.com/portare-ch/hakuX-lr/pull/296)
- **Steam Deck audio and Linux VSync.** Audio Processing **Auto** selects **Fast** on Deck LCD and OLED. **Full DSP** remains selectable. The Linux installer disables RetroArch VSync by default because the core paces frames. Rerun the installer to pick up the launcher and configuration changes. Set `video_vsync = "true"` in `user.cfg` to re-enable it. The installer tests passed with a simulated Steam client. Controller input and Halo intro performance still need a test on a Deck. [#296](https://github.com/portare-ch/hakuX-lr/pull/296)

## linux-v0.36.3 (Linux ARM64, Linux x86-64, and Android ARM64)

- **Prince of Persia: The Sands of Time.** Fix a freeze during the intro movies: a polling thread now yields without resetting its scheduler quantum, so other game threads can run. In Linux x86-64 `xboxrun` tests, 2 of 7 runs froze before the fix and 0 of 12 after; a separate run reached the first room. The fix has not yet been retested in RetroArch or on ARM64. [#293](https://github.com/portare-ch/hakuX-lr/pull/293)
- **ARM64 80-bit x87.** Handle x87 stack overflow and underflow faults like the original CPU, and make `FFREEP` free its register before popping. On the Retroid Pocket Nova, the optional full 80-bit mode (`NC_FEX_X87=80`) now passes all 15 Xbox low-level CPU tests, up from 14; the default mode remains at 12 of 15. [#292](https://github.com/portare-ch/hakuX-lr/pull/292) · [test results](https://github.com/portare-ch/hakux-lr-compat/pull/39)

## linux-v0.36.2 (Linux ARM64, Linux x86-64, and Android ARM64)

FEX’s optional 80-bit x87 mode (`NC_FEX_X87=80`) now reports floating-point exceptions correctly. New guest threads start at the Xbox’s 53-bit precision, which fixes double rounding in the 80-bit mode. On the Retroid Pocket Nova, TestFloat F32, F64, and ExtF80 all pass in this mode, bringing the Xbox CPU suite from 11 to **14 of 15** passing tests. The remaining failure is MMX/x87 Aliasing & EMMS. The default FEX mode still passes 12 of 15. [#291](https://github.com/portare-ch/hakuX-lr/pull/291)

## linux-v0.36.1 (Linux ARM64, Linux x86-64, and Android ARM64)

- **World Championship Poker 2.** Fix a crash during the opening movies by running the game’s loader thread in the same order as the Xbox. The fix was verified through the character-select prompt in RetroArch on Linux x86-64. [#286](https://github.com/portare-ch/hakuX-lr/pull/286)
- **ARM64 reciprocal estimates.** FEX now matches the Pentium III’s `RCPSS` and `RCPPS` results. All 29 checks in the Xbox CPU suite’s SSE Approximations test pass on the Retroid Pocket Nova, up from 24. [#287](https://github.com/portare-ch/hakuX-lr/pull/287)
- **ARM64 floating point.** Improve SSE and x87 exception flags, NaN handling, and x87 underflow. TestFloat F32 now passes all eight functions on the Nova, bringing the Xbox CPU suite from 8 to 12 of 15 passing tests. Remaining failures are MMX/x87 aliasing and `EMMS`, TestFloat F64 multiply and divide, and ExtF80. [#288](https://github.com/portare-ch/hakuX-lr/pull/288) · [#290](https://github.com/portare-ch/hakuX-lr/pull/290)

## linux-v0.36.0 (Linux ARM64, Linux x86-64, and Android ARM64)

- **Native widescreen.** Screen Format **Auto** now selects 16:9 for 331 known North American titles with native widescreen support when the frontend reports a wide display or leaves the display size unknown. **Normal** forces 4:3. An applied widescreen patch still takes priority in Auto. [#276](https://github.com/portare-ch/hakuX-lr/pull/276)
- **ARM64 CPU accuracy.** Update FEX and use the modeled Intel reciprocal-square-root values for `RSQRTSS` and `RSQRTPS`. Correct x87 integer stores for invalid and out-of-range inputs and preserve full precision in adjacent 64-bit integer load/store pairs. [#278](https://github.com/portare-ch/hakuX-lr/pull/278) · [#280](https://github.com/portare-ch/hakuX-lr/pull/280) · [#281](https://github.com/portare-ch/hakuX-lr/pull/281)
- **Vulkan depth clears.** Restore 24-bit floating-point depth clears to infinity on Mesa 26.3 RADV. The 1× NV2A test run on Mesa 26.3.1 rose from 2,955 to 3,050 matching images out of 3,576. [#274](https://github.com/portare-ch/hakuX-lr/pull/274)
- **Bump maps.** Preserve both 16-bit channels and their signed filtering when sampling R16B16 textures. Correct the luminance calculation for those textures. [#275](https://github.com/portare-ch/hakuX-lr/pull/275)

The CPU differential tests ran on the Retroid Pocket Nova. All four tested reciprocal-square-root forms matched the Intel model, and all 19 affected x87 integer-store and round-trip forms matched the x86 reference across 2,048 inputs each. [#279](https://github.com/portare-ch/hakuX-lr/pull/279) · [#280](https://github.com/portare-ch/hakuX-lr/pull/280) · [#281](https://github.com/portare-ch/hakuX-lr/pull/281)

## linux-v0.35.2 (Linux ARM64, Linux x86-64, and Android ARM64)

- **Morrowind.** Fix a boot crash when the game closes a disc file while a read is still pending. [#273](https://github.com/portare-ch/hakuX-lr/pull/273)
- **Surface clipping and shared buffers.** Skip draws and clears when the clip has zero width or height, and preserve pixels when a game draws to the same video memory through different colour formats. [#270](https://github.com/portare-ch/hakuX-lr/pull/270) · [#271](https://github.com/portare-ch/hakuX-lr/pull/271)
- **Textures and 2D copies.** Use the correct row layout when a texture shares memory with a render target, and preserve the destination layout of overlapping 2D copies. [#272](https://github.com/portare-ch/hakuX-lr/pull/272)

The Morrowind fix was tested in three runs on Linux x86-64. The longest reached the game world. In the x86-64 NV2A tests for #271, Surface clip improved from 21 to 37 matching images out of 47 at both 1× and 2×.

## linux-v0.35.1 (Linux ARM64, Linux x86-64, and Android ARM64)

- **Rendering above 1×.** Align scaled rendering with the Xbox pixel grid and use the corresponding pixel when a game reads back a render target. This improves the accuracy of edges and effects that sample rendered images. [#266](https://github.com/portare-ch/hakuX-lr/pull/266) · [#269](https://github.com/portare-ch/hakuX-lr/pull/269)
- **RetroArch integration.** Add Libretro Buildbot jobs for all three platforms and update the bundled core info with their requirements. [#267](https://github.com/portare-ch/hakuX-lr/pull/267) · [#268](https://github.com/portare-ch/hakuX-lr/pull/268)

On Linux x86-64, 2,996 of 3,576 NV2A test images matched the hardware capture at 2×, 3,008 at 3×, and 2,993 at 4×. Burnout 3 was smoke-tested at 2×. [#269](https://github.com/portare-ch/hakuX-lr/pull/269)

## linux-v0.35.0 (Linux ARM64, Linux x86-64, and Android ARM64)

RetroArch now lists **Microsoft - Xbox (hakuX-lr)**. Linux and Android downloads use the `hakux-lr-` prefix.

- **Burnout 3: Takedown.** Fix glow streaks that lingered over dark parts of the track. The affected glow pass can now fade low-intensity pixels out of its 16-bit buffer. [#264](https://github.com/portare-ch/hakuX-lr/pull/264)
- **Upgrade from the old core name.** The Linux installer can still open older archives and keeps existing saves and Steam shortcuts accessible. For manual installs and older PortareOS images, follow the [upgrade guide](https://github.com/portare-ch/hakuX-lr/blob/linux-v0.35.0/USER_GUIDE.md#upgrading-from-the-old-core-name). [#265](https://github.com/portare-ch/hakuX-lr/pull/265)

In the first race of the US version of Burnout 3 at 2× scale on a Radeon RX 9070 XT, the glow buffer cleared when there were no bright objects on screen. Both runs measured 59.9 fps.

## linux-v0.34.0 (Linux, aarch64 and x86-64, and Android)

Lower CPU usage on ARM64 and x86-64, easier widescreen and 60 fps patch selection, and a Steam Deck installer.

### Changes

- **ARM64 performance** (#261): Reduce CPU work in the graphics decoder. On the Retroid Pocket Nova, Project Gotham Racing's decoder used about 26% of one CPU core, down from 35%.
- **x86-64 audio performance** (#258): Use SSE4.1 rounding instructions in the audio processor. In the tested Project Gotham Racing 2 race, the two audio threads used 28.1% of one CPU core, down from 37.6%. These measurements describe CPU usage, not equivalent FPS gains.
- **Audio Processing: Auto** (#257): The new default selects Fast with Potato accuracy and Full DSP at other levels; Android keeps Fast. Fast skips DSP reverb and effects. Explicit Fast or Full DSP settings are preserved, so existing users must select Auto to use the new behaviour.
- **Independent patch toggles** (#260): Enable compatible widescreen and 60 fps patches together, with a separate entry for each feature. Conflicting byte writes are rejected before any patch is applied.
- **Screen Format: Auto** (#259): The new default selects 16:9 when an applied patch requests widescreen, and 4:3 otherwise. Existing screen-format choices are preserved; select Auto to use this behaviour and set RetroArch's aspect ratio to Core provided. Patches carrying the new widescreen marker require this release or newer.
- **Steam Deck setup** (#255): Install through RetroArch Flatpak, add a Steam shortcut, and detect EmuDeck's Xbox games folder. The setup script does not request root; KVM access is still required. Other Linux systems can select Flatpak or AppImage, and game symlinks are supported.
- **Patch sources** (#256): Update the patches submodule with Need for Speed Underground and Underground 2 patches, and document how Android app builds fetch the latest mods.

### Testing

Linux ARM64 and x86-64 CI passed. PR #261 reports 30/30 HLE unit tests and 35/35 native tests; its full x86-64 graphics comparison was unchanged at 3,016 of 3,556 cases meeting the comparison threshold. This does not imply pixel-perfect rendering.

Steam Deck installation has installer and launcher regression coverage and an AppImage smoke test on CachyOS. Installation on a real Steam Deck, Flatpak with KVM, and Gaming Mode controls remain untested. Android ARM64 remains experimental.

Available for Linux ARM64, Linux x86-64 (KVM), and Android ARM64.

## linux-v0.33.3 (Linux, aarch64 and x86-64, and Android)

Fix an extra frame of display delay in games that queue multiple completed frames, including **Need for Speed Underground 2**, **Project Gotham Racing 2**, **Burnout 3** and **Midtown Madness 3** (#254).

Display flips now show the frame whose front buffer the game requested, instead of always showing the oldest queued frame. In NFS Underground 2's 30 fps races, this removes an unnecessary frame of delay — about 33 ms.

### Testing

PR #254 reports 30/30 HLE unit tests and 35/35 native tests. In a 150-second headless x86-64 NFSU2 run, internal swap-to-guest-flip delay fell from 58 ms to 25 ms. The delivered frame rate was unchanged across the tested games.

These are internal timing measurements; total controller-to-screen latency was not measured. The full graphics-test suite has not been rerun for this change.

Available for Linux ARM64, Linux x86-64 (KVM), and Android ARM64 (experimental).

## linux-v0.33.2 (Linux, aarch64 and x86-64, and Android)

Hotfix for menu audio in **Need for Speed Underground 2** and rendering into overlapping framebuffers.

### Fixes

- **Need for Speed Underground 2 audio** (#253): Fix clicks and brief dropouts when navigating menus, caused by an unstable voice filter since v0.25. The correction also applies to other games using the same default filter setting.
- **Overlapping framebuffers** (#252): Keep shared pixels in sync when one render target starts inside another's memory, including across 2D copies. This fixes all eight Image blit overlap tests.

### Testing

PR #253 reports 30/30 HLE tests and 35/35 native tests. A 57-second NFSU2 menu recording had no detected spikes or dropouts after the fix.

The full graphics-test run gained eight passing overlap tests with no newly failing cases. Breakdown was checked for rendering regressions, and OutRun 2006 was played on Linux x86-64.

Available for Linux ARM64, Linux x86-64 (KVM), and Android ARM64 (experimental).

## linux-v0.33.1 (Linux, aarch64 and x86-64, and Android)

Fix rendering in **OutRun 2** and **OutRun 2006: Coast 2 Coast**. A regression introduced in v0.32.0 could leave races covered in persistent smoke.

The hotfix restores framebuffer copies that were incorrectly clipped away when games selected a null clip object (#251). It also corrects the corresponding blend-context check. The fix applies at every Accuracy Level, including Potato.

### Testing

PR #251 reports 30/30 HLE tests and 35/35 native tests. OutRun 2006 was checked in RetroArch on Linux x86-64, and the full graphics-test run showed unchanged Image blit results.

Available for Linux ARM64, Linux x86-64 (KVM), and Android ARM64 (experimental).

## linux-v0.33.0 (Linux, aarch64 and x86-64, and Android)

Potato mode is here, designed with lower-powered handhelds in mind — especially the legendary OGU. NBA Inside Drive 2003 has been the test game of choice during the performance work.

### Accuracy Level

Choose a preset in RetroArch under **Quick Menu → Core Options → Accuracy Level**, then restart the game:

- **Potato – Performance:** Fast combiners and approximations for signed blending and dithering after blending into 16-bit targets. Intended for constrained devices; some colours and effects may look different.
- **Medium – Balanced:** Accurate combiners and signed blending, with approximate post-blend dithering. Recommended for general play.
- **High – Accuracy:** Enables all implemented graphics accuracy features supported by the device.
- **Custom – Individual settings:** Preserves your existing Combiner Precision setting. This remains the default, so select Potato explicitly to try it.

Render scale and audio settings remain separate. The preset mapping is provisional, and results depend on the game and GPU.

### Testing

PR #250 reports 30/30 HLE tests and 35/35 native tests. All four presets were checked in RetroArch on Linux x86-64.

Measurements of individual settings on the Retroid Pocket Nova found about 2% fewer GPU cycles with fast combiners at 1x and 6% at 2x in NBA Inside Drive 2003. Approximate post-blend dithering used 37% fewer GPU cycles in the tested Jet Set Radio Future sequence. These measure GPU work, not equivalent FPS gains or the combined Potato preset. OGU-specific performance measurements are still pending.

Available for Linux ARM64, Linux x86-64 (KVM), and Android ARM64 (experimental).

## linux-v0.32.2 (Linux, aarch64 and x86-64, and Android)

Follow-up performance hotfix for the graphics decoder (#249). Vertex-array
checks now use a cached list of render-target memory ranges, rebuilt when
targets or object slots change. The carried-attribute loop also stops at
the last attribute in use. No change in rendering behaviour is intended.

In the tested 120-second NBA Inside Drive 2003 sequence on a Ryzen 7
9800X3D, decoder CPU time fell from 24.6–24.9 seconds with #248 to
23.3–23.5 seconds, close to v0.26.0's 23.5–24.2 seconds. This measures CPU
work, not an equivalent increase in game frame rate. Nova measurements
for the final revision are pending; the OGU has not been measured.

**Lower-end devices:** Use [v0.26.0](https://github.com/portare-ch/hakuX-lr/releases/tag/linux-v0.26.0)
for now if recent versions remain too slow. A low accuracy mode is still
being implemented and tested.

### Testing

PR #249 reports 29/29 HLE tests, 35/35 native tests, and passing Linux
ARM64 and x86-64 CI. A full graphics-test run on an earlier revision
matched the previous master, with 3,008 of 3,556 cases meeting the
comparison threshold. That run predates the final cache-invalidation
change. Android ARM64 remains experimental.

## linux-v0.32.1 (Linux, aarch64 and x86-64, and Android)

Performance hotfix for the graphics decoder (#248). Render-target memory
checks and texture-format lookups now avoid repeated linear searches,
reducing CPU overhead without intentionally changing rendering accuracy.

In the tested 120-second NBA Inside Drive 2003 sequence on the Retroid
Pocket Nova, decoder CPU time fell from about 37–39 seconds to 30 seconds.
This measures CPU work, not an equivalent increase in game frame rate.
The OGU has not been measured.

**Lower-end devices:** Use [v0.26.0](https://github.com/portare-ch/hakuX-lr/releases/tag/linux-v0.26.0)
for now if recent versions remain too slow. A low accuracy mode is still
being implemented and tested.

### Testing

Linux ARM64 and x86-64 CI passed. The hotfix was tested with NBA Inside
Drive 2003 on the Nova and Linux x86-64 (KVM). The PR reports HLE tests
29/29, native tests 35/35, and a full graphics-test run with no newly
failing cases against the previous master. Android ARM64 remains
experimental.

## linux-v0.32.0 (Linux, aarch64 and x86-64, and Android)

**Lower-end devices:** Use [v0.26.0](https://github.com/portare-ch/hakuX-lr/releases/tag/linux-v0.26.0)
for now. A low accuracy mode is still being implemented and tested.

This release improves NV2A shading, framebuffer copies, depth handling
and vertex positioning. In the full graphics-test run, 3,005 of 3,556
tests meet the comparison threshold against Xbox reference captures,
up from 2,727 in 0.31.0. See the [graphics test results](https://hakuxlr.portareos.org/nv2atests/)
for the breakdown.

### Fixes

- **Shading and alpha testing** (#240) — Use the correct vertex for
  flat-shaded colours, compare alpha as 8-bit values and round vertex
  colours before interpolation. Shade model now passes 168/168 and
  Alpha func passes 16/16.
- **Framebuffer copies and textures** (#241, #247) — Keep newer GPU
  rendering intact when copying into a framebuffer, apply blit clipping
  and blending, and correct dot-product texture mappings and the alpha
  values of render targets without an alpha channel.
- **Depth and W buffering** (#242, #244, #245, #247) — Apply the selected
  depth range, improve depth readback and match the Xbox's truncation of
  fixed-point depth. Drivers with `VK_EXT_depth_range_unrestricted` can
  store 24-bit floating-point depth without the previous scaling.
- **Vertex positioning** (#246) — Truncate positions to the NV2A's
  1/16-pixel grid where polygon offsets are exact. Other devices keep the
  existing positioning rule.
- **Wireframe and culling** (#241, #243, #247) — Improve polygon outlines,
  near/far culling and handling of invalid graphics state. Correct
  screen-linear interpolation when texture perspective is disabled.
- **Fog** (#245) — Handle infinite fog coordinates with a zero multiplier
  as the Xbox does.

### Testing

Linux CI builds and tests passed on ARM64 and x86-64. The graphics
comparison and game checks used Linux x86-64 (KVM). HLE unit tests pass
29/29 and native x86-64 tests pass 35/35.

Short game checks covered Halo 2, Burnout 3, Dead or Alive 3, Conker and
Forza. Longer checks for decal flicker in Burnout 3 and Dead or Alive 2
remain pending, as does gameplay testing on ARM64 devices. Android ARM64
remains experimental. Graphics-test matches use the suite's comparison
threshold and do not imply pixel-perfect rendering.

## linux-v0.31.0 (Linux, aarch64 and x86-64, and Android)

This release improves NV2A blending, bump mapping, lighting and depth
handling. In the full graphics-test run, 2,727 of 3,556 tests now meet
the comparison threshold against Xbox reference captures, up from 2,113
in 0.30.0. See the [graphics test results](https://hakuxlr.portareos.org/nv2atests/)
for the breakdown.

### Fixes

- **Blending and render targets** (#237) — Correct signed blend
  equations and recycle temporary upload images. Previously, uploads
  could silently stop after eight different image sizes. The Blend tests
  suite now passes 105/105 and Texture render target passes 42/42.
- **Window clipping** (#237) — Use the clip rectangles selected by the
  game, including single-pixel rectangles. Window clip now passes 92/92.
- **Bump mapping** (#236) — Correct bump-offset scaling, filtering,
  signed 16-bit texture formats and luminance.
- **Textures and lighting** (#235) — Improve point sampling at texel
  boundaries and apply the selected material colour to ambient lighting.
- **Depth buffers** (#238) — Write floating-point depth back to Xbox
  memory, preserve clears when switching between fixed and floating-point
  formats, and keep vertices already on the NV2A's subpixel grid in place.
- **Polygon offset** (#239) — Use exact depth-bias units on drivers that
  support `VK_EXT_depth_bias_control` with `floatRepresentation`. Other
  drivers keep the existing path.

### Testing

Validation used Linux x86-64 (KVM), render scale 1x and synchronous
pipeline compilation. HLE tests pass 28/28 and native tests pass 35/35.
Short smoke runs of Burnout 3, Dead or Alive 3, Halo 2 and Conker
completed without errors.

The graphics-test count uses the suite's comparison threshold; it does
not mean every pixel matches. Longer gameplay checks remain pending,
particularly decals in Burnout 3 and Dead or Alive 2, Midnight Club 3's
headlights and Dead or Alive 3's character selection. These changes have
not been tested on ARM64 hardware; Android ARM64 remains experimental.

## linux-v0.30.0 (Linux, aarch64 and x86-64, and Android)

This release improves NV2A rendering accuracy, with fixes for shadows,
fog, texture formats and render-target reuse. It also fixes a GPU FIFO
wait that could hang nxdk graphics tests.
See the [graphics test results](https://hakuxlr.portareos.org/nv2atests/)
for the current breakdown.

### Fixes

- **Shadows and textures** (#231) — Correct depth-texture comparisons,
  per-stage shadow filtering, texture border colours and linear row
  pitches, including YUY2/UYVY textures.
- **Render-target reuse** (#231, #232, #234) — Read updated memory when
  a texture differs from the render target at the same address. Wait for
  pending GPU copies before reading that memory as textures or vertices.
- **Vertex attributes and lighting** (#232) — Preserve the last vertex's
  attributes for later draws that omit them, and use the correct component
  of a vertex shader's fog output.
- **Fog** (#234) — Match the Xbox's exponential fog calculations and
  handling of infinite and NaN fog terms.
- **GPU FIFO** (#233) — Clear acknowledged PFIFO interrupt bits and
  preserve the cache-drain state expected by pbkit. The Image blit suite
  now completes during full graphics-test runs.

### Testing

The latest full-disc comparison against Xbox reference captures matches
2,113 of 3,556 tests, excluding deprecated cases. Native tests pass 35/35
and HLE tests pass 28/28. Validation used Linux x86-64 (KVM), render scale
1x and synchronous pipeline compilation.

Earlier changes passed short game smoke runs. The final fog changes have
not yet been retested in retail games or on ARM64 devices.

## linux-v0.29.0 (Linux, aarch64 and x86-64, and Android)

The AMD64 (x86-64) KVM backend now passes all 15 tests and all 183 checks
in `nxdk_low_level_cpu_tests`, covering FPU, SSE, MMX and TestFloat.
See the [CPU test results](https://hakuxlr.portareos.org/cputests/)
for the full breakdown.

### Fixes

- **AMD64 CPU accuracy** (#230) — Start each thread with the Xbox's
  default 53-bit x87 precision. This fixes double-rounding errors and an
  incorrect underflow flag in TestFloat F64, completing the CPU test pass.
- **Spartan: Total Warrior** (#229, #125) — Correct the bump-mapping
  matrix order. In-engine intro scenes now show their normal colours
  instead of green and purple.

### Testing

The CPU test pass was verified on Linux x86-64 (KVM) with a Ryzen 7
9800X3D. The CPU fix also passed 34 CTest checks and short smoke runs of
Spartan: Total Warrior and Street Fighter Anniversary Collection.
The CPU result above applies to the AMD64 KVM backend.

## linux-v0.28.0 (Linux, aarch64 and x86-64, and Android)

This release improves game compatibility with more reliable texture-cache
updates and a kernel memory layout closer to the original Xbox.

### Game fixes

- **Street Fighter Anniversary Collection (3rd Strike)** (#156) —
  Refresh every cached texture when the game updates a shared texture
  atlas. This restores missing menu text and fixes corrupted sprites on
  the Super Arts selection and VS screens.
- **Samurai Shodown V** (#116) — The same texture-cache fix restores
  complete stage backgrounds and the round timer.
- **Shin Sangoku Musou 3** (#121) — Allocate thread stacks, system memory
  and kernel pool pages in a shared, console-like address range. This
  fixes a crash when the first battle loads.

### Testing and limitations

- The fixes were tested on Linux x86-64 (KVM). The two pull requests
  report 34 passing local CTest checks each and short game smoke tests.
- The new system-memory layout affects all games. A broad compatibility
  pass and loading older savestates have not yet been verified. The
  changes have not been tested on an ARM64 device.
- Tomb Raider: Legend still has an intermittent heap-corruption crash.
  It was seen during testing of the new memory layout, but was also
  present in earlier builds. Samurai Shodown V may still log
  "texture table full" messages without visible rendering problems.

## linux-v0.27.0 (Linux, aarch64 and x86-64, and Android)

- **AMD CPUs** — On an AMD host the KVM backend gives `RSQRTSS` and
  `RSQRTPS` the Intel results the Xbox's CPU returns. It is on by default:
  the booted XBE is scanned for the instructions and each one is corrected,
  those with a register source inside the guest. `NC_KVM_RSQRT=0` turns it
  off, and `NC_KVM_RSQRT_SITES` corrects explicitly listed addresses in
  place of the scan. Intel hosts execute the original instructions.
- **Kernel and game compatibility** (#215)
  - A file can be waited on from the moment it is opened. KOF: Maximum
    Impact - Maniax boots instead of staying on a black screen.
  - Hard-disk files keep the share access they were opened with; an open
    that conflicts is refused. Mission: Impossible - Operation Surma starts
    a new game.
  - A thread's base priority stays within the range of a game's process,
    and a suspended thread no longer takes the object it was waiting for.
- **Video** (#215) — A frame the game wrote into its frame buffer itself is
  shown as the video mode lays it out, whatever render target is still
  bound. Aquaman: Battle for Atlantis shows its intro movies.
- **Console memory** (#184) — Add **Console Memory** options for 64 MB
  (default), 128 MB or 256 MB. Games keep their XBE's 64 MB limit unless
  **Patch Games for Console Memory** is enabled (off by default).
  GPU access is capped at 128 MB; additional RAM is available to the CPU.
  Both options require a game restart and leave game files unchanged.
- **Small render target writebacks** (#119, #147) — Write drawn small
  targets back at decoder idle, before the game reuses their memory.
  This fixes crashes in The Sims and Tony Hawk's American Wasteland.
- **Render target self-sampling** (#97, #98) — Sample a snapshot when a
  projective texture stage reads the active target at a different size.
  This fixes washed-out menus in Prince of Persia: Warrior Within and
  The Two Thrones.
- **SX Superstar** (#114) — Avoid writing stale render targets into
  freed memory after a video-mode change. This fixes a crash at the
  main menu.
- **Star Wars Jedi Knight: Jedi Academy** (#126) — Ignore a draw Begin
  sent while a primitive is still open, as the console does. This fixes
  the torn character models in the intro and the blurry patch on the
  ground in the first level.

## linux-v0.26.0 (Linux, aarch64 and x86-64, and Android)

- **Video** (#199) — 480p is enabled by default in RetroArch. PAL60 is
  enabled for PAL consoles.
- **Framebuffer and depth copies** (#200, #202, #205, #210) — GPU copies
  from framebuffers and linear D24S8 or D16 depth buffers can read back
  the latest rendered data. The NV2A now signals completion for copies
  that request a notifier. This also lets `nxdk_pgraph_tests` capture
  rendered frames and depth buffers.
- **Rendering accuracy** (#204, #206–#210, #212) — Decode more inline
  vertex attributes and correct R16B16 texture channels, point sizes,
  spotlight saturation, colour clears and specular output. Skip GPU
  methods while the active graphics class is zero.
- **Vulkan pipelines** (#211) — Recycle the pipeline table when it fills
  and keep pipelines alive until the GPU finishes using them. Retry a
  pipeline that ran out of memory once the retired pipelines are freed.
- **ARM64 CPU** (#217, #218) — Update FEX and round single-precision x87
  arithmetic once. The rounding step keeps the wider exponent range
  used by the x87 emulation.
- **Kernel faults** (#181) — Pass faults in kernel calls to the game's
  exception handlers. This fixes the RetroArch crash during the intro
  of Rainbow Six: Lockdown. The game can still stop later (#148).

## linux-v0.25.2 (Linux, aarch64 and x86-64, and Android)

- **Cheats** — Off by default in RetroArch and the Android app. Applied
  cheats, patches, mods and uncapped frame rates disable Xbox Live until
  the game restarts. System link remains available.

## linux-v0.25.1 (Linux, aarch64 and x86-64, and Android)

- **Frame rate** — The core skips unchanged frames by default so FPS
  counters show the game's frame rate. Enable **Repeat Frames** for
  RetroArch recording, streaming or black-frame insertion.

## linux-v0.25.0 (Linux, aarch64 and x86-64, and Android)

- **Insignia account recovery** (#185) — Under **Xbox Live**, select
  **Recover an Insignia account** and enter your gamertag and the 16-digit
  recovery number revealed on Insignia's website. Recovery refreshes the
  matching account slot or uses a free slot, preserves other accounts, and
  resumes a failed local save without repeating the recovery request.
  Recovery and persistence after restart were verified on Linux x86-64.

## linux-v0.24.0 (Linux, aarch64 and x86-64, and Android)

Set up Insignia from the bundled dashboard. In RetroArch, load the core
and select **Start Core**. On Android, the app's Xbox Live setup wizard
opens the same dashboard.

- **Insignia** (experimental, #192) — Under **Xbox Live**, select
  **Register this console**, then **Create an Insignia account** with the
  subscription code from Insignia. Registration and signup work without
  Microsoft's dashboard or the separate Setup Assistant. On-console
  account recovery is still pending.
- **Dashboard** (#188, #192) — At boot, the core installs the bundled
  dashboard at `C:\xboxdash.xbe` and `C:\xodash\xonlinedash.xbe`, replacing
  any dashboard executables at those paths. It keeps other files on C:.
- **Network** (#84, #192) — One switch enables Xbox Live and system link
  together and defaults to On. System link consoles negotiate separate
  IP addresses. Older Android network modes migrate to On, and explicit
  Off stays off.
- **Console HDD keys** (#191) — New consoles store a random HDD key in
  EEPROM. Existing consoles keep their key. First boots with saves or
  downloadable content already on E: use the legacy key. Android
  re-signs saves transferred between consoles.
- **Homebrew and EEPROM** (#186, #187) — Honor NV2A DMA base addresses so
  nxdk programs such as the dashboard can render. Persist guest EEPROM
  writes over SMBus, with RetroArch settings taking priority at boot.
- **Multi-game discs** (#188, #190) — Map `D:` to a game's disc subfolder
  when it launches from there. The Star Wars - The Clone Wars + Tetris Worlds
  disc reaches its menu and can launch both games.

Downloads include Linux ARM64 and x86-64 builds and an experimental
RetroArch core for Android ARM64.

## linux-v0.23.0 (Linux, aarch64 and x86-64, and Android)

A compatibility-focused release with fixes for Xbox audio, rendering,
memory, file I/O and game loading. It also adds XBE patches through
RetroArch's Cheats menu.

### Graphics

- **Full-height framebuffers** (#180) — Thrillville and Wallace & Gromit:
  The Curse of the Were-Rabbit now render their full 640 x 480 images
  instead of losing the bottom of the frame. Adjacent allocations are
  treated as one physical run only when they share a caller, preserving
  the oversized-target guard needed by NBA Inside Drive 2003.
- **NV2A 2D blits** (#182) — Respect source/destination pitch and GPU tile
  boundaries, including a partial last row. WWE WrestleMania 21 reaches
  its main menu with audio instead of corrupting its own push buffer.
  A separate crash after further menu input remains under investigation.

### Kernel and game compatibility

- **Unbuffered overlapped writes** (#179) — Return `STATUS_PENDING` for
  asynchronous hard-disk transfers without an explicit event. Sniper
  Elite now reaches player-name entry; Rogue Trooper reaches its tutorial
  with sound. Buffered writes retain immediate completion.
- **More contiguous allocations** (#175) — Raise the limit from 4,096 to
  32,768 blocks. Wings of War loads its first mission, SNK vs. Capcom:
  SVC Chaos reaches a fight, and Shrek Super Party reaches its game
  selection. With the DSP fix below, The Simpsons: Road Rage reaches
  playable races.
- **Directory wildcard matching** (#176) — Correct `*.` and `*.*`
  matching for names without extensions. Trivial Pursuit: Unhinged
  now finds its language directories and reaches profile selection.
- **More XBE sections** (#174) — Support up to 1,024 sections instead of
  256. Spikeout: Battle Street loads and reaches its player-name screen.
- **Nested exceptions** (#177) — Raise the per-thread exception limit
  from 8 to 64, fixing XIII's early exception overflow. Older savestates
  remain supported.

### Audio and stability

- **DSP56300 JIT loop returns** (#178) — Handle subroutine returns at
  the end of a `DO` loop correctly. Fixes DMA stalls, missing audio and
  hangs in games including WWE Raw 2, Oddworld: Munch's Oddysee,
  Project: Snowblind, Genma Onimusha, The Simpsons: Road Rage,
  RollerCoaster Tycoon and Whiplash. The DSP JIT regression suite
  passed 1,053 tests on x86-64.

### Patches and tools

- **XBE patches through RetroArch cheats** (#169) — Apply widescreen
  and other executable patches from `.cht` entries, matched to the
  original XBE by CRC-32 and size. Use `tools/mods/xbe-to-cht.py`
  for IPS/BPS or patched-XBE conversion; enable the cheat, apply
  changes and restart. Ordinary memory cheats remain supported.
- **Community patch repository** (#173) — Keep Android mods and
  converted RetroArch patches in
  [hakux-lr-patches](https://github.com/portare-ch/hakux-lr-patches).
  The Android app uses the `patches` submodule; initialize it when
  building the app. Six 60 FPS mods have been converted to `.cht`
  entries; refresh-rate-dependent 120 FPS mods remain Android-only.

### Testing

The fixes above were tested primarily with RetroArch 1.22.2 on x86-64
Linux with KVM. Linux CI builds and tests both architectures; the Android
ARM64 core remains experimental and has not been tested on a device.
Game progress described above is not a guarantee of full playability.

## linux-v0.22.0 (Linux, aarch64 and x86-64, and Android)

### Graphics

- **NV2A logic operations** — Apply framebuffer logic operations on
  Vulkan GPUs that support them. Logic operations take precedence over
  blending, and invalid register values leave the previous state intact.
- **GL-style texture clamping** — Keep the edge texel with nearest
  filtering and blend with the border color with linear filtering.
  Mip selection still uses the original texture gradients, and fractional
  minimum and maximum LOD limits are now applied with mipmapping.
  Draws that do not use GL-style clamp keep their existing shader cache keys.

These paths were checked with shader tests and Linux smoke tests.
Their use in retail games and output on Xbox hardware remain unverified.

### Licensing

- Clarify which hakuX-lr files are available under GPL-2.0-or-later and
  document upstream hakuX, xemu, and the combined core's licensing in
  `LICENSE`.

The Android ARM64 core remains experimental and targets Android 9 or newer.

## linux-v0.21.0 (Linux, aarch64 and x86-64)

This release brings the measured Xbox voice processor behavior from xemu
to hakuX-lr, improves video overlays and NV2A rendering, and makes the
x86-64 core load on Ubuntu 22.04.

### What's new

- **More accurate Xbox audio** — Port raddad772's work from
  [xemu #3105](https://github.com/xemu-project/xemu/pull/3105). HRTF routing,
  filters, attenuation, envelopes, LFOs and multipass mixing follow retail
  Xbox measurements. The hardware resampler is now the default. Sinc and
  linear remain selectable under **Audio Resampler**. In the
  [retail console probe comparison](https://github.com/portare-ch/hakuX-lr/pull/166#issuecomment-6712645972),
  exact matches rose from 237 to 587 of 770 rows. Envelope and LFO timing
  still differ in some cases.
- **NV2A rendering** — Add solid, wireframe and point fill modes for front
  and back faces, with line and polygon smoothing where Vulkan supports
  them. **Combiner Precision** offers optional 9-bit stage rounding.
  Accurate is the default on x86-64 Linux and Fast on ARM64.
- **Ubuntu 22.04 on x86-64** — Lower the core's glibc and libstdc++ runtime
  requirements. KVM still needs Linux 5.16 or newer, so Ubuntu 22.04 users
  on the original 5.15 kernel need an HWE or newer kernel.
- **ISO to CHD tool** — Use `python3 tools/iso_to_chd.py Game.iso` to repack
  a Redump ISO as XISO before DVD CHD compression. This requires
  `xdvdfs` and `chdman` and preserves the input file.

### Fixes

- Scale and crop PVIDEO overlays correctly and apply their color keys
  against the original framebuffer. This fixes clipped video in titles
  including SpyHunter: Nowhere to Run, Jedi Academy and Worms 4: Mayhem.
- Preserve voice page addresses when games write output-buffer SGEs and
  handle unusual multipass layouts without asserting.
- Restore voice modulation, ramps and filter history when loading internal
  APU state.

Original fork code marked `GPL-2.0-or-later` is available under those terms.
The combined core is distributed under `GPL-3.0-or-later`.

## linux-v0.20.0 (Linux, aarch64 and x86-64, and Android)

### What's new

- **ETC2 textures on GPUs without BC** — Re-encode DXT textures as ETC2
  instead of expanding to RGBA where ETC2 is supported. Voodoo Vince's
  first-level textures drop from about 125 MB to 21 MB on a 1 GB RG DS Plus.
  `HAKUX_HLE_DXT_ETC2=0` disables this; `=1` also enables it on GPUs with BC.
  Android uses `debug.hakux.dxt_etc2`. Volume textures still expand to RGBA.
- **Texture-memory budget** — Evict older cached textures above 96 MiB on
  hosts with at most 1.5 GiB of RAM. Other hosts have no default limit.
  Set `HAKUX_HLE_TEX_BUDGET_MB` (`debug.hakux.tex_budget_mb` on Android), or
  use `0` to disable the budget. Textures needed by the current draw are kept.
- **Compatibility list** — Link the [game compatibility list](https://hakuxlr.portareos.org/)
  from the README.

### Fixes

- Reserve the top 128 KiB of RAM at boot, preventing early heap-guard faults
  in Conflict: Desert Storm, Desert Storm II, and The Great Escape.
- Seed the guest page directory and support RAM aliases created from its
  4 MiB entries, fixing Hitman 2's early heap accesses. Preserve page
  ownership and dirty tracking when alias tracking fills.
- Map a zeroed page above each kernel stack, fixing reads past the stack
  top in Dave Mirra Freestyle BMX 2 and Tomb Raider: Legend.
- Build `vm-alias-test` before running CTest in clean Linux builds.

A separate intermittent Tomb Raider: Legend heap crash remains under investigation.

## linux-v0.19.2 (Linux, aarch64 and x86-64, and Android)

### Fixes

- **Fix memory leaks after failed allocations** — `NtAllocateVirtualMemory`
  now rolls back failed commits and removes reservations created by the
  failed call. Games can retry smaller heap allocations without losing RAM.
  Fixes Jedi Academy's crash after New Game (#92) and loading failures in
  Aeon Flux, BloodRayne 2, Beat Down, and other titles. On AMD64, 12 of 13
  affected games now reach gameplay; Cabela's Outdoor Adventures reaches
  its gameplay options screen without crashing. Repeated failure logs are
  rate-limited.

## linux-v0.19.1 (Linux, aarch64 and x86-64, and Android)

3D sound is stereo again, and a game that polls the system time no longer
enters the kernel for each reading.

### Fixes

- **3D sound by ear** — A 3D voice's four HRTF outputs carry the left ear
  (the first two) and the right ear (the last two), as the game's DSP image
  mixes them. hakuX took the left ear from the even outputs, so with
  DirectSound's submix table each ear reached both sides and positional
  sound was mono: The Thing's gameplay audio had L = R exactly. The Full
  DSP path also dropped a mono 3D voice's right ear. Every game with 3D
  sound is affected; The Thing's gameplay now has its stereo width back,
  at the same level and balance.
- **System time without a kernel call** — `KeQuerySystemTime` now runs in
  guest code and reads `KeSystemTime`, as on the Xbox, in its 1 ms steps.
  The Thing's intro polls it about 140,000 times a second on AMD64 and over
  400,000 on the Nova, each poll a kernel entry; its kernel entries fell to
  about 2,100 a second on AMD64 and 14,200 on the Nova, at the same frame
  rates. `NC_NO_FAST=1` brings the kernel call back for debugging.
- **Android core link** — The core for RetroArch on Android links AAudio,
  which the Communicator needs; without it the core didn't link. 0.19.0's
  Android zip was already built with this fix.

### Testing

The Linux builds pass CI's checks on both architectures; the `kernel-io`
guest test now also checks the system time. The APU's stereo tests use
DirectSound's real submix table, with new checks that a voice heard only by
the left ear stays on the left. The Thing ran with the new system time on
AMD64 (KVM, RADV) and on the Retroid Pocket Nova (PortareOS, RetroArch) at
the same frame rates as before. The Android core builds and packages with
NDK r29 but hasn't run on an Android device.

Savestates load in both directions; a state saved by an older build keeps
the kernel call for the system time until the next fresh boot.

Implementations: [3D sound by ear](https://github.com/portare-ch/hakuX-lr/pull/91),
[system time in guest code](https://github.com/portare-ch/hakuX-lr/pull/89),
[Android AAudio link](https://github.com/portare-ch/hakuX-lr/pull/88).

## linux-v0.19.0 (Linux, aarch64 and x86-64, and Android)

The Xbox kernel is complete: every one of its 337 functions is implemented,
so no game stops on a missing one any more. Threads woken by another now run
first, as on the Xbox. Also the first core for RetroArch on Android
(experimental) and the fixes from 0.18.1-exp.1 and exp.2.

### What's new

- **Every kernel function** — hakuX implemented 207 of the Xbox kernel's
  337 functions; a game that called one of the other 130 stopped with
  `kunimpl`, which the log names. All 337 are there now: the I/O manager's
  driver model (IRPs, a game's own drivers with their StartIo and
  completion routines), I/O completion ports and kernel queues, device
  queues, directory objects, thread notify routines, interlocked lists, the
  runtime library's strings, numbers and `sprintf`, exceptions and stack
  walks, and the rest. NBA Inside Drive 2003's memory unit driver and the
  games that use completion ports had imports this kernel didn't have.
  Where the Xbox's behaviour isn't fully known or needed, the function is a
  stub that logs its first call; `native/kernel/STUBS.md` lists them.
- **Threads woken by another run first** — On the Xbox, a thread released
  from a wait gets a priority boost (the releaser's increment: 1 for an
  event set or a semaphore released), so it runs before the thread that
  woke it. hakuX ignored the boost, and the woken thread waited until the
  waker blocked or used up its 20 ms time slice. Games hand work between
  threads this way thousands of times a minute (an event set with that
  increment, in each game measured); they now take turns as on
  the console.
- **RetroArch on Android (experimental, untested)** —
  `hakux-0.19.0-android-arm64.zip` holds the core for RetroArch on 64-bit
  Android 9 or newer with a Vulkan 1.2 or newer GPU driver. It hasn't run on
  an Android device yet. If you try it, please report whether a game
  starts, with your device, GPU, Android version and the log (`adb logcat`,
  tags starting with `hakuX`). To install, set **Settings → Drivers →
  Video** to **vulkan** and restart RetroArch, then choose **Load Core →
  Install or Restore a Core** and select `hakux_libretro_android.so`; the
  [README](https://github.com/portare-ch/hakuX-lr/blob/linux-v0.19.0/README.md#play-on-android)
  has the details. The DSP JIT is Linux-only, so **Audio Processing**
  defaults to **Fast** on Android.

### Fixes

- **Device I/O requests** — A device control request sent through
  `IoSynchronousDeviceIoControlRequest` got zeros and success whatever it
  asked, so a game asking a drive's geometry got 0 bytes per sector. It now
  goes to the device, which answers as the same request through a file
  does, and the disc reports its geometry.
- **Small render targets read by texel** — At a render scale above 1x, a
  small render-to-texture target (kept at 1x) that a game reads by texel
  was read from part of its area, stretched. Reported for Sega GT 2002's
  car skins. From upstream hakuX.
- **Arm Mali drivers** — From upstream hakuX: on Arm's Mali-G57 driver,
  W-buffered draws use the rasterizer's depth, avoiding a GPU hang
  (Morrowind). On Arm's drivers before r40, timeline waits poll the GPU's
  counter instead of the driver's wait, which lost the device. On Arm's
  Mali-G52 driver, presents skip the CPU wait and GPU timestamps are off.
- **Vulkan 1.3 GPUs without descriptor indexing** — The core no longer asks
  for descriptor-indexing features it doesn't use, which a Vulkan 1.3
  driver without them refused, so the core couldn't start (ROCKNIX's
  S922X, Mali-G52). Before creating the device, the core logs the GPU, its
  driver and each feature it asks for that the GPU lacks.

### Testing

The Linux builds pass CI's checks on both architectures, among them a new
guest test (`kernel-io`) that drives the kernel's queues, completion ports, a
game's own driver, IRPs to the disc and the priority boosts, on ARM64 (FEX)
and AMD64 (KVM). On the Retroid Pocket Nova (PortareOS, RetroArch, on
screen, 70 s each without input, so title screens and attract modes),
Burnout 3, Dead or Alive 3, Halo, NBA Inside Drive 2003 and RalliSport
Challenge ran at the same frame rates with the priority boosts as without
(59.6, 59.6, 29.8, 30.0 and 30.0 fps), Halo's slowest 5 s at 29.8 fps with
them against 29.2 without, and nothing stopped. On AMD64 (KVM, RADV) NBA
Inside Drive 2003, Burnout 3 and Dead or Alive 3 ran at their frame rates
too. The Android core builds and packages cleanly with the NDK, but hasn't
run on an Android device.

Savestates from 0.18 load: their threads' priorities become the threads'
base priorities.

Implementations: [every kernel function](https://github.com/portare-ch/hakuX-lr/pull/86),
[priority boosts and device I/O requests](https://github.com/portare-ch/hakuX-lr/pull/87),
[Android core](https://github.com/portare-ch/hakuX-lr/pull/81),
[upstream fixes](https://github.com/portare-ch/hakuX-lr/pull/80),
[Vulkan 1.3 without descriptor indexing](https://github.com/portare-ch/hakuX-lr/pull/79).

## linux-v0.18.1-exp.2 (Linux, aarch64 and x86-64, and Android, experimental)

A first build for RetroArch on Android, untested on devices so far, and
upstream hakuX's latest fixes. It's a pre-release; 0.18.0 stays the latest
stable release.

### What's new

- **RetroArch on Android (experimental, untested)** —
  `hakux-0.18.1-exp.2-android-arm64.zip` holds the core for RetroArch on
  64-bit Android 9 or newer with a Vulkan 1.2 or newer GPU driver. It hasn't
  run on an Android device yet. If you try it, please report whether a game
  starts, with your device, GPU, Android version and the log (`adb logcat`,
  tags starting with `hakuX`). To install, set **Settings → Drivers →
  Video** to **vulkan** and restart RetroArch, then choose **Load Core →
  Install or Restore a Core** and select `hakux_libretro_android.so`; the
  [README](https://github.com/portare-ch/hakuX-lr/blob/linux-v0.18.1-exp.2/README.md#play-on-android)
  has the details. The DSP JIT is Linux-only, so **Audio Processing**
  defaults to **Fast** on Android.

### Fixes

- **Small render targets read by texel** — At a render scale above 1x, a
  small render-to-texture target (kept at 1x) that a game reads by texel
  was read from part of its area, stretched. Reported for Sega GT 2002's
  car skins. From upstream hakuX.
- **Arm Mali drivers** — From upstream hakuX: on Arm's Mali-G57 driver,
  W-buffered draws use the rasterizer's depth, avoiding a GPU hang
  (Morrowind). On Arm's drivers before r40, timeline waits poll the GPU's
  counter instead of the driver's wait, which lost the device. On Arm's
  Mali-G52 driver, presents skip the CPU wait and GPU timestamps are off.
  A failed timeline wait now logs what it waited for.
- Everything in 0.18.1-exp.1: Vulkan 1.3 GPUs without descriptor indexing,
  and the device-creation log.

### Testing

The Linux builds pass CI's checks on both architectures, and on an AMD64
machine (RADV) Burnout 3 ran normally at 2x. The Mali fixes haven't been
tried on Mali hardware here. The Android core builds and packages cleanly
with the NDK. The stop it uses (the core unloads without ending RetroArch's
process) ran four load/unload cycles of Burnout 3 on AMD64, but the core
hasn't run on Android.

Implementations: [upstream fixes](https://github.com/portare-ch/hakuX-lr/pull/80),
[Android core](https://github.com/portare-ch/hakuX-lr/pull/81).

## linux-v0.18.1-exp.1 (Linux, aarch64 and x86-64, experimental)

A fix for Vulkan 1.3 GPUs without descriptor indexing, for testing on
ROCKNIX's S922X (Mali-G52). It's a pre-release; 0.18.0 stays the latest
stable release, and everything else is as in 0.18.0.

### Fixes

- **Vulkan 1.3 GPUs without descriptor indexing** — On a Vulkan 1.3
  driver, the core asked for four descriptor-indexing features even when
  it used its fixed-size descriptor sets, which need none of them. Vulkan
  1.3 doesn't require these features, and a driver without them refuses to
  create the device, so the core can't start. It now asks for them only for
  its bindless descriptor set, as it already did below 1.3. ROCKNIX's first
  test on the S922X (Mali-G52, Arm's driver) stopped at device creation
  with an unsupported feature.
- **Device creation in the log** — Before creating the device, the core
  logs the GPU, its Vulkan version, the driver and its release, and each
  feature it asks for that the GPU doesn't report, as `vk: features: ...
  asked for, not supported`. A failed start now shows them.

### Testing

On an AMD GPU made to report Vulkan 1.3 without these features (the
`VP_HAKUX_vk13_nodi` profile, see TESTING.md), Burnout 3 ran on the
fixed-size descriptor sets with no validation errors or warnings. It hasn't
run on a Mali yet. If the core still doesn't start there, the `vk:
features:` lines in the log name what the GPU lacks.

Implementation: [Vulkan 1.3 without descriptor indexing](https://github.com/portare-ch/hakuX-lr/pull/79).

## linux-v0.18.0 (Linux, aarch64 and x86-64)

Adds RetroArch cheats, optional frame pacing, and Full DSP and sinc audio
on AMD64, alongside game compatibility and renderer fixes.

### What's new

- **RetroArch cheats** — Enable codes through **Quick Menu → Cheats** or
  a `.cht` file. Supports hakuX's cheat syntax and `AAAAAAAA VVVVVVVV`
  32-bit writes, with multiple codes joined by `+`, spaces or newlines.
  Changes apply during play and survive a reset; invalid codes stay off
  with a log message. See the [code formats](https://github.com/portare-ch/hakuX-lr/blob/linux-v0.18.0/native/README.linux.md#the-libretro-core).
- **Full DSP on AMD64** — The DSP56300 JIT now runs on x86-64 Linux as
  well, so AMD64 defaults to **Full DSP (experimental)** like ARM64 and plays
  the game's Xbox reverb and other effects. Choose **Fast** if audio
  crackles or a game runs slowly.
- **Sinc resampling and 3D audio with AVX2 on AMD64** — The 32-tap sinc
  resampler, now the default on AMD64 as well, and the 3D audio (HRTF)
  filter use AVX2 and FMA on CPUs that have them (Intel Haswell, AMD Zen and
  newer), producing the same samples as ARM64's NEON, and SSE2 on older
  CPUs. The voice mix and output conversion also gain vectorized paths.
- **Frame Pacing (experimental)** — A core option from rfandango/hakuX#14,
  off by default. When a game's rendering falls behind its simulation,
  **On** holds the game to the render pace so unrendered frames don't queue
  up as input lag; **Lowest Latency** waits one frame less. It switches
  during play. Each second a game draws, the renderer logs a `frame pace`
  line for measuring it, pacing on or off.

### Fixes

- **DSP effects on both architectures** — Update the DSP56300 JIT to
  v1.0.0, fixing stale addresses in repeated DSP instructions that could
  produce incorrect reverb and filter output.
- **ADPCM and streaming audio** — Accept ADPCM blocks with a non-zero
  reserved byte, as used by Jet Set Radio Future, and clamp out-of-range
  step indexes. Wait for unfinished stream entries instead of reading
  audio from address zero.
- **Deep disc directories** — Find and list files beyond the previous
  64-level limit, including Conker's deep audio directory. Cyclic directory
  trees terminate without overflowing the host stack.
- **DVD security checks** — Provide the security-sector response checked
  by titles such as Rayman 3 (EUR), which previously returned to the
  dashboard.
- **Guest faults and game code patches** — Dispatch access violations to
  the game's exception handlers and preserve forward REP-copy progress
  on ARM64. Refresh translated code when a game rewrites its executable
  pages. These address Serious Sam (EUR) streaming stalls and Rainbow Six
  3: Black Arrow mission-loading crashes. Exception and interrupt dispatch
  also make tracked stack pages writable before writing to them.
- **Crimson Skies with DLC** — Trim an image copy that overwrote the USB
  driver's memory after selecting a profile with DLC installed.
- **Renderer lookups and texture cleanup** — Keep texture and surface
  lookups fast as IDs grow during long sessions. Grow the retired-texture
  table when needed to prevent an out-of-bounds write during large bursts
  of texture destruction.

### Testing

- x86-64 CI builds the DSP JIT with the image's Rust toolchain and runs its
  checks; the audio unit tests run at each vector level the runner's CPU
  has and compare the AVX2 paths with scalar models of NEON's arithmetic.
- Regression coverage includes cheat parsing, concurrent updates and
  resets; frame-pacing settings; deep and cyclic disc directories; DVD
  signatures; ADPCM headers; and exception dispatch on tracked stacks.

In Burnout 3 on a Ryzen 7 9800X3D (headless, 20 seconds from 20 s in), the
audio thread used about 14% of one CPU core with Full DSP (29% with the C
interpreter, 1% with Fast). Full DSP and sinc resampling on AMD64 still
need in-game listening tests.

The newly ported game fixes have not been verified in those games on
Linux. Real-game cheats and frame pacing on
the Retroid Pocket Nova also still need device testing. The AMD64 backend
and Full DSP remain experimental; frame pacing is off by default.

Implementations: [renderer](https://github.com/portare-ch/hakuX-lr/pull/70),
[audio guards](https://github.com/portare-ch/hakuX-lr/pull/71),
[disc access](https://github.com/portare-ch/hakuX-lr/pull/72),
[kernel and CPU](https://github.com/portare-ch/hakuX-lr/pull/73),
[cheats](https://github.com/portare-ch/hakuX-lr/pull/74),
[frame pacing](https://github.com/portare-ch/hakuX-lr/pull/75),
[AMD64 audio](https://github.com/portare-ch/hakuX-lr/pull/77),
[DSP update](https://github.com/portare-ch/hakuX-lr/pull/78).

## linux-v0.17.4 (Linux, aarch64 and x86-64)

### Fixes

- **Halo level loading** — Fix a regression since `linux-v0.14.0` that
  crashed Halo while loading its first level. Move the initial kernel pool
  to the top MiB of RAM, leaving the game's low memory pages available and
  preserving space for Burnout 2's fixed memory layout.
- **Allocation diagnostics** — Include the caller, address bounds and
  alignment when a contiguous memory allocation fails.

### Testing

- Add a regression check that kernel boot leaves title memory free between
  the kernel and the top MiB of RAM.
- Halo's first level, opening cutscene and gameplay were verified on a
  Retroid Pocket Nova (ARM64, Turnip).

Halo gameplay on AMD64 and Burnout 2 were not tested.

## linux-v0.17.3 (Linux, aarch64 and x86-64)

### What's new

- **Vulkan 1.2 compatibility** — Requirements and core metadata now reflect
  the renderer's existing compatibility path. Vulkan 1.3 is recommended.
  The Vulkan loader (`libvulkan.so.1`) must still be 1.3 or newer; the setup
  script warns about older loaders.

### Fixes

- **Debug frame dumps** — Prevent a second free of buffer memory when the
  renderer stops after a render-target dump.
- **Compatibility log** — Report `Vulkan below 1.3` instead of incorrectly
  identifying Vulkan 1.2 drivers as Vulkan 1.1.

### Testing

- Add compatibility-path smoke tests for resets and video driver rebuilds,
  plus a Vulkan 1.2 test profile and instructions.
- On x86-64 with RADV and simulated Vulkan 1.2, Burnout 3 and Dead or Alive 3
  ran at full speed in the harness without Vulkan validation errors.
  Dead or Alive 3 also ran at 60 fps in RetroArch. Repeatable scenes matched
  the normal rendering path pixel for pixel.

Vulkan 1.2 capabilities were simulated on a modern GPU. Real Vulkan 1.2
hardware was not tested.

## linux-v0.17.2 (Linux, aarch64 and x86-64)

### Fixes

- **AMD64 movie playback** — Preserve MMX and SSE registers when switching
  guest threads. This fixes the partially black intro videos in Burnout 3
  caused by the KVM backend losing the decoder's alpha mask.
- **Vulkan image lifetime** — Wait for the shared queue before replacing
  export images after a frame-size or sync-mask change. This prevents
  freeing images still in use after RetroArch rebuilds its swapchain.
  Steady-state rendering adds no wait.
- **Vulkan device setup** — Enable the mirror-clamp sampling feature when
  supported, matching the extension RetroArch enables for its samplers.
  This resolves the related Vulkan validation error during device creation.
- **Updated libretro headers** — Match RetroArch `11e8931021`, now used by
  PortareOS.

### Setup and documentation

- **Linux setup script** — `tools/linux/setup-hakux.sh` installs RetroArch,
  downloads the latest stable core for the CPU, and creates a separate
  configuration and game launcher. It checks KVM access on AMD64 and
  supports desktop and direct-display use. The launcher accepts file names
  or partial names and keeps separate core and RetroArch logs.
- **README** — Simplify the installation instructions and architecture
  comparison, explain the settings in plain language, and document where
  to find logs.

### Testing

- Add a regression check for MMX and SSE state restored over an initial
  FPU state. On the AMD64 test machine, Burnout 3's intro plays without the
  black rows, and Dead or Alive 3 reaches its attract mode at 60 fps.
- Make repeated-load memory checks distinguish allocated memory from
  heap space retained by glibc, avoiding false leak reports with RADV.

## linux-v0.17.1 (Linux, aarch64 and x86-64)

### Fixes

- **Overscan crop preserves the aspect ratio** — Crop Overscan now removes
  3.75% from each edge. At 2x, a 640 x 480 game produces 1184 x 888,
  exactly 4:3, while still hiding Burnout 3's black border. RetroArch also
  receives an aspect ratio adjusted for the crop, avoiding distortion when
  crop sizes are rounded to whole pixels.

## linux-v0.17.0 (Linux, aarch64 and x86-64)

Adds an experimental AMD64 (x86-64) Linux core alongside the ARM64 build
used by PortareOS. Download the archive for your machine's architecture.

### What's new

- **AMD64 Linux core** — Runs Xbox code on Intel and AMD CPUs through
  KVM, sharing the ARM64 build's kernel, devices and Vulkan renderer.
  Requires Linux 5.16 or newer, access to `/dev/kvm`, TSC scaling and UMIP.
  See the [AMD64 installation guide](https://github.com/portare-ch/hakuX-lr/blob/linux-v0.17.0/README.md#play-on-amd64-x86-64-linux-systems)
  for virtualization setup, permissions and RetroArch installation.
- **Archives for both architectures** — Releases now include `aarch64`
  and `x86_64` archives, each with a SHA-256 checksum and `BUILD-INFO`.
  Publication waits for both architectures' build, regression and package
  checks to pass.
- **KVM regression coverage** — Checks CPU exits, thread state, memory
  faults, interrupts, Xbox clock timing and page protection across threads.
  The libretro harness also tests synthetic titles, graphics and repeated
  loading and unloading under KVM.
- **Comparing ARM64 and AMD64** — The testing guide covers using the
  same game, in-game saves and audio settings to investigate differences
  between FEX and KVM.

The KVM backend and core have automated test coverage on GitHub's Linux
runners. Real-game play and GPU driver compatibility on AMD64 still need
device validation. [Implementation](https://github.com/portare-ch/hakuX-lr/issues/56).

### Current limitations

- AMD64 uses linear audio resampling and defaults to Fast audio
  processing; the DSP JIT is available only on ARM64.
- Only one console behind the same router can use external UDP 3074.
  An upstream NAT, including carrier-grade NAT, may still block peers.
- Dashboard files are not included; install your own copy to use Start Core.
  Dashboard navigation and end-to-end Insignia setup still need device validation.
- Save states, rewind and run-ahead are unavailable. Transfer progress
  between architectures using in-game saves.
- XLink Kai and a general-purpose Internet (NAT) option are unavailable in
  RetroArch; NAT is used by the Insignia option.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- NBA Inside Drive 2003 has blank saved player textures because GPU readback is incomplete.

## linux-v0.16.0 (PortareOS)

Adds UDP forwarding and automatic router port mapping for Xbox Live
(Insignia), allowing peers to reach the console before it sends to them.

### What's new

- **Insignia UDP forwarding** — Forwards the console's UDP 3074 through
  the device's UDP 3074. With **Network → Xbox Live (Insignia)** enabled,
  enable UPnP on the router or forward UDP 3074 to the device manually for
  Open NAT. If the device has a firewall, allow inbound UDP 3074.
- **Automatic router setup** — Discovers UPnP routers, requests a port
  forward, renews leases with retries and checks ownership before cleanup
  on shutdown. Supports routers that require permanent leases.
- **Fallbacks and diagnostics** — If UDP 3074 is busy, outgoing traffic
  uses a free port without automatic forwarding. Logs explain port
  conflicts, missing routers and upstream NAT. Advanced overrides are
  documented in the
  [NAT options](https://github.com/portare-ch/hakuX-lr/blob/linux-v0.16.0/native/README.linux.md#insignia-nat).
- **Network regression checks** — Adds tests using console Ethernet
  frames and a fake UPnP router for incoming traffic, busy ports, lease
  renewal, router replies and ownership checks during shutdown.

The merged code passed the Linux build, automated regression tests, package
verification, generated Vulkan shaders and save-state schema checks.
Real-router interoperability, dashboard navigation in RetroArch and
end-to-end Insignia registration, account setup and online play still need
device validation.
[Implementation and validation](https://github.com/portare-ch/hakuX-lr/pull/55).

### Current limitations

- Only one console behind the same router can use external UDP 3074.
  An upstream NAT, including carrier-grade NAT, may still block peers.
- Dashboard files are not included; install your own copy to use Start Core.
- Save states are not yet available.
- XLink Kai and a general-purpose Internet (NAT) option are unavailable in
  RetroArch; NAT is used by the Insignia option.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- NBA Inside Drive 2003 has blank saved player textures because GPU readback is incomplete.

## linux-v0.15.0 (PortareOS)

Boot the Xbox dashboard from RetroArch to access its Xbox Live pages for
Insignia account setup.

### What's new

- **Xbox dashboard** — Select **Load Core → Microsoft - Xbox (hakuX) →
  Start Core** without loading a game. Copy your dashboard files
  (`xboxdash.xbe` and its folders) into `hdd/Partition2/` under RetroArch's
  save directory (`/storage/saves/xbox/hdd/Partition2/` on PortareOS).
  If the dashboard is missing, the core shows where to install it.
- **Dashboard restarts** — Supports resets, video driver rebuilds and
  navigation between the dashboard's main menu and Xbox Live pages.
  Process relaunches preserve the configuration and save directory,
  including when the core was loaded through RetroArch's menu.
- **Insignia guidance** — Prompts when a game has no Insignia account or
  the dashboard needs **Network → Xbox Live (Insignia)** enabled. Existing
  Insignia gamertags are listed in the log. Register the console with
  Insignia's Setup Assistant before creating an account in the dashboard.
- **Regression checks** — Adds dashboard boot, reset, game switching,
  relaunch and account-detection coverage. Includes the restart memory-check
  fix documented after 0.14.0.

The merged code passed the Linux build, automated regression tests, package
verification, generated Vulkan shaders and save-state schema checks.
Dashboard coverage uses synthetic executables in the libretro harness;
real RetroArch dashboard navigation and end-to-end Insignia registration,
account setup and sign-in still need device validation.
[Implementation and validation](https://github.com/portare-ch/hakuX-lr/pull/54).

### Current limitations

- Dashboard files are not included; install your own copy to use Start Core.
- Save states are not yet available.
- XLink Kai and a general-purpose Internet (NAT) option are unavailable in
  RetroArch; NAT is used by the Insignia option.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- NBA Inside Drive 2003 has blank saved player textures because GPU readback is incomplete.

## linux-v0.14.0 (PortareOS)

Brings upstream hakuX 1.3.0's game fixes to RetroArch and adds an experimental
Xbox Live (Insignia) network option.

### What's new

- **Xbox Live (Insignia)** — Choose **Quick Menu → Core Options → Network →
  Xbox Live (Insignia)**, then restart the game. Register the console first
  with Insignia's Setup Assistant. If your provider blocks Insignia's DNS
  server, put an insigniaDNS server's IPv4 address in `insignia-dns.txt` in
  the save directory. Only the first address is used; a missing or invalid
  address falls back to Insignia's default DNS server.
- **Console drive timing** — Disc and hard-disk reads now take a little
  time, activating upstream's fix for Morrowind freezing when leaving a
  building.
- **Graphics and memory handling** — Imports upstream's render-target
  coherence fixes while retaining the fork's allocation checks, CHD
  support, graphics features and DSP audio.
- **Restarts** — Cleans up the new timer, networking and title-update
  resources when closing, resetting or switching games. Fixes a network
  receive wait that could keep most of a CPU core busy.

### Game fixes from upstream

- **Fable: The Lost Chapters** — Fixes black or noisy faces and arms.
- **Morrowind** — Fixes the inventory character's red background, black
  band and ghost copies after loading.
- **Halo 2** — Fixes striped fog and the light-blue view around the scope.
- **Munch's Oddysee** — Removes the dark box around character shadows.
- **Project Zero II (PAL), Amped 2, Burnout 2, Def Jam: Fight for NY and
  Soldier of Fortune II** — Fixes startup, loading and intro failures.
- **Double-S.T.E.A.L: The Second Clash and Touge R** — Fixes scene startup
  and black-screen rendering problems.

The Linux build, automated regression tests, package verification, generated
Vulkan shaders and save-state schema checks passed. These upstream game
fixes have not been verified on the Nova for this release. Insignia sign-in
and Setup Assistant registration remain untested.
[Implementation and validation](https://github.com/portare-ch/hakuX-lr/pull/53).

### Current limitations

- The Xbox dashboard cannot be booted from RetroArch yet. Creating or
  recovering an Insignia account requires the dashboard.
- Save states are not yet available.
- XLink Kai and a general-purpose Internet (NAT) option are unavailable in
  RetroArch; NAT is used by the Insignia option.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- NBA Inside Drive 2003 has blank saved player textures because GPU readback is incomplete.

## linux-v0.13.0 (PortareOS)

Xbox reverb and other DSP effects now play through stereo output, enabled by
default and accelerated by a DSP56300 JIT on ARM64 Linux.

### What's new

- **Full DSP by default** — Runs the game's Xbox audio programs for reverb and
  other effects. Uses the DSP JIT automatically; no setting change is needed
  unless a previous build saved an explicit audio-processing preference.
- **Fast fallback** — If a game has audio or performance problems, choose
  **Quick Menu → Core Options → Audio Processing → Fast**, then restart the
  game. This restores the previous dry mix and uses less CPU.
- **Voice completion** — Rechecks released voices before notifying the game,
  preventing stale notifications when a voice has been locked, restarted or
  removed. Also optimizes the C interpreter retained for debugging and builds
  without the JIT.

On the Retroid Pocket Nova, paired replay of DOA3's captured audio programs used
**27% less DSP CPU time with the JIT** than the optimized interpreter
(0.483 → 0.351 CPU-seconds per audio-second). Seven silence, impulse and tone
recordings were byte-identical, including the stereo reverb response. A live
fight passed listening and control checks with no observed audio underruns.
[Implementation and validation](https://github.com/portare-ch/hakuX-lr/pull/52).

Full DSP remains experimental and costs more CPU than Fast. Please report the
game and scene if audio sounds wrong or performance regresses, and whether
switching to Fast helps.

### Current limitations

- Save states are not yet available.
- XLink Kai and Internet (NAT) networking are unavailable in RetroArch.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- NBA Inside Drive 2003 has blank saved player textures because GPU readback is incomplete.

## linux-v0.12.2 (PortareOS)

Corrects misplaced specular highlights from point and spot lights, including
character lighting during Dead or Alive 3's electrical-fence effect in X-Octagon.

Verified against original Xbox lighting-test captures and in DOA3 on the Retroid
Pocket Nova. [Matched before/after screenshots and test results](https://github.com/portare-ch/hakuX-lr/pull/51).

### Current limitations

- Save states are not yet available.
- Reverb and other Xbox DSP effects are missing from the default audio mix.
- XLink Kai and Internet (NAT) networking are unavailable in RetroArch.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- NBA Inside Drive 2003 has blank saved player textures because GPU readback is incomplete.

## linux-v0.12.1 (PortareOS)

Clearer core options and documentation. The emulator is unchanged from 0.12.0.

### What's changed

- **Core options** — Shorter, plainer descriptions in **Quick Menu → Core Options**. Options that apply at the next boot now say "Restart the game to apply", and RetroArch's message after changing one says the same.
- **Core information** — The description and notes RetroArch shows for the core are rewritten.
- **`BUILD-INFO`** — Links the source revision to the hakuX-lr repository.

### Current limitations

- Save states are not yet available.
- Reverb and other Xbox DSP effects are missing from the default audio mix.
- XLink Kai and Internet (NAT) networking are unavailable in RetroArch.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- NBA Inside Drive 2003 has blank saved player textures because GPU readback is incomplete.

## linux-v0.12.0 (PortareOS)

Better stereo audio, a NEON-accelerated audio resampler, and broader graphics support. Replaces 0.11.0 and all 0.12.0 experimental builds.

### What's new

- **Stereo positioning** — Sounds keep their left/right placement, including 3D effects. Surround channels use the stereo downmix measured from Halo's audio programs, correcting rear sounds that were too loud.
- **Clearer audio with ARM NEON** — A new 32-tap sinc resampler preserves high frequencies in speech and effects and reduces aliasing in high-pitched sounds. It uses ARM NEON vector instructions. To use the lighter, previous resampler, choose **Quick Menu → Core Options → Audio Resampler → Linear**, then restart the game.
- **Fewer audio glitches** — Short sounds play to the end, new 3D sounds no longer inherit audio from a previous sound, and audio left over after a partial RetroArch write is queued instead of dropped.
- **More texture formats** — L16, V16U16, R6G5B5, R5G5B5A1, R4G4B4A4 and depth textures used by pixel shaders render instead of appearing white.
- **Clipping** — Supports exclusive and multiple clip windows used for split-screen, picture-in-picture and HUD masks.
- **Lighting and shaders** — More accurate spotlight falloff and specular highlights. Adds depth replacement (`texm3x2depth`), BRDF lookups and constant-eye specular reflections (`texm3x3spec`).

On the Nova, brief play sessions in Burnout 3 and Halo showed no graphics glitches. Halo ran at 30 fps with sinc resampling; audio processing used about 3% of one CPU core. The new stereo mix has been measured against Halo's audio programs, but still needs in-game listening tests.

### Current limitations

- Save states are not yet available.
- Reverb and other Xbox DSP effects are missing from the default audio mix.
- XLink Kai and Internet (NAT) networking are unavailable in RetroArch.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- NBA Inside Drive 2003 has blank saved player textures because GPU readback is incomplete.

## linux-v0.12.0-exp.3 (PortareOS, experimental)

Clearer audio and complete playback of short sounds. Experimental; 0.11.0 remained stable at release.

### What's new

- **NEON sinc resampler** — Preserves high-frequency detail in speech and effects and reduces aliasing in high-pitched sounds. In tests with 22 kHz input, 10 kHz content was within 0.2 dB of its original level, compared with a 6 dB loss before. Choose **Quick Menu → Core Options → Audio Resampler → Linear** for the previous resampler, then restart the game.
- **Complete short sounds** — Fixes lost audio at the end of non-looping sounds (2–3 ms) and very short effects disappearing at high pitch.
- Everything in 0.12.0-exp.2 below.

### Experimental

Sinc passed automated tests and device benchmarks; in-game listening tests were still pending. With 64 simultaneous sounds, it used about 5–9% of a frame on the Nova's big cores, two to three times the linear resampler. If audio sounds worse or crackles, try **Linear** and report the game.

### Current limitations

- Save states are not yet available.
- XLink Kai and Internet (NAT) networking are unavailable in RetroArch.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- NBA Inside Drive 2003 has blank saved player textures because GPU readback is incomplete.

## linux-v0.12.0-exp.2 (PortareOS, experimental)

Audio fixes alongside the graphics changes in 0.12.0-exp.1. Experimental; 0.11.0 remained stable at release.

### What's new

- **Stereo panning** — 2D sounds, including music and menu effects, keep their left/right balance instead of playing equally through both speakers.
- **Clean 3D sound starts** — New sounds no longer inherit audio from the previous sound using the same voice.
- **Audio buffering** — Queues samples RetroArch could not accept, fixing clicks and gaps caused by dropping about 17 ms of audio per partial write.
- Everything in 0.12.0-exp.1 below.

### Experimental

Automated tests passed; in-game listening tests were still pending. These changes may not fix quiet, off-centre audio in Halo and Ninja Gaiden Black: 3D sounds, surround channels and reverb are unchanged in this build. Report differences from 0.11.0 with the game and scene.

### Current limitations

- Save states are not yet available.
- XLink Kai and Internet (NAT) networking are unavailable in RetroArch.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- NBA Inside Drive 2003 has blank saved player textures because GPU readback is incomplete.

## linux-v0.12.0-exp.1 (PortareOS, experimental)

Broader Xbox GPU support, shipped in PortareOS for testing. Experimental; 0.11.0 remained stable at release.

### What's new

- **Texture formats** — L16, V16U16, R6G5B5, R5G5B5A1, R4G4B4A4 and depth textures used by pixel shaders render instead of appearing white.
- **Clipping** — Supports exclusive and multiple clip windows for split-screen, picture-in-picture and HUD masks.
- **Lighting** — Uses the Xbox lighting curve for spotlight falloff and specular highlights.
- **Pixel shaders** — Adds depth replacement (`texm3x2depth`), BRDF lookups and constant-eye specular reflections (`texm3x3spec`).

### Experimental

Based on NVIDIA documentation, xemu and available Xbox captures from nxdk_pgraph_tests. Brief Nova sessions in Burnout 3 and Halo showed no graphics glitches; other games were untested. Report regressions from 0.11.0 with the game and scene.

### Current limitations

- Save states are not yet available.
- XLink Kai and Internet (NAT) networking are unavailable in RetroArch.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- NBA Inside Drive 2003 has blank saved player textures because GPU readback is incomplete.

## linux-v0.11.0 (PortareOS)

System link: play a game's LAN mode with other devices on your network.

### What's new

- **System link (LAN)** — Enable **Quick Menu → Core Options → Network → LAN (system link)** on each device, then restart the game. Devices on the same Wi-Fi discover each other. Add peers on another subnet or a VPN to `lan-peers.txt` in the save directory. Off by default.
- **Duplicate console identities** — Detects devices sharing a copied hard disk identity and warns in RetroArch. A new identity is generated on the next game start; existing saves remain valid.

Verified two-way LAN traffic between Halo on the Nova and another computer. Multiplayer between two devices was still untested.

### Current limitations

- Save states are not yet available.
- XLink Kai and Internet (NAT) networking are unavailable in RetroArch.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- NBA Inside Drive 2003 has blank saved player textures because GPU readback is incomplete.

## linux-v0.10.0 (PortareOS)

Fixes an NBA Inside Drive 2003 crash and nxdk startup, and adds antialiasing controls.

### What's new

- **NBA Inside Drive 2003** — Fixes a crash after the intro caused by an oversized framebuffer copy overwriting game code. Confirmed past the intro at full speed on the Nova.
- **Antialiasing controls** — Adds alpha-to-coverage and sample masks for effects such as foliage, fences and hair.
- **nxdk homebrew** — Programs built with the open-source Xbox SDK get past startup. nxdk_pgraph_tests completes, but its graphics still show a white screen.
- **Cache rebuild** — Graphics pipelines rebuild on first launch after updating, which may cause brief stutter.

Antialiasing controls follow register documentation for the NV2A's successor and pass automated tests and shader checks. In-game use, sample order and coverage patterns still need verification against an Xbox.

### Current limitations

- Save states are not yet available.
- Networking is off; RetroArch network settings are not available in this release.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- NBA Inside Drive 2003 has blank saved player textures because GPU readback is incomplete.

## linux-v0.9.0 (PortareOS)

More of the Xbox GPU's texture and drawing features.

### What's new

- **Anisotropic filtering** — Textures a game filters anisotropically, such as floors and roads seen at an angle, are filtered at the game's degree (2x to 8x, up to what the GPU supports) instead of blurring.
- **Two-sided lighting** — Lit geometry drawn with both sides visible, such as foliage, cloth and flags, gets its own lighting on the back faces instead of the front's.
- **Colour key** — Textures keyed by a colour, such as sprites, no longer show that colour: matching texels become transparent, black, or are not drawn, as the game chooses.
- **Line width** — Lines, such as HUDs, radars and beams, are as wide as the game asks, scaled with the render scale. At 2x they were half as thick as on an Xbox.
- **Dithering** — Games that dither into 16-bit images are dithered, so skies, fog and gradients there no longer show bands.
- **Quincunx and gaussian filters** — Textures read through the Xbox's convolution filters, used by D3D's quincunx and gaussian antialiasing and by blur effects, are filtered with those kernels instead of plainly.
- **Signed textures** — Texture channels a game reads as signed, such as the normal maps of bump lighting, are read as signed, so bumps are no longer flat or inverted.
- **First start after updating** — The GPU pipelines are built again once, so a game may stutter briefly the first time.

These follow the Xbox GPU's registers and its published hardware tests, and pass the build's tests and shader checks. They haven't been tried in games on the Nova yet. The dither pattern, the quincunx kernel and the exact signed range haven't been compared against an Xbox.

### Current limitations

- Save states are not yet available.
- Networking is off; RetroArch network settings are not available in this release.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- Full disc dumps (Redump), as ISO or CHD, are untested with real games.

## linux-v0.8.0 (PortareOS)

Controller rumble and a sharper default picture.

### What's new

- **Rumble** — Enable **Quick Menu → Core Options → Rumble**; it applies immediately. Vibration stops when paused, closed or restarted. Adjust strength in **Settings → Input → Haptic Feedback/Vibration**.
- **2x render scale by default** — Most games render at 1280x960, with sharper text and edges. Overscan stays cropped to fill a 4:3 screen. Choose **1x** if a game runs slowly.

### Current limitations

- Save states are not yet available.
- Networking is off; RetroArch network settings are not available in this release.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- Full disc dumps (Redump), as ISO or CHD, are untested with real games.

## linux-v0.7.2 (PortareOS)

Every frame the game draws reaches RetroArch.

### What's fixed

- **Repeated and skipped frames** — Fixes frame timing with variable RetroArch delays, such as audio sync waits. On ROCKNIX, these delays reduced a 59.9 fps game to 47.5 displayed frames/s. Frame selection now uses the actual read time. PortareOS's settings were unaffected.

### Current limitations

- Controller rumble is unavailable.
- Save states are not yet available.
- Networking is off; RetroArch network settings are not available in this release.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- Full disc dumps (Redump), as ISO or CHD, are untested with real games.

## linux-v0.7.1 (PortareOS)

Sound after a game starts again in RetroArch.

### What's fixed

- **Sound after a restart** — After RetroArch's Restart, a video driver rebuild, or a game switching to another of its programs (Jade Empire after New Game), the game went on without sound. Each new boot now gets its audio output set up again. Reported, with the fix and a test, by the pocket-ui project.
- **Build image** — The pinned Debian image now has a Vulkan loader with Mesa's drivers and `llvm-strip-19`, so `linux-build.sh`'s checks and `linux-package.sh` run in it without extra packages.

### Current limitations

- Controller rumble is unavailable.
- Save states are not yet available.
- Networking is off; RetroArch network settings are not available in this release.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- Full disc dumps (Redump), as ISO or CHD, are untested with real games.

## linux-v0.7.0 (PortareOS)

Upstream hakuX 1.2.0, with game compatibility and sound fixes.

### What's new

- **Upstream hakuX 1.2.0** — Includes upstream fixes for Doom 3, Fatal Frame II, Silent Hill 2, Splinter Cell: Double Agent, Ultimate Spider-Man, Grand Theft Auto III, Super Monkey Ball Deluxe, Sega GT 2002, Project Gotham Racing 2 and Dungeons & Dragons Heroes. These game fixes have not been checked on the Nova in this release.
- **Sound** — Includes upstream's fixes for games freezing while they hold audio voices, or continuing to play a voice after stopping it.
- **Linux integration** — The new network and Ethernet controller threads stop with the game, so closing, restarting and loading another game release their resources. Upstream's controller updates use the same hot-plugging state as RetroArch's ports.
- **Getting started** — The README covers installation, game formats, controls and troubleshooting on PortareOS and other ARM64 Linux systems.

### Current limitations

- Controller rumble is unavailable.
- Save states are not yet available.
- Networking is off; RetroArch network settings are not available in this release.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- Full disc dumps (Redump), as ISO or CHD, are untested with real games.

## linux-v0.6.0 (PortareOS)

CHD disc images in the RetroArch core.

### What's new

- **CHD disc images** — Games can be `.chd` files made with `chdman createdvd` from an `.iso` image. The core reads them in place, without unpacking them. A CHD takes about a third less space than its `.iso` (Burnout 3: 2.48 GB to 1.49 GB), and the game runs from it as fast as from the `.iso`.

### Fixed

- **Discs that can't be read** — When a game's disc image can't be read, the core closes its file once, not a second time when the game stops.

### Current limitations

- Controller rumble is unavailable.
- Save states are not yet available.
- CD CHDs and CHDs that require a parent image are unsupported. Use `chdman createdvd`.
- Full disc dumps (Redump), as ISO or CHD, are untested with real games.

## linux-v0.5.0 (PortareOS)

Players 2-4 in the RetroArch core.

### What's new

- **Players 2-4** — RetroArch's ports 1-4 are players 1-4: a second controller plays as player 2, and so on up to four. Each port has a controller plugged in unless its Device Type (Quick Menu → Controls → Port N Controls) is None.
- **Plugging in and out** — Changing a port's Device Type during the game plugs its controller in or pulls it out, and the game sees it as on a console: most games pause when player 1's controller goes. The ports stay so when the game restarts.

### Current limitations

- Controller rumble is unavailable.
- Save states are not yet available.
- Games must be `.iso` disc images.

## linux-v0.4.0 (PortareOS)

The RetroArch core stops and starts games inside RetroArch, and the Linux standalone is gone.

### What's new

- **Restart** — RetroArch's Restart starts the game again inside RetroArch.
- **Games that start another of their programs** — They continue inside RetroArch without restarting it.
- **Closing a game** — The core stops the game inside RetroArch. On PortareOS, RetroArch then returns to the launcher, as with every core; elsewhere it can load another game in the same session.
- **Video driver restarts** — If RetroArch restarts its video driver, the game starts again with a message, instead of RetroArch crashing.
- **No freeze on closing** — If stopping a game ever takes longer than 10 seconds, RetroArch closes instead of freezing.
- **Testing instructions** — [TESTING.md](TESTING.md) covers installing a release, logs and what to check, on PortareOS and on other ARM64 Linux systems.

### Removed

- **The Linux standalone `hakux`** — It wasn't tested, and PortareOS no longer used it. The release now holds only the RetroArch core.

### Current limitations

- Only player 1 is supported.
- Save states are not yet available.
- Games must be `.iso` disc images.

## linux-v0.3.0 (PortareOS)

Core options for the RetroArch core, and upstream hakuX 1.1.0.

### What's new

- **Core options** — RetroArch's Quick Menu has options for the render scale (1x to 4x) and the console's settings: screen format (widescreen games then show 16:9), language (RetroArch's by default) and video region. They take effect the next time the game starts.
- **Overscan crop option** — The border a TV hid is still cropped by default; turning the option off shows the whole picture, at once.
- **PAL games at 60 Hz** — European games that offer 60 Hz now run at it.
- **Upstream hakuX 1.1.0** — Includes upstream's emulator changes up to its version 1.1.0, mainly support for GPUs other than Adreno. Adreno GPUs, such as the Nova's, are unchanged.

### Current limitations

- Closing a game also closes RetroArch.
- Only player 1 is supported.
- Reset and save states are not yet available.
- Games must be XISO disc images with a `.iso` extension.

## linux-v0.2.1 (PortareOS)

Two fixes for the RetroArch core.

### What's fixed

- **Games that switch programs** — When a game starts another of its programs, RetroArch restarts on the same game and continues into it instead of returning to the launcher.
- **Video driver restarts** — If RetroArch restarts its video driver while a game is running, the game now closes and returns to the launcher, with a log entry, instead of possibly crashing.

### Current limitations

- Closing a game also closes RetroArch.
- Only player 1 is supported.
- Reset, core settings and save states are not yet available.
- Games must be XISO disc images with a `.iso` extension.

## linux-v0.2.0 (PortareOS)

Play Xbox games through RetroArch on PortareOS (Retroid Pocket Nova).

### What's new

- **RetroArch support** — Run hakuX as a RetroArch core, with access to RetroArch's menu, hotkeys and controller remapping.
- **Display timing** — RetroArch handles when frames appear on screen, including variable refresh rates and compensation for low frame rates. Graphics stay on the GPU throughout.
- **Xbox timing** — Matches the original Xbox's 59.94 Hz video timing and keeps audio in sync.
- **4:3 display** — Removes the border normally hidden by a TV, so standard-definition games fill a 4:3 screen.
- **Game saves** — Stores the emulated Xbox hard drive in RetroArch's save folder (`/storage/saves/xbox` on PortareOS).
- **Performance logs** — Optional logs show frame rates, frame delivery delays and the core's processing time per frame. Enable them with `HAKUX_DISP_STATS` and `HAKUX_LR_STATS`.

### Current limitations

- Closing a game also closes RetroArch.
- Only player 1 is supported.
- Reset, core settings and save states are not yet available.
- Games must be XISO disc images with a `.iso` extension.

## linux-v0.1.0 (PortareOS)

The first standalone hakuX release for PortareOS on the Retroid Pocket Nova, replacing xemu.

### What's new

- **Standalone emulator** — Play fullscreen with `hakux` on ARM64 Linux (glibc). A command-line version, `xboxrun`, is also available for testing without a display.
- **Audio** — Game audio plays through PipeWire.
- **Controllers** — All connected gamepads control player 1. Press **Home + Start** to quit.
- **PortareOS package** — Adds a script to create reproducible release archives for installation on PortareOS.

## v1.3.0

Xbox Live through Insignia, and game fixes.

### Xbox Live
- **Insignia** — Settings → Network → Connection → Xbox Live: Insignia connects the console to Insignia, the revival of the original Xbox Live: Live games sign in, find matches and play online. If your Internet provider blocks Insignia's DNS server, point it at a computer running insigniaDNS instead
- **Xbox Live setup** — Settings → Network → Xbox Live setup walks you through it, one step at a time: the connection, the Xbox dashboard, registering the console with Insignia's Setup Assistant (downloaded for you), then making or recovering your account in the dashboard
- **Dashboard** — the library's Dashboard button (top left) starts the Xbox dashboard from the console's hard disk, where Xbox Live accounts are made and recovered. The first time, it installs the dashboard from a zip of its files (dashboard 5960) that you provide: hakuX doesn't include one
- **Title updates** — a game's Xbox Live update, once downloaded, starts with the game. Forza Motorsport's 60 and 120 fps mods cover its update too

### Games
- **Fable: The Lost Chapters** — the hero's face and arms are no longer black or noise
- **Morrowind** — no longer freezes when you leave a building: disc and hard-disk reads now take a little time, as on the console. The inventory's character is drawn properly: it no longer stands on red with a black band over its head, or leaves ghost copies of itself around it when you change gear after a load
- **Halo 2** — the fog no longer shows as stripes that move with the camera, and with the scope up the view around it is dimmed with black lines, not light blue
- **Munch's Oddysee** — no dark box over the ground under the characters' shadows
- **Project Zero II (PAL)** — no longer hangs on its first frame
- **Amped 2** — no longer crashes as its first level loads
- **Mortal Kombat: Shaolin Monks** — the models no longer explode on Mali-G57 GPUs
- **Burnout 2: Point of Impact** — no longer crashes as it starts
- **Def Jam: Fight for NY** — no longer freezes on one frame at the intro cutscene: while hakuX holds a game up (such as while its shaders compile), the game's clock now waits too
- **Double-S.T.E.A.L: The Second Clash** — no longer stops as its first scene begins, and the screen is no longer black, also after loading a savestate
- **Soldier of Fortune II: Double Helix** — no longer crashes when you skip an intro movie
- **Touge R** — races are no longer black under the HUD

### Performance
- **Network** — with the network on (system link or XLink Kai), the console no longer keeps most of a CPU core busy

### App
- **On-screen controls editor** — its toolbar wraps onto more rows on narrower screens, such as 4:3 handhelds, instead of pushing buttons off the edge

## v1.2.0

System link, stability and compatibility improvements.

### Network
- **System link over your network** — Settings → Network → System link → LAN: hakuX devices on the same Wi-Fi network find each other as Xbox consoles on a LAN do. Devices the network's broadcasts don't reach, on another subnet or a VPN such as ZeroTier or Tailscale, are added by address under Other consoles
- **XLink Kai** — system link over the Internet through an XLink Kai engine running on a computer on your network; its web page picks the game's arena
- **Console identity** — each console has its own serial number, network address and online key. A device whose hard disk was copied from another one offers to make itself a new identity, since two consoles with one identity can't see each other


### Games
- **Sega GT 2002** — the cars have their paint, reflections and sun highlights
- **Doom 3** — no longer crashes as its main menu loads
- **Fatal Frame II** — starts and reads its disc in the order it asks for
- **AirForce Delta Storm** — answers the controller and the on-screen controls (it ignored all input)
- **Silent Hill 2** — no longer crashes when it loads a room
- **Splinter Cell: Double Agent** — no longer closes on boot
- **Super Monkey Ball Deluxe** — its title movie plays and its movies aren't black
- **Ultimate Spider-Man** — no longer crashes a second into boot
- **Grand Theft Auto III** — no longer shows its bad-disc screen
- **Project Gotham Racing 2** — the attract replay no longer goes black
- **Dungeons & Dragons Heroes** — the tutorial's prompts show
- **Sound** — games that hold their voices while the sound engine updates them, or stop a voice as it changes, no longer freeze or play a stopped voice on

### Performance
- **Fewer stutters with Turnip** — frames reach the screen without a CPU wait in front of each one

### App
- **Controllers** — only the players with a controller are plugged into the console (player 1 always, for the on-screen controls), and a controller plugs in or out as it connects, disconnects or is assigned to another player, without restarting the game

## v1.1.0

GPUs beyond Adreno (experimental).

### GPUs
- **Mali, Xclipse and PowerVR (experimental)** — hakuX runs on GPUs other than Adreno: features they lack are replaced (BC and 4444 textures decoded up front, standard border colours, the push block in a buffer, D32S8 depth), and known driver bugs are worked around (`hw/xbox/hle/vk/quirks.c`). Burnout 3 and Mercenaries run cleanly on a Pixel 8 (Mali-G715)
- **Vulkan 1.1 drivers** — GPUs whose drivers stop at Vulkan 1.1 (Valhall Mali on older or vendor-capped drivers, Qualcomm's own older drivers, early Xclipse, PowerVR BXM) run through a compatibility layer (`hw/xbox/hle/vk/compat.c`)
- **Older GPUs without descriptor indexing (experimental)** — Bifrost Mali (G71, G72, G76, G52) and PowerVR Rogue: each draw binds its own textures, and depth is clamped in the shader where the GPU can't
- **Adreno** — unchanged: every replacement is off where the GPU has the feature.

### App
- **GPU driver** — a screen of its own (Settings → GPU driver): the system driver and the stored packages in one list, with their versions and authors. Packages are checked when added and can be deleted (deleting the one in use goes back to the system driver)
- **Turnip recommended** — a Qualcomm phone running its own driver older than Vulkan 1.3 suggests a Turnip driver once, from the library
- **Back key** — the device's back key opens the in-game menu, from any input, including the Retroid Pocket 5's own Back. A controller with both Back and Select keeps Back for the menu; on one without a Select key, Back is the Xbox Back button
- **Dark theme** — Settings → Display → App theme: the phone's, light or dark; the in-game menus follow it, in the app's green rather than Android's teal
- **Controller navigation** — the app works with a controller: the focused item stands out (a game is outlined in green), A selects, B goes back, and Y or Select opens a game's menu. The search field opens the keyboard only on A, the library has a refresh button, the mapping sliders move with left and right, release notes scroll, and X deletes a savestate from the in-game Load state list


## v1.0.0

A new core replaces xemu's QEMU-based one.

### New core
- **CPU** — the Xbox's x86 code runs on a FEX JIT (FEXCore fork), and the Xbox kernel is reimplemented natively (`native/kernel`): no QEMU
- **GPU** — the NV2A push buffer is decoded into Vulkan (HLE, `hw/xbox/hle`). Custom drivers (Turnip) load through adrenotools; driver-specific workarounds are quirks (`hw/xbox/hle/vk/quirks.c`, `debug.hakux.quirks`)
- **Audio** — the MCPX APU runs on the core's own services (`native/dev/apu`), out through AAudio
- **Savestates** — per game, in slots, with the hard disk's files
- **Mods and cheats** — per game, from `mods/` (library long-press "Mods & cheats"): XBE patches and replaced disc files; 60 and 120 fps mods for 13 games (`mods/README.md`, generators in `tools/mods`)
- **Controllers** — each physical controller routed to a player with its own mapping; the on-screen controller adds to player 1

### New features
- **Updates** — hakuX looks for a newer release on GitHub when it starts and on demand (Settings → Updates); one found shows its notes and installs from there
- **Frontends** — a game launched from ES-DE or another frontend returns to it when it closes
- **Console clock** — follows the phone's time and time zone, or a time set by hand (Settings → Console → Clock)
- **Start errors** — a game that can't start says why (the file can't be read, isn't an Xbox disc, or its program can't load) and goes back to the library
- **Mods** — Halo 2's 60 fps mod draws characters, vehicles and objects at 60; DOA2's 120 fps mod keeps the select screen's legend

### Performance
- **No pipeline-cache stutter** — each game keeps its own pipeline cache, written only after new compiles; the one shared by every game was rewritten every few seconds and froze the picture for 0.2–0.8 s (Ninja Gaiden Black)
- **Audio** — about 32 ms of latency instead of 128 ms, and less CPU for the sound engine
- **GPU emulation** — faster push-buffer decoding, texture unswizzling (NEON) and hashing, fewer lookups per draw
- **Savestates** — compressed on several threads (a Halo 2 save: 9.6 s to 3.9 s)
- **Idle frames** — the screen isn't redrawn when nothing changed, and the on-screen controller redraws only what changed
- **Disc reads** — a large read waits only its own thread, not the whole game
- **Library** — folders scanned in one pass (38 games: 270 ms to 63 ms)

### App
- **On-screen controller** — the menu button is a green dot
- **Large screens** — Android 16 keeps the landscape lock (the app is declared a game)
- **Storage** — JIT symbol maps left by earlier builds (gigabytes on some devices) are deleted at start
- **Backups** — hakuX's data is left out of Android's cloud backups and device transfers
- **Library** — savestate thumbnails and driver ZIPs load off the main thread

## v0.3.1

### New Features
- **Persistent log capture** — logs kept per session, rotated

### Improvements
- **Texture decompression** — S3TC decoded on several threads; 3D textures no longer use native BC (it corrupted BC3)
- **Surface eviction** — lazy, without a GPU finish per eviction, and no download for VRAM data that is never read
- **Texture cache** — no thrashing from an aggressive memory budget trim
- **Profiling** — all instrumentation behind `NV2A_PERF_LOG` (off by default)
- **XISO conversion** — extract-xiso replaces the Rust xdvdfs converter (no Rust/Cargo dependency)

## v0.3.0

### New Features
- **Per-game settings** — overrides per game in the settings UI
- **Xbox dashboard** — dashboard management, HDD tools, Insignia networking (NAT)
- **Texture dump and replacement**
- **Game compatibility quirks** — a per-game layer (Fable's cycle-breaker)
- **Debug log export** — from the settings
- **Skip boot animation** toggle

### Improvements
- **Vulkan** — native BC texture upload when the GPU has it, batched render sync, NEON blits, descriptor management without bindless textures
- **Vertex shaders** — the emulator stub replaced; uniform uploads optimized
- **Audio** — aligned with x1_box
- **Emulator process** — runs separately again (`:xemu`)
- **XISO** — the original ISO kept after conversion

### Bug Fixes
- Surface eviction VRAM corruption and stale texture sampling
- Vulkan pipeline exhaustion and eviction crashes
- A crash on a quick emulation restart (RCU)
- The 30 fps trap
- XISO conversion launching the original file when SAF renamed the output

## v0.2.1

### Bug Fixes
- **Fix HDD corruption** — restore block device flush on app terminate and background to persist QCOW2 metadata. Cache partition clear now uses synchronous writes
- **Fix game freeze on TB flush** — disable post-flush rewarm on Android which could hang on self-modified code
- **Fix TB cache prewarm crash** — disable startup prewarm on Android. Add build hash to tb_cache.bin for auto-invalidation on new builds
- **Fix on-screen controller hidden on some devices** — filter out virtual/internal devices (accelerometers, gyroscopes) that falsely report as gamepads

### Improvements
- **Simplified FPS overlay** — shows only FPS count
- **Unified log tags** — all logcat output uses hakuX prefix. Filter with: `adb logcat | grep hakuX`
- **HDD cache clear on background thread** — prevents ANR on large images

## v0.2.0

### New Features
- **OpenGL ES renderer** — experimental alternative to Vulkan, selectable in Graphics settings
- **EEPROM editor** — change Xbox language, video standard, resolution modes, aspect ratio, refresh rate
- **Settings index** — reorganized into 4 sections: hakuX Data, Graphics, Debug, EEPROM
- **System file pickers** — change MCPX ROM, Flash ROM, HDD image from settings
- **HDD export** — save a copy of the Xbox HDD to any folder
- **Games folder in settings** — moved from library screen to settings
- **Game search** — search bar with live filtering in game library
- **Pull-to-refresh** — swipe down to rescan games folder
- **XISO progress bar** — real progress tracking across copy/convert/save phases
- **XISO integrity check** — verifies XISO before launch, auto-rebuilds from ISO if corrupt

### Improvements
- **Controller overlay** — D-pad/stick repositioned, LS/RS as separate buttons, menu button, swipe-up gesture, trigger axis fix (-1.0 for release), per-pointer tracking
- **Pause menu** — actually pauses emulation, simplified UI
- **NEON optimizations** — S3TC decompression and texture swizzle (benefits both renderers)
- **XISO conversion** — staged in temp directory, clean up on interruption, write permission check
- **FPS overlay** — shows driver info or "OpenGL ES" label, frame pacing, shader stats
- **Clear code cache** button in Debug settings
- **Graceful VK texture LRU handling** — skip instead of crash when cache exhausted

### Bug Fixes
- Fix TB cache crash when FP settings change between sessions
- Fix pause/resume not working from in-game menu
- Fix GLES geometry shader crash (gl_PointSize unavailable without extension)
- Fix GLES shader version detection (was hardcoded to 320, now auto-detected)
- Fix shader link failure crash (graceful fallback instead of assert)
- Fix shared GLSL changes breaking VK (gated behind renderer check)

### Rebranding
- Package renamed to `com.rfandango.haku_x`
- Debug builds install alongside release (`com.rfandango.haku_x.debug`)

## v0.1.0

- Initial release
