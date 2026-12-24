[![Zyxeon logo](https://github.com/user-attachments/assets/07d29fac-3bd4-4d96-9eb2-09a61b13fbcf)](#zyxeon)

# Zyxeon

[Tiếng Việt](VI_README.md)

Zyxeon is a programming language that aims to be safe, readable, easy to learn,
and fast.

The project is in very early development. The compiler currently supports
integer and identifier assignments, output statements, semantic checks, and an
LLVM IR backend.

## Build and run

The compiler requires CMake, a C++ compiler, LLVM development files with
`llvm-config`, and Clang to turn generated LLVM IR into a native executable.

```sh
cmake -S . -B build
cmake --build build
./build/zyxc
clang output.ll -o zyxeon_program
./zyxeon_program
```

Running `zyxc` writes the generated LLVM IR to `output.ll`. The sample program
prints `1000` when the generated executable runs.

The currently supported source statements look like this:

```text
let count = 1000
let copy = count
out copy
```

## Our Goal

Build Zyxeon into a usable programming language through these milestones:

- [x] Lexer
- [x] Parser
- [x] Semantic analysis
- [x] LLVM backend
- [ ] Beta release
- [ ] Early 0.1 release

## Contributing

Contributions, suggestions, and technical discussions
are welcome as the project evolves.

## License

See the [LICENSE](LICENSE) file for license details.
