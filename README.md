# Theora GDExtension

This addon lets you import Theora (`.ogv`), the only video format supported by Godot 4, in the event that Theora is removed from Godot in the future.

Theora GDExtension adds `VideoStreamTheoraExt`, which is almost identical in features to the built-in `VideoStreamTheora`.

The supported video codec is Theora.
The supported audio codec is Vorbis.

## Features

- Import `.ogv` files in the editor.
- Load `.ogv` files at runtime.
- Play `.ogv` files at runtime.
- Seek `.ogv` files at runtime.

## How to Use

To convert an MP4 file to OGV Theora at video quality 7, audio quality 7, and maximum keyframe interval of 4 frames, install [FFmpeg](https://ffmpeg.org) and run:
```
ffmpeg -i input.mp4 -c:v libtheora -q:v 7 -pix_fmt yuv420p -c:a libvorbis -q:a 7 -g:v 4 output.ogv
```

To also downscale to 720p using Lanczos and set the framerate to 30 FPS:
```
ffmpeg -i input.mp4 -vf "scale=1280x720:flags=lanczos,fps=30" -c:v libtheora -q:v 7 -pix_fmt yuv420p -c:a libvorbis -q:a 7 -g:v 4 output.ogv
```

## Recommended Quality

Since Theora is an outdated video codec with the potential for unexpected artifacts, you should play around with the settings for each video until you get a good result.

The recommended Theora video quality level is around 7. Lower levels may result in unexpected artifacts.

The recommended Vorbis audio quality level is 7. While the "transparent" bitrate for Vorbis is ~160 kbps (quality level 5), Vorbis is an outdated audio codec that may have unexpected artifacts at lower quality levels (especially when re-encoded).

The recommended maximum keyframe interval is 4 frames. Higher values may reduce the video size for an unnoticeable quality cost, but have a high probability of introducing unexpected artifacts.

## Supported Platforms

Theora GDExtension has a baseline of Godot 4.5 and aims to support every platform supported by Godot 4.5.

Note: Every supported platform has binaries for single (but not double) precision and debug/release mode.

| Platform | Supported | SIMD Optimizations | Hardware Acceleration |
| --- | --- | --- | --- |
| Windows x64 | ✅ | ✅ | ❌ (3) |
| Windows x32 | ✅ | ✅ | ❌ (3) |
| Windows ARM64 | ✅ | ❌ (1) | ❌ (3) |
| Linux x64 | ✅ | ✅ | ❌ (3) |
| Linux x32 | ✅ | ✅ | ❌ (3) |
| Linux ARM64 | ✅ | ❌ (1) | ❌ (3) |
| Linux ARM32 | ✅ | ❌ (1) | ❌ (3) |
| macOS Universal | ✅ | ✅❌ (2) | ❌ (3) |
| Android x64 | ✅ | ✅ | ❌ (3) |
| Android x32 | ✅ | ✅ | ❌ (3) |
| Android ARM64 | ✅ | ❌ (1) | ❌ (3) |
| Android ARM32 | ✅ | ❌ (1) | ❌ (3) |
| iOS ARM64 | ✅ | ❌ (1) | ❌ (3) |
| Web WASM32 | ✅ | ❌ (1) | ❌ (3) |

*(1) The available ARM optimizations are not included, because they rely on `.s` files which are complicated to compile. These optimizations are also not included by Godot 4.*

*(2) The macOS Universal platform contains both x64 and ARM64 binaries. Similar to other platforms, the ARM64 binary does not contain architecture-specific optimizations.*

*(3) The Theora video codec does not support widespread hardware acceleration. As such, Theora GDExtension will never support hardware decoding.*

## Credits

To use this library, you need to follow the license of the following repositories:
- [Theora GDExtension by Joyless (MIT license)](https://github.com/Joy-less/TheoraGdextension)
- [Ogg by Xiph (BSD-3-Clause license)](https://github.com/xiph/ogg)
- [Vorbis by Xiph (BSD-3-Clause license)](https://www.xiph.org/vorbis)
- [Theora by Xiph (BSD-3-Clause license)](https://github.com/xiph/theora)
- [YUV2RGB by Robin Watts (BSD license)](http://wss.co.uk/pinknoise/yuv2rgb)
- [Godot by Godot Engine contributors (MIT license)](https://github.com/godotengine/godot)
