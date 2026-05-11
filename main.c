#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "algoritmos.h"

#define NUM_SIZES 10
#define REPETICOES 5

// --- IMPLEMENTAÇÃO DOS ALGORITMOS ---

int busca_sequencial(int arr[], int n, int alvo) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == alvo) return i;
    }
    return -1;
}

int busca_binaria(int arr[], int n, int alvo) {
    int esq = 0, dir = n - 1;
    while (esq <= dir) {
        int meio = esq + (dir - esq) / 2;
        if (arr[meio] == alvo) return meio;
        if (arr[meio] < alvo) esq = meio + 1;
        else dir = meio - 1;
    }
    return -1;
}

void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int particiona(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            int temp = arr[i]; arr[i] = arr[j]; arr[j] = temp;
        }
    }
    int temp = arr[i + 1]; arr[i + 1] = arr[high]; arr[high] = temp;
    return (i + 1);
}

void quicksort(int arr[], int low, int high) {
    if (low < high) {
        int pi = particiona(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

// --- FUNÇÕES DE MEDIÇÃO E AJUSTE (R^2) ---

// Função auxiliar para gerar um vetor aleatório
void gerar_vetor(int arr[], int n, int ordenado) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100000;
    }
    if (ordenado) quicksort(arr, 0, n - 1); // Busca binária precisa de vetor ordenado
}

// Calcula o R^2 entre os tamanhos transformados (x) e os tempos reais (y)
double calcular_r2(double x[], double y[], int n) {
    double sum_x = 0, sum_y = 0, sum_xy = 0, sum_xx = 0, sum_yy = 0;
    for(int i = 0; i < n; i++) {
        sum_x += x[i]; sum_y += y[i]; 
        sum_xy += x[i] * y[i]; 
        sum_xx += x[i] * x[i]; 
        sum_yy += y[i] * y[i];
    }
    double numerador = (n * sum_xy - sum_x * sum_y);
    double denominador = sqrt((n * sum_xx - sum_x * sum_x) * (n * sum_yy - sum_y * sum_y));
    if (denominador == 0) return 0.0;
    double r = numerador / denominador;
    return r * r;
}

// Identifica a melhor complexidade
void identificar_complexidade(int tamanhos[], double tempos[], int num_pontos) {
    double x_1[NUM_SIZES], x_logn[NUM_SIZES], x_n[NUM_SIZES];
    double x_nlogn[NUM_SIZES], x_n2[NUM_SIZES], x_n3[NUM_SIZES];

    // Transforma o eixo X para cada complexidade teórica
    for(int i = 0; i < num_pontos; i++) {
        double n = tamanhos[i];
        x_1[i] = 1.0;
        x_logn[i] = log2(n);
        x_n[i] = n;
        x_nlogn[i] = n * log2(n);
        x_n2[i] = n * n;
        x_n3[i] = n * n * n;
    }

    double r2_1 = calcular_r2(x_1, tempos, num_pontos);
    double r2_logn = calcular_r2(x_logn, tempos, num_pontos);
    double r2_n = calcular_r2(x_n, tempos, num_pontos);
    double r2_nlogn = calcular_r2(x_nlogn, tempos, num_pontos);
    double r2_n2 = calcular_r2(x_n2, tempos, num_pontos);
    double r2_n3 = calcular_r2(x_n3, tempos, num_pontos);

    printf("Resultados R^2:\n");
    printf("O(1): %.4f | O(log n): %.4f | O(n): %.4f\n", r2_1, r2_logn, r2_n);
    printf("O(n log n): %.4f | O(n^2): %.4f | O(n^3): %.4f\n\n", r2_nlogn, r2_n2, r2_n3);
}

// --- FUNÇÃO PRINCIPAL ---
int main() {
    srand(time(NULL));
    int tamanhos[NUM_SIZES] = {1000, 6000, 11000, 16000, 21000, 26000, 31000, 36000, 41000, 46000};
    double tempos[NUM_SIZES];
    struct timespec inicio, fim;

    printf("=== ANALISE DE COMPLEXIDADE ===\n\n");

    // Exemplo de teste: Bubble Sort
    printf("Testando Bubble Sort...\n");
    for (int i = 0; i < NUM_SIZES; i++) {
        int n = tamanhos[i];
        double tempo_total = 0;
        
        for (int r = 0; r < REPETICOES; r++) {
            int *arr = malloc(n * sizeof(int));
            gerar_vetor(arr, n, 0); // Desordenado

            clock_gettime(CLOCK_MONOTONIC, &inicio);
            bubble_sort(arr, n);
            clock_gettime(CLOCK_MONOTONIC, &fim);

            tempo_total += (fim.tv_sec - inicio.tv_sec) * 1e6 + (fim.tv_nsec - inicio.tv_nsec) / 1e3; // Microsegundos
            free(arr);
        }
        tempos[i] = tempo_total / REPETICOES;
        printf("N = %d | Tempo: %.2f us\n", n, tempos[i]);
    }
    identificar_complexidade(tamanhos, tempos, NUM_SIZES);

    // DICA: Para testar os outros algoritmos (Busca Sequencial, Quicksort), 
    // basta replicar o bloco "for" acima, chamando a função correspondente.
    // Lembre-se de passar "1" no gerar_vetor() para a Busca Binária (ordenado).

    return 0;
}
