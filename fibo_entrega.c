#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define CUTOFF 20 

long long fib_sequencial(int n) {
  if (n < 2) return n;
  return fib_sequencial(n - 1) + fib_sequencial(n - 2);
}

long long fib_paralelo(int n) {
  long long i, j;

  if (n < CUTOFF) {
    return fib_sequencial(n);
  }

  #pragma omp task shared(i)
  {
    i = fib_paralelo(n - 1);
  }

  #pragma omp task shared(j)
  {
    j = fib_paralelo(n - 2);
  }
  #pragma omp taskwait

  return i + j;
}

int main(int argc, char** argv) {
  if (argc < 2) {
    printf("Uso correto: %s <valor_de_N>\n", argv[0]);
    printf("Exemplo: %s 40\n", argv[0]);
    return 1;   }

  int n = atoi(argv[1]);
  if (n < 0) {
    printf("Por favor, insira um valor inteiro positivo para N.\n");
    return 1;
  }

  long long resultado_seq, resultado_par;
  double tempo_inicio, tempo_fim, duracao_seq, duracao_par;
  printf("Calculando Fibonacci para N = %d\n\n", n);

  tempo_inicio = omp_get_wtime();
  resultado_seq = fib_sequencial(n);
  tempo_fim = omp_get_wtime();
  duracao_seq = tempo_fim - tempo_inicio;

  printf("[Sequencial] Resultado: %lld\n", resultado_seq);
  printf("[Sequencial] Tempo de execucao: %f segundos\n\n", duracao_seq);

  tempo_inicio = omp_get_wtime();
  #pragma omp parallel
  {
    #pragma omp single
    {
      resultado_par = fib_paralelo(n);
    }
  }
  
  tempo_fim = omp_get_wtime();
  duracao_par = tempo_fim - tempo_inicio;

  printf("[OpenMP Tasks] Resultado: %lld\n", resultado_par);
  printf("[OpenMP Tasks] Tempo de execucao: %f segundos\n\n", duracao_par);

  printf("--- Resumo ---\n");
  printf("Aceleracao (Speedup): %.2f x mais rapido\n", duracao_seq / duracao_par);

  return 0;
}
