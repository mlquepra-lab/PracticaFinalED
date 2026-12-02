#include <string>
#include <cctype>
#include "estudiante.h"

using namespace std;

Estudiante::Estudiante(string& dni, string& nombre, string& apellidos){
    setDni(dni);
    setNombre(nombre);
    setApellidos(apellidos);
}

pair<unsigned,char> Estudiante::getDni() const{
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

void Estudiante::setDni(string& dni) {

    // Comprobar que no se pase un valor vacio o un dni no util
    if (!dni.empty() && dni.length() == 9) {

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

void Estudiante::setNombre(const string& nombre){
    if (!nombre.empty() && nombre.length() >= 3){
        this->nombre = nombre;
    }
}

void Estudiante::setApellidos(const string& apellidos){
    if (!apellidos.empty()){
        this->apellidos = apellidos;
    }
}
