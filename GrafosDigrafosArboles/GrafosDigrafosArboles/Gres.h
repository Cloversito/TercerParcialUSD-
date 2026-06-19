#ifndef GRES_H
#define GRES_H

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Guarda el estado de cualquier estructura con el formato custom rígido
void registrarHistorial(string tipoEstructura, int totalVerts, int totalAristas, string rutasFormateadas, string ruta) {
    ofstream historial(ruta, ios::app);
    if(historial.is_open()){
        historial << "Tipo: " << tipoEstructura << "\n";
        historial << "Nodos: " << totalVerts << "\n";
        historial << "Aristas: " << totalAristas << "\n";
        historial << rutasFormateadas; 
        historial << "--------------------------------------\n\n";
        historial.close();
    } else {
        cout << "Error al abrir el archivo de guardado.\n";
    }
}

// Sobrecarga para mensajes del sistema
void registrarHistorial(string evento, string mensaje, string ruta) {
    ofstream historial(ruta, ios::app);
    if(historial.is_open()){
        historial << "--- " << evento << " ---\n";
        historial << mensaje << "\n";
        historial << "--------------------------------------\n\n";
        historial.close();
    }
}

#endif