#include "PArch.h"
#include <iostream>
#include <fstream>
#include <stack>
#include <string>
using namespace std;
stack<int> pila;
    bool PA::PLeerarchivo(std::string AN){
        ifstream datos(AN);
        if(datos.is_open()){
               int numero;
cout<<"Contenido del archivo y la pila:"<<endl;
    while(datos >> numero)
    {
        cout<<numero<<endl;
        pila.push(numero);
    }
            datos.close();
        return true;
		}else{
            cout<<"No se pudo abrir el archivo"<<endl;
            return false;
        }
    }
    void PA::Pgrabar(string NT){
NT+=".txt";
        ofstream Des(NT);
stack<int> aux = pila;
if(Des.is_open()){
    while(!aux.empty())
    {
        Des<<aux.top()<<endl;
        aux.pop();
    }
    Des.close();
}else{
    cout<<"No se pudo abrir el archivo"<<endl;
}
}
void PA::PgrabarH(string NT){
NT+=".html";
        ofstream DesH(NT);

if(DesH.is_open()){
    stack<int> aux = pila;
    DesH<<"<html>"<<endl;
        DesH<<"<body>"<<endl;
    while(!aux.empty())
    {
        DesH<<"<h1>"<<aux.top()<<"</h1>"<<endl;
        aux.pop();
    }
    DesH<<"</body>"<<endl;
    DesH<<"</html>"<<endl;
    DesH.close();
}else{
    cout<<"No se pudo abrir el archivo"<<endl;
}
}
void PA::PgrabarC(string NT){
NT+=".csv";
        ofstream DesC(NT);

if(DesC.is_open()){
    stack<int> aux = pila;
    while(!aux.empty())
    {
        DesC<<aux.top()<<endl;
        aux.pop();
         if(!aux.empty()){
            DesC<<",";
        }
    }
    DesC.close();
}else{
    cout<<"No se pudo abrir el archivo"<<endl;
}
}
void PA::PgrabarJ(string NT){
NT+=".json";
        ofstream DesJ(NT);

if(DesJ.is_open()){
    stack<int> aux = pila;
    DesJ<<"{"<<endl;
    while(!aux.empty())
    {
        DesJ<<aux.top()<<", "<<endl;
        aux.pop();
    }
    DesJ<<"}"<<endl;
    DesJ.close();
}else{
    cout<<"No se pudo abrir el archivo"<<endl;
}
}    

