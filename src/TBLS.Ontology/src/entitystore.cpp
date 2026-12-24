#include "meta/ontology/entitystore.hpp"

#include <cstddef>
#include <utility>

#include "meta/core/diagnostic.hpp"
#include "meta/core/errorcode.hpp"
#include "meta/core/metaerror.hpp"
#include "meta/metamodel/declared.hpp"
#include "meta/metamodel/entityvisitor.hpp"
#include "meta/metamodel/tuple.hpp"

namespace meta::ontology {

using metamodel::Declared;
using metamodel::Entity;
using metamodel::EntityId;
using metamodel::Tuple;

namespace {

core::MetaError error(core::ErrorCode code, const char* message) {
  return core::MetaError(core::Diagnostic{code, message, "ontology", std::nullopt});
}

}  // namespace

EntityStore::EntityStore(std::uint32_t space, std::uint64_t firstSequence)
    : space_(space), firstSequence_(firstSequence) {}

bool EntityStore::contains(EntityId id) const noexcept {
  return id.valid() && id.space() == space_ && id.sequence() >= firstSequence_ &&
         id.sequence() - firstSequence_ < entities_.size();
}

void EntityStore::requireKnown(EntityId id) const {
  if (contains(id)) return;
  const char* message = "no entity of this space has this id";
  if (!id.valid()) {
    message = "the id is empty";
  } else if (id.space() != space_) {
    message = "the id belongs to another space";
  }
  throw error(core::ErrorCode::UnknownEntity, message);
}

EntityId EntityStore::nextId() const {
  std::uint64_t sequence = firstSequence_ + entities_.size();
  if (sequence > EntityId::kMaxSequence) {
    throw error(core::ErrorCode::IdsExhausted, "this space has no sequence number left to issue");
  }
  return EntityId::make(space_, sequence);
}

EntityId EntityStore::declare(std::string label, std::optional<core::SourceLocation> origin) {
  EntityId id = nextId();
  entities_.push_back(std::make_unique<const Declared>(key(), id, std::move(label), std::move(origin)));
  return id;
}

EntityId EntityStore::tuple(std::vector<EntityId> elements) {
  if (elements.size() < 2) {
    throw error(core::ErrorCode::TupleTooShort, "a tuple needs at least 2 components");
  }
  for (EntityId element : elements) requireKnown(element);
  if (EntityId existing = tuples_.find(elements); existing.valid()) return existing;

  EntityId id = nextId();
  entities_.push_back(std::make_unique<const Tuple>(key(), id, elements));
  try {
    for (EntityId element : elements) {
      std::vector<EntityId>& tuples = tuplesWith_[element];
      // A component that repeats is listed once.
      if (tuples.empty() || tuples.back() != id) tuples.push_back(id);
    }
    tuples_.insert(elements, id);
  } catch (...) {
    // Take back all of it: a tuple missing from the index could be made a second time.
    for (EntityId element : elements) {
      auto it = tuplesWith_.find(element);
      if (it != tuplesWith_.end() && !it->second.empty() && it->second.back() == id) {
        it->second.pop_back();
      }
    }
    entities_.pop_back();
    throw;
  }
  return id;
}

const Entity& EntityStore::get(EntityId id) const {
  requireKnown(id);
  return *entities_[id.sequence() - firstSequence_];
}

std::vector<EntityId> EntityStore::tuplesWith(EntityId element) const {
  requireKnown(element);
  auto it = tuplesWith_.find(element);
  return it == tuplesWith_.end() ? std::vector<EntityId>() : it->second;
}

std::string EntityStore::show(EntityId id) const {
  // Uses its own stack instead of recursion, so a deeply nested tuple cannot overflow the call stack.
  // Each entry is an entity still to print, or a piece of punctuation when text is set.
  struct Entry {
    EntityId entity;
    const char* text = nullptr;
  };
  struct Printer : metamodel::EntityVisitor {
    std::string out;
    std::vector<Entry> pending;
    void visitDeclared(const Declared& entity) override { out += entity.label(); }
    void visitTuple(const Tuple& entity) override {
      out += "(";
      // Pushed in reverse, so they pop in order.
      pending.push_back({EntityId(), ")"});
      for (std::size_t i = entity.size(); i-- > 0;) {
        pending.push_back({entity.at(i), nullptr});
        if (i > 0) pending.push_back({EntityId(), ", "});
      }
    }
  };

  Printer printer;
  printer.pending.push_back({id, nullptr});
  while (!printer.pending.empty()) {
    Entry entry = printer.pending.back();
    printer.pending.pop_back();
    if (entry.text != nullptr) {
      printer.out += entry.text;
    } else {
      get(entry.entity).accept(printer);
    }
  }
  return std::move(printer.out);
}

}  // namespace meta::ontology
