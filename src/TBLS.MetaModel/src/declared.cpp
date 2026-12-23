#include "meta/metamodel/declared.hpp"

#include <utility>

#include "meta/metamodel/entityvisitor.hpp"

namespace meta::metamodel {

Declared::Declared(CreationKey, EntityId id, std::string label,
                   std::optional<core::SourceLocation> origin)
    : Entity(id), label_(std::move(label)), origin_(std::move(origin)) {}

const std::string& Declared::label() const { return label_; }

const std::optional<core::SourceLocation>& Declared::origin() const { return origin_; }

void Declared::accept(EntityVisitor& visitor) const { visitor.visitDeclared(*this); }

}  // namespace meta::metamodel
