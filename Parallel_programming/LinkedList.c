#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>
#include <semaphore.h> 

#define NUMBER_OF_THREADS 4

sem_t sempahore[NUMBER_OF_THREADS] ; 

typedef struct Node_t{
    int data ; 
    int position ; 
    struct Node_t* next ; 
} node_t ;

typedef struct List_t{ 
    struct Node_t* first ; 
    pthread_mutex_t mutex ;
} list_t ;

typedef struct thread_argument{
    list_t* list ; 
    int position ;  
    int size ;
    node_t* node ; 
    int rank ; 
} thread_argument ; 

pthread_mutex_t mutex ; 

void init_list(list_t *list){
    list->first = NULL ; 
}

void print_list(list_t* list){
    int flag = 1 ; 
    node_t* current = list->first;
    while(flag){
        if(current != NULL){
            printf("Node in position %d has data : %d\n" , current->position , current->data) ;
            sleep(1) ;
            current = current->next ;  
        }
        else{
            flag = 0 ; 
        }
    }
}

void print_node(node_t* node){
    printf("Node in position %d has data : %d\n" , node->position , node->data) ; 
}

int number_of_elements(list_t* list){
    int num = 0 ; 
    int flag = 1 ; 
    node_t* current = list->first;
    while(flag){
        if(current != NULL){
            current = current->next ; 
            num++ ; 
        }
        else{
            flag = 0 ; 
        }
    }
    return num ; 
}

void insert_end(list_t *list , node_t *node){
    int num = 0 ; 
    int flag = 1 ; 
    node_t* current = list->first;
    node_t* previous ;
    if(list->first == NULL){
        list->first = node ; 
        list->first->position = 0 ;
    }
    else{  
        while(flag){
            if(current != NULL){
                previous = current ; 
                current = current->next ; 
            }
            else{
                flag = 0 ; 
                previous->next = node; 
                node->position = number_of_elements(list) - 1 ; 
            }
        }
    }
}

void create_thread_argument(thread_argument* thread_arg ,list_t* list, int position, int size , node_t* node , int rank){

    thread_arg->list = list ;
    thread_arg->position = position ;
    thread_arg->size = size ;
    thread_arg->node = node ;
    thread_arg->rank = rank ; 

}

void* concorrent_insert_in_position(void* arg){

    thread_argument* local_arg = (thread_argument * ) arg ;
    int num = 0 ; 
    int flag = 1 ; 
    node_t* current = local_arg->list->first;
    node_t* previous ;
    pthread_mutex_lock(&mutex) ;
    if(local_arg->list->first == NULL){
        local_arg->list->first = local_arg->node ; 
        local_arg->list->first->position = 0 ;
    }
    else{  
        for(int i = 0 ; i < local_arg->position ; i++){
            previous = current ; 
            current = current->next ;  
        }
        previous->next = local_arg->node ; 
        local_arg->node->next = current ;
        local_arg->node->position = local_arg->position ; 
    }
    for(int i = local_arg->position ; i < local_arg->size ; i++){
        current->position++ ; 
        current = current->next ; 
    }
    pthread_mutex_unlock(&mutex);
}

void* concorrent_insert_in_position_corrected(void* arg){
    
    thread_argument* local_arg = (thread_argument * ) arg ;
    int num = 0 ; 
    int flag = 1 ; 
    node_t* current = local_arg->list->first;
    node_t* previous ;

    sem_wait(&sempahore[0]) ; 

    if(local_arg->list->first == NULL){
        local_arg->list->first = local_arg->node ; 
        local_arg->list->first->position = 0 ;
    }
    else{  
        for(int i = 0 ; i < local_arg->position ; i++){
            previous = current ; 
            current = current->next ;  
        }
        previous->next = local_arg->node ; 
        local_arg->node->next = current ;
        local_arg->node->position = local_arg->position ; 
    }
    for(int i = local_arg->position ; i < local_arg->size ; i++){
        current->position++ ; 
        current = current->next ; 
    }

    sem_post(&sempahore[0]) ;

}

int insert_in_position(list_t *list , int position , int size , node_t *node){
    int num = 0 ; 
    int flag = 1 ; 
    node_t* current = list->first;
    node_t* previous ;
    if(list->first == NULL){
        list->first = node ; 
        list->first->position = 0 ;
    }
    else{  
        for(int i = 0 ; i < position ; i++){
            previous = current ; 
            current = current->next ;  
        }
        previous->next = node ; 
        node->next = current ;
        node->position = position ;  
    }
    for(int i = position ; i < size ; i++){
        current->position++ ; 
        current = current->next ; 
    }
}

void create_data_for_list(list_t* list , int number_of_nodes , node_t *aux_node){
    //srand(time(0));
    int data ;
    for(int i = 0 ; i < number_of_nodes ; i++){
        data = (int)rand();
        aux_node->data = data ;
        aux_node->next = NULL ;
        aux_node->position = 0 ;   
        insert_end(list , aux_node) ;
    }
}

node_t* create_node(){ 
    srand(time(0)) ;
    node_t* node = (node_t*)malloc(sizeof(node_t)) ;
    node->data = (int)rand()/1000000 ; 
    node->next = NULL; 
    node->position = 0 ; 
    return node ; 
}

void create_data_list(list_t* list, int number_of_nodes){
    node_t* node_aux ;
    for(int i = 0 ; i < number_of_nodes ; i++){ 
        node_aux = create_node();
        insert_end(list , node_aux) ;
        sleep(1) ;
    }
}

int main(){
    
    list_t list ; 
    init_list(&list) ;

    node_t* aux_node_p ; 

    pthread_mutex_init(&mutex , NULL) ;
    for(int i = 0 ; i < NUMBER_OF_THREADS ; i++){
        sem_init(&sempahore[i], 0 , 1) ; 
    }

    node_t nodeVector[4] ; 
    node_t node6 = {
        462 , 
        0 , 
        NULL , 
    };
    node_t node7 = {
        1024 , 
        0 , 
        NULL , 
    };
    node_t node8 = {
        53 , 
        0 , 
        NULL , 
    };
    node_t node9 = {
        97 , 
        0 , 
        NULL , 
    };
 
    nodeVector[0] = node6 ;
    nodeVector[1] = node7 ; 
    nodeVector[2] = node8 ; 
    nodeVector[3] = node9 ; 
    
    create_data_list(&list , 5) ; 

    thread_argument *thread_argp = (thread_argument*)malloc(sizeof(thread_argument)) ; 
    pthread_t* thread_handler = (pthread_t*)malloc(NUMBER_OF_THREADS*sizeof(pthread_t)) ;
    for(int i = 0 ; i < NUMBER_OF_THREADS ; i++){
        create_thread_argument(thread_argp , &list , 2 , number_of_elements(&list) , &nodeVector[i] , i) ;
        pthread_create(&thread_handler[i] , NULL , concorrent_insert_in_position_corrected , (void*) &thread_argp[i]) ;
    }

    for(int i = 0 ; i < NUMBER_OF_THREADS ; i++){
        pthread_join(thread_handler[i] , NULL) ; 
    }

    print_list(&list) ;

    return 0 ; 
}