add_executable(unit_tests)
target_compile_definitions(unit_tests PRIVATE TESTING=1)
target_compile_features(unit_tests PUBLIC cxx_std_20)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

# Getting GTest
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.17.0  # Use a specific version tag for stability
)
FetchContent_MakeAvailable(googletest)

# Setting up gtest 
enable_testing()

# Getting library undertest
find_package(charger_lib REQUIRED)

# Get all tests and add to application
file(GLOB TestSource CONFIGURE_DEPENDS *test.cpp)
target_sources( unit_tests
    PRIVATE
        ${TestSource}
)

# setting the librarys to the project
target_link_libraries( unit_tests 
    PRIVATE 
        charger_lib::charger_lib
        GTest::gtest_main
)

# Use gtest_discover_tests to automatically add tests to CTest
include(GoogleTest)
gtest_discover_tests(unit_tests)