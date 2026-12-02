#ifndef SIS_MATRICULA
#define SIS_MATRICULA

#include "estudiante.h"
#include <iostream>
#include <set>
#include <string>
#include <map>

using namespace std;

class SistemaMatriculas{
    private:
        map<pair<unsigned,char>, Estudiante> estudiantes; // ID -> Estudiante
        set<Asignatura> asignaturas; // Asignaturas únicas
        map<string, set<pair<unsigned,char>>> matriculas; // Asignatura -> IDs estudiante
    
    public:

     // Posible cambio a nombre como un pair<string,string>
        void darAltaEstudiante(const pair<unsigned,char>& dni, const string& nombre, const string& apellidos);
        
        void darBajaEstudiante(const pair<unsigned,char>& dni);

        void crearAsignatura(const string& asig);

        void eliminarAsignatura(const string& asig);

        void matricularEstudiante(const string& asig, const pair<unsigned,char>& dni);

        void desmatricularEstudiante(const string& asig, const pair<unsigned,char>& dni);

        string listarEstudiantes() const;

        string listarAsignaturas() const;

        void listarAsigEstudiante(const pair<unsigned,char>& dni) const;

        // Otras

}

#endif
