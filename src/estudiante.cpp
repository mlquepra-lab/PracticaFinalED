#include <string>
#include <cctype>
#include <vector>
#include <iostream>
#include "estudiante.h"

using namespace std;

Estudiante::Estudiante(istream &is){
    is >> *this;
}

Estudiante::Estudiante(string i, string nom, string ap){
    id = setId(i);
    nombre = setNombre(nom);
    apellidos = setApellidos(ap);
}

string Estudiante::getId() const{
    return id;
}

string Estudiante::getNombre() const{
    return nombre;
}

string Estudiante::getApellidos() const{
    return apellidos;
}

string Estudiante::getNomCompleto() const{
    return nombre + " " + apellidos;
}

// ? VERIFICAR FUNCIONAMIENTO RESPECTO A LA IMPLEMENTACIÓN
void Estudiante::setId(const string &i) {

    id = "12345678Z";
    // Comprobar que no se pase un valor vacio o un dni no util
    if (!i.empty() && i.length() == 9) {

        int num = stoi(i.substr(0, 8));
        string letra = i.substr(8, 1);

        letra[0] = toupper(letra[0]);

        string letras = "TRWAGMYFPDXBNJZSQVHLCKE";


        // Comparar la letra obtenida con la correspondiente del dni
        if (letra == letras.substr(num % 23, 1)) {
            id = i;
            id[8] = letra[0];
        }
    }
}

// ? VERIFICAR FUNCIONAMIENTO RESPECTO A LA IMPLEMENTACIÓN
void Estudiante::setId(const string& i) {
    if (i.length() == 9) {
        bool valido = true;

        for (int j = 0; j < 8; j++) {
            if (!isdigit(i[j])) {
                valido = false;
            }
        }

        if (valido) {
            int num = stoi(i.substr(0, 8));
            string letra = i.substr(8, 1);

            letra[0] = toupper(letra[0]);

            string letras = "TRWAGMYFPDXBNJZSQVHLCKE";

            if (letra == letras.substr(num % 23, 1)) {
                id = i;
                id[8] = letra[0];
            }
        }
    }
}

void Estudiante::setNombre(const string& nom){

    nombre = "";

    if (!nom.empty()){
        vector<string> palabras = extraerPalabras(nom);
        nombre = transformarPalabras(palabras);
        if(nombre == "")
            nombre = "John";
    }
    else
        nombre = "John";
}

void Estudiante::setApellidos(const string& ap){
    if (!ap.empty()){
        vector<string> palabras = extraerPalabras(ap);
        apellidos = transformarPalabras(palabras);
        if(apellidos == "" || apellidos == "-")
            apellidos = "Doe -";
        else if(palabras.size() == 1)
            apellidos += " -";
    }
    else
        apellidos = "Doe -";
}


// ! Bug, Puede haber 2 con misma id
// * Solucion, Usar 2 set en la clase gestora.
// * No diferencia entre mayúsculas y minúsculas.
bool Estudiante::operator < (const Estudiante &otro) const
{
    bool menor = true;

    if(apellidos != otro.apellidos)
        menor =  (apellidos < otro.apellidos);
    else if(nombre != otro.nombre)
        menor = (nombre < otro.nombre);
    else 
        menor = (id < otro.id);

    return menor;
}

vector<string> Estudiante::extraerPalabras(const string& cadena)
{
    vector<string> palabras;
    string palabra = "";
    bool inicio = false;

    for(int i=0; i<cadena.size();i++) {
        if (cadena[i] == ' '){
            if(inicio) {
                palabras.push_back(palabra);
                inicio = false;
                palabra = "";
            }
                
        }
        if(cadena[i] != ' '){
            inicio=true;
            palabra += cadena[i];
        }
    }
    
    if(inicio)
        palabras.push_back(palabra);

    return palabras;

}

// * No funciona con tildes y ñs
void Estudiante::procesarPalabra(string& palabra)
{
    if (!palabra.empty()){
        if(palabra[0]>='a' && palabra[0]<='z')
            palabra[0] -= 32;
        for(int i=1;i<palabra.size();i++){
            if(palabra[i]>='A' && palabra[i]<='Z')
                palabra[i] += 32;
        }       
    }

}

string Estudiante::transformarPalabras(vector<string> &palabras)
{
    string cadena="";
    for(int i=0;i<palabras.size();i++){
        procesarPalabra(palabras[i]);
        cadena += palabras[i];
        cadena += " ";
    }
    if(!cadena.empty())
        cadena.pop_back();

    return cadena;
}

// * Implementar << y >> 
istream& operator>>(istream &is, Estudiante &es){
    string linea;
    string aux;
    int i=0;
    const int PALABRAS_MINIMAS=3;
    bool coma=false;

    getline(is >> ws, linea);
    vector<string> palabras = es.extraerPalabras(linea);

    //Retornamos flujo si el número de palabras no es suficiente
    if(palabras.size()<PALABRAS_MINIMAS){
        es.setApellidos("");
        es.setNombre("");
        es.setId("");
        return is;
    }
        
    
    aux="";
    while (i < palabras.size() && !coma){
        if(palabras[i].back() == ','){
            palabras[i].pop_back();
            coma=true;
        }
        if(!palabras[i].empty()) {
            aux+=palabras[i];
            aux+=" ";
        }

        i++;
    }
    if(!aux.empty())
        aux.pop_back();

    es.setApellidos(aux);
    
    aux="";
    while(i<palabras.size()-1){
        aux+=palabras[i];
        aux+=" ";
        i++;
    }
    if(!aux.empty())
        aux.pop_back();
    es.setNombre(aux);

    es.setId(palabras[i]);
    
    return is;

}


ostream& operator<<(ostream &os, const Estudiante &es){

    os << es.apellidos;
    os << ",";
    os << " ";
    os << es.nombre;
    os << " ";
    os << es.id;

    return os;
}
