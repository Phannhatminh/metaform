#pragma once
#include <cstddef>
#include <unordered_map>
#include <vector>

#include "meta/metamodel/entityid.hpp"

namespace meta::ontology {

// Finds the tuple whose components are exactly a given sequence of ids, in order.
class TupleIndex {
 public:
  // The id of the tuple with these components, or an empty id when there is none.
  metamodel::EntityId find(const std::vector<metamodel::EntityId>& elements) const;
  void insert(const std::vector<metamodel::EntityId>& elements, metamodel::EntityId tuple);

 private:
  // Combines the hash of every component, in order, so that (x, y) and (y, x) hash differently.
  struct SequenceHash {
    std::size_t operator()(const std::vector<metamodel::EntityId>& elements) const noexcept;
  };

  std::unordered_map<std::vector<metamodel::EntityId>, metamodel::EntityId, SequenceHash> tuples_;
};

}  // namespace meta::ontology
