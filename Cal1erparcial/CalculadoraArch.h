#ifndef CALCULADORAARCH_H
#define CALCULADORAARCH_H
#include <iostream>
using namespace std;

template <typename T>
class calculadora {
public: // CORRECCIÓN: Todo debe ser público para poder usarse en el main
    T res;  // CORRECCIÓN: Tipo T para admitir decimales si el template es double o float

    // CORRECCIÓN: Se eliminó el template redundante de aquí adentro
    void suma (T num1, T num2){
        this->res = num1 + num2;
    }
    
    void resta(T num1, T num2){
        this->res = num1 - num2;
    }

    void multiplicacion (T num1, T num2){
        this->res = num1 * num2;
    }

    void division (T num1, T num2){
        if (num2 != 0){
            this->res = num1 / num2;
        } else {
            cout << "Error: No se puede dividir entre cero" << endl;
        }
    }
};
#endif