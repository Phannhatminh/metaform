#include <string>
#include <type_traits>
#include <vector>

#include "meta/core/errorcode.hpp"
#include "meta/core/sourcelocation.hpp"
#include "meta/metamodel/declared.hpp"
#include "meta/metamodel/entity.hpp"
#include "meta/metamodel/entityid.hpp"
#include "meta/metamodel/tuple.hpp"
#include "meta/ontology/entitystore.hpp"
#include "meta/testing/check.hpp"

using meta::core::ErrorCode;
using meta::core::SourceLocation;
using meta::metamodel::Declared;
using meta::metamodel::Entity;
using meta::metamodel::EntityId;
using meta::metamodel::Tuple;
using meta::ontology::EntityStore;

static_assert(!std::is_copy_constructible_v<EntityStore>);
static_assert(!std::is_copy_assignable_v<EntityStore>);
static_assert(!std::is_move_constructible_v<EntityStore>);

void Declare_FirstEntity_CarriesSpaceAndSequenceOne() {
  EntityStore store(7);
  META_CHECK(store.declare("alice") == EntityId::make(7, 1));
}

void Declare_SameLabelTwice_MakesTwoEntities() {
  EntityStore store(1);
  EntityId first = store.declare("Lan");
  EntityId second = store.declare("Lan");
  META_CHECK(!(first == second));
  META_CHECK(store.contains(first));
  META_CHECK(store.contains(second));
}

void Get_Declared_ReturnsLabelAndOrigin() {
  EntityStore store(1);
  EntityId id = store.declare("alice", SourceLocation{"proof.mfx", 3});
  const auto* entity = dynamic_cast<const Declared*>(&store.get(id));
  META_CHECK(entity != nullptr);
  if (entity == nullptr) return;
  META_CHECK(entity->id() == id);
  META_CHECK_EQ(entity->label(), "alice");
  META_CHECK(entity->origin().has_value() && entity->origin()->line == 3u);
}

void Get_Tuple_ReturnsElementsInOrder() {
  EntityStore store(1);
  EntityId a = store.declare("a"), b = store.declare("b");
  EntityId id = store.tuple({b, a, b});
  const auto* entity = dynamic_cast<const Tuple*>(&store.get(id));
  META_CHECK(entity != nullptr);
  if (entity == nullptr) return;
  META_CHECK(entity->id() == id);
  META_CHECK(entity->elements() == (std::vector<EntityId>{b, a, b}));
}

void Get_ReferenceTakenEarly_StaysValidAsStoreGrows() {
  EntityStore store(1);
  EntityId id = store.declare("a");
  const Entity* before = &store.get(id);
  for (int i = 0; i < 1000; ++i) store.declare("x");
  META_CHECK(&store.get(id) == before);
}

void Tuple_SameElementsSameOrder_ReturnsExisting() {
  EntityStore store(1);
  EntityId a = store.declare("a"), b = store.declare("b");
  EntityId first = store.tuple({a, b});
  META_CHECK(store.tuple({a, b}) == first);
  // The repeated request used no sequence number.
  META_CHECK_EQ(store.declare("c").sequence(), first.sequence() + 1);
}

void Tuple_OtherOrder_IsAnotherEntity() {
  EntityStore store(1);
  EntityId a = store.declare("a"), b = store.declare("b");
  META_CHECK(!(store.tuple({a, b}) == store.tuple({b, a})));
}

void Tuple_NestedDifferently_AreDifferentEntities() {
  EntityStore store(1);
  EntityId a = store.declare("a"), b = store.declare("b"), c = store.declare("c");
  EntityId flat = store.tuple({a, b, c});
  EntityId left = store.tuple({store.tuple({a, b}), c});
  EntityId right = store.tuple({a, store.tuple({b, c})});
  META_CHECK(!(flat == left));
  META_CHECK(!(flat == right));
  META_CHECK(!(left == right));
}

void Tuple_FewerThanTwoElements_ThrowsTupleTooShort() {
  EntityStore store(1);
  EntityId a = store.declare("a");
  META_CHECK_THROWS_CODE(store.tuple({}), ErrorCode::TupleTooShort);
  META_CHECK_THROWS_CODE(store.tuple({a}), ErrorCode::TupleTooShort);
}

void Tuple_ElementOfAnotherSpace_ThrowsUnknownEntity() {
  EntityStore store(1), other(2);
  EntityId a = store.declare("a");
  EntityId foreign = other.declare("a");
  META_CHECK_THROWS_CODE(store.tuple({a, foreign}), ErrorCode::UnknownEntity);
}

void Tuple_EmptyOrUnissuedElement_ThrowsUnknownEntity() {
  EntityStore store(1);
  EntityId a = store.declare("a");
  META_CHECK_THROWS_CODE(store.tuple({a, EntityId()}), ErrorCode::UnknownEntity);
  META_CHECK_THROWS_CODE(store.tuple({a, EntityId::make(1, 2)}), ErrorCode::UnknownEntity);
}

