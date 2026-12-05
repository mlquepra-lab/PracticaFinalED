#include "sistemamatricula.h"
#include <utility>
#include <string>


using namespace std;

void SistemaMatriculas::darAltaEstudiante(pair<unsigned,char> dni, string& nombre, string& apellidos){
    
    if (estudiantes.find(dni) == estudiantes.end()) {
        Estudiante nuevo(dni, nombre, apellidos);

        auto estudiante = make_pair(dni, nuevo);

        estudiantes.insert(estudiante);
    } else{
        cout << "Ya existe ese estudiante." << endl;
    }
}

void SistemaMatriculas::darBajaEstudiante(pair<unsigned,char> dni){
    if(estudiantes.find(dni) != estudiantes.end()){
        // Eliminar al estudiante del sistema
        for(auto it = matriculas.begin(); it != matriculas.end(); it++){
            it->second.erase(dni);
        }
        estudiantes.erase(dni);
    }else{
        cout << "No se ha encontrado al estudiante." << endl;
    }
}

void SistemaMatriculas::crearAsignatura(const string& asig){
    if(asinaturas.find(asig) == asinaturas.end()){
        asignaturas.insert(asig);
    }else{
        cout << "Ya existe esa asignatura." << endl;
    }
}

void SistemaMatriculas::eliminarAsignatura(const string& asig){
    if(asinaturas.find(asig) != asinaturas.end()){
        // Eliminar al estudiante del sistema
        matriculas.erase(asig);
        asinaturas.erase(asig);
    }else{
        cout << "No se ha encontrado la asignatura." << endl;
    }
}

void SistemaMatriculas::matricularEstudiante(const string& asig, const pair<unsigned,char>& dni){
    if((estudiantes.find(dni) != estudiantes.end())){
        
        auto it = matriculas.find(asig);

        if(it != matriculas.end()){

            if (it->second.find(dni) == it->second.end()) {
                it->second.insert(dni);

            } else{
                cout << "El estudiante ya esta matriculado." << endl;
            }

        } else{
            cout << "No existe la asignatura" << endl;
        }

    } else{
        cout << "No existe el estudiante" << endl;
    }
}

void SistemaMatriculas::desmatricularEstudiante(const string& asig, const pair<unsigned,char>& dni){
    if((estudiantes.find(dni) != estudiantes.end())){

        auto it = matriculas.find(asig);

        if(it != matriculas.end()){

            it->second.erase(dni);

        } else{
            cout << "No existe la asignatura" << endl;
        }

    } else{
        cout << "No existe el estudiante" << endl;
    }
}
