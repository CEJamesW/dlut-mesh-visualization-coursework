# Repository Guidelines

## Project Structure & Module Organization
`basic_opengl.sln` and `basic_opengl.vcxproj` define a single Visual Studio C++ OpenGL application. This folder mainly contains solution metadata plus generated build output under `x64/` and `basic_opengl/x64/`. The code actually compiled by the project lives in the sibling directory `../zzzlib/viewer/`, including `main.cpp`, `viewer.h`, `Arcball.h`, `Point.h`, `Point2.H`, `quat.h`, and `stb_image.h`.

Runtime data is expected in `../zzzdata/basic_opengl/`. The `Release|x64` target writes binaries to `../zzzbin/basic_opengl/` and resolves `freeglut` from `../zzzlib/freeglut/`. Keep those sibling directories in place; the project uses hard-coded relative include, library, and output paths.

## Build, Test, and Development Commands
Use Visual Studio for day-to-day work:

- `devenv basic_opengl.sln` opens the solution.
- `msbuild basic_opengl.sln /p:Configuration=Debug /p:Platform=x64` builds a debug binary.
- `msbuild basic_opengl.sln /p:Configuration=Release /p:Platform=x64` builds the preferred release target with `freeglut.lib`.
- Run from `../zzzdata/basic_opengl/` with sample arguments such as `luffy.bmp OIP.jpg test.png` to match the local debugger setup in `basic_opengl.vcxproj.user`.

## Coding Style & Naming Conventions
Match the existing C++ style in `../zzzlib/viewer/`. Headers currently use tabs in several files, so preserve the surrounding indentation style instead of reformatting entire files. Keep current naming patterns: class/type names use `PascalCase` or the existing `C` prefix (`CArcball`, `CPoint`), while functions and variables follow the established local style (`drawCube`, `show_mode`).

No formatter or linter is configured in this project. Avoid whitespace-only diffs and keep includes relative to the sibling `zzzlib` tree.

## Testing Guidelines
There is no automated test suite in this workspace. Validate changes by building `Debug|x64` or `Release|x64`, launching the viewer, and checking window creation, mouse interaction, and image/texture loading. For rendering changes, attach before/after screenshots or a short capture in the review.

## Commit & Pull Request Guidelines
Git history is not available in this checkout, so no repository-specific commit pattern could be inferred. Use short imperative messages such as `render: fix cube UV mapping` or `build: update freeglut path`.

Pull requests should summarize the change, list the Visual Studio configuration used for verification, note any dependency on `../zzzlib`, `../zzzdata`, or `../zzzbin`, and include screenshots for visual changes. Do not commit generated artifacts such as `x64/`, `basic_opengl/x64/`, binaries, or `*.vcxproj.user` unless the change explicitly targets build output or debugger settings.
