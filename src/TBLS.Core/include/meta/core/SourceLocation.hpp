#pragma once
#include <cstdint>
#include <string>

namespace meta::core {

// Where something was written: the name of its source (a file, the prelude, an instance of a
// theory) and the line in that source.
struct SourceLocation {
  std::string source;
  std::uint32_t line = 0;
};

}  // namespace meta::core
