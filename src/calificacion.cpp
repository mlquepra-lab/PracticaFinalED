#include "calificacion.h"
#include <string>

using namespace std;

Calificacion::Calificacion(string dni, string asignatura, float nota, string convocatoria) {
    this->dni = dni;
    this->asignatura = asignatura;
    this->nota = nota;
    this->convocatoria = convocatoria;
}

string Calificacion::getDni() const {
    return this->dni;
}

string Calificacion::getAsignatura() const {
    return this->asignatura;
}

float Calificacion::getNota() const {
    return this->nota;
}

string Calificacion::getConvocatoria() const {
    return this->convocatoria;
}

void Calificacion::setNota(float nota) {
    this->nota = nota;
}

string Calificacion::mostrar() const {
    string aux = "DNI: " + dni + "\n";
    aux += "Asignatura: " + asignatura + "\n";
    aux += "Nota: " + to_string(nota) + "\n";
    aux += "Convocatoria: " + convocatoria + "\n";

    return aux;
}
