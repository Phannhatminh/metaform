#pragma once

namespace meta::metamodel {

class EntityFactory;

// The key of the passkey: every entity constructor asks for one. Its constructor is private and only
// EntityFactory may call it, so only EntityFactory and the classes that inherit it can make entities.
class CreationKey {
  CreationKey() = default;
  friend class EntityFactory;
};

}  // namespace meta::metamodel
