/**
 * @file calificacion.h
 * @brief Especificación de la clase Calificacion.
 */

#ifndef CALIFICACION
#define CALIFICACION

#include <string>


using namespace std;

/**
 * @class Calificacion
 * @brief Representa la nota de un estudiante en una asignatura y convocatoria.
 */
class Calificacion{
    private:
        string dni;
        string asignatura;
        float nota;
        string convocatoria;

    public:
        /**
         * @brief Crea una calificación.
         * @param dni Id del estudiante.
         * @param asignatura Asignatura calificada.
         * @param nota Nota obtenida.
         * @param convocatoria Convocatoria del examen.
         */
        Calificacion(string dni, string asignatura, float nota, string convocatoria);

        /** @brief Devuelve el id del estudiante. */
        string getDni() const;

        /** @brief Devuelve la asignatura. */
        string getAsignatura() const;

        /** @brief Devuelve la nota. */
        float getNota() const;

        /** @brief Devuelve la convocatoria. */
        string getConvocatoria() const;

        /**
         * @brief Modifica la nota.
         * @param nota Nueva nota.
         */
        void setNota(float nota);

        /**
         * @brief Genera el texto de la calificación.
         * @return Cadena con el DNI, la asignatura, la nota y la convocatoria.
         */
        string mostrar() const;
};

#endif
