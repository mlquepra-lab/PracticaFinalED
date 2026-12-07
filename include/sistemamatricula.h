/**
 * @file sistemamatricula.h
 * @brief Especificación de la clase SistemaMatriculas.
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
#include <vector>

/**
 * @class SistemaMatriculas
 * @brief Gestiona los estudiantes, las asignaturas y la relación entre ellas.
 *
 * @details
 * Estructuras elegidas y su eficiencia (n = elementos de la estructura):
 * - **estudiantes** (`map`): indexado por id; búsqueda, inserción y borrado
 *   en O(log n), y listados ya ordenados por id.
 * - **asignaturas** (`set`): asignaturas únicas y ordenadas; búsqueda,
 *   inserción y borrado en O(log n).
 * - **matriculas** (`map` de `set`): cada asignatura guarda los ids de sus
 *   estudiantes. El `set` evita duplicados y comprueba si un estudiante está
 *   matriculado en O(log n).
 * - **expedientes** (`unordered_map` de `list`): acceso medio O(1) por
 *   estudiante, sin necesidad de orden porque ya lo aporta `estudiantes`.
 *   La `list` permite borrar calificaciones en medio en O(1) (en un `vector`
 *   sería O(n)) y añadir al final en O(1).
 * - **historial** (`deque`): `push_back` y `pop_front` en O(1), para añadir
 *   movimientos y descartar el más antiguo al superar el tope, y acceso por
 *   índice en O(1), que aprovecha listarUltimos().
 *
 * Las calificaciones se conservan aunque el estudiante sea dado de baja,
 * ya que forman parte de su historial.
 */
class SistemaMatriculas{
    private:
        std::map<std::string, Estudiante> estudiantes;  ///< ID -> Estudiante
        std::set<Asignatura> asignaturas;               ///< Asignaturas únicas
        std::map<std::string, std::set<std::string>> matriculas; ///< Asignatura -> IDs de estudiante

        /// DNI -> calificaciones del estudiante.
        std::unordered_map<std::string, std::list<Calificacion>> expedientes;

        /// Movimientos en orden cronológico.
        std::deque<HistorialMatriculas> historial;

        static const std::size_t MAX_HISTORIAL = 1000;  ///< Tope de movimientos guardados
        int contadorMovimientos = 0;                    ///< Nº de orden del último movimiento

        /**
         * @brief Registra un movimiento en el historial.
         * @param dni Id del estudiante.
         * @param asig Asignatura implicada.
         * @param tipo Tipo de movimiento ("MATRICULA" o "BAJA").
         */
        void registrar(const std::string& dni, const std::string& asig, const std::string& tipo);

    public:
        /**
         * @brief Da de alta a un estudiante.
         * @param dni Id del estudiante.
         * @param nombre Nombre del estudiante.
         * @param apellidos Apellidos del estudiante.
         * @return true si se ha insertado, false en caso contrario.
         */
        bool darAltaEstudiante(const std::string& dni, const std::string& nombre, const std::string& apellidos);

        /**
         * @brief Da de baja a un estudiante, con sus matrículas y su expediente.
         * @param dni Id del estudiante.
         * @return true si se ha eliminado, false en caso contrario.
         */
        bool darBajaEstudiante(const std::string& dni);

        /**
         * @brief Añade una asignatura al sistema.
         * @param asig Id de la asignatura.
         * @return true si se ha insertado, false en caso contrario.
         */
        bool crearAsignatura(const std::string& asig);

        /**
         * @brief Elimina una asignatura, sus matrículas y sus calificaciones.
         * @param asig Id de la asignatura.
         * @return true si se ha eliminado, false en caso contrario.
         */
        bool eliminarAsignatura(const std::string& asig);

        /**
         * @brief Matricula a un estudiante en una asignatura.
         * @param asig Id de la asignatura.
         * @param dni Id del estudiante.
         * @return true si se ha matriculado, false en caso contrario.
         */
        bool matricularEstudiante(const std::string& asig, const std::string& dni);

        /**
         * @brief Desmatricula a un estudiante de una asignatura.
         * @param asig Id de la asignatura.
         * @param dni Id del estudiante.
         * @return true si se ha desmatriculado, false en caso contrario.
         */
        bool desmatricularEstudiante(const std::string& asig, const std::string& dni);

        /**
         * @brief Lista los estudiantes del sistema.
         * @return Cadena con un estudiante por línea.
         */
        std::string listarEstudiantes() const;

        /**
         * @brief Lista las asignaturas del sistema.
         * @return Cadena con una asignatura por línea.
         */
        std::string listarAsignaturas() const;

        /**
         * @brief Lista las asignaturas de un estudiante.
         * @param dni Id del estudiante.
         * @param os Flujo de salida.
         * @return true si el estudiante existe, false en caso contrario.
         */
        bool listarAsigEstudiante(const std::string& dni, std::ostream& os = std::cout) const;

        /**
         * @brief Obtiene las asignaturas que comparten dos estudiantes.
         * @param dni1 Id del primer estudiante.
         * @param dni2 Id del segundo estudiante.
         * @return Vector con las asignaturas comunes.
         */
        std::vector<std::string> asignaturasComunes(const std::string& dni1, const std::string& dni2) const;

        /**
         * @brief Califica a un estudiante en una asignatura.
         * @param asig Id de la asignatura.
         * @param dni Id del estudiante.
         * @param nota Nota entre 0 y 10.
         * @param convocatoria Convocatoria del examen.
         * @return true si se ha guardado, false si no está matriculado, la nota
         *         es inválida o la calificación ya existe.
         */
        bool calificar(const std::string& asig, const std::string& dni, float nota, const std::string& convocatoria);

        /**
         * @brief Muestra el expediente de un estudiante.
         * @param dni Id del estudiante.
         * @param os Flujo de salida.
         * @return true si el estudiante existe, false en caso contrario.
         */
        bool listarExpediente(const std::string& dni, std::ostream& os = std::cout) const;

        /**
         * @brief Calcula la nota media de un estudiante.
         * @param dni Id del estudiante.
         * @return La nota media, o -1 si no tiene calificaciones.
         */
        float notaMedia(const std::string& dni) const;

        /**
         * @brief Muestra el historial completo de movimientos.
         * @param os Flujo de salida.
         */
        void listarHistorial(std::ostream& os = std::cout) const;

        /**
         * @brief Muestra los movimientos de un estudiante.
         * @param dni Id del estudiante.
         * @param os Flujo de salida.
         * @return Número de movimientos del estudiante.
         */
        int listarHistorialEstudiante(const std::string& dni, std::ostream& os = std::cout) const;

        /**
         * @brief Muestra los n movimientos más recientes.
         * @param n Número de movimientos.
         * @param os Flujo de salida.
         */
        void listarUltimos(std::size_t n, std::ostream& os = std::cout) const;

        /**
         * @brief Lee el sistema desde un flujo.
         *
         * Cada asignatura va en una línea, seguida de sus estudiantes,
         * uno por línea y con un tabulador delante.
         * @param is Flujo de entrada.
         * @param sm Sistema donde se guardan los datos.
         * @return El flujo de entrada.
         */
        friend std::istream& operator>>(std::istream& is, SistemaMatriculas& sm);

        /**
         * @brief Escribe el sistema en un flujo, con el mismo formato que operator>>.
         * @param os Flujo de salida.
         * @param sm Sistema a escribir.
         * @return El flujo de salida.
         */
        friend std::ostream& operator<<(std::ostream& os, const SistemaMatriculas& sm);
};

#endif
