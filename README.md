## Introdução e Descrição do algoritmo

Para esta atividade prática, o algoritmo selecionado foi o cálculo da sequência de Fibonacci utilizando recursão. O algoritmo de Fibonacci é um problema clássico de divisão e
conquista que divide a resolução em subproblemas menores, chamando a si mesmo para calcular os valores de n-1 e n-2.

Devido à sua natureza de ramificação intensa, ele gera uma grande árvore de chamadas recursivas, o que o torna um candidato ideal para observar o comportamento da paralelização
por meio da criação de tarefas (tasks).

## Implementação e trechos de código Relevantes

A implementação foi dividida em duas abordagens principais para permitir a comparação:

Abordagem Sequencial:
Serve como nossa linha de base. É a implementação recursiva tradicional em C.

```c
long long fib_sequencial(int n) {
  if (n < 2) return n;
  return fib_sequencial(n - 1) + fib_sequencial(n - 2);
}
```
Abordagem Paralela com OpenMP Tasks:
Utiliza a diretiva #pragma omp task para instanciar novas tarefas a cada ramificação da recursão. Uma estratégia crucial adicionada ao código foi a implementação de um CUTOFF
(ponto de corte). Quando o valor de N atinge um limiar pequeno (no caso, 20), o programa interrompe a criação de novas threads e resolve o restante sequencialmente.

```c
long long fib_paralelo(int n) {
  long long i, j;
  if (n < CUTOFF) { // Estratégia para mitigar overhead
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
```

## Medições de Tempo e Análise de Desempenho

Foram realizados testes variando o valor da carga de trabalho (N) para analisar o ganho e a perda de desempenho e o overhead. As médias dos tempos de execução observados foram:  

    Para N = 25:

        Sequencial: ~0.0008 segundos

        OpenMP: ~0.0025 segundos

        Speedup Médio: ~0.3x (Perda de desempenho)

    Para N = 32:

        Sequencial: ~0.025 segundos

        OpenMP: ~0.017 segundos

        Speedup Médio: ~1.4x (Ganho moderado)

    Para N = 40:

        Sequencial: ~1.00 segundos

        OpenMP: ~0.50 segundos

        Speedup Médio: ~2.0x (Ganho expressivo)

    Para N = 43:

        Sequencial: ~4.25 segundos

        OpenMP: ~2.10 segundos

        Speedup Médio: ~2.0x (Ganho expressivo e estável)

Análise Crítica: Para valores pequenos (como N=25), a versão paralela foi mais lenta. Isso evidencia de forma clara o overhead da criação de tarefas. O tempo que o sistema
operacional e o OpenMP levam para instanciar, escalonar e gerenciar as tasks é maior do que o tempo necessário para simplesmente calcular o resultado de forma sequencial.
No entanto, à medida que a carga de trabalho cresce (N=40 e N=43), o custo do overhead é diluído e a escalabilidade se mostra presente, com a versão paralela executando na metade
do tempo (Speedup de 2x).

## O Mecanismo de Work Stealing

Um dos pilares que garante a eficiência da execução paralela do Fibonacci é o mecanismo de Work Stealing (Roubo de Trabalho) utilizado pelo OpenMP.  
No contexto da criação intensiva de tarefas, o OpenMP não distribui as tasks de forma estática; em vez disso, ele coloca as tarefas em filas locais associadas a cada thread. A
árvore recursiva do Fibonacci é altamente desbalanceada: o ramo de fib(n-1) leva muito mais tempo e gera muito mais subtarefas do que o ramo de fib(n-2).
Sem o work stealing, a thread responsável por fib(n-2) terminaria rapidamente e ficaria ociosa. O work stealing permite que essa thread ociosa "roube" tarefas não executadas da fila
da thread sobrecarregada que está processando fib(n-1). Esse comportamento dinâmico maximiza a utilização da CPU, garantindo um balanceamento de carga eficiente e justificando os
ganhos de tempo observados nos testes com N=40 e N=43.

## Conclusão

A presente investigação demonstrou de forma prática as vantagens e as limitações do paralelismo de tarefas recursivas com OpenMP. Conclui-se que a criação de tasks é uma ferramenta
extremamente poderosa para algoritmos irregulares, especialmente porque o OpenMP gerencia de forma autônoma o balanceamento de carga através do work stealing.  
Porém, a limitação recai sobre o overhead. Não é vantajoso paralelizar rotinas minúsculas. A utilização conjunta de diretivas do OpenMP e de otimizações algorítmicas, como o uso de
um CUTOFF para frear a criação desenfreada de tarefas, mostra-se imprescindível para extrair o máximo de desempenho em ambientes de processamento multicore.
