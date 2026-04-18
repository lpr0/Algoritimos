#include <stdio.h>
#include <stdlib.h>

#define INF 10000000
#define MAXV 100

typedef struct {
    int no;
    int distancia;
} aresta;

typedef struct {
    int Nnos;
    int Narestas;
    aresta arestas[MAXV + 1][MAXV - 1];
    int grau[MAXV + 1];
} grafo;

void inicializarGrafo (grafo* g) {
    g->Narestas = 0;
    g->Nnos = 0;

    for (int I=1; I<= MAXV; I++) g->grau[I] = 0;
}

void insertEdge(grafo* g, int x, int y, int dis, int undirected) {
    g->arestas[x][g->grau[x]].no = y;
    g->arestas[x][g->grau[x]].distancia = dis;
    g->grau[x] ++;

    if (undirected) {
        insertEdge(g, y, x, dis, 0);
    } else {
        g->Narestas ++;
    }
}

void printGrafo(grafo* g) {
    for (int I = 1; I <= g->Nnos; I++) {
        printf("%d: ", I);
        for (int II = 0; II < g->grau[I]; II++) {
            printf(" %d-%d", g->arestas[I][II].no, g->arestas[I][II].distancia);
        }
        printf("\n");
    }
}

void dijkstra (grafo* g, int distancias[MAXV + 1], int anteriores[MAXV + 1], int inicio) {

    int naArvore[MAXV + 1];
    int v, p, dis, minDis;

    for (int I = 1; I <= g->Nnos; I++) {
        naArvore[I] = 0;
        distancias[I] = INF;
        anteriores[I] = -1;
    }

    distancias[inicio] = 0;
    v = inicio;

    while (naArvore[v] == 0) {
        naArvore[v] = 1;
        for (int I=0; I <g->grau[v]; I++) {
            p = g->arestas[v][I].no;
            dis = g->arestas[v][I].distancia;

            if (distancias[p] > (distancias[v] + dis)) {
                distancias[p] = distancias[v] + dis;
                anteriores[p] = v;
            }
        }

        v = 1;
        minDis = INF;
        for (int I=1; I <= g->Nnos; I++) {
            if ((naArvore[I] == 0) && (minDis > distancias[I])) {
                minDis = distancias[I];
                v = I;
            }
        }
    }
}




int main (){

    grafo g;
    int distancias[MAXV + 1];
    int anteriores[MAXV + 1];
    int x,y,dis,Narestas;

    inicializarGrafo(&g);
    scanf("%d %d", &(g.Nnos), &Narestas);

    for (int I = 1; I <= Narestas; I++) {
        scanf("%d %d %d", &x, &y, &dis);
        insertEdge(&g, x, y, dis, 1);
    }

    printf("\n");
    printGrafo(&g);
    printf("\n");

    dijkstra(&g, distancias, anteriores, 1);

    printf(" %d, %d \n", distancias[4], anteriores[4]);

    return 0;
}