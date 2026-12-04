#include <string>
#include <cctype>
#include "estudiante.h"

using namespace std;

Estudiante::Estudiante(std::istream &is){
    is >> *this;
}

String Estudiante::getId() const{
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


// ! MODIFICAR 
void Estudiante::setId(string &i) {

    // Comprobar que no se pase un valor vacio o un dni no util
    if (!i.empty() && i.length() == 9) {

        int num = stoi(dni.substr(0, 8));
        string letra = dni.substr(8, 1);

        letra[0] = toupper(letra[0]);

        string letras = "TRWAGMYFPDXBNJZSQVHLCKE";

        if (letra == letras.substr(num % 23, 1)) {
            this->dni = dni;
            this->dni[8] = letra[0];
        }
    }
}

void Estudiante::setNombre(const string& nom){
    if (!nom.empty())
        nombre = nom;
    else
        nombre = "John";
}

void Estudiante::setApellidos(const string& ap){
    if (!ap.empty())
        this->apellidos = ap;
    else
        apellidos = "Doe -";
}

// * No diferencia entre mayúsculas y minúsculas.
bool operator < (const Estudiante &otro) const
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

std::vector<string> Estudiante::extraerPalabras(const string& cadena)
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

// * Implementar << y >> 
istream& operator>>(istream &is, Estudiante &es){
    string linea;
    int i=0;
    const int PALABRAS_MINIMAS=3;
    bool coma=false;

    getline(is >> ws, linea);
    vector<string> palabras = es.extraerPalabras(linea);

    //Retornamos flujo si el número de palabras no es suficiente
    if(palabras.size()<PALABRAS_MINIMAS)
        return is;
    
    es.apellidos="";
    while (i < palabras.size() && !coma){
        if(palabras[i].back() == ','){
            palabras[i].pop_back();
            coma=true;
        }
        if(!palabras[i].empty()) {
            es.apellidos+=palabras[i];
            es.apellidos+=" ";
        }

        i++;
    }

    es.apellidos.pop_back();
    
    es.nombre="";
    while(i<palabras.size()-1){
        es.nombre+=palabras[i];
        es.nombre+=" ";
        i++;
    }

    es.nombre.pop_back();

    es.id=palabras[i];
    
    return is;

}


ostream& operator<<(ostream &os, const Estudiante &es){

    os << es.apellido1;
    os << " ";
    os << es.apellido2;
    os << " ";
    os << es.nombre;
    os << " ";
    os << es.id;

    return os;
}
