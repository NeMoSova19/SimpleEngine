# Third-party notices and external dependencies

The MIT project license covers SimpleEngine's own code. The following included components retain their upstream terms. Version numbers describe the source files in this snapshot where identifiable. Build projects can refer to libraries that are supplied separately.

## Included source

| Component and source | Repository location | Terms and notices |
| --- | --- | --- |
| [Dear ImGui](https://github.com/ocornut/imgui/tree/v1.92.5), 1.92.5 WIP | `Engine/Includes/ImGUI/` | [MIT, Omar Cornut and contributors](LICENSES/Dear-ImGui.txt). The embedded ProggyClean font has Tristan Grimmer's MIT notice in `imgui_draw.cpp`. The `imstb_*` headers carry Sean Barrett and contributors' notices. |
| [ImGuiFileDialog](https://github.com/aiekick/ImGuiFileDialog/tree/v0.6.8), 0.6.8 | `Engine/Includes/ImGUI/ImGuiFileDialog*` | [MIT, Stephane Cuillerdier](LICENSES/ImGuiFileDialog.txt). |
| [dirent for Windows](https://github.com/tronkko/dirent) | `Engine/Includes/ImGUI/dirent/` | [Bundled MIT notice, Toni Rönkkö](Engine/Includes/ImGUI/dirent/LICENSE). |
| [GLEW](https://github.com/nigels-com/glew/releases/tag/glew-2.2.0), 2.2.0 header | `Engine/Includes/GL/` | The generated headers retain the full upstream and Khronos notices. |
| [GLFW](https://github.com/glfw/glfw/tree/3.4), 3.4 headers | `Engine/Includes/GLFW/` | [zlib, Marcus Geelnard and Camilla Löwy](LICENSES/GLFW.txt). |
| [GLM](https://github.com/g-truc/glm/tree/0.9.9.4), 0.9.9.4 | `Engine/Includes/glm/` | [MIT option, G-Truc Creation](LICENSES/GLM.txt). |
| [miniaudio](https://github.com/mackron/miniaudio/tree/0.11.21), 0.11.21 | `Engine/Includes/Miniaudio/`, `Engine/Source/Miniaudio/` | MIT-0 or the public-domain alternative. Full statements appear in the upstream source. |
| [libuv](https://github.com/libuv/libuv/tree/v1.51.0), 1.51.0 header marker | `Engine/Includes/libuv/`, `Engine/Source/libuv/` | [MIT](LICENSES/libuv.txt), [additional upstream notices](LICENSES/libuv-extra.txt) and individual file notices. |
| [nlohmann/json](https://github.com/nlohmann/json/tree/v3.11.2), 3.11.2 | `Engine/Includes/nlohmann/` | [MIT, Niels Lohmann](LICENSES/nlohmann-json.txt) and embedded notices. |
| [stb_image](https://github.com/nothings/stb), 2.30 | `Engine/Includes/Engine/Graphics/stb_image.hpp` | MIT or public-domain alternative with full texts included in the header. |
| [fkYAML](https://github.com/fktn-k/fkYAML/tree/v0.3.13), 0.3.13 | `Engine/Includes/Yaml/node.hpp` | [MIT text](LICENSES/fkYAML.txt) and Kensuke Fukutani's embedded copyright notices. |
| [utf8cpp](https://github.com/nemtrif/utfcpp) | `Engine/Includes/UTF/` | Boost Software License 1.0, with the full statement and Nemanja Trifunovic's notice in the headers. |
| INI parser | `Engine/Includes/INI/` | Giovanni Salinas's MIT text is in `ini.h`. Historical [inih](https://github.com/benhoyt/inih) copies carry their [BSD-3-Clause notice](LICENSES/inih.txt). |
| [DualSense-Windows](https://github.com/Ohjurot/DualSense-Windows) | `Engine/Includes/DualSenseWindows/`, `Engine/Source/DualSenseWindows/` | Local adaptation containing upstream implementation under the [MIT notice, Ludwig Füchsl](LICENSES/DualSense-Windows.txt). The imported source revision is undetermined. |
| [Khronos OpenCL headers](https://github.com/KhronosGroup/OpenCL-Headers) | `Engine/Includes/Statistics/utils/cl*.h` | [Apache-2.0](LICENSES/OpenCL-Apache-2.0.txt) and per-header Khronos copyright notices. |

## Separately supplied or omitted

| Area | Historical dependency |
| --- | --- |
| Compiler and reflection experiments | [LLVM/Clang 18.1.8](https://github.com/llvm/llvm-project/tree/llvmorg-18.1.8) header version. The local binary kit was removed. Its precise build is undetermined. |
| Editor and core | The linked GLFW and GLEW binaries, [Boost](https://www.boost.org/), [ChaiScript](https://github.com/ChaiScript/ChaiScript), and [cpptrace](https://github.com/jeremy-rifkin/cpptrace) may be referenced in source or project files. Historical versions are undetermined unless given above. |
| Discord and system telemetry | [Discord Game SDK](https://discord.com/developers/docs/game-sdk/sdk-starter-guide), [NVIDIA NVML](https://developer.nvidia.com/management-library-nvml), and [oneAPI Level Zero](https://github.com/oneapi-src/level-zero) are outside the source snapshot. Some historical dependencies were taken from local SDK installations. |
| Hardware monitoring | All WinRing0 packages are omitted. The historical Statistics source still references this interface and requires future rework. |
| Legacy editor and selector | Historical [SFML](https://github.com/SFML/SFML), [FLAC](https://xiph.org/flac/), [FreeType](https://freetype.org/), [Ogg and Vorbis](https://xiph.org/), [OpenAL Soft](https://github.com/kcat/openal-soft) and old prebuilt modules are omitted. |
| Windows projects and editor resources | The [Visual Studio C++ toolchain](https://learn.microsoft.com/en-us/cpp/build/vscpp-step-0-installation) and Windows SDK come from Microsoft. Local redistributables, standalone fonts and assets with unresolved provenance are omitted. |

The historical project files may still refer to omitted dependencies and resources. The current snapshot has known build errors.
