#include "meta/core/MetaError.hpp"

#include <utility>

namespace meta::core {

MetaError::MetaError(Diagnostic diagnostic) : diagnostic_(std::move(diagnostic)) {
  what_ = std::string(codeString(diagnostic_.code)) + ": " + diagnostic_.message;
}

const Diagnostic& MetaError::diagnostic() const noexcept { return diagnostic_; }

const char* MetaError::what() const noexcept { return what_.c_str(); }

}  // namespace meta::core
