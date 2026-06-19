#include "Gres.h"
#include "CalculadoraArch.h"
#include <iostream>
#include <string>
using namespace std;

int main(){
    int op, archivo; // op maneja la operación, archivo maneja el formato
    double n, m;     // Cambiado a double para que coincida con la calculadora<double>
    string ruta_carpeta, nombre_archivo;

    cout << "Ingresa los valores a calcular\n";
    cout << "Ingresa el primer valor: ";
    cin >> n;
    cout << "Ingresa el segundo valor: ";
    cin >> m;
    
    calculadora<double> miCalcu; // Template especificado correctamente

    cout << "\n¿Que operacion deseas realizar?\n";
    cout << "(1)-Suma (2)-Resta (3)-multiplicar (4)-dividir\nSelecciona: ";
    cin >> op;

    switch (op) {
        case 1:
            miCalcu.suma(n, m);
            break;
        case 2: // CORRECCIÓN: ':' en lugar de ';'
            miCalcu.resta(n, m);
            break;
        case 3:
            miCalcu.multiplicacion(n, m);
            break;
        case 4:
            miCalcu.division(n, m);
            break;
        default:
            cout << "Ingresa una opción correcta\n";
            return 1; // Termina el programa si la operación no es válida
    }

    cout << "\nEl resultado de la operacion es: " << miCalcu.res << endl;

    //  LUGAR DE GUARDADO 
    cout << "\n--- CONFIGURACIÓN DE GUARDADO ---" << endl;
    cout << "Introduce la ruta de la carpeta (ej. /home/usuario/ o C:/carpeta/ ).\nSi lo deseas en la carpeta raíz del programa escribe './': ";
    cin >> ruta_carpeta;
    cout << "Introduce el nombre del archivo (sin extension): ";
    cin >> nombre_archivo;

    string ruta_base = ruta_carpeta + nombre_archivo;

    // FORMATO DE ARCHIVO
    cout << "\n¿En qué formato deseas guardar el archivo?" << endl;
    cout << "1. Texto Plano (.TXT)" << endl;
    cout << "2. Formato JSON (.JSON)" << endl;
    cout << "3. Formato XML (.XML)" << endl;
    cout << "4. Formato Excel (.XLSX)" << endl;
    cout << "Selecciona una opción (1-4): ";
    cin >> archivo;

    switch(archivo) {
        case 1:
            guardarTXT(n, m, miCalcu.res, ruta_base + ".TXT");
            break;
        case 2:
            guardarJSON(n, m, miCalcu.res, ruta_base + ".JSON");
            break;
        case 3:
            guardarXML(n, m, miCalcu.res, ruta_base + ".XML");
            break;
        case 4:
            guardarXLSX(n, m, miCalcu.res, ruta_base + ".XLSX");
            break;
        default:
            cout << "Opción de archivo no válida. Los datos no se guardaron." << endl;
            break;
    }

    return 0;
}