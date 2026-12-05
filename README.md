# SimpleEngine

[По-русски](README.ru.md)

SimpleEngine is an experimental C++ game engine and editor for Windows. It explores component-based game development, scene editing and integration of C++ application code with the engine.

## Development status

**Work in Progress.** Development stopped in late 2025 during an unfinished architectural change. The latest source snapshot includes that work. The last numbered historical version was 0.7.1. The repository has no ready-to-run releases. Several subsystems are experimental, and some dependencies and assets are distributed separately or omitted.

## Features and architecture

- The engine contains a `GameObject` and `Component` model, scenes and transforms, runtime type reflection and object and scene serialization.
- The graphics code includes a Windows OpenGL/WGL backend, 2D rendering, cameras and viewports, materials, textures and shaders. 3D rendering, animation and particles are experimental.
- Dear ImGui supplies the editor UI. The source contains hierarchy, inspector, resource and project tools. The latest local state leaves parts of the audio UI and listener integration unfinished.
- The audio code uses miniaudio and has emitter, listener and resource classes. Physics includes collider and collision code in development. Video playback includes a stub.
- Events, input and a parallel task scheduler are represented in the implementation. Networking and DualSense integration are experimental.
- The compiler, reflection, bridge and loader code explore compiling and loading user C++ modules. The existing project tooling can launch external commands and load native DLLs in the editor process. Use trusted projects and plug-ins only. The engine provides no sandbox for that code.

## Repository layout

| Path | Contents |
| --- | --- |
| `Engine/` | Main Visual Studio solution, engine, editor, supporting modules and selected source dependencies |
| `Compiler/` | Experimental Clang-based tooling and source generation |
| `Editor/`, `Selecter/` | Historical standalone editor and project selector code |
| `Project1/` | Standalone Visual Studio project definition. Earlier revisions also include examples under `Projects/`. |

## Development environment and build status

The known environment is Windows x64, Visual Studio with MSBuild and MSVC v143, and the Windows 10/11 SDK. The main entry point is `Engine/Visualizer.sln`. The rendering backend uses OpenGL, with GLFW and GLEW interfaces in the tree. Other visible components include GLM, miniaudio, libuv and Dear ImGui.

A prior audit found compile errors in the main solution and auxiliary projects. The current snapshot is not a stable release and a successful build from a clean clone is unconfirmed. MSBuild project files and references reflect the historical development state. Where machine-specific paths were removed, `SIMPLEENGINE_EXTERNAL_INCLUDE`, `SIMPLEENGINE_EXTERNAL_LIB` and `SIMPLEENGINE_EXTERNAL_ROOT` identify external paths that can be supplied as MSBuild properties. Existing source references can require further environment setup.

## External dependencies

The Clang tooling previously used LLVM/Clang 18.1.8 headers and a local library kit. Discord Game SDK, NVIDIA NVML and several legacy libraries or assets are also absent from the source distribution. WinRing0 binaries and headers are intentionally omitted. Hardware monitoring still references that dependency and needs future rework. See [Third-party notices and external dependencies](THIRD_PARTY_NOTICES.md) for the details.

## History, contributors and license

See [History](HISTORY.md) for the project generations and 0.7.1, and [Contributors](CONTRIBUTORS.md) for historical attribution. SimpleEngine's own code is under the [MIT License](LICENSE). Included third-party materials carry their [respective notices and licenses](THIRD_PARTY_NOTICES.md).
