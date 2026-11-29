#include <iostream>
#include "linked_list.h"
#include "doubly_linked_list.h"
#include "stack.h"
#include "queue.h"
#include "heap.h"
#include "priority_queue.h"
#include "binary_tree.h"


int main()
{
    // linked list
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

    // doubly linked list
    std::cout << "\n======= Doubly linked list: browser history =======\n";

    DList* history = dll_create();
    if (history == NULL) return 1;

    dll_push_back(history, 1);   // page 1
    dll_push_back(history, 2);   // page 2
    dll_push_back(history, 3);   // page 3

    std::cout << "History (oldest -> newest): ";
    dll_print(history);
    std::cout << "History (newest -> oldest): ";
    dll_print_reverse(history);

    dll_pop_back(history);       // bouton "retour" : on quitte la page 3
    std::cout << "After going back: ";
    dll_print(history);

    dll_destroy(history);

    // stack
    std::cout << "\n======= Stack: undo history =======\n";

    Stack* undo = stack_create();
    if (undo == NULL) return 1;

    stack_push(undo, 1);   // action 1
    stack_push(undo, 2);   // action 2
    stack_push(undo, 3);   // action 3
    std::cout << "Actions done: 3, stack size = " << stack_size(undo) << "\n";

    int action = 0;
    while (stack_pop(undo, &action))
        std::cout << "Undo action " << action << "\n";   // 3, puis 2, puis 1

    stack_destroy(undo);


    // queue
    std::cout << "\n======= Queue: print jobs =======\n";

    Queue* jobs = queue_create();
    if (jobs == NULL) return 1;

    queue_enqueue(jobs, 101);   // document 101 envoyé en premier
    queue_enqueue(jobs, 102);
    queue_enqueue(jobs, 103);
    std::cout << "Jobs waiting: " << queue_size(jobs) << "\n";

    int job = 0;
    while (queue_dequeue(jobs, &job))
        std::cout << "Printing job " << job << "\n";   // 101, puis 102, puis 103

    queue_destroy(jobs);

    //heap
    std::cout << "\n======= Heap: best scores =======\n";

    Heap* scores = heap_create();
    if (scores == NULL) return 1;

    int values[] = {40, 10, 90, 25, 70};
    for (int v : values) heap_push(scores, v);

    std::cout << "Internal array: ";
    heap_print(scores);                       // ordre du tableau, le maximum en premier

    std::cout << "Scores from best to worst: ";
    int score = 0;
    while (heap_pop(scores, &score)) std::cout << score << " ";   // 90 70 40 25 10
    std::cout << "\n";

    heap_destroy(scores);

    //priority queue
    std::cout << "\n======= Priority queue: emergency room =======\n";

    PriorityQueue* er = pq_create();
    if (er == NULL) return 1;

    // (numéro de patient, gravité de 1 à 5)
    pq_push(er, 1, 2);
    pq_push(er, 2, 5);   // urgence vitale
    pq_push(er, 3, 2);   // même gravité que le patient 1, arrivé après lui
    pq_push(er, 4, 4);

    int patient = 0, severity = 0;
    while (pq_pop(er, &patient, &severity))
        std::cout << "Patient " << patient << " (severity " << severity << ")\n";   // 2, 4, 1, 3

    pq_destroy(er);

    // Binrary tree
    std::cout << "\n======= Binary search tree: student IDs =======\n";

    BinaryTree* ids = bt_create();
    if (ids == NULL) return 1;

    int students[] = {50, 30, 70, 20, 40, 60, 80};
    for (int s : students) bt_insert(ids, s);

    std::cout << "Sorted IDs (inorder): ";
    bt_print_inorder(ids);                                        // 20 30 40 50 60 70 80
    std::cout << "Height: " << bt_height(ids) << "\n";            // 3
    std::cout << "Is 60 registered ? " << (bt_contains(ids, 60) ? "Yes" : "No") << "\n";

    bt_remove(ids, 30);                                           // nœud à deux enfants
    std::cout << "After removing 30: ";
    bt_print_inorder(ids);                                        // 20 40 50 60 70 80

    bt_destroy(ids);
    
    return 0;
}