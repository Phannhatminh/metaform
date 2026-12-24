#pragma once
#include <unordered_map>
#include <unordered_set>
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

// What is asserted in one space. A fact that is not here is unknown, not false. The store derives
// nothing, keeps no reasons and treats every set alike. It does not lock; its owner does.
class FactStore {
 public:
  // `entities` must outlive this store.
  explicit FactStore(const EntityStore& entities);

  FactStore(const FactStore&) = delete;
  FactStore& operator=(const FactStore&) = delete;

  // Returns false when the fact was already here. Throws ENT002, and changes nothing, when either
  // side is not an entity of this space.
  bool add(Fact fact);
  // Returns false when the fact was not here.
  bool remove(Fact fact);
  bool contains(Fact fact) const;

  // Both are ordered by id, and empty when there is no such fact.
  std::vector<metamodel::EntityId> members(metamodel::EntityId set) const;
  std::vector<metamodel::EntityId> sets(metamodel::EntityId element) const;

 private:
  using Index = std::unordered_map<metamodel::EntityId, std::unordered_set<metamodel::EntityId>>;

  const EntityStore& entities_;
  // The same facts, looked up from either side.
  Index members_;
  Index sets_;
};

}  // namespace meta::ontology
