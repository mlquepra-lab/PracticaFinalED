
#include <string>
#include <cctype>
#include <vector>
#include <iostream>
#include "estudiante.h"
#include "utils.h"
using namespace std;

Estudiante::Estudiante(const string& dni, const string& nombre, const string& apellidos) {
    setId(dni);
    setNombre(nombre);
    setApellidos(apellidos);
}

Estudiante::Estudiante(istream &is){
    is >> *this;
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
void Estudiante::setId(const string& i) {
    id = "";    // Si el DNI no es válido, el id queda vacío (no conserva el anterior)

    if (i.length() == 9) {
        bool valido = true;

        for (int j = 0; j < 8 && valido; j++) {
            if (i[j] < '0' || i[j] > '9') {
                valido = false;
            }
        }

        if (valido) {
            int num = stoi(i.substr(0, 8));
            char letra = i[8];

            // Si la letra está en minúscula, la pasamos a mayúscula
            if (letra >= 'a' && letra <= 'z') {
                letra -= 32;
            }

            string letras = "TRWAGMYFPDXBNJZSQVHLCKE";

            if (letra == letras[num % 23]) {
                id = i;
                id[8] = letra;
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

// * Implementar << y >> 
istream& operator>>(istream &is, Estudiante &es){
    string linea;
    string aux;
    size_t i=0;
    const size_t PALABRAS_MINIMAS=3;
    bool coma=false;

    getline(is >> ws, linea);
    vector<string> palabras = extraerPalabras(linea);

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

    // Sin coma, o con la coma en la última palabra: no queda DNI
    if (!coma || i >= palabras.size()) {
        es.setApellidos("");
        es.setNombre("");
        es.setId("");
        return is;
    }

    if(!aux.empty()){
        aux.pop_back();
    }
    es.setApellidos(aux);
    
    aux="";
    while(i<palabras.size()-1){
        aux+=palabras[i];
        aux+=" ";
        i++;
    }
    if(!aux.empty()){
        aux.pop_back();
    }
    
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
