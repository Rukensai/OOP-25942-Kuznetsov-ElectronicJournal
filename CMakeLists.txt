cmake_minimum_required(VERSION 3.14 FATAL_ERROR)
project(ElectronicJournal VERSION 0.4.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(journal_lib STATIC
    src/person.cpp
    src/student.cpp
    src/teacher.cpp
    src/subject.cpp
    src/grade.cpp
    src/db_manager.cpp
    src/sqlite_repository.cpp
    src/journal.cpp
    src/person_factory.cpp
    src/sqlite3.c
)

target_include_directories(journal_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
if(WIN32)
    target_compile_definitions(journal_lib PRIVATE _WIN32_WINNT=0x0601)
endif()
add_executable(journal_app main.cpp)
target_link_libraries(journal_app PRIVATE journal_lib)

option(BUILD_TESTS "Build unit tests" ON)
if(BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_subdirectory(tests)
endif()