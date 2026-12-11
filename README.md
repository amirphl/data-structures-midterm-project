# Data structures midterm project

A C++11 command-line implementation of the generalized linked lists and order-priority heaps described in [DS-Project1.pdf](DS-Project1.pdf). The [project report](Description%20of%20midterm%20project.pdf) explains the original design.

## Prerequisites

- CMake 3.16 or newer
- A C++11 compiler: GCC, Clang/Apple Clang, or MSVC
- Git

No third-party libraries are required. These steps are tested with Apple Clang on macOS and GCC on Ubuntu in CI.

## Clone, build, and run

```sh
git clone https://github.com/amirphl/data-structures-midterm-project.git
cd data-structures-midterm-project
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/project1
```

On Windows with a multi-configuration generator, run `.\build\Release\project1.exe` instead.

## Usage

Enter one command per line. Names cannot contain spaces; priority `1` is processed before larger priorities, and orders with equal priority are processed in arrival order.

```text
add service repair
add subservice engine to repair with index 0
add agency central
add offer repair from central
list agencies
list services
order engine from central for alice priority 1 index 0
list orders central
exit
```

`list orders central` prints and removes that agency's queued orders. Other commands are `list services from repair`, `delete repair from central`, `all` (list all defined services), and `exit`.

## Tests

Configure and build as above, then run:

```sh
ctest --test-dir build --output-on-failure
```

The test suite checks the service/agency API, priority and arrival ordering, and an end-to-end command-line session.

For the optional static-analysis check, install `cppcheck` and run:

```sh
cppcheck --enable=warning,performance,portability --std=c++11 --error-exitcode=1 \
  --suppress=missingIncludeSystem -I . main.cpp Service.cpp Agency.cpp Order.cpp
```

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). Bug reports and pull requests can use the templates under `.github`.

## License

No license has been selected yet. Contact the repository owner before reusing or distributing this code.
