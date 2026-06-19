#include "CArc.h"
#include <iostream>
#include <fstream>
#include <queue>
#include <string>
using namespace std;
queue<int> cola;
    void CA::hola(){
    }
    bool CA::Leerarchivo(std::string AN){
        ifstream datos(AN);
        if(datos.is_open()){
               int numero;
cout<<"Contenido del archivo y la cola:"<<endl;
    while(datos >> numero)
    {
        cout<<numero<<endl;
        cola.push(numero);
    }
            datos.close();
            return true;
        }else{
            cout<<"No se pudo abrir el archivo"<<endl;
            return false;
        }
    }
     void CA::grabar(string NT){
NT+=".txt";
        ofstream Des(NT);

if(Des.is_open()){
    queue<int> aux = cola;
    while(!aux.empty())
    {
        Des<<aux.front()<<endl;
        aux.pop();
    }
    Des.close();
}else{
    cout<<"No se pudo abrir el archivo"<<endl;
}
}
void CA::CgrabarH(string NT){
NT+=".html";
        ofstream DesH(NT);
if(DesH.is_open()){
      queue<int> aux = cola;
      DesH<<"<html>"<<endl;
        DesH<<"<body>"<<endl;
    while(!aux.empty())
    {
        DesH<<"<h1>"<<aux.front()<<"</h1>"<<endl;
        aux.pop();
    }
    DesH<<"</body>"<<endl;
    DesH<<"</html>"<<endl;
    DesH.close();
}else{
    cout<<"No se pudo abrir el archivo"<<endl;
}
}
void CA::CgrabarC(string NT){
NT+=".csv";
        ofstream DesC(NT);

if(DesC.is_open()){
    queue<int> aux = cola;
    while(!aux.empty())
    {
        DesC<<aux.front();
        aux.pop();
        if(!aux.empty())
            {
                DesC<<",";
            }
    }
    DesC.close();
}else{
    cout<<"No se pudo abrir el archivo"<<endl;
}
}
void CA::CgrabarJ(string NT){
NT+=".json";
        ofstream DesJ(NT);

if(DesJ.is_open()){
    queue<int> aux = cola;
    DesJ<<"{"<<endl;
    while(!aux.empty())
    {
        DesJ<<aux.front()<<","<<endl;
        aux.pop();
    }
    DesJ<<"}"<<endl;
    DesJ.close();
}else{
    cout<<"No se pudo abrir el archivo"<<endl;
}
}    

  

