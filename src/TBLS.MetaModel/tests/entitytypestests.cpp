#include <optional>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "meta/core/sourcelocation.hpp"
#include "meta/metamodel/creationkey.hpp"
#include "meta/metamodel/declared.hpp"
#include "meta/metamodel/entityfactory.hpp"
#include "meta/metamodel/entityid.hpp"
#include "meta/metamodel/entityvisitor.hpp"
#include "meta/metamodel/tuple.hpp"
#include "meta/testing/check.hpp"

using meta::core::SourceLocation;
using meta::metamodel::CreationKey;
using meta::metamodel::Declared;
using meta::metamodel::EntityFactory;
using meta::metamodel::EntityId;
using meta::metamodel::EntityVisitor;
using meta::metamodel::Tuple;

// Outside EntityFactory nobody can make the key, so nobody can make an entity.
static_assert(!std::is_default_constructible_v<CreationKey>);
static_assert(!std::is_constructible_v<Declared, EntityId, std::string,
                                       std::optional<SourceLocation>>);
static_assert(!std::is_constructible_v<Tuple, EntityId, std::vector<EntityId>>);

// An entity does not change after it is made.
static_assert(!std::is_copy_assignable_v<Declared>);
static_assert(!std::is_move_assignable_v<Declared>);
static_assert(!std::is_copy_assignable_v<Tuple>);
static_assert(!std::is_move_assignable_v<Tuple>);

// Getters hand out read-only views.
static_assert(std::is_same_v<decltype(std::declval<const Declared&>().label()), const std::string&>);
static_assert(std::is_same_v<decltype(std::declval<const Declared&>().origin()),
                             const std::optional<SourceLocation>&>);
static_assert(std::is_same_v<decltype(std::declval<const Tuple&>().elements()),
                             const std::vector<EntityId>&>);

// The only way to make entities in this file: inherit EntityFactory and ask it for the key.
struct TestFactory : EntityFactory {
  static Declared declared(EntityId id, std::string label, std::optional<SourceLocation> origin) {
    return Declared(key(), id, std::move(label), std::move(origin));
  }
  static Tuple tuple(EntityId id, std::vector<EntityId> elements) {
    return Tuple(key(), id, std::move(elements));
  }
};

struct CountingVisitor : EntityVisitor {
  int declared = 0;
  int tuples = 0;
  void visitDeclared(const Declared&) override { ++declared; }
  void visitTuple(const Tuple&) override { ++tuples; }
};

void Declared_Fields_AreReturnedUnchanged() {
  Declared entity = TestFactory::declared(EntityId::make(1, 1), "alice", SourceLocation{"proof.mfx", 3});
  META_CHECK(entity.id() == EntityId::make(1, 1));
  META_CHECK_EQ(entity.label(), "alice");
  META_CHECK(entity.origin().has_value());
  META_CHECK_EQ(entity.origin()->source, "proof.mfx");
  META_CHECK_EQ(entity.origin()->line, 3u);
}

void Declared_WithoutOrigin_HasNoOrigin() {
  Declared entity = TestFactory::declared(EntityId::make(1, 2), "bob", std::nullopt);
  META_CHECK(!entity.origin().has_value());
}

void Tuple_Fields_KeepOrder() {
  EntityId a = EntityId::make(1, 1), b = EntityId::make(1, 2), c = EntityId::make(1, 3);
  Tuple entity = TestFactory::tuple(EntityId::make(1, 4), {c, a, b});
  META_CHECK(entity.id() == EntityId::make(1, 4));
  META_CHECK_EQ(entity.size(), 3u);
  META_CHECK(entity.at(0) == c);
  META_CHECK(entity.at(1) == a);
  META_CHECK(entity.at(2) == b);
  META_CHECK(entity.elements() == (std::vector<EntityId>{c, a, b}));
}

void Accept_EachKind_CallsMatchingVisit() {
  Declared declared = TestFactory::declared(EntityId::make(1, 1), "a", std::nullopt);
  Tuple tuple = TestFactory::tuple(EntityId::make(1, 2), {EntityId::make(1, 1), EntityId::make(1, 1)});
  CountingVisitor visitor;
  declared.accept(visitor);
  META_CHECK_EQ(visitor.declared, 1);
  META_CHECK_EQ(visitor.tuples, 0);
  tuple.accept(visitor);
  META_CHECK_EQ(visitor.declared, 1);
  META_CHECK_EQ(visitor.tuples, 1);
}

int main() {
  META_RUN(Declared_Fields_AreReturnedUnchanged);
  META_RUN(Declared_WithoutOrigin_HasNoOrigin);
  META_RUN(Tuple_Fields_KeepOrder);
  META_RUN(Accept_EachKind_CallsMatchingVisit);
  return meta::testing::finish();
}
