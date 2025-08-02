#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>

#define MAX_CHAR 128
#define MAX_LINE 1001

typedef struct {
    int ascii;
    int freq;
} CharFreq;

// Função de comparação para o merge sort
int compare(const void *a, const void *b) {
    CharFreq *c1 = (CharFreq *)a;
    CharFreq *c2 = (CharFreq *)b;
    if (c1->freq != c2->freq)
        return c1->freq - c2->freq; // frequência crescente
    return c1->ascii - c2->ascii;   // ASCII crescente em caso de empate
}

// Merge sort paralelo
void parallel_merge_sort(CharFreq *arr, int n) {
    if (n <= 1) return;

    int mid = n / 2;

    #pragma omp task shared(arr)
    parallel_merge_sort(arr, mid);

    #pragma omp task shared(arr)
    parallel_merge_sort(arr + mid, n - mid);

    #pragma omp taskwait

    // Merge manual
    CharFreq *temp = malloc(n * sizeof(CharFreq));
    int i = 0, j = mid, k = 0;

    while (i < mid && j < n) {
        if (compare(&arr[i], &arr[j]) <= 0) temp[k++] = arr[i++];
        else temp[k++] = arr[j++];
    }
    while (i < mid) temp[k++] = arr[i++];
    while (j < n) temp[k++] = arr[j++];

    memcpy(arr, temp, n * sizeof(CharFreq));
    free(temp);
}

int main() {
    char line[MAX_LINE];
    int threads = omp_get_max_threads();

    while (fgets(line, MAX_LINE, stdin)) {
        size_t len = strlen(line);
        if (line[len - 1] == '\n') line[len - 1] = '\0';

        if (strlen(line) == 0) continue;

        int freq[MAX_CHAR] = {0};

        // Contagem paralela dos caracteres
        #pragma omp parallel for num_threads(threads)
        for (int i = 0; i < strlen(line); i++) {
            unsigned char ch = line[i];
            if (ch >= 32 && ch <= 127) {
                #pragma omp atomic
                freq[ch]++;
            }
        }

        // Construir array de CharFreq com caracteres presentes
        CharFreq *list = malloc(MAX_CHAR * sizeof(CharFreq));
        int count = 0;

        for (int i = 32; i <= 127; i++) {
            if (freq[i]) {
                list[count].ascii = i;
                list[count].freq = freq[i];
                count++;
            }
        }

        // Ordenação paralela usando merge sort
        #pragma omp parallel
        {
            #pragma omp single
            parallel_merge_sort(list, count);
        }

        // Imprimir o resultado
        for (int i = 0; i < count; i++) {
            printf("%d %d\n", list[i].ascii, list[i].freq);
        }
        printf("\n");

        free(list);
    }

    return 0;
}
