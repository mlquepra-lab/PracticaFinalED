#include "sistemamatricula.h"
#include <utility>
#include <string>


using namespace std;

// ? No se si void y devolver un comentario es mejor que hacerlo booleano y devolver
// ? true si se ha hecho con exito y false en caso contrario

bool SistemaMatriculas::darAltaEstudiante(const string& dni, const string& nombre, const string& apellidos)    
    bool result = false;

    if (estudiantes.find(dni) == estudiantes.end()) {
        Estudiante nuevo(dni, nombre, apellidos);

        auto estudiante = make_pair(dni, nuevo);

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

    if((estudiantes.find(dni) != estudiantes.end())){
        
        auto it = matriculas.find(asig);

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

        auto it = matriculas.find(asig);

        if(it != matriculas.end()){

            int correcto = it->second.erase(dni)

            if (correcto == 1) {
                result = true;
            }

        } 
    }

    return result;
}

void SistemaMatriculas::listarEstudiantes() const{
    for(auto it = estudiantes.begin(); it != estudiantes.end(); it++){
        cout << it->second << endl;
    }
}

void SistemaMatriculas::listarAsignaturas() const{
    for(auto it = asignaturas.begin(); it != asignaturas.end(); it++){
        cout << *it << endl;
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
