#include "meta/ontology/tupleindex.hpp"

#include <cstdint>
#include <functional>

namespace meta::ontology {

using metamodel::EntityId;

std::size_t TupleIndex::SequenceHash::operator()(const std::vector<EntityId>& elements) const noexcept {
  std::uint64_t seed = elements.size();
  for (EntityId element : elements) {
    std::uint64_t h = std::hash<EntityId>{}(element);
    seed ^= h + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
  }
  return static_cast<std::size_t>(seed);
}

EntityId TupleIndex::find(const std::vector<EntityId>& elements) const {
  auto it = tuples_.find(elements);
  return it == tuples_.end() ? EntityId() : it->second;
}

void TupleIndex::insert(const std::vector<EntityId>& elements, EntityId tuple) {
  tuples_.emplace(elements, tuple);
}

}  // namespace meta::ontology
