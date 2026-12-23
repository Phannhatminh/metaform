#include "meta/metamodel/tuple.hpp"

#include <utility>

#include "meta/metamodel/entityvisitor.hpp"

namespace meta::metamodel {

Tuple::Tuple(CreationKey, EntityId id, std::vector<EntityId> elements)
    : Entity(id), elements_(std::move(elements)) {}

std::size_t Tuple::size() const { return elements_.size(); }

EntityId Tuple::at(std::size_t index) const { return elements_.at(index); }

const std::vector<EntityId>& Tuple::elements() const { return elements_; }

void Tuple::accept(EntityVisitor& visitor) const { visitor.visitTuple(*this); }

}  // namespace meta::metamodel
