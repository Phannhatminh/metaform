#include "meta/core/ErrorCode.hpp"

namespace meta::core {

std::string_view codeString(ErrorCode code) {
  switch (code) {
    case ErrorCode::TupleTooShort: return "ENT001";
    case ErrorCode::ForeignHandle: return "ENT002";
    case ErrorCode::RemovedEntity: return "ENT003";
    case ErrorCode::StaleMark: return "ENT004";
    case ErrorCode::HandlesExhausted: return "ENT005";
  }
  return "ENT???";
}

}  // namespace meta::core
