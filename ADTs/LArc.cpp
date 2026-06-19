#include "LArc.h"
#include <iostream>
#include <fstream>
#include <list>
#include <string>
using namespace std;
list<int> lista;
    bool LA::LLeerarchivo(std::string AN){
        ifstream datos(AN);
        if(datos.is_open()){
               int numero;
cout<<"Contenido del archivo y la lista:"<<endl;
    while(datos >> numero)
    {
        cout<<numero<<endl;
        lista.push_back(numero);
    }
            datos.close();
            return true;
        }else{
            cout<<"No se pudo abrir el archivo"<<endl;
            return false;
        }
    }
    void LA::Lgrabar(string NT){
NT+=".txt";
        ofstream Des(NT);
list<int> aux=lista;
if(Des.is_open()){
    while(!aux.empty())
    {
        Des<<aux.front()<<endl;
        aux.pop_front();
    }
    Des.close();
}else{
    cout<<"No se pudo abrir el archivo"<<endl;
}
}
void LA::LgrabarH(string NT){
NT+=".html";
        ofstream DesH(NT);

if(DesH.is_open()){
    list<int> aux=lista;
DesH<<"<html>"<<endl;
DesH<<"<body>"<<endl;
    while(!aux.empty())
    {
        DesH<<"<h1>"<<aux.front()<<"</h1>"<<endl;
        aux.pop_front();
    }
    DesH<<"</body>"<<endl;
    DesH<<"</html>"<<endl;
    DesH.close();
}else{
    cout<<"No se pudo abrir el archivo"<<endl;
}
}
void LA::LgrabarC(string NT){
NT+=".csv";
        ofstream DesC(NT);

if(DesC.is_open()){
    list<int> aux=lista;
    while(!aux.empty())
    {
        DesC<<aux.front()<<endl;
        aux.pop_front();
            if(!aux.empty()){
                DesC<<",";
            }
    }
    DesC.close();
}else{
    cout<<"No se pudo abrir el archivo"<<endl;
}
}
void LA::LgrabarJ(string NT){
NT+=".json";
        ofstream DesJ(NT);

if(DesJ.is_open()){
    list<int> aux=lista;
    DesJ<<"{"<<endl;
    while(!aux.empty())
    {
        DesJ<<aux.front()<<", "<<endl;
        aux.pop_front();
    }
    DesJ<<"}"<<endl;
    DesJ.close();
}else{
    cout<<"No se pudo abrir el archivo"<<endl;
}
}    

