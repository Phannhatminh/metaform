#include "meta/metamodel/entityid.hpp"
#include "meta/ontology/tupleindex.hpp"
#include "meta/testing/check.hpp"

using meta::metamodel::EntityId;
using meta::ontology::TupleIndex;

const EntityId x = EntityId::make(1, 1);
const EntityId y = EntityId::make(1, 2);
const EntityId pair = EntityId::make(1, 3);

void Find_Missing_ReturnsEmptyId() {
  TupleIndex index;
  META_CHECK(!index.find({x, y}).valid());
}

void Find_AfterInsert_ReturnsInsertedId() {
  TupleIndex index;
  index.insert({x, y}, pair);
  META_CHECK(index.find({x, y}) == pair);
}

void Find_OtherOrderOrLength_IsAnotherKey() {
  TupleIndex index;
  index.insert({x, y}, pair);
  META_CHECK(!index.find({y, x}).valid());
  META_CHECK(!index.find({x, y, y}).valid());
}

int main() {
  META_RUN(Find_Missing_ReturnsEmptyId);
  META_RUN(Find_AfterInsert_ReturnsInsertedId);
  META_RUN(Find_OtherOrderOrLength_IsAnotherKey);
  return meta::testing::finish();
}
