#pragma once
#include <exception>
#include <iostream>

#include "meta/core/MetaError.hpp"

// Checks shared by the tests of every layer. A test is a function named
// Method_Scenario_ExpectedResult; main runs each one with META_RUN and returns meta::testing::finish().
// Every failed check prints the file, the line, the test and the check, and is counted.

namespace meta::testing {

inline int& failures() {
  static int count = 0;
  return count;
}

inline void fail(const char* file, int line, const char* test, const char* what) {
  ++failures();
  std::cerr << file << ":" << line << ": FAIL in " << test << ": " << what << "\n";
}

// Returns 1 when at least one check failed, so ctest marks the test program as failed.
inline int finish() {
  if (failures() == 0) std::cout << "all checks passed\n";
  return failures() == 0 ? 0 : 1;
}

}  // namespace meta::testing

#define META_CHECK(cond)                                                     \
  do {                                                                    \
    if (!(cond)) ::meta::testing::fail(__FILE__, __LINE__, __func__, #cond); \
  } while (0)

#define META_CHECK_EQ(a, b)                                                          \
  do {                                                                            \
    if (!((a) == (b))) ::meta::testing::fail(__FILE__, __LINE__, __func__, #a " == " #b); \
  } while (0)

// Passes only when expr throws a meta::core::MetaError whose code is `expected`. Not throwing, throwing
// something else, or throwing a MetaError with another code all count as a failure. The parameter must
// not be named `code`: the macro body reads the member `diagnostic().code`, and a parameter of that
// name would replace it.
#define META_CHECK_THROWS_CODE(expr, expected)                                                        \
  do {                                                                                         \
    try {                                                                                      \
      (void)(expr);                                                                            \
      ::meta::testing::fail(__FILE__, __LINE__, __func__, #expr " did not throw");                \
    } catch (const ::meta::core::MetaError& error) {                                                 \
      if (error.diagnostic().code != (expected))                                                   \
        ::meta::testing::fail(__FILE__, __LINE__, __func__, #expr " threw another error code");   \
    } catch (...) {                                                                            \
      ::meta::testing::fail(__FILE__, __LINE__, __func__, #expr " threw something other than MetaError"); \
    }                                                                                          \
  } while (0)

// Runs one test function. An exception that escapes the test counts as a failure of that test, so
// the remaining tests still run.
#define META_RUN(test)                                                                    \
  do {                                                                                 \
    try {                                                                              \
      test();                                                                          \
    } catch (const std::exception& error) {                                            \
      ::meta::testing::fail(__FILE__, __LINE__, #test, error.what());                     \
    } catch (...) {                                                                    \
      ::meta::testing::fail(__FILE__, __LINE__, #test, "unknown exception");              \
    }                                                                                  \
  } while (0)
