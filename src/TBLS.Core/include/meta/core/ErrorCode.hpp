#pragma once
#include<string_view>

namespace meta::core {

// The catalogue of error kinds. Every kind has one string code, given by codeString; the prefix of
// the code names the layer that raises it.
enum class ErrorCode {
  TupleTooShort,     // ENT001: a tuple needs at least 2 components
  ForeignHandle,     // ENT002: the handle was not issued by this store, or is empty
  RemovedEntity,     // ENT003: the entity of the handle has been removed
  StaleMark,         // ENT004: the mark no longer holds
  HandlesExhausted,  // ENT005: no store tag or sequence number is left to issue
};

std::string_view codeString(ErrorCode code);

} // namespace meta::core