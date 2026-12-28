# Crusha
Crusha is an experimental, general-purpose, statically-typed, multi-paradigm, high-level programming language. It aims to simplify semantics and syntax while enhancing performance by eliminating the need for garbage collection algorithms.

## Detailed Documentation
Detailed documentation can be found [here](./docs/en/0.%20Basic%20Concepts.md).

## Building the Project Locally
To build the project yourself, you will need the following pre-installed utilities:
- CMake (version 4.5 or higher)
- Make or Ninja
- GCC (version 16 or higher) or Clang (version 23 or higher)
- Flex and Bison (optional on Windows)
- vcpkg (optional)
- GoogleTest (optional)

For Windows, it is recommended to install Visual Studio (version 2022 17.14 or higher) instead of Make/Ninja and GCC/Clang.

Building:
```bash
cmake --presets-file=CMakePresets.json --preset=<selected-preset> .
cd ./out/build/<selected-preset>
cmake --build .
```
