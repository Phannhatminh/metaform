#include "meta/ontology/graph.hpp"

#include <algorithm>
#include <utility>

#include "meta/metamodel/entityvisitor.hpp"
#include "meta/metamodel/tuple.hpp"

namespace meta::ontology {

using metamodel::Declared;
using metamodel::EntityId;
using metamodel::Tuple;

namespace {

struct ComponentReader : metamodel::EntityVisitor {
  std::vector<Edge> edges;
  void visitDeclared(const Declared&) override {}
  void visitTuple(const Tuple& tuple) override {
    for (std::size_t i = 0; i < tuple.size(); ++i) {
      edges.push_back({EdgeKind::Component, tuple.id(), tuple.at(i), i});
    }
  }
};

}  // namespace

Graph::Graph(const EntityStore& entities, const FactStore& facts)
    : entities_(entities), facts_(facts) {}

std::vector<Edge> Graph::edgesFrom(EntityId node) const {
  ComponentReader reader;
  entities_.get(node).accept(reader);
  std::vector<Edge> edges = std::move(reader.edges);
  for (EntityId set : facts_.sets(node)) edges.push_back({EdgeKind::MemberOf, node, set});
  return edges;
}

std::vector<Edge> Graph::edgesTo(EntityId node) const {
  ComponentReader reader;
  for (EntityId tuple : entities_.tuplesWith(node)) entities_.get(tuple).accept(reader);
  std::vector<Edge> edges = std::move(reader.edges);
  std::erase_if(edges, [node](const Edge& edge) { return edge.to != node; });
  std::stable_sort(edges.begin(), edges.end(),
                   [](const Edge& a, const Edge& b) { return a.position < b.position; });
  for (EntityId element : facts_.members(node)) edges.push_back({EdgeKind::MemberOf, element, node});
  return edges;
}

}  // namespace meta::ontology
