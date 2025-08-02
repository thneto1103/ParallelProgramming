#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define T 4

int value = 0 ; 
sem_t semaphore[T] ; 

void* increment_value(void* arg){
    
        int local_arg = (int) arg ; 
        sem_wait(&semaphore[local_arg]) ; 
        value++ ;
        printf("Thread number %d has just updated global value to : %d\n" , local_arg , value) ; 
        if(local_arg != T-1) sem_post(&semaphore[local_arg+1]) ; 
        else{
            sem_post(&semaphore[0]) ; 
        }

} 

int main(){
    
    for(int i = 0 ; i < T ; i++){
        if(i == 0 ) sem_init(&semaphore[i] , 0 , 1) ;
        else sem_init(&semaphore[i] , 0 , 0 ) ;  
    }
    pthread_t* thread_handler = (pthread_t*)malloc(T*sizeof(pthread_t));

    for(int i = 0 ; i < T ; i++){
        pthread_create(&thread_handler[i] , NULL , increment_value , (void*) i ) ; 
    }

    for(int i = 0 ; i < T ; i++){
        pthread_join(thread_handler[i] , NULL ) ; 
    }

}