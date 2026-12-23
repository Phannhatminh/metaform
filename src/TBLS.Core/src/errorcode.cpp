#include "meta/core/errorcode.hpp"

namespace meta::core {

std::string_view codeString(ErrorCode code) {
  switch (code) {
    case ErrorCode::TupleTooShort: return "ENT001";
    case ErrorCode::UnknownEntity: return "ENT002";
    case ErrorCode::IdsExhausted: return "ENT003";
  }
  return "ENT???";
}

}  // namespace meta::core
