#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

int** criaMatrizA(int size){
    
    int** matriz;
    for(int i = 0 ; i < size ; i++){
        matriz[i] = (int*)malloc(size * sizeof(int)) ; 
    }
    for(int i = 0 ; i < size ; i++){
        for(int j = 0 ;j < size ; j++){
            matriz[i][j]= i + j ; 
        } 
    }
    
    return matriz ; 
}

int main(){

    for(int i = 0 ; i < 3 ; i++){
        for(int j = 0 ; j < 3 ; j++){
            y[i] += A[i][j] * v[j] ; 
        }
    }
    for(int i = 0 ; i < 3 ; i++){
        printf("|%d|\n", y[i]) ;
    }
}