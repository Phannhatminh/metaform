add_library(meta_metamodel STATIC
  src/entity.cpp
  src/declared.cpp
  src/tuple.cpp
)
target_include_directories(meta_metamodel PUBLIC include)
target_link_libraries(meta_metamodel PUBLIC meta_core)

meta_add_test(NAME EntityIdTests SOURCE tests/entityidtests.cpp LINK meta_metamodel meta_testing)
meta_add_test(NAME EntityTypesTests SOURCE tests/entitytypestests.cpp LINK meta_metamodel meta_testing)
