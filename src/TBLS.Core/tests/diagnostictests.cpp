#include <string>

#include "meta/core/diagnostic.hpp"
#include "meta/core/errorcode.hpp"
#include "meta/core/sourcelocation.hpp"
#include "meta/core/metaerror.hpp"
#include "meta/testing/check.hpp"

using meta::core::codeString;
using meta::core::Diagnostic;
using meta::core::ErrorCode;
using meta::core::SourceLocation;
using meta::core::MetaError;

void CodeString_EachCode_ReturnsCatalogString() {
  META_CHECK_EQ(codeString(ErrorCode::TupleTooShort), "ENT001");
  META_CHECK_EQ(codeString(ErrorCode::UnknownEntity), "ENT002");
  META_CHECK_EQ(codeString(ErrorCode::IdsExhausted), "ENT003");
}

void Diagnostic_StoredInError_IsReturnedUnchanged() {
  Diagnostic given{ErrorCode::UnknownEntity, "no such entity", "ontology",
                   SourceLocation{"proof.mfx", 12}};
  MetaError error(given);
  const Diagnostic& back = error.diagnostic();
  META_CHECK(back.code == ErrorCode::UnknownEntity);
  META_CHECK_EQ(back.message, "no such entity");
  META_CHECK_EQ(back.layer, "ontology");
  META_CHECK(back.where.has_value());
  META_CHECK_EQ(back.where->source, "proof.mfx");
  META_CHECK_EQ(back.where->line, 12u);
}

void What_AnyError_StartsWithCodeThenMessage() {
  MetaError error(Diagnostic{ErrorCode::TupleTooShort, "a tuple needs at least 2 components", "ontology",
                          std::nullopt});
  META_CHECK_EQ(std::string(error.what()), "ENT001: a tuple needs at least 2 components");
}

int main() {
  META_RUN(CodeString_EachCode_ReturnsCatalogString);
  META_RUN(Diagnostic_StoredInError_IsReturnedUnchanged);
  META_RUN(What_AnyError_StartsWithCodeThenMessage);
  return meta::testing::finish();
}
