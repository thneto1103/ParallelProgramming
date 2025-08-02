#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

int globalVariable = 0; 
pthread_mutex_t mutex ;

void* Helloworld(void* rank){
    long my_rank = (long) rank ; 
    
    printf("Global Variable: %d in thread %ld before update\n", globalVariable , my_rank) ;

    pthread_mutex_lock(&mutex) ;
    globalVariable++ ;  
    pthread_mutex_unlock(&mutex) ;

    printf("Global Variable: %d in thread %ld after update\n", globalVariable , my_rank) ;

    return NULL ; 
}

int main(){

    pthread_t* thread_handles ;
    
    long thread_count = 10 ;

    pthread_mutex_t mutex ;
    pthread_mutex_init(&mutex , NULL) ; 

    thread_handles = malloc(thread_count * sizeof(pthread_t)) ;

    for(int i = 0 ; i < thread_count ; i++){
        pthread_create(&thread_handles[i], NULL, Helloworld, (void*) i) ; 
    }

    for(int i = 0 ; i < thread_count ; i++){
        pthread_join(thread_handles[i] , NULL) ; 
    }

    return 0 ; 
}