#pragma once
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "meta/metamodel/entityid.hpp"
#include "meta/ontology/entitystore.hpp"
#include "meta/ontology/factstore.hpp"

namespace meta::ontology {

// Keeps the facts as adjacency sets: for each set its elements, and for each element its sets. Adding,
// removing and looking up one fact take constant time on average.
class AdjacencyFactStore final : public FactStore {
 public:
  // `entities` must outlive this store.
  explicit AdjacencyFactStore(const EntityStore& entities);

  bool add(Fact fact) override;
  bool remove(Fact fact) override;
  bool contains(Fact fact) const override;
  std::vector<metamodel::EntityId> members(metamodel::EntityId set) const override;
  std::vector<metamodel::EntityId> sets(metamodel::EntityId element) const override;

 private:
  using Index = std::unordered_map<metamodel::EntityId, std::unordered_set<metamodel::EntityId>>;

  const EntityStore& entities_;
  // The same facts, looked up from either side.
  Index members_;
  Index sets_;
};

}  // namespace meta::ontology
