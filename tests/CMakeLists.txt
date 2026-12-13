add_executable(journal_tests 
    test_grade.cpp
    test_student.cpp
    test_journal.cpp
)

target_link_libraries(journal_tests PRIVATE journal_lib GTest::gtest_main)
target_include_directories(journal_tests PRIVATE ${CMAKE_SOURCE_DIR}/include)

include(GoogleTest)
gtest_discover_tests(journal_tests)