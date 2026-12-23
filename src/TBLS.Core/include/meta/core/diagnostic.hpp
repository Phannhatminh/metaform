#pragma once
#include <optional>
#include <string>

#include "meta/core/errorcode.hpp"
#include "meta/core/sourcelocation.hpp"

namespace meta::core {

// One error: what kind it is, a sentence saying what went wrong, which layer raised it, and where in
// the source it happened when that is known.
struct Diagnostic {
  ErrorCode code;
  std::string message;
  std::string layer;
  std::optional<SourceLocation> where;
};

}  // namespace meta::core