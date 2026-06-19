#include "Gres.h"
#include "Grafos.h"
#include "Digrafos.h"
#include "Arboles.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <ctime>

using namespace std;

int main() {
    srand(time(0)); 

    string ruta_final = "historial.TXT";
    int opcionEstructura;
    bool continuarPrograma = true;

    // Punteros globales para la estructura
    Grafo* miGrafo = nullptr;
    Digrafo* miDigrafo = nullptr;
    Arbol* miArbol = nullptr;
    string tipoActivo = "Ninguno";

    //revisar si existe historial
    ifstream archivoCheck(ruta_final);
    if (archivoCheck.good()) {
        cout << "[i] Detectado archivo '" << ruta_final << "'. Reconstruyendo estructura...\n";
        string token;
        string tipoLeido = "";
        int nodosLeidos = 0;
        
        int nInicial = -1, nFinal = -1, t = 0, c = 0;
        string idA = "";

        while (archivoCheck >> token) {
            if (token == "Tipo:") {
                archivoCheck >> token;
                if (token == "Grafo") {
                    archivoCheck >> token; archivoCheck >> token; // Consumir "No" "Dirigido"
                    tipoLeido = "Grafo No Dirigido";
                } else if (token == "Digrafo") {
                    tipoLeido = "Digrafo";
                } else if (token == "Arbol") {
                    archivoCheck >> token; // Consumir "Binario"
                    tipoLeido = "Arbol Binario";
                }
                nInicial = -1; nFinal = -1;
            }
            else if (token == "Nodos:") {
                archivoCheck >> nodosLeidos;
                tipoActivo = tipoLeido;
                if (tipoActivo == "Grafo No Dirigido") {
                    delete miGrafo; miGrafo = new Grafo(nodosLeidos);
                } else if (tipoActivo == "Digrafo") {
                    delete miDigrafo; miDigrafo = new Digrafo(nodosLeidos);
                } else if (tipoActivo == "Arbol") {
                    delete miArbol; miArbol = new Arbol();
                }
            }
            else if (token == "nodoInicial") archivoCheck >> nInicial;
            else if (token == "nodoFinal") archivoCheck >> nFinal;
            else if (token == "aristaConexion") archivoCheck >> idA;
            else if (token == "tiempo") archivoCheck >> t;
            else if (token == "costo") {
                archivoCheck >> c;
                // Al llegar a costo, la conexión está completa: insertamos en el objeto activo
                if (tipoActivo == "Grafo No Dirigido" && miGrafo && nInicial != -1) {
                    miGrafo->agregarArista(nInicial, nFinal, idA, t, c);
                } else if (tipoActivo == "Digrafo" && miDigrafo && nInicial != -1) {
                    miDigrafo->agregarArista(nInicial, nFinal, idA, t, c);
                } else if (tipoActivo == "Arbol" && miArbol) {
                    miArbol->insertar(nFinal, idA, t, c); // En BST preorden reconstruye la topología exacta
                }
            }
        }
        archivoCheck.close();
        cout << "[+] Reconstrucción finalizada con éxito. Tipo activo: " << tipoActivo << "\n";
    } else {
        cout << "[i] No se encontró historial previo. Iniciando base de datos limpia.\n";
        registrarHistorial("SISTEMA", "Base de datos iniciada sin registros previos.", ruta_final);
    }


    do {
        cout << "\n--- ESTRUCTURA ACTUAL EN MEMORIA: " << tipoActivo << " ===\n";
        if (tipoActivo == "Grafo No Dirigido" && miGrafo) cout << miGrafo->obtenerCaminosFormatoCustom();
        else if (tipoActivo == "Digrafo" && miDigrafo) cout << miDigrafo->obtenerCaminosFormatoCustom();
        else if (tipoActivo == "Arbol" && miArbol) cout << miArbol->obtenerCaminosFormatoCustom() << "\n";

        cout << "\n--- MENÚ DE CONTROL ---\n";
        cout << "1. Modificar Estructura Actual (Agregar Conexión/Nodo)\n";
        cout << "2. Encontrar Ruta Más Óptima (Dijkstra)\n";
        cout << "3. Sobreescribir / Crear Nueva Estructura Aleatoria\n";
        cout << "4. Salir del Programa\n";
        cout << "Selecciona una opción: ";
        cin >> opcionEstructura;

        if (opcionEstructura == 4) {
            continuarPrograma = false;
            registrarHistorial("FIN DE SESIÓN", "El usuario cerró el sistema.", ruta_final);
            break;
        }

        switch(opcionEstructura) {
            case 1: { // modificar grafos/digrafos/arboles
                if (tipoActivo == "Ninguno") {
                    cout << "Error: No hay ninguna estructura cargada. Crea una primero (Opción 3).\n";
                    break;
                }
                int origen, destino, tiempo, costo;
                string idArista;

                if (tipoActivo == "Grafo No Dirigido") {
                    cout << "\n[Modificando Grafo] Origen y Destino (0 a " << miGrafo->numVertices-1 << "): "; cin >> origen >> destino;
                    cout << "Nombre de Arista: "; cin >> idArista;
                    cout << "Tiempo y Costo: "; cin >> tiempo >> costo;
                    miGrafo->agregarArista(origen, destino, idArista, tiempo, costo);
                    registrarHistorial(tipoActivo, miGrafo->numVertices, miGrafo->numAristas, miGrafo->obtenerCaminosFormatoCustom(), ruta_final);
                } 
                else if (tipoActivo == "Digrafo") {
                    cout << "\n[Modificando Digrafo] Origen y Destino (0 a " << miDigrafo->numVertices-1 << "): "; cin >> origen >> destino;
                    cout << "Nombre de Arco: "; cin >> idArista;
                    cout << "Tiempo y Costo: "; cin >> tiempo >> costo;
                    miDigrafo->agregarArista(origen, destino, idArista, tiempo, costo);
                    registrarHistorial(tipoActivo, miDigrafo->numVertices, miDigrafo->numAristas, miDigrafo->obtenerCaminosFormatoCustom(), ruta_final);
                } 
                else if (tipoActivo == "Arbol") {
                    cout << "\n[Modificando Árbol] Valor del nuevo nodo: "; cin >> destino;
                    cout << "Identificador de enlace: "; cin >> idArista;
                    cout << "Tiempo y Costo: "; cin >> tiempo >> costo;
                    miArbol->insertar(destino, idArista, tiempo, costo);
                    registrarHistorial(tipoActivo, miArbol->numNodos, miArbol->numNodos - 1, miArbol->obtenerCaminosFormatoCustom(), ruta_final);
                }
                break;
            }

            case 2: { // DIJKSTRA ruta optima
                if (tipoActivo != "Grafo No Dirigido" && tipoActivo != "Digrafo") {
                    cout << "Dijkstra no está disponible para la estructura activa actual.\n";
                    break;
                }
                int nodoA, nodoB;
                cout << "Introduce Nodo Origen: "; cin >> nodoA;
                cout << "Introduce Nodo Destino: "; cin >> nodoB;
                
                if (tipoActivo == "Grafo No Dirigido") miGrafo->ejecutarDijkstra(nodoA, nodoB);
                else miDigrafo->ejecutarDijkstra(nodoA, nodoB);
                break;
            }

            case 3: { // generar aletorio
                int subOp, v, e;
                cout << "\n¿Qué tipo de estructura deseas instanciar?\n1. Grafo No Dirigido\n2. Digrafo\n3. Árbol Binario\nSelecciona: ";
                cin >> subOp;
                
                if (subOp == 1) {
                    tipoActivo = "Grafo No Dirigido";
                    cout << "Cantidad de Vértices: "; cin >> v;
                    cout << "Cantidad de Aristas Aleatorias: "; cin >> e;
                    delete miGrafo; miGrafo = new Grafo(v); miGrafo->generarAleatorio(e);
                    registrarHistorial(tipoActivo, miGrafo->numVertices, miGrafo->numAristas, miGrafo->obtenerCaminosFormatoCustom(), ruta_final);
                } 
                else if (subOp == 2) {
                    tipoActivo = "Digrafo";
                    cout << "Cantidad de Vértices: "; cin >> v;
                    cout << "Cantidad de Arcos Aleatorios: "; cin >> e;
                    delete miDigrafo; miDigrafo = new Digrafo(v); miDigrafo->generarAleatorio(e);
                    registrarHistorial(tipoActivo, miDigrafo->numVertices, miDigrafo->numAristas, miDigrafo->obtenerCaminosFormatoCustom(), ruta_final);
                } 
                else if (subOp == 3) {
                    tipoActivo = "Arbol Binario";
                    cout << "Cantidad de Nodos Aleatorios: "; cin >> v;
                    delete miArbol; miArbol = new Arbol(); miArbol->generarAleatorio(v);
                    registrarHistorial(tipoActivo, miArbol->numNodos, miArbol->numNodos - 1, miArbol->obtenerCaminosFormatoCustom(), ruta_final);
                }
                break;
            }

            default:
                cout << "Opción inválida.\n";
                break;
        }

    } while(continuarPrograma);

    // Liberación de memoria
    delete miGrafo;
    delete miDigrafo;
    delete miArbol;
    return 0;
}