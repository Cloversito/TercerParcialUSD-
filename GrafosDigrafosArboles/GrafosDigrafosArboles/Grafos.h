#ifndef GRAFOS_H
#define GRAFOS_H
#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <queue>
#include <climits>

using namespace std;

struct AristaInfo {
    int destino;
    string idConexion;
    int tiempo;
    int costo;
};

class Grafo {
public:
    int numVertices;
    int numAristas;
    vector<vector<AristaInfo>> adyacencia;

    Grafo(int v) {
        numVertices = v;
        numAristas = 0;
        adyacencia.resize(v);
    }

    void agregarArista(int origen, int destino, string id, int tiempo, int costo) {
        if(origen >= 0 && origen < numVertices && destino >= 0 && destino < numVertices) {
            adyacencia[origen].push_back({destino, id, tiempo, costo});
            adyacencia[destino].push_back({origen, id, tiempo, costo});
            numAristas++;
        }
    }

    void generarAleatorio(int aristas_deseadas) {
        for (int i = 0; i < aristas_deseadas; i++) {
            int u = rand() % numVertices;
            int v = rand() % numVertices;
            if(u != v) agregarArista(u, v, "a" + to_string(i), (rand() % 10) + 1, (rand() % 50) + 10);
        }
    }

    string obtenerCaminosFormatoCustom() {
        string res = "rutas:\n  conjunto de conecciones\n  {";
        bool primero = true;
        for (int i = 0; i < numVertices; i++) {
            for (auto edge : adyacencia[i]) {
                if (i < edge.destino) {
                    if (!primero) res += ",";
                    res += "{conexionNodo2Nodo\n";
                    res += "    nodoInicial           " + to_string(i) + "\n";
                    res += "    nodoFinal             " + to_string(edge.destino) + "\n";
                    res += "    aristaConexion        " + edge.idConexion + "\n";
                    res += "    tiempo                " + to_string(edge.tiempo) + "\n";
                    res += "    costo                 " + to_string(edge.costo) + "\n";
                    res += "  }";
                    primero = false;
                }
            }
        }
        res += "\n  }\n";
        return res;
    }

    void ejecutarDijkstra(int src, int dest) {
        if(src < 0 || src >= numVertices || dest < 0 || dest >= numVertices) {
            cout << "Nodos fuera de rango para ruta.\n";
            return;
        }
        vector<int> dist(numVertices, INT_MAX);
        vector<int> padre(numVertices, -1);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        dist[src] = 0;
        pq.push({0, src});

        while(!pq.empty()) {
            int u = pq.top().second;
            int d = pq.top().first;
            pq.pop();

            if (d > dist[u]) continue;

            for(const auto& edge : adyacencia[u]) {
                int v = edge.destino;
                if (dist[u] + edge.costo < dist[v]) {
                    dist[v] = dist[u] + edge.costo;
                    padre[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        if(dist[dest] == INT_MAX) {
            cout << "No existe una ruta transitable entre el nodo " << src << " y el nodo " << dest << "\n";
            return;
        }

        cout << "\n------------------------------------\n";
        cout << "   Ruta optima del grafo       \n";
        cout << "------------------------------------\n";
        cout << "Costo total de la trayectoria: " << dist[dest] << "\n";
        cout << "Camino a seguir: ";
        vector<int> camino;
        for(int v = dest; v != -1; v = padre[v]) camino.push_back(v);
        for(int i = camino.size() - 1; i >= 0; i--) {
            cout << camino[i] << (i == 0 ? "" : " -> ");
        }
        cout << "\n------------------------------------\n";
    }
};
#endif