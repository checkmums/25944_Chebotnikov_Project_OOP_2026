include(FetchContent)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG b514bdc898e2951020cbdca1304b75f5950d1f59
)
FetchContent_MakeAvailable(googletest)

add_executable(glukhar_tests
    MusicWorkTests.cpp
    CatalogTests.cpp
    DirectoryTests.cpp
    SearchAndSortTests.cpp
    PlaylistTests.cpp
    DataStorageTests.cpp
    DemoDataTests.cpp
)
target_link_libraries(glukhar_tests PRIVATE glukhar_core GTest::gtest_main)
if(MSVC)
    target_compile_options(glukhar_tests PRIVATE /utf-8)
endif()

include(GoogleTest)
gtest_discover_tests(glukhar_tests)
