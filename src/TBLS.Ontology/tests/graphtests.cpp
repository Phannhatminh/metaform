#include <vector>

#include "meta/core/errorcode.hpp"
#include "meta/metamodel/entityid.hpp"
#include "meta/ontology/adjacencyfactstore.hpp"
#include "meta/ontology/entitystore.hpp"
#include "meta/ontology/graph.hpp"
#include "meta/testing/check.hpp"

using meta::core::ErrorCode;
using meta::metamodel::EntityId;
using meta::ontology::AdjacencyFactStore;
using meta::ontology::Edge;
using meta::ontology::EdgeKind;
using meta::ontology::EntityStore;
using meta::ontology::Graph;

using Edges = std::vector<Edge>;

void Edges_TupleInRelation_AreSeenFromEveryNode() {
  EntityStore entities(1);
  AdjacencyFactStore facts(entities);
  Graph graph(entities, facts);
  EntityId lan = entities.declare("Lan"), dm5 = entities.declare("DM-5");
  EntityId approved = entities.declare("Duyệt");
  EntityId pair = entities.tuple({lan, dm5});
  facts.add({pair, approved});

  Edge first{EdgeKind::Component, pair, lan, 0};
  Edge second{EdgeKind::Component, pair, dm5, 1};
  Edge member{EdgeKind::MemberOf, pair, approved};
  META_CHECK(graph.edgesFrom(pair) == (Edges{first, second, member}));
  META_CHECK(graph.edgesTo(lan) == Edges{first});
  META_CHECK(graph.edgesTo(dm5) == Edges{second});
  META_CHECK(graph.edgesTo(approved) == Edges{member});
  META_CHECK(graph.edgesFrom(lan).empty());
  META_CHECK(graph.edgesTo(pair).empty());
}

void EdgesTo_RepeatedComponent_HasOneEdgePerPosition() {
  EntityStore entities(1);
  AdjacencyFactStore facts(entities);
  Graph graph(entities, facts);
  EntityId a = entities.declare("a"), b = entities.declare("b");
  EntityId ba = entities.tuple({b, a});
  EntityId aa = entities.tuple({a, a});
  META_CHECK(graph.edgesTo(a) == (Edges{{EdgeKind::Component, aa, a, 0},
                                        {EdgeKind::Component, ba, a, 1},
                                        {EdgeKind::Component, aa, a, 1}}));
}

void Edges_FactRemoved_OnlyMemberOfDisappears() {
  EntityStore entities(1);
  AdjacencyFactStore facts(entities);
  Graph graph(entities, facts);
  EntityId a = entities.declare("a"), b = entities.declare("b"), r = entities.declare("R");
  EntityId pair = entities.tuple({a, b});
  facts.add({pair, r});
  facts.remove({pair, r});
  META_CHECK(graph.edgesTo(r).empty());
  META_CHECK_EQ(graph.edgesFrom(pair).size(), 2u);
}

void Walk_WhatDidLanApprove_FindsOnlyApproved() {
  EntityStore entities(1);
  AdjacencyFactStore facts(entities);
  Graph graph(entities, facts);
  EntityId lan = entities.declare("Lan"), hoang = entities.declare("Hoàng");
  EntityId dm5 = entities.declare("DM-5"), dm8 = entities.declare("DM-8");
  EntityId approved = entities.declare("Duyệt"), read = entities.declare("Đọc");
  facts.add({entities.tuple({lan, dm5}), approved});
  facts.add({entities.tuple({lan, dm8}), read});
  facts.add({entities.tuple({hoang, dm8}), approved});
  entities.tuple({lan, hoang});  // mentioned, never asserted

  std::vector<EntityId> found;
  for (const Edge& edge : graph.edgesTo(lan)) {
    if (edge.kind != EdgeKind::Component || edge.position != 0) continue;
    Edges out = graph.edgesFrom(edge.from);
    if (out.back() == Edge{EdgeKind::MemberOf, edge.from, approved}) found.push_back(out[1].to);
  }
  META_CHECK(found == std::vector<EntityId>{dm5});
}

void Edges_UnknownNode_ThrowsUnknownEntity() {
  EntityStore entities(1);
  AdjacencyFactStore facts(entities);
  Graph graph(entities, facts);
  META_CHECK_THROWS_CODE(graph.edgesFrom(EntityId()), ErrorCode::UnknownEntity);
  META_CHECK_THROWS_CODE(graph.edgesTo(EntityId::make(1, 1)), ErrorCode::UnknownEntity);
}

int main() {
  META_RUN(Edges_TupleInRelation_AreSeenFromEveryNode);
  META_RUN(EdgesTo_RepeatedComponent_HasOneEdgePerPosition);
  META_RUN(Edges_FactRemoved_OnlyMemberOfDisappears);
  META_RUN(Walk_WhatDidLanApprove_FindsOnlyApproved);
  META_RUN(Edges_UnknownNode_ThrowsUnknownEntity);
  return meta::testing::finish();
}
