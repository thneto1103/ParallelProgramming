#include <stdio.h> 
#include <stdlib.h>
#include <omp.h>
#include <time.h>

#define SIZE 5

int main(){
    
    #pragma omp parallel 
        #pragma omp single
            for(int i = 0 ; i < SIZE ; i++){
            #pragma omp task
            {
                printf("Hello from task : %d and from thread : %d \n " , i , omp_get_thread_num()) ; 
            } 
            }

    
    return 0 ; 
}