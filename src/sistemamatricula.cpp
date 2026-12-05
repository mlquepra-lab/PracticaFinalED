#include "sistemamatricula.h"
#include <utility>
#include <string>
#include <iostream>

using namespace std;


// ! dni tiene que seguir el formato, sino puede ser dni != id.
bool SistemaMatriculas::darAltaEstudiante(string dni, const string& nombre, const string& apellidos){
    
    bool result = false;
    Estudiante nuevo(dni, nombre, apellidos);
    // Pongo dni = id para que lo formate y sean equivalentes
    dni = nuevo.getId();

    if (!dni.empty() && estudiantes.find(dni) == estudiantes.end()) {
        pair<string,Estudiante> estudiante = make_pair(dni, nuevo);

        estudiantes.insert(estudiante);

        result = true;
    } 

    return result;
}

bool SistemaMatriculas::darBajaEstudiante(const string& dni){

    bool result = false;

    if(estudiantes.find(dni) != estudiantes.end()){
        // Eliminar al estudiante del sistema
        for(auto it = matriculas.begin(); it != matriculas.end(); it++){
            it->second.erase(dni);
        }
        estudiantes.erase(dni);

        result = true;
    }

    return result;
}

bool SistemaMatriculas::crearAsignatura(const string& asig){

    bool result = false;

    if(asignaturas.find(asig) == asignaturas.end()){
        // ? Depende de implementación de asignatura
        asignaturas.insert(asig);
        result = true;
    }

    return result;
}

bool SistemaMatriculas::eliminarAsignatura(const string& asig){

    bool result = false;

    if(asignaturas.find(asig) != asignaturas.end()){
        // Eliminar al estudiante del sistema
        matriculas.erase(asig);
        asignaturas.erase(asig);
        result = true;
    }

    return result;
}

bool SistemaMatriculas::matricularEstudiante(const string& asig, const string& dni){
    
    bool result = false;
    bool no_introducida = false;
    // Si esta dado de alta
    if((estudiantes.find(dni) != estudiantes.end())){
        
        // Busca la asignatura, si existe y no esta en matriculas la introduce
        if(matriculas.find(asig) == matriculas.end() && asignaturas.find(asig) != matriculas.end())
            matriculas.insert(make_pair(asig,set<string>()));

        // Asigna un iterador a la asignatura 
        map<string, set<string>>::iterator it = matriculas.find(asig);


        // Si la asignatura está le añade el estudiante
        if(it != matriculas.end()){

            if (it->second.find(dni) == it->second.end()) {
                it->second.insert(dni);
                result = true;
            } 
        } 
    }

    return result;
}

bool SistemaMatriculas::desmatricularEstudiante(const string& asig, const string& dni){
    
    bool result = false;

    if((estudiantes.find(dni) != estudiantes.end())){

        map<string, set<string>>::iterator  it = matriculas.find(asig);

        if(it != matriculas.end()){
            if(it->second.find(dni) != it->second.end()){
                it->second.erase(dni);
                result = true;
            }
        } 
    }

    return result;
}


// * REVISAR TODOS ESTOS MÉTODOS
void SistemaMatriculas::listarEstudiantes() const{
    for(auto it = estudiantes.begin(); it != estudiantes.end(); it++){
        cout << it->second << endl;
    }
}

void SistemaMatriculas::listarAsignaturas() const{
    for(auto it = asignaturas.begin(); it != asignaturas.end(); it++){
        cout << it << endl;
    }
}

void SistemaMatriculas::listarAsigEstudiante(const string& dni) const{
    cout << "El alumno con el dni: " << dni << endl;

    for(auto it = matriculas.begin(); it != matriculas.end(); it++){
        if(it->second.find(dni) != it->second.end()){
            cout << it->first << endl;
        }
    }
}

// * Implementar << y >> 
// * FORMATO ¿? 
istream& operator>>(istream &is, SistemaMatriculas &es){

}

