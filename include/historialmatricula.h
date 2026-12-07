/**
 * @file historialmatricula.h
 * @brief Especificación de la clase HistorialMatriculas.
 */

#ifndef HIS_MATRICULA
#define HIS_MATRICULA

#include <string>

using namespace std;

/**
 * @class HistorialMatriculas
 * @brief Representa un movimiento (matrícula o baja) del historial.
 */
class HistorialMatriculas{
    private:
        string dni;
        string asignatura;
        string tipoMovimiento;
        string fecha;
    public:
        /**
         * @brief Crea un movimiento.
         * @param dni Id del estudiante.
         * @param asignatura Asignatura del movimiento.
         * @param tipoMovimiento "MATRICULA" o "BAJA".
         * @param fecha Fecha o número de orden.
         */
        HistorialMatriculas(string dni, string asignatura,string tipoMovimiento, string fecha);

        /** @brief Devuelve el id del estudiante. */
        string getDni() const;

        /** @brief Devuelve la asignatura. */
        string getAsignatura() const;

        /** @brief Devuelve el tipo de movimiento. */
        string getTipoMovimiento() const;

        /** @brief Devuelve la fecha o número de orden. */
        string getFecha() const;

        /**
         * @brief Genera el texto del movimiento.
         * @return Cadena con el DNI, la asignatura, el tipo y la fecha.
         */
        string mostrar() const;
};

#endif
