#include <stdio.h> 
#include <stdlib.h>
#include <omp.h>

int main(){
    
    #pragma omp parallel for 
        for(int i = 0 ; i < omp_get_num_threads() ; i++){
            printf("Hello from thread %d of %d \n" , omp_get_thread_num() , omp_get_num_threads()) ; 
        }
    

    return 0 ; 

}