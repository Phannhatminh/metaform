#pragma once
#include <cstdint>
#include <memory>

#include "meta/metamodel/entityid.hpp"
#include "meta/ontology/entitystore.hpp"
#include "meta/ontology/factstore.hpp"
#include "meta/ontology/graph.hpp"

namespace meta::ontology {

// The entities every space starts with. They are ordinary entities: the stores treat them like any
// other, and only their ids are known in advance.
struct SystemEntities {
  metamodel::EntityId set;         // SET, the set of all sets
  metamodel::EntityId rel;         // REL, the set of all relations
  metamodel::EntityId memberOf;    // thuộc_về, membership as a relation in the world
  metamodel::EntityId applicable;  // Applicable, the statements that may be applied
};

// The knowledge of one space. Opening it makes the system entities, always with sequence numbers 1
// to 4 in the order above, and asserts what they are. It does not check reasoning and does not lock.
class Ontology {
 public:
  // `space` as in EntityStore. Facts are kept in an AdjacencyFactStore.
  explicit Ontology(std::uint32_t space);
  // Facts are kept in the store that `makeFacts` returns, which must not be null.
  Ontology(std::uint32_t space, const FactStoreFactory& makeFacts);

  // The facts and the graph refer to the entities beside them, so an ontology stays where it is.
  Ontology(const Ontology&) = delete;
  Ontology& operator=(const Ontology&) = delete;

  const SystemEntities& system() const;

  EntityStore& entities();
  const EntityStore& entities() const;
  FactStore& facts();
  const FactStore& facts() const;
  const Graph& graph() const;

 private:
  // The order matters: each one refers to those before it.
  EntityStore entities_;
  const std::unique_ptr<FactStore> facts_;
  Graph graph_;
  SystemEntities system_;
};

}  // namespace meta::ontology
