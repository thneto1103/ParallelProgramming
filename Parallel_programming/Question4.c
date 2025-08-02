#include <stdio.h> 
#include <stdlib.h>
#include <omp.h>
#include <time.h>

#define NUM 10

int main(){
    
    int vector[NUM];  
    for(int i = 0 ; i < NUM ; i++){
        vector[i] = 1000*rand() ; 
        printf("vector[%d] = %d \n" , i+1 , vector[i]) ;  
    }

    int maximo = 0 ;
    int previous = 0 ;
    previous = vector[0] ;   
    #pragma omp parallel for reduction(max:maximo)
    for(int i = 0 ; i < NUM ; i++){
        maximo = vector[i] ; 
    }
    
    printf("%d \n" , maximo) ; 
    
    return 0 ; 
}    