void Tuple_Rejected_LeavesStoreUnchanged() {
  EntityStore store(1);
  EntityId a = store.declare("a");
  META_CHECK_THROWS_CODE(store.tuple({a}), ErrorCode::TupleTooShort);
  META_CHECK_THROWS_CODE(store.tuple({a, EntityId()}), ErrorCode::UnknownEntity);
  META_CHECK(!store.contains(EntityId::make(1, 2)));
  META_CHECK(store.declare("b") == EntityId::make(1, 2));
}

void TuplesWith_Component_ListsEachTupleOnce() {
  EntityStore store(1);
  EntityId a = store.declare("a"), b = store.declare("b"), c = store.declare("c");
  EntityId ab = store.tuple({a, b});
  EntityId aa = store.tuple({a, a});
  EntityId nested = store.tuple({ab, c});
  store.tuple({a, b});
  META_CHECK(store.tuplesWith(a) == (std::vector<EntityId>{ab, aa}));
  META_CHECK(store.tuplesWith(b) == (std::vector<EntityId>{ab}));
  META_CHECK(store.tuplesWith(ab) == (std::vector<EntityId>{nested}));
  META_CHECK(store.tuplesWith(nested).empty());
}

void Lookup_UnknownIds_AreRejected() {
  EntityStore store(1, 5);
  EntityId a = store.declare("a");
  META_CHECK(store.contains(a));
  for (EntityId id : {EntityId(), EntityId::make(2, 5), EntityId::make(1, 4), EntityId::make(1, 6)}) {
    META_CHECK(!store.contains(id));
    META_CHECK_THROWS_CODE(store.get(id), ErrorCode::UnknownEntity);
    META_CHECK_THROWS_CODE(store.show(id), ErrorCode::UnknownEntity);
    META_CHECK_THROWS_CODE(store.tuplesWith(id), ErrorCode::UnknownEntity);
  }
}

void Create_NoSequenceLeft_ThrowsIdsExhausted() {
  EntityStore store(1, EntityId::kMaxSequence - 1);
  EntityId a = store.declare("a");
  EntityId pair = store.tuple({a, a});
  META_CHECK_EQ(pair.sequence(), EntityId::kMaxSequence);
  META_CHECK_THROWS_CODE(store.declare("b"), ErrorCode::IdsExhausted);
  META_CHECK_THROWS_CODE(store.tuple({a, pair}), ErrorCode::IdsExhausted);
  // A tuple that already exists needs no new number.
  META_CHECK(store.tuple({a, a}) == pair);
}

void Show_DeclaredAndNestedTuple_PrintsStructure() {
  EntityStore store(1);
  EntityId mem = store.declare("Mem"), x = store.declare("x"), s = store.declare("S");
  EntityId no = store.declare("Not");
  META_CHECK_EQ(store.show(x), "x");
  META_CHECK_EQ(store.show(store.tuple({no, store.tuple({mem, x, s})})), "(Not, (Mem, x, S))");
}

void Show_VeryDeepTuple_DoesNotOverflow() {
  constexpr std::size_t kDepth = 200000;
  EntityStore store(1);
  EntityId a = store.declare("a");
  EntityId nested = a;
  for (std::size_t i = 0; i < kDepth; ++i) nested = store.tuple({nested, a});
  // Each level adds "(", ", a" and ")".
  META_CHECK_EQ(store.show(nested).size(), 1 + 5 * kDepth);
}

int main() {
  META_RUN(Declare_FirstEntity_CarriesSpaceAndSequenceOne);
  META_RUN(Declare_SameLabelTwice_MakesTwoEntities);
  META_RUN(Get_Declared_ReturnsLabelAndOrigin);
  META_RUN(Get_Tuple_ReturnsElementsInOrder);
  META_RUN(Get_ReferenceTakenEarly_StaysValidAsStoreGrows);
  META_RUN(Tuple_SameElementsSameOrder_ReturnsExisting);
  META_RUN(Tuple_OtherOrder_IsAnotherEntity);
  META_RUN(Tuple_NestedDifferently_AreDifferentEntities);
  META_RUN(Tuple_FewerThanTwoElements_ThrowsTupleTooShort);
  META_RUN(Tuple_ElementOfAnotherSpace_ThrowsUnknownEntity);
  META_RUN(Tuple_EmptyOrUnissuedElement_ThrowsUnknownEntity);
  META_RUN(Tuple_Rejected_LeavesStoreUnchanged);
  META_RUN(TuplesWith_Component_ListsEachTupleOnce);
  META_RUN(Lookup_UnknownIds_AreRejected);
  META_RUN(Create_NoSequenceLeft_ThrowsIdsExhausted);
  META_RUN(Show_DeclaredAndNestedTuple_PrintsStructure);
  META_RUN(Show_VeryDeepTuple_DoesNotOverflow);
  return meta::testing::finish();
}
