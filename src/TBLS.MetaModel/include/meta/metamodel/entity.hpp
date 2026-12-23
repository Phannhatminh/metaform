#pragma once
#include "meta/metamodel/entityid.hpp"

namespace meta::metamodel {

class EntityVisitor;

// Every kind of entity derives from this. An entity never changes after it is made.
class Entity {
 public:
  virtual ~Entity() = default;

  EntityId id() const;
  virtual void accept(EntityVisitor& visitor) const = 0;

 protected:
  explicit Entity(EntityId id);

 private:
  const EntityId id_;
};

}  // namespace meta::metamodel
