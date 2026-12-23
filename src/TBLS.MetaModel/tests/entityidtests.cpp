#include <cstdint>
#include <functional>

#include "meta/metamodel/entityid.hpp"
#include "meta/testing/check.hpp"

using meta::metamodel::EntityId;

constexpr std::uint32_t kMaxSpace = (1u << 24) - 1;
constexpr std::uint64_t kMaxSequence = (std::uint64_t{1} << 40) - 1;

void Default_Constructed_IsNotValid() {
  EntityId none;
  META_CHECK(!none.valid());
}

void Make_SpaceAndSequence_AreReturnedUnchanged() {
  EntityId id = EntityId::make(7, 42);
  META_CHECK(id.valid());
  META_CHECK_EQ(id.space(), 7u);
  META_CHECK_EQ(id.sequence(), 42u);
}

void Make_LargestValues_AreReturnedUnchanged() {
  EntityId id = EntityId::make(kMaxSpace, kMaxSequence);
  META_CHECK(id.valid());
  META_CHECK_EQ(id.space(), kMaxSpace);
  META_CHECK_EQ(id.sequence(), kMaxSequence);
}

void Equality_SameSpaceAndSequence_AreEqual() {
  META_CHECK(EntityId::make(3, 9) == EntityId::make(3, 9));
  META_CHECK(!(EntityId::make(3, 9) == EntityId::make(3, 10)));
  META_CHECK(!(EntityId::make(3, 9) == EntityId::make(4, 9)));
  META_CHECK(!(EntityId::make(3, 9) == EntityId()));
}

void Hash_EqualIds_HaveEqualHash() {
  std::hash<EntityId> hash;
  META_CHECK_EQ(hash(EntityId::make(5, 100)), hash(EntityId::make(5, 100)));
}

int main() {
  META_RUN(Default_Constructed_IsNotValid);
  META_RUN(Make_SpaceAndSequence_AreReturnedUnchanged);
  META_RUN(Make_LargestValues_AreReturnedUnchanged);
  META_RUN(Equality_SameSpaceAndSequence_AreEqual);
  META_RUN(Hash_EqualIds_HaveEqualHash);
  return meta::testing::finish();
}
