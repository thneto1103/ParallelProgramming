#include <stdio.h> 
#include <stdlib.h>
#include <omp.h>
#include <time.h>

#define MAX_COUNT 1000000

int contador = 0 ; 

int main(){
    float t0 = omp_get_wtime() ; 
    #pragma omp parallel for 
    for(int i = 0 ; i < MAX_COUNT ; i++){
        #pragma omp critical
        {
        contador ++ ; 
        //printf("%d \n" , contador) ; 
        }
    }
    float tf = omp_get_wtime() ; 
    float deltaT = tf - t0 ; 
    printf("%.9f \n" , deltaT) ; 
    
    /*float t0 = omp_get_wtime() ; 
    #pragma omp parallel for num_threads(4)
    for(int i = 0 ; i < MAX_COUNT ; i++){
        #pragma omp atomic
        contador ++ ;
        //printf("%d \n" , contador) ; 
    }
    float tf = omp_get_wtime() ; 
    float deltaT = tf - t0 ; 
    printf("%f \n" , deltaT) ;
    return 0 ; */
}
