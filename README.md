# CoordSpace

CoordSpace is a small C++23 library for experimenting with vector/matrix math and
basic coordinate-space transforms. The repo also ships with a sample
`coordspace_example` executable that demonstrates the library in action.

## Requirements
- cmake 3.20+
- Ninja
- A C++23-capable compiler (e.g., clang++ 17+ or g++ 13+)

## Quick Start
- Build everything: `./build.sh`
- Run the sample app: `./run.sh [args]`
- Build artifacts live in `./build/` (and include `compile_commands.json`)

## Library Artifacts
- `libcoordspace.a` — static library for fully static linking or embedding.
- `libcoordspace.dylib`/`libcoordspace.so` — shared library with version info
  (linked by `coordspace_example` by default).
- Both libraries expose the same headers under `include/coordspace/`; pick the
  variant that suits your distribution strategy.

## Layout
- `include/coordspace/` — public headers for the CoordSpace library
- `src/coordspace/` — library implementation files
- `examples/stylus_demo.cpp` — the reusable sample (built as `coordspace_example`)
- `build.sh` / `run.sh` — convenience scripts for configuring, building, and running

## Notes
- Add new math helpers under `src/coordspace/` and expose them via headers in
  `include/coordspace/`.
- Additional demos can be dropped into `examples/` and wired up in
  `CMakeLists.txt` (there is an `COORDSPACE_BUILD_EXAMPLES` option if you want to
  disable them).
- Backporting to C++17 requires removing newer language/library features:
  `std::println`/`<print>`, the `<format>` formatters, `<version>`, concepts
  (`std::integral auto`), and designated initializers (e.g., `.x = ...`).
