#include "meta/ontology/ontology.hpp"

#include "meta/ontology/adjacencyfactstore.hpp"

namespace meta::ontology {

Ontology::Ontology(std::uint32_t space)
    : Ontology(space, [](const EntityStore& entities) {
        return std::make_unique<AdjacencyFactStore>(entities);
      }) {}

Ontology::Ontology(std::uint32_t space, const FactStoreFactory& makeFacts)
    : entities_(space), facts_(makeFacts(entities_)), graph_(entities_, *facts_) {
  // This order fixes the ids; changing it breaks every space already saved.
  system_.set = entities_.declare("SET");
  system_.rel = entities_.declare("REL");
  system_.memberOf = entities_.declare("thuộc_về");
  system_.applicable = entities_.declare("Applicable");

  facts_->add({system_.set, system_.set});
  facts_->add({system_.rel, system_.set});
  facts_->add({system_.memberOf, system_.rel});
  // A relation is a set, so it is in both.
  facts_->add({system_.memberOf, system_.set});
  facts_->add({system_.applicable, system_.set});
}

const SystemEntities& Ontology::system() const { return system_; }

EntityStore& Ontology::entities() { return entities_; }
const EntityStore& Ontology::entities() const { return entities_; }

FactStore& Ontology::facts() { return *facts_; }
const FactStore& Ontology::facts() const { return *facts_; }

const Graph& Ontology::graph() const { return graph_; }

}  // namespace meta::ontology
