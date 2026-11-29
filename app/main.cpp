#include <iostream>
#include "linked_list.h"


int main()
{
    std::cout << "======= Linked list: tasks =======\n";
    
    Linked_list* tasks = ll_create();
    if(tasks == NULL) return 1;

    ll_push_back(tasks, 12);
    ll_push_back(tasks, 13);
    ll_push_back(tasks, 14);
    
    std::cout << "Tasks: \n";
    ll_print(tasks);
    
    std::cout << "Is task 12 present ? " << (ll_find(tasks, 12) ? "Yes\n" : "No\n");

    ll_remove(tasks, 12);
    std::cout << "After removing 12: \n";
    ll_print(tasks);

    ll_destroy(tasks);

    return 0;
}