include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

FetchContent_MakeAvailable(googletest)

add_executable(tests_datastruct
    test_linked_list.cpp
    test_doubly_linked_list.cpp
    test_stack.cpp
    test_queue.cpp
    test_heap.cpp
    test_priority_queue.cpp
    test_binary_tree.cpp
)

target_link_libraries(tests_datastruct PRIVATE datastruct GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(tests_datastruct)