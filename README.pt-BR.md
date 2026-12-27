> 🇺🇸 **English:** [Read this README in English](README.md)

# Antecedência Mínima de Fuga em Grafo Ponderado (TP2 - Na Tora)

Trabalho Prático 2 desenvolvido para a disciplina de **Algoritmos I** do Departamento de Ciência da Computação da **Universidade Federal de Minas Gerais (DCC/UFMG)**.

---

## 📌 Visão Geral do Projeto

O mapa do campus é modelado como um grafo conexo simples e ponderado com $N$ salas e $M$ corredores bidirecionais de distância $d$. O personagem parte da sala $1$ rumo à saída na sala $N$, enquanto $K$ perseguidores partem simultaneamente de suas salas iniciais $k_i$ no instante $t = 0$.

- O personagem percorre um corredor de distância $d$ em $d$ segundos.
- Cada perseguidor percorre o mesmo corredor em $2d$ segundos.
- Chegar a uma sala no mesmo instante que um perseguidor é permitido, mas não é possível passar por uma sala se algum perseguidor já chegou antes.

O objetivo é determinar a **menor antecedência** $T \ge 0$ (saindo no instante $-T$) necessária para existir uma rota segura da sala $1$ até a sala $N$.

---

## 🏗️ Estratégia e Decisões de Implementação

A solução combina **Dijkstra Multi-Origem** com **Busca Binária na Resposta**:

1. **Pré-processamento dos Perseguidores (Dijkstra Multi-Origem):**
   - Todas as $K$ posições iniciais dos amigos são inseridas na fila de prioridade mínima (`priority_queue`) com tempo inicial `0`.
   - O algoritmo calcula `distF[v]`, o menor instante em que qualquer perseguidor consegue alcançar a sala $v$, considerando o peso de cada aresta como $2d$.

2. **Busca Binária sobre a Antecedência (`low` .. `high`):**
   - A viabilidade de escapar é monotônica em relação à antecedência $T$: se é possível escapar saindo $T$ segundos antes, também é possível para qualquer $T' > T$.
   - Para cada candidato `mid`, executa-se um Dijkstra a partir da sala `1` com tempo inicial `start_time = -mid`.
   - Uma transição $(u \to v)$ de peso $d$ só é relaxada se o tempo de chegada `d_u + w` satisfizer `d_u + w <= distF[v]`, garantindo que nenhum perseguidor chegue antes à sala $v$.
   - Se o vértice $N$ for alcançado, a busca reduz o limite superior (`high = mid - 1`) para minimizar a resposta; caso contrário, eleva `low = mid + 1`.

3. **Precisão e Desempenho:**
   - Uso de inteiros de 64 bits (`long long`) para distâncias e limites de busca, evitando *overflow* para $N, M \le 10^5$ e $d \le 20000$.
   - Otimização de I/O com `ios_base::sync_with_stdio(false)` e `cin.tie(NULL)`.

---

## ⏱️ Análise de Complexidade

* **Tempo:** $O\big((N + M) \log N \cdot \log(\text{MAX\_T})\big)$, onde o Dijkstra multi-origem custa $O((N + M) \log N)$ e a busca binária realiza $O(\log(\text{MAX\_T}))$ verificações via Dijkstra.
* **Espaço:** $O(N + M)$, para armazenar a lista de adjacência, os vetores de distância (`distF`, `distA`) e as filas de prioridade.

---

## 🚀 Compilação e Execução

```bash
# Compilar com g++ (C++17)
g++ -O2 -std=c++17 tp2.cpp -o tp2

# Ou via Makefile
make

# Executar redirecionando a entrada padrão
./tp2 < entrada.txt
```

### Exemplos

**Entrada 1:**
```text
4 3 1
1 2 40
2 3 10
2 4 30
3
```

**Saída 1:**
```text
20
```

**Entrada 2:**
```text
5 4 3
1 2 10
5 2 10
3 2 6
4 5 15
1 4 3
```

**Saída 2:**
```text
0
```
