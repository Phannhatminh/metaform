#include <string>

#include "meta/core/Diagnostic.hpp"
#include "meta/core/ErrorCode.hpp"
#include "meta/core/SourceLocation.hpp"
#include "meta/core/MetaError.hpp"
#include "meta/testing/Check.hpp"

using meta::core::codeString;
using meta::core::Diagnostic;
using meta::core::ErrorCode;
using meta::core::SourceLocation;
using meta::core::MetaError;

void CodeString_EachCode_ReturnsCatalogString() {
  META_CHECK_EQ(codeString(ErrorCode::TupleTooShort), "ENT001");
  META_CHECK_EQ(codeString(ErrorCode::ForeignHandle), "ENT002");
  META_CHECK_EQ(codeString(ErrorCode::RemovedEntity), "ENT003");
  META_CHECK_EQ(codeString(ErrorCode::StaleMark), "ENT004");
  META_CHECK_EQ(codeString(ErrorCode::HandlesExhausted), "ENT005");
}

void Diagnostic_StoredInError_IsReturnedUnchanged() {
  Diagnostic given{ErrorCode::RemovedEntity, "entity is gone", "entities",
                   SourceLocation{"proof.v", 12}};
  MetaError error(given);
  const Diagnostic& back = error.diagnostic();
  META_CHECK(back.code == ErrorCode::RemovedEntity);
  META_CHECK_EQ(back.message, "entity is gone");
  META_CHECK_EQ(back.layer, "entities");
  META_CHECK(back.where.has_value());
  META_CHECK_EQ(back.where->source, "proof.v");
  META_CHECK_EQ(back.where->line, 12u);
}

void What_AnyError_StartsWithCodeThenMessage() {
  MetaError error(Diagnostic{ErrorCode::TupleTooShort, "a tuple needs at least 2 components", "entities",
                          std::nullopt});
  META_CHECK_EQ(std::string(error.what()), "ENT001: a tuple needs at least 2 components");
}

int main() {
  META_RUN(CodeString_EachCode_ReturnsCatalogString);
  META_RUN(Diagnostic_StoredInError_IsReturnedUnchanged);
  META_RUN(What_AnyError_StartsWithCodeThenMessage);
  return meta::testing::finish();
}
