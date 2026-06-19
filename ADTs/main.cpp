#include <iostream>
#include "CArc.h"
#include "PArch.h"
#include "LArc.h"
#include <fstream>
using namespace std;
int main (){
cout<<"Que tipo de ADT desea usar?"<<endl;
cout<<"1. Cola"<<endl;
cout<<"2. Pila"<<endl;
cout<<"3. Lista"<<endl;
int op;
cin>>op;
switch (op)
{
case 1:
{
 CA Ca;
    string Nom;
    cout<<"Nombre del archivo"<<endl;
    cin>>Nom;
    bool tinue= Ca.Leerarchivo(Nom);
    if(tinue==true){
    cout<<"Ingrese el nombre del archivo donde guardaremos la cola (sin extension)"<<endl;
string NomDes;
cin>>NomDes;
    Ca.grabar(NomDes);
    Ca.CgrabarH(NomDes);
    Ca.CgrabarC(NomDes);
    Ca.CgrabarJ(NomDes);
   }
}
      break;
case 2:
{
    PA PA;
    string Nom;
    cout<<"Nombre del archivo"<<endl;
    cin>>Nom;
    bool tinue= PA.PLeerarchivo(Nom);
    if(tinue==true){
    cout<<"Ingrese el nombre del archivo donde guardaremos la pila (sin extension)"<<endl;
string NomDes;
cin>>NomDes;
    PA.Pgrabar(NomDes);
    PA.PgrabarH(NomDes);
    PA.PgrabarC(NomDes);
    PA.PgrabarJ(NomDes);
} 
}
    break;
case 3:
{
    LA LA;
    string Nom;
    cout<<"Nombre del archivo"<<endl;
    cin>>Nom;
      bool tinue= LA.LLeerarchivo(Nom);
        if(tinue==true){
    cout<<"Ingrese el nombre del archivo donde guardaremos la lista (sin extension)"<<endl;
string NomDes;
cin>>NomDes;
    LA.Lgrabar(NomDes);
    LA.LgrabarH(NomDes);
    LA.LgrabarC(NomDes);
    LA.LgrabarJ(NomDes);
}
}
    break;

default: cout<<"Opcion no valida"<<endl;
    break;
}
    return 0;
}