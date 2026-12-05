#include "historialmatricula.h"
#include <string>

using namespace std;

HistorialMatriculas::HistorialMatriculas(string dni, string asignatura,string tipoMovimiento, string fecha){
    this->dni = dni;
    this->asignatura = asignatura;
    this-> tipoMovimiento = tipoMovimiento;
    this->fecha = fecha;
}

string HistorialMatriculas::getDni() const{
    return this->dni;
}

string HistorialMatriculas::getAsignatura() const{
    return this->asignatura;
}

string HistorialMatriculas::getTipoMovimiento() const{
    return this->tipoMovimiento;
}

string HistorialMatriculas::getFecha() const{
    this->fecha;
}

string HistorialMatriculas::mostrar() const{
    


}