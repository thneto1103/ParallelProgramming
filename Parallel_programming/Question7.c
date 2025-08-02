#include <stdio.h> 
#include <stdlib.h>
#include <omp.h>
#include <time.h>

#define SIZE 10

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

    int a[SIZE] ;
    int b[SIZE] ; 

    #pragma omp parallel 
    {
        #pragma omp for nowait
        for(int i = 0 ; i < SIZE ; i++){
            a[i] = i*i ; 
            printf("thread : %d executando posição : %d do vetor a \n" , omp_get_thread_num() , i) ; 
        }
        #pragma omp for 
        for(int i = 0 ; i < SIZE ; i++){
            b[i] = a[i] + 1 ; 
            printf("thread : %d executando posição : %d do vetor b \n" , omp_get_thread_num() , i) ;
        }   
    }

    print_vector(a , 1);
    print_vector(b , 0); 

}