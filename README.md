# cpp-simple-uuid-lib

A lightweight C++ library for generating and working with UUID v4 identifiers.

This file was created by ChatGPT because my English isn't very good, but no AI was used in the library itself.

## Features

- **UUID v4 generation** - generates randomly based UUIDs.
- **Simple API** — easy-to-use classes and methods.
- **Custom separators** — choose the separator used when converting UUIDs to strings.
- **Stream support** — print UUIDs directly using `std::cout`.
- **No external dependencies** — uses only the C++ standard library.

## Requirements

- C++17 or later.
- A compiler with support for the C++ standard library.

## Installation

Simply download or clone the repository and include `include/uuidlib.hpp` with `src/uuidlib.cpp` and `third_party` folder in your project.

```bash
git clone https://github.com/qweasd371/cpp-simple-uuid-lib.git
```

## Usage

### Basic example

```cpp
#include <iostream>
#include <uuidlib.hpp>

int main() {
    uuid_lib::uuid_generator generator;

    uuid_lib::uuid_data id = generator.generate_v4();

    std::cout << id << std::endl;

    return 0;
}

```
Build with CMake:

in file CMakeLists.txt:

```CMake
cmake_minimum_required(VERSION 3.10)
project(test)

set(CMAKE_CXX_STANDARD 17)

include_directories(
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/src
        ${PROJECT_SOURCE_DIR}/third_party/csprng/
)

file(GLOB SRCS
        "${PROJECT_SOURCE_DIR}/include/*"
        "${PROJECT_SOURCE_DIR}/src/*"
        "${PROJECT_SOURCE_DIR}/third_party/csprng/*"
        "${PROJECT_SOURCE_DIR}/main.cpp"
)

add_executable(${PROJECT_NAME}
    ${SRCS}
)
```

Or just use `main.cpp` with `CMakeLists.txt` in repository


And then:
```bash 
cmake . -b build
cd build
make (or ninja) 
```

The executable file will be in the "build" directory.


Example output:

```text
263b81c4-c355-4dea-a512-91ec1fc43906
```

Each call to `generate_v4()` produces a new UUID v4 identifier.

### Converting UUID to string

Use `get_string()` to retrieve the UUID as a `std::string` or use `static_cast<std::string>`.

```cpp
uuid_lib::uuid_generator generator;

uuid_lib::uuid_data id = generator.generate_v4();

std::string uuid = id.get_string();

std::cout << uuid << std::endl;
```

### Custom separator

You can specify a custom separator when converting a UUID to a string.

```cpp
auto id = generator.generate_v4();

std::cout << id.get_string(':') << std::endl;
```

Example output:

```text
ecc97994:b6fe:4059:bd78:5099a96492c2
```

### Accessing raw UUID data

The `get_raw_data()` method returns the underlying UUID representation as `std::array<char, 32>`.

```cpp
auto id = generator.generate_v4();

std::array<char, 32> raw = id.get_raw_data();
```

### Resetting UUID data

You can reset a `uuid_data` object to its default zero-initialized state.

```cpp
auto id = generator.generate_v4();

id.reset();
```

## API Reference

### `uuid_lib::uuid_generator`

Responsible for generating UUID identifiers.

| Method | Description |
|---|---|
| `generate_v4()` | Generates a UUID version 4 and returns a `uuid_data` object. |

### `uuid_lib::uuid_data`

Represents a UUID identifier.

| Method | Description |
|---|---|
| `get_string(sep)` | Returns the UUID as a formatted string. Uses `-` by default. |
| `get_raw_data()` | Returns the underlying 32-character array. |
| `reset()` | Resets the UUID data. |
| `operator std::string()` | Explicitly converts the UUID to a string. |
| `operator<<` | Allows printing UUIDs to output streams. |

The class also supports copy and move assignment.

## License

This project is licensed under the [MIT License](LICENSE).

Third-party components are distributed under their respective licenses.

See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for details.

## Contributing

Contributions, suggestions, and bug reports are welcome!

Feel free to open an issue or submit a pull request.

---

**cpp-simple-uuid-lib** — Simple UUID generation for C++.