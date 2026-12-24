#include <type_traits>
#include <vector>

#include "meta/core/errorcode.hpp"
#include "meta/metamodel/entityid.hpp"
#include "meta/ontology/adjacencyfactstore.hpp"
#include "meta/ontology/entitystore.hpp"
#include "meta/ontology/factstore.hpp"
#include "meta/testing/check.hpp"

using meta::core::ErrorCode;
using meta::metamodel::EntityId;
using meta::ontology::AdjacencyFactStore;
using meta::ontology::EntityStore;
using meta::ontology::FactStore;

// Every test here is the contract of FactStore, not of one implementation. A new implementation adds
// one line to main.

static_assert(std::is_abstract_v<FactStore>);
static_assert(!std::is_copy_constructible_v<AdjacencyFactStore>);

using Ids = std::vector<EntityId>;

template <class Store>
void Contains_NothingAdded_IsFalse() {
  EntityStore entities(1);
  Store store(entities);
  FactStore& facts = store;
  EntityId alice = entities.declare("Alice"), human = entities.declare("Human");
  // Having the pair as an entity does not assert it.
  entities.tuple({alice, human});
  META_CHECK(!facts.contains({alice, human}));
  META_CHECK(facts.members(human).empty());
  META_CHECK(facts.sets(alice).empty());
}

template <class Store>
void Add_NewFact_IsFoundFromBothSides() {
  EntityStore entities(1);
  Store store(entities);
  FactStore& facts = store;
  EntityId alice = entities.declare("Alice"), human = entities.declare("Human");
  META_CHECK(facts.add({alice, human}));
  META_CHECK(facts.contains({alice, human}));
  META_CHECK(!facts.contains({human, alice}));
  META_CHECK(facts.members(human) == Ids{alice});
  META_CHECK(facts.sets(alice) == Ids{human});
}

template <class Store>
void Add_SameFactTwice_KeepsOne() {
  EntityStore entities(1);
  Store store(entities);
  FactStore& facts = store;
  EntityId alice = entities.declare("Alice"), human = entities.declare("Human");
  META_CHECK(facts.add({alice, human}));
  META_CHECK(!facts.add({alice, human}));
  META_CHECK(facts.members(human) == Ids{alice});
  META_CHECK(facts.remove({alice, human}));
  META_CHECK(!facts.contains({alice, human}));
}

template <class Store>
void Add_UnknownSide_ThrowsAndChangesNothing() {
  EntityStore entities(1), other(2);
  Store store(entities);
  FactStore& facts = store;
  EntityId alice = entities.declare("Alice");
  for (EntityId bad : {EntityId(), other.declare("Human"), EntityId::make(1, 99)}) {
    META_CHECK_THROWS_CODE(facts.add({alice, bad}), ErrorCode::UnknownEntity);
    META_CHECK_THROWS_CODE(facts.add({bad, alice}), ErrorCode::UnknownEntity);
    META_CHECK(facts.members(bad).empty());
    META_CHECK(facts.sets(bad).empty());
  }
  META_CHECK(facts.sets(alice).empty());
  META_CHECK(facts.members(alice).empty());
}

template <class Store>
void Remove_OneFact_LeavesTheOthers() {
  EntityStore entities(1);
  Store store(entities);
  FactStore& facts = store;
  EntityId alice = entities.declare("Alice"), bob = entities.declare("Bob");
  EntityId human = entities.declare("Human"), staff = entities.declare("Staff");
  facts.add({alice, human});
  facts.add({alice, staff});
  facts.add({bob, human});
  META_CHECK(facts.remove({alice, human}));
  META_CHECK(!facts.remove({alice, human}));
  META_CHECK(facts.members(human) == Ids{bob});
  META_CHECK(facts.sets(alice) == Ids{staff});
  // The entities stay.
  META_CHECK(entities.contains(alice) && entities.contains(human));
  META_CHECK(facts.add({alice, human}));
}

template <class Store>
void Lists_AnyInsertionOrder_AreOrderedById() {
  EntityStore entities(1);
  Store store(entities);
  FactStore& facts = store;
  EntityId set = entities.declare("S");
  Ids elements;
  for (int i = 0; i < 100; ++i) elements.push_back(entities.declare("x"));
  for (std::size_t i = elements.size(); i-- > 0;) {
    facts.add({elements[i], set});
    facts.add({set, elements[i]});
  }
  META_CHECK(facts.members(set) == elements);
  META_CHECK(facts.sets(set) == elements);
}

template <class Store>
void Add_MembershipAsRelation_IsAnOrdinaryFact() {
  EntityStore entities(1);
  Store store(entities);
  FactStore& facts = store;
  EntityId rel = entities.declare("REL"), in = entities.declare("thuộc_về");
  EntityId pair = entities.tuple({in, rel});
  facts.add({in, rel});
  // One does not bring the other with it.
  META_CHECK(!facts.contains({pair, in}));
  facts.add({pair, in});
  META_CHECK(facts.members(in) == Ids{pair});
  facts.remove({in, rel});
  META_CHECK(facts.contains({pair, in}));
}

template <class Store>
void runContract() {
  META_RUN(Contains_NothingAdded_IsFalse<Store>);
  META_RUN(Add_NewFact_IsFoundFromBothSides<Store>);
  META_RUN(Add_SameFactTwice_KeepsOne<Store>);
  META_RUN(Add_UnknownSide_ThrowsAndChangesNothing<Store>);
  META_RUN(Remove_OneFact_LeavesTheOthers<Store>);
  META_RUN(Lists_AnyInsertionOrder_AreOrderedById<Store>);
  META_RUN(Add_MembershipAsRelation_IsAnOrdinaryFact<Store>);
}

int main() {
  runContract<AdjacencyFactStore>();
  return meta::testing::finish();
}
