#pragma once
#include <cstddef>
#include <vector>

#include "meta/metamodel/entityid.hpp"
#include "meta/ontology/entitystore.hpp"
#include "meta/ontology/factstore.hpp"

namespace meta::ontology {

enum class EdgeKind {
  MemberOf,   // from ∈ to, a fact
  Component,  // from is a tuple and has `to` at `position`
};

struct Edge {
  EdgeKind kind;
  metamodel::EntityId from;
  metamodel::EntityId to;
  // Counted from 0, as in Tuple::at. Always 0 for MemberOf.
  std::size_t position = 0;

  friend bool operator==(const Edge&, const Edge&) = default;
};

// Reads the two stores of one space as a single graph: every entity is a node, relations and tuples
// included. It holds no data of its own, so it always shows what the stores hold now.
class Graph {
 public:
  // Both stores must be of the same space and outlive this graph.
  Graph(const EntityStore& entities, const FactStore& facts);

  // Component edges come first, then MemberOf edges. Within a kind they are ordered by position and
  // by the id at the other end. Both throw ENT002 when the id is not an entity of this space.
  std::vector<Edge> edgesFrom(metamodel::EntityId node) const;
  std::vector<Edge> edgesTo(metamodel::EntityId node) const;

 private:
  const EntityStore& entities_;
  const FactStore& facts_;
};

}  // namespace meta::ontology
