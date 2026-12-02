// toml++ is compiled once, here. Every other translation unit sees only its
// declarations (TOML_HEADER_ONLY=0, set on the target), which keeps their
// compile time and memory low.
#define TOML_IMPLEMENTATION
#include <toml++/toml.hpp>
