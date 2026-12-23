#pragma once
#include "meta/metamodel/creationkey.hpp"

namespace meta::metamodel {

// Inheriting this class is how a layer above gets the right to make entities. The metamodel never
// names that layer; the layer takes the right itself.
class EntityFactory {
 protected:
  static CreationKey key() { return CreationKey(); }
};

}  // namespace meta::metamodel
