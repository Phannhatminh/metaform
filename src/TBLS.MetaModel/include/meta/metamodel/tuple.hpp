#pragma once
#include <cstddef>
#include <vector>

#include "meta/metamodel/creationkey.hpp"
#include "meta/metamodel/entity.hpp"

namespace meta::metamodel {

// An entity made of an ordered sequence of at least 2 other entities, kept exactly as given. Its
// identity is that sequence; the store, not this class, makes sure one sequence gives one tuple.
class Tuple final : public Entity {
 public:
  // Called only with at least 2 elements; the store checks that before calling.
  Tuple(CreationKey key, EntityId id, std::vector<EntityId> elements);

  std::size_t size() const;
  EntityId at(std::size_t index) const;
  const std::vector<EntityId>& elements() const;

  void accept(EntityVisitor& visitor) const override;

 private:
  const std::vector<EntityId> elements_;
};

}  // namespace meta::metamodel
