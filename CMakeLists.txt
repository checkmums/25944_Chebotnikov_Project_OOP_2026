cmake_minimum_required(VERSION 3.20)
project(Glukhar VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(glukhar_core
    src/Playlist.cpp
    src/TextUtils.cpp
    src/SortStrategy.cpp
    src/Performer.cpp
    src/Album.cpp
    src/MusicWork.cpp
    src/Song.cpp
    src/InstrumentalWork.cpp
    src/Catalog.cpp
)
target_include_directories(glukhar_core PUBLIC include)

if(MSVC)
    target_compile_options(glukhar_core PRIVATE /W4 /utf-8)
else()
    target_compile_options(glukhar_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(glukhar src/main.cpp)
target_link_libraries(glukhar PRIVATE glukhar_core)
if(MSVC)
    target_compile_options(glukhar PRIVATE /utf-8)
endif()

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
