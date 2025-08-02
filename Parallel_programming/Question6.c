#include <stdio.h> 
#include <stdlib.h>
#include <omp.h>
#include <time.h>

#define SIZE 100


void print_vector(int* vector , int ops){
    if(ops == 1){
    for(int i = 0 ; i < SIZE ; i++){
        printf("a[%d] = %d \n" , i+1 , vector[i]) ; 
    }
    }
    if(ops == 0){
        for(int i = 0 ; i < SIZE ; i++){
            printf("b[%d] = %d \n" , i+1 , vector[i]) ; 
        }
        }
    printf("\n"); 
}

int main(){
    
    int* vector ; 
    int* vector1 = malloc(SIZE*sizeof(int)); 
    int soma = 0 ; 
    int flag = 0 ; 

    #pragma omp parallel
    {
        #pragma omp single
        {
            #pragma omp task depend(out:vector) 
                {
                vector = malloc(SIZE*sizeof(int)); 
                for(int i = 0 ; i<SIZE ; i++){
                    vector[i] = rand() / 100000000 ; 
                }
                }
            #pragma omp task depend(in:vector) depend(out:vector1)
                {
                {
                for(int i = 0 ; i < SIZE ; i++){
                    vector1[i] = 2*vector[i] ; 
                }
                }
            #pragma omp task depend(in:vector1) depend(out:soma)
                {    
                for(int i = 0 ; i < SIZE ; i++){
                    soma = soma + vector1[i] ; 
                }
                }
            }
        }
    }
    print_vector(vector , 1) ; 
    print_vector(vector1 , 0) ; 
    printf("soma = %d \n" , soma) ; 
    return 0 ; 
}