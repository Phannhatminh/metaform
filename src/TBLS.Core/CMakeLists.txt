add_library(meta_core STATIC
  src/errorcode.cpp
  src/metaerror.cpp
)
target_include_directories(meta_core PUBLIC include)

# Header-only helpers that the tests of every layer share. It does not link meta_core itself: every test
# already links a layer that brings meta_core, and linking it twice makes the linker warn.
add_library(meta_testing INTERFACE)
target_include_directories(meta_testing INTERFACE testing/include)

meta_add_test(NAME DiagnosticTests SOURCE tests/diagnostictests.cpp LINK meta_core meta_testing)
