# Unit tests. Add a new test file to the list below and it gets built + discovered.
add_executable(test_main
  unit/main.cpp
  unit/test_opcodes.cpp
  example/test_example.cpp
)

target_link_libraries(test_main
  GTest::gtest_main
  chip8
)

include(GoogleTest)

# gtest_discover_tests runs `test_main --gtest_list_tests` and registers every
# test it finds with CTest, so `ctest` can run/filter them individually.
#
# NO_PRETTY_VALUES:
#   For value-parameterized tests (TEST_P), --gtest_list_tests prints each test as
#     TestCpuState/0x1234  # GetParam() = 70-byte object <00-02 34-12 ...>
#   By default CMake tries to swap a numeric index (/0) for that printed value,
#   and when the suffix is a custom name (/0x1234) it leaves the whole
#   "# GetParam() = ..." comment glued onto the CTest name.
#   NO_PRETTY_VALUES strips the comment, so CTest names stay as
#     CpuStateSnapshot/VariousCpuState.TestCpuState/0x1234
#   (see GoogleTestAddTests.cmake, the `_NO_PRETTY_VALUES` branch).
#
# Readable names come from the 4th argument of INSTANTIATE_TEST_SUITE_P
# (the name generator); this option only stops CMake appending the raw value.
gtest_discover_tests(test_main
  NO_PRETTY_VALUES
)
