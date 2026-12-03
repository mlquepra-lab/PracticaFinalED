#include <string>
#include <cctype>
#include "estudiante.h"

using namespace std;

Estudiante::Estudiante(string& i, string& nom, string& ape){
    setId(dni);
    setNombre(nombre);
    setApellidos(apellidos);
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
        apellidos = "Doe";
}

// ! REVISAR IMPLEMENTACIÓN
bool operator < (const Estudiante &otro) const
{
    // * Doy por hecho cadenas limpias
    bool menor = false;
    if (!menor && nombre < otro.nombre)
        menor = true;
    else if (!menor && apellido1 < otro.apellido1 && !menor)
        menor = true;
    else if (!menor && apellido2 < otro.apellido2 && !menor)
        menor = true;
    else if (!menor && id < otro.id && !menor)
        menor = true;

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
    int palabras_necesarias=4;
    getline(is >> ws, linea);
    vector<string> palabras = es.extraerPalabras(linea);

    //Retornamos flujo si el número de palabras no es suficiente
    if(palabras.size()<4)
        return is;
    
    es.apellido1=palabras[0];
    es.apellido2=palabras[1];
    
    es.nombre="";
    for(int i=2;i<palabras.size()-1;i++){
        if (i>2)
            es.nombre+=" "; 
        es.nombre+=palabras[i];
        
    }

    es.id=palabras[palabras.size()-1];
    
    return is;

}


ostream& operator<<(ostream &os, const Estudiante &es){
    Dictionary::const_iterator it;

    for(it = dic.begin(); it != dic.end(); it++){
        os << *it;
        os << "\n";
    }

    return os;
}
