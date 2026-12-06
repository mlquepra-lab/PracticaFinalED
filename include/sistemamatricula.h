/**
 * @file sistemamatricula.h
 * @brief Especificación de la clase estudiante.
*/

#ifndef SIS_MATRICULA
#define SIS_MATRICULA

#include "estudiante.h"
#include "asignatura.h"
#include "calificacion.h"
#include "historialmatricula.h"
#include <iostream>
#include <set>
#include <string>
#include <map>
#include <list>
#include <unordered_map>
#include <deque>
#include <ctime>


/**
 * @class SistemaMatriculas
 * @brief Gestiona los estudiantes, asignaturas y la relación entre ellas.
*/

class SistemaMatriculas{
    private:
        map<string, Estudiante> estudiantes; // ID -> Estudiante
        set<Asignatura> asignaturas; // Asignaturas únicas
        map<string, set<string>> matriculas; // Asignatura -> IDs estudiante
        
        // Acceso O(1) de media, frente al O(log n) del map.
        // No es necesario el orden ya que ya existe estudiantes.
        // Se usa list ya que borrar en medio de un vector es O(n), en la lista insertar es O(1)
        unordered_map<string, list<Calificacion>> expedientes;   // DNI -> calificaciones del estudiante

        // Cada movimiento se añade al final con push_back, en O(1).
        // Frente a list, tiene acceso por índice y mejor localidad en memoria, y no hace falta insertar en medio.
        deque<HistorialMatriculas> historial;        // movimientos en orden cronológico
        static const size_t MAX_HISTORIAL = 1000;    // tope de movimientos guardados
        int contadorMovimientos;     // nº de orden del siguiente movimiento
        
        void registrar(const string& dni, const string& asig, const string& tipo);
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
        bool desmatricularEstudiante(const string& asig, const string& dni);


        // ? REVISAR
        std::string listarEstudiantes() const;

        std::string listarAsignaturas() const;

        bool listarAsigEstudiante(const string& dni, ostream& os = cout) const;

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
        vector<string> asignaturasComunes(const string& dni1, const string& dni2)const;


        // * Idea de metodo, Expediente académico
        // * Estructura recomendada: list de calificaciones.
        // * Permitiría guardar las calificaciones de cada estudiante en sus asignaturas.
        // * Estructura recomendada: list de calificaciones.
        // * DNI del estudiante.
        // * Asignatura.
        // * Nota obtenida.
        // * Convocatoria o fecha de examen.
        bool calificar(const string& asig, const string& dni, float nota, const string& convocatoria);
        bool listarExpediente(const string& dni, ostream& os = cout) const;
        float notaMedia(const string& dni) const;   // -1 si no tiene calificaciones

        // Como diseño se dejan las notas aunque el estudiante sea borrado, ya que es su historial

        // * Idea de metodo, Historial de matrículas
        // * Estructura recomendada: deque.
        // * Cuándo se matriculó de una asignatura.
        // * Cuándo se desmatriculó.
        // * Qué asignatura abandonó
        void listarHistorial(ostream& os = cout) const;
        int listarHistorialEstudiante(const string& dni, ostream& os = cout) const;
        void listarUltimos(size_t n, ostream& os = cout) const;

        friend istream& operator>>(istream &is, SistemaMatriculas &sm);
        friend ostream& operator<<(ostream &os, const SistemaMatriculas &sm);


};

#endif
