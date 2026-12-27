# Getting started with Funke.UI

Funke.UI is the retained-mode UI framework used by the [Funke](https://github.com/Ben-Scr/Funke) editor and games. Use the C++20 library to lay out widgets, process input and produce draw commands. The Funke packages add rendering, screen and world-space canvases, editor tools and C# bindings.

## Build the standalone library

You need CMake 3.21 or newer and a C++20 compiler. The standalone build includes the document, widget tree and control kit. It runs without a window or graphics device.

```sh
git clone https://github.com/Ben-Scr/Funke.UI.git
cd Funke.UI
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

[Button.cpp](../../examples/Button.cpp) creates a Play button, simulates a click and prints the draw count and click event. Run `build/Release/Button.exe` with Visual Studio or `./build/Button` with a single-configuration generator.

## Continuous integration

[GitHub Actions](https://github.com/Ben-Scr/Funke.UI/actions/workflows/ci.yml) builds the standalone library and runs CTest on Windows, Linux and macOS for every push and pull request. The jobs run independently so a failure on one platform still leaves results for the others.

The button example checks input and draw commands. The document and control kit suites cover layout, editing, accessibility data and widget behavior, including 64-bit widget IDs and UTF-8 keyboard offsets. The engine renderer, native accessibility adapters and C# bridge require a matching Funke workspace and are outside this workflow.

## Use it in your C++ project

Put this repository in `external/Funke.UI` and link the library to your target.

```cmake
add_subdirectory(external/Funke.UI)
target_link_libraries(my_app PRIVATE Funke::UI)
```

Build a [widget tree](../../packages/Funke.UI/include/WidgetTree.hpp) with stable IDs and submit it to a [document](../../packages/Funke.UI/include/FunkeUI.hpp). Call `Layout` with the available size, pass pointer and keyboard input to `Update`, render the commands returned by `Paint`, and read events with `Poll`. Consume the draw data before changing the document. Your host supplies input, text metrics and rendering.

The [C++ control kit](../../packages/Funke.UI/include/FunkeUIKit.hpp) includes tree views, docking, property grids, menus and node graphs. See the [control tests](../../packages/Funke.UI/tests/KitTests.cpp) for usage examples.

## Use it with Funke

This snapshot contains **Funke.UI 0.8.0** and **Funke.UI.CSharp 0.8.0**. Engine integration requires a matching Funke source tree and generated package workspace. A checkout with 0.4.0 packages is incompatible. The CMake target above covers the standalone C++ API only.

- [Native package](../../packages/Funke.UI/README.md) covers engine integration and widget previews.
- [C# package](../../packages/Funke.UI.CSharp/README.md) includes a [reactive settings menu](../../packages/Funke.UI.CSharp/examples/Settings.cs) and an [authored scene](../../packages/Funke.UI.CSharp/examples/AuthoredMenu.scene).
- [Framework guide](Packages/Funke-UI.md) covers layout, events, animation, accessibility and platform support.

The two package directories retain their Funke workspace paths. Run the engine-specific preview scripts, bridge tests and editor benchmarks from a compatible engine checkout.
