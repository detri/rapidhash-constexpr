## rapidhash-constexpr

See [the original repository](https://github.com/Nicoshev/rapidhash) for information about the algorithm, performance, and design.

This fork adds:
- compile-time hashing
- a rapidhash namespace
- a small hashed-string type and user-defined literal
- CMake support for both vendored and installed use

It does not include the upstream test suite. The original license is preserved.

This adaptation was produced with significant AI assistance and manually
reviewed. It exists because I needed this exact thing and could not find it
already packaged the way I wanted.

Serious bug reports are welcome. I will hopefully respond within both of our lifetimes.

### Usage:

```c++
#include <rapidhash/rapidhash.hpp>

constexpr unsigned char data[] = {1, 2, 3, 4};

constexpr auto hash = rapidhash::rapidhash_micro(
    data,
    sizeof(data));
```
Hashed string literals:
```c++
#include <rapidhash/hashed_string.hpp>

using namespace rapidhash::literals;

constexpr auto identifier = "transform"_rhs;

static_assert(identifier.value() == rapidhash::rapidhash_micro("transform", 9));
```
Transparent string lookup:
```c++
#include <rapidhash/hashed_string.hpp>

#include <string>
#include <unordered_map>

template<class T>
using transparent_string_map = std::unordered_map<
    std::string,
    T,
    rapidhash::string_hash,
    std::equal_to<>>;

transparent_string_map<int> integers;

integers.emplace("hello", 0);
integers.emplace("world", 1);

// No temporary std::string allocation is required for lookup.
const auto iter = integers.find("hello");
```
### CMake
Vendored:
```c++
add_subdirectory(path/to/rapidhash)

target_link_libraries(
    your_target
    PRIVATE
        rapidhash::rapidhash
)
```
Installed:
```c++
find_package(rapidhash CONFIG REQUIRED)

target_link_libraries(
    your_target
    PRIVATE
        rapidhash::rapidhash
)
```
