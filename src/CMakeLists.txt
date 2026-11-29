add_library(datastruct STATIC 
    linked_list.cpp 
    ds_alloc.cpp
    doubly_linked_list.cpp
    stack.cpp
    queue.cpp
    heap.cpp
    priority_queue.cpp
    binary_tree.cpp
)

target_include_directories(datastruct PUBLIC ${PROJECT_SOURCE_DIR}/include)