#pragma once
#include <cstdint>
#include <string>

namespace meta::core {

// Where something was written: the name of its source file and the line in that file.
struct SourceLocation {
  std::string source;
  std::uint32_t line = 0;
};

}  // namespace meta::core
