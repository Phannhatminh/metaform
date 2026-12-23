#pragma once
#include <optional>
#include <string>

#include "meta/core/sourcelocation.hpp"
#include "meta/metamodel/creationkey.hpp"
#include "meta/metamodel/entity.hpp"

namespace meta::metamodel {

// An entity made by one declaration. It has no components. The label is only for printing and the
// origin is where it was declared, when known; neither takes part in identity.
class Declared final : public Entity {
 public:
  Declared(CreationKey key, EntityId id, std::string label,
           std::optional<core::SourceLocation> origin);

  const std::string& label() const;
  const std::optional<core::SourceLocation>& origin() const;

  void accept(EntityVisitor& visitor) const override;

 private:
  const std::string label_;
  const std::optional<core::SourceLocation> origin_;
};

}  // namespace meta::metamodel
