#pragma once
#include <optional>
#include <string>

#include "meta/core/ErrorCode.hpp"
#include "meta/core/SourceLocation.hpp"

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