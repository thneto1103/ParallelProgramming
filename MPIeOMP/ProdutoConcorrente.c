#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define SIZE 5
#define THREADCOUNT 5

int *Resultado ;
int size = SIZE ;
pthread_mutex_t mutex ;
int **GlobalMatriz ;
int *GlobalVetor ;

int** CriaMatriz(){
    int size = SIZE ; 
    
    int** Matriz =(int**)malloc(size * sizeof(int*)) ;
    for(int i = 0 ; i < size ; i++){
        Matriz[i] = (int*)malloc(size * sizeof(int)) ;
    }
    
    for(int i = 0 ; i < size ; i++){
        for(int j = 0 ; j < size ; j++){
            if(i ==j) Matriz[i][j] = 1;
            else Matriz[i][j] = 0 ; 
        }
    }
    return Matriz ; 
}

void printaMatriz(int** Matriz){
    int size = SIZE ;
    for(int i = 0 ; i < size ; i++){
        for(int j = 0 ; j < size ; j++){
            printf("%d " , Matriz[i][j]) ; 
        }
        printf("\n") ; 
    }
}

int* CriaVetor(){
    int size = SIZE ; 
    int* vector = (int*)malloc(size * sizeof(int)) ;

    for(int i = 0 ; i < size ; i++){
        vector[i] = i ;  
    }
    
    return vector ; 
}

int* CriaVetorDeZeros(){
    int size = SIZE ; 
    int* vector = (int*)malloc(size * sizeof(int)) ;

    for(int i = 0 ; i < size ; i++){
        vector[i] = 0 ;  
    }
    
    return vector ; 
}

void printaVetor(int* Vetor){
    int size = SIZE ;
    for(int i = 0 ; i < size ; i++){
        printf("%d " , Vetor[i]) ; 
        printf("\n") ; 
    }
}

void* produtoConcorrente(void* rank){
    
    long my_rank = (long) rank ; 
    int size = SIZE ; 
    int thread_count = THREADCOUNT ;
    int local_size = size / thread_count ;
    int *local_result = (int*)malloc(local_size * sizeof(int)) ;
    for(int i = 0; i < local_size ; i++){
        local_result[i] = 0 ; 
    }
    int my_first_row = my_rank * local_size ;
    int my_last_row = (my_rank + 1) * local_size ;

    printf("Matriz na visao da thread %ld\n" , my_rank) ;
    printaMatriz(GlobalMatriz) ;
    printf("Vetor na visao da thread %ld\n" , my_rank) ;
    printaVetor(GlobalVetor) ;
    printf("Resultado na visao da thread %ld\n" , my_rank) ;
    printaVetor(Resultado) ; 

    for(int i = my_first_row ; i < my_last_row ; i++){
        for(int j = 0 ; j < size ; j++){
            local_result[i]+= GlobalMatriz[i][j] * GlobalVetor[j] ; 
            printf("Local Result: %d in thread %ld\n" , local_result[i] , my_rank) ;
        }
    }
    
    pthread_mutex_lock(&mutex) ;
    for(int i = 0 ; i < local_size ; i++){
        Resultado[my_first_row + i] = local_result[i] ; 
    }
    pthread_mutex_unlock(&mutex) ;

    free(local_result) ; 
}

int main(){

    int size = SIZE ;

    GlobalMatriz = (int**) malloc(size * sizeof(int*)) ;
    for(int i = 0 ; i < size ; i++){
        GlobalMatriz[i] = (int*) malloc(size * sizeof(int)) ; 
    }
    GlobalMatriz = CriaMatriz() ; 
    GlobalVetor = (int*)malloc(size * sizeof(int)) ;
    GlobalVetor = CriaVetor() ; 

    Resultado = CriaVetorDeZeros() ; 

    //printaMatriz(GlobalMatriz) ;
    //printaVetor(GlobalVetor) ;

    pthread_mutex_init(&mutex , NULL) ;
    pthread_t* thread_handles ;
    thread_handles = (pthread_t*)malloc(THREADCOUNT * sizeof(pthread_t)) ;

    for(int i = 0 ; i < THREADCOUNT ; i++){
        pthread_create(&thread_handles[i] , NULL , produtoConcorrente , (void*) i) ; 
    }
    
    for(int i = 0 ; i < THREADCOUNT ; i++){
        pthread_join(thread_handles[i] , NULL) ; 
    }
    
    printf("Resultado Final\n") ;
    printaVetor(Resultado) ;
    
    return 0 ; 
}