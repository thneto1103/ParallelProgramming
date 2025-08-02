#include <stdio.h> 
#include <stdlib.h>
#include <omp.h>

#define Num 6

int main(){
    int soma = 0 ; 

    int vector[Num];

    for(int i = 0 ; i < Num ; i++){
        vector[i] = i + 1 ; 
    } 

    #pragma omp parallel for reduction(+:soma)
        for(int i = 0 ; i < Num ; i++){
            soma = soma + vector[i]; 
        }    
    

    printf("%d\n" , soma) ; 

    return 0 ; 
}