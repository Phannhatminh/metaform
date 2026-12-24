#include <memory>
#include <type_traits>
#include <vector>

#include "meta/core/errorcode.hpp"
#include "meta/metamodel/entityid.hpp"
#include "meta/ontology/adjacencyfactstore.hpp"
#include "meta/ontology/ontology.hpp"
#include "meta/testing/check.hpp"

using meta::core::ErrorCode;
using meta::metamodel::EntityId;
using meta::ontology::AdjacencyFactStore;
using meta::ontology::Edge;
using meta::ontology::EdgeKind;
using meta::ontology::EntityStore;
using meta::ontology::FactStore;
using meta::ontology::Ontology;
using meta::ontology::SystemEntities;

static_assert(!std::is_copy_constructible_v<Ontology>);
static_assert(!std::is_move_constructible_v<Ontology>);

using Ids = std::vector<EntityId>;

void Open_AnySpace_NumbersSystemEntitiesOneToFour() {
  for (std::uint32_t space : {1u, 9u}) {
    Ontology ontology(space);
    const SystemEntities& system = ontology.system();
    META_CHECK(system.set == EntityId::make(space, 1));
    META_CHECK(system.rel == EntityId::make(space, 2));
    META_CHECK(system.memberOf == EntityId::make(space, 3));
    META_CHECK(system.applicable == EntityId::make(space, 4));
    META_CHECK_EQ(ontology.entities().show(system.set), "SET");
    META_CHECK_EQ(ontology.entities().show(system.rel), "REL");
    META_CHECK_EQ(ontology.entities().show(system.memberOf), "thuộc_về");
    META_CHECK_EQ(ontology.entities().show(system.applicable), "Applicable");
    META_CHECK(ontology.entities().declare("Alice") == EntityId::make(space, 5));
  }
}

void Open_NewSpace_AssertsOnlyWhatTheyAre() {
  Ontology ontology(1);
  const auto& [set, rel, memberOf, applicable] = ontology.system();
  META_CHECK(ontology.facts().members(set) == (Ids{set, rel, memberOf, applicable}));
  META_CHECK(ontology.facts().members(rel) == Ids{memberOf});
  META_CHECK(ontology.facts().members(memberOf).empty());
  META_CHECK(ontology.facts().members(applicable).empty());
}

void Facts_AliceIsAHuman_IsReadFromTheGraph() {
  Ontology ontology(1);
  EntityId alice = ontology.entities().declare("Alice");
  EntityId human = ontology.entities().declare("Human");
  ontology.facts().add({human, ontology.system().set});
  ontology.facts().add({alice, human});
  META_CHECK(ontology.graph().edgesFrom(alice) ==
             (std::vector<Edge>{{EdgeKind::MemberOf, alice, human}}));
  META_CHECK(ontology.graph().edgesFrom(human) ==
             (std::vector<Edge>{{EdgeKind::MemberOf, human, ontology.system().set}}));
}

void Open_WithFactory_UsesTheStoreItMakes() {
  const FactStore* made = nullptr;
  Ontology ontology(1, [&made](const EntityStore& entities) {
    auto store = std::make_unique<AdjacencyFactStore>(entities);
    made = store.get();
    return store;
  });
  META_CHECK(&ontology.facts() == made);
  META_CHECK_EQ(ontology.facts().members(ontology.system().set).size(), 4u);
}

void Spaces_TwoOpen_DoNotShareEntities() {
  Ontology first(1), second(2);
  META_CHECK(!first.entities().contains(second.system().set));
  EntityId alice = first.entities().declare("Alice");
  META_CHECK_THROWS_CODE(first.facts().add({alice, second.system().set}), ErrorCode::UnknownEntity);
}

int main() {
  META_RUN(Open_AnySpace_NumbersSystemEntitiesOneToFour);
  META_RUN(Open_NewSpace_AssertsOnlyWhatTheyAre);
  META_RUN(Facts_AliceIsAHuman_IsReadFromTheGraph);
  META_RUN(Open_WithFactory_UsesTheStoreItMakes);
  META_RUN(Spaces_TwoOpen_DoNotShareEntities);
  return meta::testing::finish();
}
