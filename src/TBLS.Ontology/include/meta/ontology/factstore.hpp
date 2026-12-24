#pragma once
#include <functional>
#include <memory>
#include <vector>

#include "meta/metamodel/entityid.hpp"
#include "meta/ontology/entitystore.hpp"

namespace meta::ontology {

// "element ∈ set". A fact is not an entity and has no id of its own.
struct Fact {
  metamodel::EntityId element;
  metamodel::EntityId set;

  friend bool operator==(const Fact&, const Fact&) = default;
};

// What is asserted in one space. This says what a fact store does; how the facts are kept is up to
// each implementation, and nothing outside may depend on it. A fact that is not here is unknown, not
// false. A store derives nothing, keeps no reasons and treats every set alike. It does not lock; its
// owner does. Every implementation must pass the tests in factstoretests.cpp.
class FactStore {
 public:
  virtual ~FactStore() = default;

  FactStore(const FactStore&) = delete;
  FactStore& operator=(const FactStore&) = delete;

  // Returns false when the fact was already here. Throws ENT002, and changes nothing, when either
  // side is not an entity of this space.
  virtual bool add(Fact fact) = 0;
  // Returns false when the fact was not here.
  virtual bool remove(Fact fact) = 0;
  virtual bool contains(Fact fact) const = 0;

  // Both are ordered by id, and empty when there is no such fact.
  virtual std::vector<metamodel::EntityId> members(metamodel::EntityId set) const = 0;
  virtual std::vector<metamodel::EntityId> sets(metamodel::EntityId element) const = 0;

 protected:
  FactStore() = default;
};

// Makes an empty fact store over the entities of one space, which outlive it.
using FactStoreFactory = std::function<std::unique_ptr<FactStore>(const EntityStore& entities)>;

}  // namespace meta::ontology
