#ifndef ARBOLES_H
#define ARBOLES_H
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

struct Nodo {
    int valor;
    string idArista; 
    int tiempo;
    int costo;
    Nodo* izq;
    Nodo* der;
    Nodo(int v, string id, int t, int c) : valor(v), idArista(id), tiempo(t), costo(c), izq(nullptr), der(nullptr) {}
};

class Arbol {
public:
    Nodo* raiz;
    int numNodos;

    Arbol() {
        raiz = nullptr;
        numNodos = 0;
    }

    Nodo* insertarRec(Nodo* nodo, int valor, string id, int t, int c) {
        if (nodo == nullptr) {
            numNodos++;
            return new Nodo(valor, id, t, c);
        }
        if (valor < nodo->valor) nodo->izq = insertarRec(nodo->izq, valor, id, t, c);
        else if (valor > nodo->valor) nodo->der = insertarRec(nodo->der, valor, id, t, c);
        return nodo;
    }

    void insertar(int valor, string id, int t, int c) {
        raiz = insertarRec(raiz, valor, id, t, c);
    }

    void generarAleatorio(int cantidad) {
        for(int i = 0; i < cantidad; i++) {
            insertar(rand() % 100, "arb" + to_string(i), (rand() % 10) + 1, (rand() % 50) + 10); 
        }
    }

    void preordenCustomRec(Nodo* nodo, Nodo* padre, string& res, bool& primero) {
        if (nodo != nullptr) {
            if (padre != nullptr) {
                if (!primero) res += ",";
                res += "{conexionNodo2Nodo\n";
                res += "    nodoInicial           " + to_string(padre->valor) + "\n";
                res += "    nodoFinal             " + to_string(nodo->valor) + "\n";
                res += "    aristaConexion        " + nodo->idArista + "\n";
                res += "    tiempo                " + to_string(nodo->tiempo) + "\n";
                res += "    costo                 " + to_string(nodo->costo) + "\n";
                res += "  }";
                primero = false;
            }
            preordenCustomRec(nodo->izq, nodo, res, primero);
            preordenCustomRec(nodo->der, nodo, res, primero);
        }
    }

    string obtenerCaminosFormatoCustom() {
        string res = "rutas:\n  conjunto de conecciones\n  {";
        bool primero = true;
        preordenCustomRec(raiz, nullptr, res, primero);
        res += "\n  }\n";
        return res;
    }
};
#endif