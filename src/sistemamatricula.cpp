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
string SistemaMatriculas::listarEstudiantes() const{
    ostringstream oss;
    for(auto it = estudiantes.begin(); it != estudiantes.end(); it++){
        oss << it->second;
        oss << '\n';
    }

    return oss.str();
}

string SistemaMatriculas::listarAsignaturas() const{
    ostringstream oss;
    for(auto it = asignaturas.begin(); it != asignaturas.end(); it++){
        oss << *it;
        oss << '\n';
    }

    return oss.str();
}

// * Implementar << y >> 
// * FORMATO ¿? 
istream& operator>>(istream &is, SistemaMatriculas &es){


    for(int i=0;i<asignaturas.size();i++) {
        //! IMPLEMENTACIÓN  << DE ASIGNATURA PORFA
    }




}




/*
    FORMATO PARA EL OPERADOR << y >>  

    Asignatura n_estudiantes
        estudiante 1 (Formato << estudiante normal)
        estudiante 2
        estudiante 3

    Asignatura2 n_estudiantes
        estudiante 1
        estudiante 2
        estudiante 3


    Y así (Se puede hacer sin lo del número y tal?) -> Usar tabuladores

*/