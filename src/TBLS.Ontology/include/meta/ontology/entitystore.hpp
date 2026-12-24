#pragma once
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "meta/core/sourcelocation.hpp"
#include "meta/metamodel/entity.hpp"
#include "meta/metamodel/entityfactory.hpp"
#include "meta/metamodel/entityid.hpp"
#include "meta/ontology/tupleindex.hpp"

namespace meta::ontology {

// The entities of one space, and the only place they are made. It only grows: an entity is never
// changed or removed. Being here does not make a statement applicable. Every rejected request throws
// a core::MetaError and leaves the store unchanged. The store does not lock; its owner does.
class EntityStore : private metamodel::EntityFactory {
 public:
  // `space` is the number every id of this store carries; the caller keeps it <= EntityId::kMaxSpace
  // and opens one store per space. Entities are numbered from `firstSequence`, which is at least 1;
  // tests raise it to start near the limit.
  explicit EntityStore(std::uint32_t space, std::uint64_t firstSequence = 1);

  // A copy would issue the same ids for different entities.
  EntityStore(const EntityStore&) = delete;
  EntityStore& operator=(const EntityStore&) = delete;

  // Makes a new entity on every call, even when the label was used before.
  metamodel::EntityId declare(std::string label,
                              std::optional<core::SourceLocation> origin = std::nullopt);
  // The tuple with these components in this order: the existing one, or a new one when there is none.
  metamodel::EntityId tuple(std::vector<metamodel::EntityId> elements);

  // True when this store issued the id. Never throws.
  bool contains(metamodel::EntityId id) const noexcept;
  // The reference stays valid for as long as the store lives.
  const metamodel::Entity& get(metamodel::EntityId id) const;
  // Every tuple that has this entity as a component, each once, ordered by id.
  std::vector<metamodel::EntityId> tuplesWith(metamodel::EntityId element) const;
  // The label of a Declared; a tuple as "(first, second, ...)".
  std::string show(metamodel::EntityId id) const;

 private:
  // Throws ENT002 when this store did not issue the id.
  void requireKnown(metamodel::EntityId id) const;
  // The id the next entity gets. Throws ENT003 when no sequence number is left.
  metamodel::EntityId nextId() const;

  const std::uint32_t space_;
  const std::uint64_t firstSequence_;
  // entities_[s - firstSequence_] holds the entity with sequence number s.
  std::vector<std::unique_ptr<const metamodel::Entity>> entities_;
  TupleIndex tuples_;
  // For each component, the tuples that have it.
  std::unordered_map<metamodel::EntityId, std::vector<metamodel::EntityId>> tuplesWith_;
};

}  // namespace meta::ontology
