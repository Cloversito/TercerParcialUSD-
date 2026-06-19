#ifndef GRES_H
#define GRES_H

#include <iostream>
#include <fstream>
#include <string> // Añadido para soportar las rutas personalizadas
using namespace std;

//las declaraciones vacías que no tenían template y causaban conflicto.

template <typename T>
void guardarXML(T dato1, T dato2, T res, string ruta){
    ofstream historial;
    historial.open(ruta);
    if(historial.is_open()){
        historial << "Valores de los datos \n"; // CORRECCIÓN: ';' en lugar de ':'
        historial << "Dato 1: " << dato1 << "\n";
        historial << "Dato 2: " << dato2 << "\n";
        historial << "La operación que se realizo es: Resultado General\n";
        historial << "Resultado: " << res << "\n";
        historial.close();
        cout << "Se guardaron los datos en XML de forma exitosa.\n"; // CORRECCIÓN: << añadido
    } else {
        cout << "Error al abrir el historial XML\n";
    }
}

template <typename T>
void guardarJSON(T dato1, T dato2, T res, string ruta){
    ofstream historial;
    historial.open(ruta);
    if(historial.is_open()){
        historial << "Valores de los datos \n";
        historial << "Dato 1: " << dato1 << "\n";
        historial << "Dato 2: " << dato2 << "\n";
        historial << "Resultado: " << res << "\n";
        historial.close();
        cout << "Se guardaron los datos en JSON de forma exitosa.\n";
    } else {
        cout << "Error al abrir el historial JSON\n";
    }
}

template <typename T> // CORRECCIÓN: Se agregó 'typename'
void guardarTXT(T dato1, T dato2, T res, string ruta){
    ofstream historial;
    historial.open(ruta);
    if(historial.is_open()){
        historial << "Valores de los datos \n";
        historial << "Dato 1: " << dato1 << "\n";
        historial << "Dato 2: " << dato2 << "\n";
        historial << "Resultado: " << res << "\n";
        historial.close();
        cout << "Se guardaron los datos en TXT de forma exitosa.\n";
    } else {
        cout << "Error al abrir el historial TXT\n";
    }
}

template <typename T>
void guardarXLSX(T dato1, T dato2, T res, string ruta){
    ofstream historial;
    historial.open(ruta);
    if(historial.is_open()){
        historial << "Valores de los datos \n";
        historial << "Dato 1: " << dato1 << "\n";
        historial << "Dato 2: " << dato2 << "\n";
        historial << "Resultado: " << res << "\n";
        historial.close();
        cout << "Se guardaron los datos en XLSX de forma exitosa.\n";
    } else {
        cout << "Error al abrir el historial XLSX\n";
    }
}
#endif