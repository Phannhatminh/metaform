#pragma once

namespace meta::metamodel {

class Declared;
class Tuple;

// How the layers above handle each kind of entity. Entity::accept calls the method that matches the
// entity's kind. Adding a kind adds a method here, so every visitor that misses it fails to compile.
class EntityVisitor {
 public:
  virtual ~EntityVisitor() = default;
  virtual void visitDeclared(const Declared& entity) = 0;
  virtual void visitTuple(const Tuple& entity) = 0;
};

}  // namespace meta::metamodel
