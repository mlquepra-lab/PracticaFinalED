#ifndef SIS_MATRICULA
#define SIS_MATRICULA

#include "estudiante.h"
#include "asignatura.h"
#include <iostream>
#include <set>
#include <string>
#include <map>

using namespace std;

class SistemaMatriculas{
    private:
        map<string, Estudiante> estudiantes; // ID -> Estudiante
        set<Asignatura> asignaturas; // Asignaturas únicas
        map<string, set<string>> matriculas; // Asignatura -> IDs estudiante
    
    public:

        bool darAltaEstudiante(const string& dni, const string& nombre, const string& apellidos);
        
        bool darBajaEstudiante(const string& dni);

        bool crearAsignatura(const string& asig);

        bool eliminarAsignatura(const string& asig);

        bool matricularEstudiante(const string& asig, const string& dni);

        bool desmatricularEstudiante(const string& asig, const string& dni);

        void listarEstudiantes() const;

        void listarAsignaturas() const;

        void listarAsigEstudiante(const string& dni) const;

        // ! Explicar porque hemos usado esas estructuras
        // ! Hay que hacer otras clases para facilitar su uso
        // ! Calificacion, HistorialMatricula, Companero

        // * Idea de metodo, compañeros de asignaturas, el nombre es provisional
        // * Ver si dos dnis salen en varias asignaturas juntos
        // * Si salen en mas de la mitad de asignaturas podemos pensar que son compañeros de asignaturas
        // * Estructura recomendada: vector<pair<DNI, int>>.
        // * El DNI identifica al compañero.
        // * El entero indica cuántas asignaturas comparten.
        // * El vector permite ordenar los resultados por coincidencias.

        // * Idea de metodo, devolver estudiantes que tienen la misma letra del nombre
        // * O algo del estilo
        // * Estructura recomendada: vector<Estudiante>.

        // * Idea de metodo, asignaturas que tienen misma letra inicial
        // * Estructura recomendada: vector<string>.

        // * Idea de metodo, Expediente académico
        // * Estructura recomendada: list de calificaciones.
        // * Permitiría guardar las calificaciones de cada estudiante en sus asignaturas.
        // * Estructura recomendada: list de calificaciones.
        // * DNI del estudiante.
        // * Asignatura.
        // * Nota obtenida.
        // * Convocatoria o fecha de examen.

        // * Idea de metodo, Historial de matrículas
        // * Estructura recomendada: deque.
        // * Cuándo se matriculó de una asignatura.
        // * Cuándo se desmatriculó.
        // * Qué asignatura abandonó

};

#endif
