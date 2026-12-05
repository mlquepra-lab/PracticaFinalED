/**
 * @file sistemamatricula.h
 * @brief Especificación de la clase estudiante.
*/

#ifndef SIS_MATRICULA
#define SIS_MATRICULA

#include "estudiante.h"
#include "asignatura.h"
#include <iostream>
#include <set>
#include <string>
#include <map>


/**
 * @class SistemaMatriculas
 * @brief Gestiona los estudiantes, asignaturas y la relación entre ellas.
*/

class SistemaMatriculas{
    private:
        map<string, Estudiante> estudiantes; // ID -> Estudiante
        set<Asignatura> asignaturas; // Asignaturas únicas
        map<string, set<string>> matriculas; // Asignatura -> IDs estudiante
    
    public:

        /**
        * @brief Introduce una estudiante al sistema.
        * @param dni id del estudiante.
        * @param nombre nombre del estudiante.
        * @param apellidos apellidos del estudiante.
        * @return Devuelve true si se ha insertado y false en caso contrario.
        */
        bool darAltaEstudiante(const string& dni, const string& nombre, const string& apellidos);
        
        /**
        * @brief Elimina un estudiante del sistema.
        * @param dni id del estudiante.
        * @return Devuelve true si se ha eliminado y false en caso contrario.
        */
        bool darBajaEstudiante(const string& dni);

        // ! MODIFICAR SEGÚN IMPLEMENTACIÓN DE ASIGNATURA
        /**
        * @brief Añade una asignatura al sistema.
        * @param asig id de la asignatura.
        * @return Devuelve true si se ha insertado y false en caso contrario.
        */
        bool crearAsignatura(const string& asig);

        /**
        * @brief Añade un estudiante al sistema.
        * @param asig id de la asignatura.
        * @return Devuelve true si se ha eliminado y false en caso contrario.
        */
        bool eliminarAsignatura(const string& asig);

        /**
        * @brief Añade un estudiante a una asignatura.
        * @param asig id de la asignatura en la que se matricula.
        * @param dni id del estudiante matriculado.
        * @return Devuelve true si se ha insertado y false en caso contrario.
        */
        bool matricularEstudiante(const string& asig, const string& dni);

        /**
        * @brief Elimina un estudiante a una asignatura.
        * @param asig id de la asignatura de la cual se desmatricula.
        * @param dni id del estudiante desmatriculado.
        * @return Devuelve true si se ha eliminado y false en caso contrario.
        */
        void desmatricularEstudiante(const string& asig, const string& dni);


        // ? REVISAR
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

}

#endif
