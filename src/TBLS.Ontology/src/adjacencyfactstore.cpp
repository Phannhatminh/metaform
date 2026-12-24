#include "meta/ontology/adjacencyfactstore.hpp"

#include <algorithm>

namespace meta::ontology {

using metamodel::EntityId;

namespace {

using Index = std::unordered_map<EntityId, std::unordered_set<EntityId>>;

bool erase(Index& index, EntityId from, EntityId to) {
  auto it = index.find(from);
  if (it == index.end() || it->second.erase(to) == 0) return false;
  if (it->second.empty()) index.erase(it);
  return true;
}

std::vector<EntityId> list(const Index& index, EntityId from) {
  auto it = index.find(from);
  if (it == index.end()) return {};
  std::vector<EntityId> ids(it->second.begin(), it->second.end());
  std::sort(ids.begin(), ids.end(), [](EntityId a, EntityId b) { return a.raw() < b.raw(); });
  return ids;
}

}  // namespace

AdjacencyFactStore::AdjacencyFactStore(const EntityStore& entities) : entities_(entities) {}

bool AdjacencyFactStore::add(Fact fact) {
  // get throws ENT002 for an id this space does not have.
  entities_.get(fact.element);
  entities_.get(fact.set);
  if (!members_[fact.set].insert(fact.element).second) return false;
  try {
    sets_[fact.element].insert(fact.set);
  } catch (...) {
    erase(members_, fact.set, fact.element);
    throw;
  }
  return true;
}

bool AdjacencyFactStore::remove(Fact fact) {
  if (!erase(members_, fact.set, fact.element)) return false;
  erase(sets_, fact.element, fact.set);
  return true;
}

bool AdjacencyFactStore::contains(Fact fact) const {
  auto it = members_.find(fact.set);
  return it != members_.end() && it->second.contains(fact.element);
}

std::vector<EntityId> AdjacencyFactStore::members(EntityId set) const {
  return list(members_, set);
}

std::vector<EntityId> AdjacencyFactStore::sets(EntityId element) const {
  return list(sets_, element);
}

}  // namespace meta::ontology
