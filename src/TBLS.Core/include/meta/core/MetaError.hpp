#pragma once
#include <exception>
#include <string>

#include "meta/core/Diagnostic.hpp"

namespace meta::core {

// The exception every layer throws. It carries one Diagnostic; what() reads "<code>: <message>".
class MetaError : public std::exception {
 public:
  explicit MetaError(Diagnostic diagnostic);

  const Diagnostic& diagnostic() const noexcept;
  const char* what() const noexcept override;

 private:
  Diagnostic diagnostic_;
  std::string what_;
};

}  // namespace meta::core
