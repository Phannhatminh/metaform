#pragma once
#include <string_view>

namespace meta::core {

// The catalogue of error kinds. Every kind has one string code, given by codeString; the prefix of
// the code names the part that raises it. ENT is the entity store of an ontology.
enum class ErrorCode {
  TupleTooShort,  // ENT001: a tuple needs at least 2 components
  UnknownEntity,  // ENT002: the id is empty, or no entity of this space has it
  IdsExhausted,   // ENT003: this space has no sequence number left to issue
};

std::string_view codeString(ErrorCode code);

}  // namespace meta::core
