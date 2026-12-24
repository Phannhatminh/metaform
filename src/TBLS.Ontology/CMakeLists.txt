add_library(meta_ontology STATIC
  src/adjacencyfactstore.cpp
  src/entitystore.cpp
  src/graph.cpp
  src/ontology.cpp
  src/tupleindex.cpp
)
target_include_directories(meta_ontology PUBLIC include)
target_link_libraries(meta_ontology PUBLIC meta_metamodel)

meta_add_test(NAME TupleIndexTests SOURCE tests/tupleindextests.cpp LINK meta_ontology meta_testing)
meta_add_test(NAME EntityStoreTests SOURCE tests/entitystoretests.cpp LINK meta_ontology meta_testing)
meta_add_test(NAME FactStoreTests SOURCE tests/factstoretests.cpp LINK meta_ontology meta_testing)
meta_add_test(NAME GraphTests SOURCE tests/graphtests.cpp LINK meta_ontology meta_testing)
meta_add_test(NAME OntologyTests SOURCE tests/ontologytests.cpp LINK meta_ontology meta_testing)
