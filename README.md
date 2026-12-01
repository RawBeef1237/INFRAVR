# INFRA VR

A VR mod for **INFRA** (Loiste Interactive, 2016) with motion controls (still a work in progress). It works like
[L4D2VR](https://github.com/keyou91/l4d2vr) and [Portal 2 VR](https://github.com/Gistix/portal2vr): a `d3d9.dll`
in INFRA's `bin` folder hooks the Source engine, the game is rendered through DXVK (Vulkan), and
the frames go to SteamVR through OpenVR (or, experimentally, to the headset's own OpenXR runtime).

> **Work in progress:** the motion controls (hands, holsters, grabbing, the phone and camera in
> your hands) are still being worked on and may feel rough in places.

## Features

- **Full stereo 3D** in SteamVR at the headset's own resolution and field of view, with 4x MSAA and
  an adjustable render scale. Works with any SteamVR headset (Quest via Link/Air Link/Virtual
  Desktop/Steam Link, Index, Vive, WMR, Pico...).
- **Motion controls (work in progress):** stick movement, snap or smooth turning, room-scale
  movement and real crouching, and "use" aimed along your hand.
- **VR hands:** hand models on both controllers, always visible, with the fingers following
  finger tracking (Index) or the grip and trigger. INFRA's own arms can be used instead
  (`[hands] model = infra`).
- **Post-processing in VR:** INFRA's bloom, colour correction and vignette work in the headset
  (the engine's buffers are made at the eye size).
- **Crash-safe:** anything risky that ever crashed INFRA switches itself off on the next start
  (`infravr_skip.txt`), and the log names where a crash happened.
- **Grab and throw** props with the grip; they follow your hand.
- **Holsters:** flashlight on the left hip, phone on the right hip, camera over your shoulder.
- **Camera in your hand:** the viewfinder shows the view from the lens, and photos are aimed along
  it.
- **Flashlight** shines from the hand that holds it.
- **Phone menu in your hand:** the pause menu opens on the phone you are holding, and the VR
  controllers work it like an Xbox controller.
- **Phone scenes:** during INFRA's phone calls (and when it takes the phone out by itself), the
  phone replaces your right hand with its incoming-call screen (INFRA's own
  `mobile_phone_001_skin1` texture, lit), the right controller buzzes like a vibrating phone, and
  the phone menu stays shut until the call is over.
- **Menus on a big virtual screen** with a laser pointer (point and pull the trigger), plus stick
  navigation like INFRA's gamepad support. Hold pause for **screen mode** (the flat game on the
  virtual screen) at any time.
- **Subtitles on their own panel** below your view, readable in normal play and in the phone
  menu (size and position under `[subtitles]` in `infravr.ini`).
- **Remappable controls** through SteamVR's binding editor, defaults for Index, Touch, Cosmos,
  Reverb G2 and Vive wands.
- **One-click install and uninstall**, with DXVK and OpenVR included.
- **Detailed log** (`infravr.log`) for troubleshooting.

Release notes for every version are on the [Releases](https://github.com/RawBeef1237/infravr/releases) page.

## Requirements

- INFRA on Steam (Windows, 32-bit `infra.exe`)
- SteamVR (any headset SteamVR supports: Index, Vive, Quest via Link/Air Link/Virtual Desktop/Steam Link, WMR, Pico...)
- A GPU with Vulkan 1.3 drivers

DXVK 2.7.1 (32-bit; DXVK-GPLALL 2.6.1-6, the build L4D2VR uses, is included as an option) and Valve's `openvr_api.dll` are included - nothing else to download.

## Install

1. Close INFRA.
2. Run `install.bat` (it finds `C:\Program Files (x86)\Steam\steamapps\common\infra` automatically;
   for another library drag the INFRA folder onto `install.bat`). Like Half-Life 2 VR and Black
   Mesa VR, the engine-level DLLs go in `bin\` and everything else lives in its own mod folder,
   `infravr\`, next to INFRA's `infra\` content folder:

   ```
   INFRA\
     infravr.bat                 starts INFRA with the VR launch options
     bin\
       d3d9.dll                  the mod
       dxvk_d3d9.dll             DXVK
       openvr_api.dll            OpenVR
     infravr\                    the mod folder
       cfg\infravr.ini           settings
       cfg\dxvk.conf             DXVK options
       cfg\steamvr\              SteamVR action manifest + controller bindings
       models\hands\             the VR hand models
       bin\                      the OpenXR helper (only used with backend = openxr)
       infravr.log               the log (also infravr_openxr.log, infra_d3d9.log, infravr_skip.txt)
   ```

   Settings from an older install (`bin\infravr\infravr.ini`) are moved to `infravr\cfg\`.

   It also applies the 4GB patch (Large Address Aware) to `infra.exe` if it is not already set,
   so the 32-bit game can use 4 GB of memory; the original is kept as `infra.exe.before-infravr-4gb`.
   If Steam verifies or updates INFRA, run `install.bat` again.

3. Start INFRA with `infravr.bat` in the INFRA folder, or set Steam -> INFRA -> Properties ->
   Launch options to:

   `-windowed -novid +mat_queue_mode 0`

4. Start SteamVR, then INFRA. Menus and loading screens appear on a large screen in front of you:
   point a controller at it and pull the trigger to click.

`uninstall.bat` removes everything again, including the 4GB patch if the installer applied it.

## Controls (defaults, right-handed)

| | Index | Touch / Cosmos / Reverb G2 | Vive wands |
|---|---|---|---|
| Move | left stick | left stick | left pad |
| Sprint (toggle, like INFRA's gamepad) | left stick click | left stick click | left pad click |
| Turn (snap 45 deg) | right stick | right stick | right pad |
| Jump | A (right) | A | right pad click |
| Crouch (toggle, like INFRA's gamepad) | tap right stick click | tap right stick click | tap right menu |
| Use / press buttons / next slide | trigger | trigger | trigger |
| Grab & hold objects | grip (hold) | grip (hold) | grip (hold) |
| Take photo (holding camera) | trigger of the camera hand | same | same |
| Flashlight | A (left) or left-hip holster | X or left-hip holster | left-hip holster |
| Phone | left trackpad click or right-hip holster | right-hip holster | right-hip holster |
| Reload (camera battery) | B (right) or right trackpad click | B | - |
| Pause menu | tap B (left) | tap Y | tap left menu |
| Screen mode on/off | hold B (left) 1 s | hold Y 1 s | hold left menu 1 s |
| Recenter & measure height | hold right stick click 1 s | hold right stick click 1 s | hold right menu 1 s |

**Phone (pause) menu:** taking the phone out of its holster, the phone button or pause opens it on
the phone in your hand. The VR controllers work it like an Xbox controller (sticks, A, B,
triggers); putting the phone back or pause closes it.

**Phone scenes:** while one of INFRA's phone calls plays (or INFRA takes the phone out by itself),
the phone model replaces your right hand wearing INFRA's `models/props_office/mobile_phone_001_skin1` texture (read
from INFRA's own files; the model's normal map stays) with its screen glowing, and the right
controller buzzes twice (two short pulses each) as it comes out and ticks when it goes away. The
phone menu (holster, phone button, pause) cannot be opened until the scene is over. You can still
walk and turn; the phone moves the way it does when the phone menu opens (the mod records that the
first time you open the phone menu and keeps it in `infravr\phone_anim.bin`). Change it under
`[phone]` (`call_scenes`, `scene_material`, `scene_right_hand`, `scene_glow`, `scene_haptics`,
`scene_rings`, `scene_haptic_strength`).

**Menus:** the left stick moves between items, A selects (like INFRA's gamepad support). Or point at the screen with either controller (a short beam comes out of the hand and a
white dot shows where you point), pull the trigger to click, right stick up/down scrolls, B / the
right menu button goes back. **Screen mode** shows the flat game on the virtual screen even while
playing; use it if a menu shows up in 3D without a pointer.

You can remap everything in SteamVR -> Settings -> Controllers -> Manage controller bindings -> INFRA.

**Grabbing:** squeeze the grip while your hand touches or points at a prop to pick it up; it moves
into that hand and turns with it, and the hand model is hidden while you hold it (like Half-Life 2:
VR). Let go of the grip to drop it; let go while swinging to throw it. `[aim] hold_in_hand = false`
holds it in front of the hand instead.
**Buttons/doors/levers:** touch or point with a hand and pull the trigger. "Use" and INFRA's white
selection outline both search from your hand along where it points, never from your eyes
(`[aim] hand_use`).

### Holsters

Reach to the spot and squeeze **grip** - the controller buzzes when your hand is over a holster.

| Where | What |
|---|---|
| Left hip | Flashlight on/off. The beam comes out of the hand that took it |
| Right hip | Phone out / put away |
| Over your shoulder, behind your head | Camera out / put away (into that hand) |

Hip height is measured when you recenter - stand straight, hold the right stick click for a second.

### The camera

With the camera out, its viewfinder screen shows the view **from the camera lens** in your hand,
not from your head, and photos are aimed along the lens. If the camera model doesn't line up with
your controller, adjust `offset_camera`, `angles` and `lens_offset` in `infravr\cfg\infravr.ini`.

## Settings

`INFRA\infravr\cfg\infravr.ini` - render scale, snap/smooth turning, HUD placement (`hud_mode =
overlay | eyes | off`), holster sizes, viewmodel offsets, hand model placement (`[hands]`), the VR
runtime (`backend = openvr | openxr`), and the console commands the holsters run. `infravr\cfg\dxvk.conf` - DXVK options (set `dxvk.deviceFilter` on multi-GPU PCs).

## Troubleshooting

Everything is logged to **`INFRA\infravr\infravr.log`** (DXVK writes `infra_d3d9.log` next to it).

| Symptom | What to check in infravr.log |
|---|---|
| Game starts flat, nothing in the headset | `SteamVR is not available` - start SteamVR first. `openvr_api.dll` missing -> reinstall |
| Headset shows only a grey/black void in menus | the menu screen is placed where you were looking when it opened - look around; `D3D9 device is not DXVK` = `bin\dxvk_d3d9.dll` missing |
| No subtitles in the headset | they need `hud_mode = overlay` and the OpenVR backend; the log says `Subtitles: own panel ...` at start and `probe: subtitle panel ...` while playing. Too small or in the way: change `width` / `distance` / `down` under `[subtitles]`. Phone menu screen empty: set `[subtitles] on_phone = true` |
| In-game view black | look at the `probe:` lines - `eye brightness avg 0 max 0` means the game drew nothing into the headset images; `HUD panel ... opaque` means the subtitle panel was covering the view (it switches itself off). The desktop window mirrors the left eye. Send the log |
| Stutters | lower `render_scale`; make sure `mat_queue_mode 0` is in the launch options; turn off MSAA in video options |
| Something stopped working after a crash | `Flags: ... stays off` - that mechanism crashed INFRA once and is listed in `infravr_skip.txt`; delete its line (or set `retry_skipped = true`) to try again |
| Hands float or point the wrong way | adjust `offset` / `angles` under `[hands]` (right hand; the left is mirrored) |
| Menu doesn't react to clicks | the mod brings the INFRA window to the front when you click; if Windows refuses, click the INFRA window once on the desktop |

## How it works

```
infra.exe -> shaderapidx9.dll -> bin\d3d9.dll (INFRA VR) -> bin\dxvk_d3d9.dll (DXVK) -> Vulkan
                                        |   openvr_api.dll is initialised first, so DXVK creates its
                                        |   Vulkan device with the extensions SteamVR needs
                                        v
             client.dll / engine.dll / server.dll / materialsystem.dll (hooks)
```

- **Rendering** - `CViewRender::RenderView` is run once per eye into two render targets (created by
  temporarily lifting the material system's "game started" guard), with the headset's field of
  view. At `Present`, the Vulkan images behind those D3D9 textures are handed to
  `IVRCompositor::Submit` through DXVK's public interop interface (layout transition + queue lock).
- **HUD** - the in-game VGUI (subtitles, hints) is painted into its own transparent texture and
  shown as a floating panel. Menus/loading screens are the desktop frame shown as a virtual screen
  with SteamVR's laser pointer.
- **Input** - `ClientModeShared::CreateMove`: stick locomotion, room-scale (your body follows your
  head), snap turn, and "use"/attack aimed along the controller or the camera lens.
- **Use** - `FindUseEntity` on the server (what "use" acts on) and on the client (what INFRA's
  selection outline marks): while it runs, the player's eye position and angles are the hand's.
- **Grab** - server `CGrabController::UpdateObject`: while a held object is updated, the player's
  eye angles/shoot position are replaced by the controller's, and `SetTargetPosition` puts the
  grabbed point in the hand, turned with it.
- **Viewmodel / flashlight / camera** - `C_BasePlayer::CalcViewModelView`,
  `CFlashlightEffect::UpdateLight` and INFRA's camera viewfinder pass are moved to your hands.

More detail: [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) (modules, frame flow, backends),
[docs/OFFSETS.md](docs/OFFSETS.md) (every hooked function and how it was found) and
[docs/RUNTIME.md](docs/RUNTIME.md) (what has been tested where).

## Building

**Windows, one step:** install Visual Studio 2022 with "Desktop development with C++", then run
`build.bat` in the repository folder. It builds the mod (32-bit) and the OpenXR helper (64-bit),
downloads DXVK 2.7.1, OpenVR and Khronos' OpenXR loader once into `build-downloads\`, and puts
everything into `dist\INFRA-VR\` with `install.bat` and `uninstall.bat`. `build.bat install`
also runs the installer right away. Set `INFRAVR_VERSION` to put a version in the log.

**By hand**, MinGW-w64 (i686) or Visual Studio (Win32):

```
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=toolchain-i686-mingw.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build
python3 tools/gen_bindings.py infravr/cfg/steamvr
```

The OpenXR helper is a separate 64-bit build (MinGW-w64 x86_64 or Visual Studio x64), plus
Khronos' loader next to it:

```
cmake -S helper/openxr -B build-xr -DCMAKE_TOOLCHAIN_FILE=toolchain-x86_64-mingw.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build-xr
tools/fetch_openxr_loader.sh build-xr
```

Repository layout: `infravr/` is the mod folder exactly as it is installed (`cfg/infravr.ini`,
`cfg/dxvk.conf`, `cfg/steamvr/` with the SteamVR action manifest and default bindings generated by
`tools/gen_bindings.py`, `models/hands/`); the package adds `infravr\bin\` with
`infravr_openxr.exe` and `openxr_loader.dll`, `bin\` with the three DLLs, and `dist-src/`'s
`install.bat`, `uninstall.bat` and `infravr.bat`. The log's version string comes from `-DINFRAVR_VERSION=...`.

`tests/` contains the checks used during development (`-DINFRAVR_TESTS=ON`): `resolve_test.cpp`
loads INFRA's real DLLs and verifies every hook target, interface index and the eye-size
signature; `glb_test.cpp` loads the hand models and checks the fingers bend; `d3d_test.cpp` +
`fake_openvr.cpp` run the D3D9 -> DXVK -> OpenVR submission path (under Wine + lavapipe) and read
the submitted pixels back through Vulkan.

## Credits & licences

- Approach from [L4D2VR](https://github.com/keyou91/l4d2vr) and Gistix's
  [Portal 2 VR](https://github.com/Gistix/portal2vr); crash-sticky mechanisms, eye-size engine
  buffers, the OpenXR helper process and stereo-once-per-Present from
  [Black Mesa VR](https://github.com/Hochgeschwindigkeitsrennfahrer/black-mesa-vr).
- [DXVK](https://github.com/doitsujin/dxvk) (zlib; DXVK 2.7.1 and [DXVK-GPLALL](https://github.com/Digger1955/dxvk-gplall) 2.6.1-6, commit 7927e64, d3d9 only),  [OpenVR](https://github.com/ValveSoftware/openvr) (BSD-3),
  [MinHook](https://github.com/TsudaKageyu/minhook) (BSD-2), [Vulkan-Headers](https://github.com/KhronosGroup/Vulkan-Headers) (Apache-2.0/MIT),
  [OpenXR SDK](https://github.com/KhronosGroup/OpenXR-SDK-Source) headers and loader (Apache-2.0),
  [cgltf](https://github.com/jkuhlmann/cgltf) (MIT), [stb_image](https://github.com/nothings/stb) (MIT / public domain).
- INFRA is (c) Loiste Interactive. This is an unofficial fan mod.
