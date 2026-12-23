#include "meta/metamodel/entity.hpp"

namespace meta::metamodel {

Entity::Entity(EntityId id) : id_(id) {}

EntityId Entity::id() const { return id_; }

}  // namespace meta::metamodel
