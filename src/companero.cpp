#include "companero.h"
#include <string>

using namespace std;

Companero::Companero(string dni, string nombre, int asignaturasCompartidas) {
    this->dni = dni;
    this->nombre = nombre;
    this->asignaturasCompartidas = asignaturasCompartidas;
}

string Companero::getDni() const {
    return this->dni;
}

string Companero::getNombre() const {
    return this->nombre;
}

int Companero::getAsignaturasCompartidas() const {
    return this->asignaturasCompartidas;
}

string Companero::mostrar() const {
    string aux = "DNI: " + dni + "\n";
    aux += "Nombre: " + nombre + "\n";
    aux += "Asignaturas compartidas: " + to_string(asignaturasCompartidas) + "\n";

    return aux;
}
