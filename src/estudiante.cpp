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

// ! TERMINAR
string Estudiante::limpiarEspacios(const string& cadena)
{
    string limpio = cadena;
    int contador=0;
    while (contador < limpio.size()) {
        if(limpio[contador] == ' ') {
            for (int aux=contador;aux<(limpio.size()-1);aux++)
                limpio[aux]=limpio[aux+1];
            contador--;
        }
        contador++;
    }   

    return limpio;
}