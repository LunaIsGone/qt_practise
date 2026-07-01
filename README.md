# Qt C++ Study Environment

This workspace uses MSYS2 UCRT64 with Qt 6, GCC, CMake, Ninja, GDB, Git, and Qt Creator.

## Build

```bat
build.cmd
```

## Run

```bat
run.cmd
```

## Source Layout

- `src/main.cpp`: creates the main window and wires buttons/views.
- `src/CanvasScene.*`: owns the canvas, stack layout, snapping, and flow execution.
- `src/BlockItem.*`: draws movable action/loop blocks.
- `src/PaletteBlock.*`: draws the right-side draggable palette.
- `src/BlockDefinitions.*`: shared block names, colors, dimensions, and constants.

The demo opens a Scratch-like block flow editor:

- Drag action samples from the right palette onto the left canvas.
- The palette samples stay in place; each drag creates a new canvas block.
- Drag blocks freely while moving them; after release, they snap into a vertical flow stack.
- Drop action blocks near a visible slot inside `Loop x3`; the loop owns and aligns those actions.
- The `Loop x3` block grows and shrinks to fit the actions it contains.
- `Run Flow` executes the explicit stack order from top to bottom, not approximate canvas height.
- The canvas expands as the flow grows; use the scrollbars for long flows.
- Click `Run Flow` to print the execution order.
- Click `Clear Canvas` to remove all canvas blocks.

## Open In Qt Creator

```bat
qtcreator.cmd
```

In Qt Creator, open this folder as a CMake project. Use the MSYS2 UCRT64 kit if Qt Creator asks which kit to configure.

## Installed Toolchain

- Qt 6.11.1
- GCC 16.1.0
- CMake 4.3.4
- Ninja 1.13.2

The helper scripts temporarily add these paths for each command:

```text
C:\msys64\ucrt64\bin
C:\msys64\usr\bin
```
