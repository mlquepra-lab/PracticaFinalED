#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "sistemamatricula.h"

using namespace std;

string leerLinea(const string& mensaje){
    string linea;
    cout << mensaje;
    getline(cin, linea);
    return linea;
}

// Lee un DNI y pasa la letra final a mayúscula, para que "11111111h" y
// "11111111H" sean el mismo estudiante
string leerDni(const string& mensaje){
    string dni = leerLinea(mensaje);
 
    if(!dni.empty() && dni.back() >= 'a' && dni.back() <= 'z')
        dni.back() -= 32;
 
    return dni;
}
 
// Pide un número entre min y max y repite hasta que sea válido.
// Si la entrada se cierra (Ctrl+D o fin de fichero) devuelve 0.
template <typename T>
T leerNumero(const string& mensaje, T min, T max){
    T valor = 0;
    bool correcto = false;

    while (!correcto && cin) {
        istringstream ss(leerLinea(mensaje));

        if ((ss >> valor) && (ss >> ws).eof() && valor >= min && valor <= max)
            correcto = true;
        else if (cin)
            cout << "Valor no válido (debe ser un número entre "
                 << min << " y " << max << ")." << endl;
    }

    if (!correcto)
        valor = 0;

    return valor;
}

void mostrarMenu(){
    cout << "\n===== SISTEMA DE MATRÍCULAS =====\n"
         << " 1. Dar de alta estudiante\n"
         << " 2. Dar de baja estudiante\n"
         << " 3. Crear asignatura\n"
         << " 4. Eliminar asignatura\n"
         << " 5. Matricular estudiante\n"
         << " 6. Desmatricular estudiante\n"
         << " 7. Listar estudiantes\n"
         << " 8. Listar asignaturas\n"
         << " 9. Asignaturas de un estudiante\n"
         << " 10. Ver asignaturas comunes de dos estudiantes\n"
         << " 11. Calificar a un estudiante\n"
         << " 12. Listar expediente de un estudiante\n"
         << " 13. Ver la nota media de un estudiante\n"
         << " 14. Listar historial de todos los estudiantes\n"
         << " 15. Listar historial de un estudiante\n"
         << " 16. Listar ultimos movimientos del historial\n"
         << " 0. Salir\n";
}

int main(){
    SistemaMatriculas sistema;
    const int MIN = 0;
    const int MAX = 16;
    int opcion;

    do{
        mostrarMenu();

        opcion = leerNumero<int>("Elige una opción: ", MIN, MAX);

        switch (opcion) {
            case 1: {
                string dni = leerDni("DNI: ");
                string nombre = leerLinea("Nombre: ");
                string apellidos = leerLinea("Apellidos: ");
 
                if (sistema.darAltaEstudiante(dni, nombre, apellidos))
                    cout << "Estudiante dado de alta." << endl;
                else
                    cout << "No se pudo dar de alta: DNI no válido o ya existe." << endl;
                break;
            }
            case 2: {
                string dni = leerDni("DNI: ");
 
                if (sistema.darBajaEstudiante(dni))
                    cout << "Estudiante dado de baja." << endl;
                else
                    cout << "No existe ningún estudiante con ese DNI." << endl;
                break;
            }
            case 3: {
                string asig = leerLinea("Nombre de la asignatura: ");
 
                if (sistema.crearAsignatura(asig))
                    cout << "Asignatura creada." << endl;
                else
                    cout << "Esa asignatura ya existe." << endl;
                break;
            }
            case 4: {
                string asig = leerLinea("Nombre de la asignatura: ");
 
                if (sistema.eliminarAsignatura(asig))
                    cout << "Asignatura eliminada." << endl;
                else
                    cout << "No existe esa asignatura." << endl;
                break;
            }
            case 5: {
                string asig = leerLinea("Asignatura: ");
                string dni = leerDni("DNI: ");
 
                if (sistema.matricularEstudiante(asig, dni))
                    cout << "Matrícula realizada." << endl;
                else
                    cout << "No se pudo matricular: el estudiante o la asignatura "
                         << "no existen, o ya estaba matriculado." << endl;
                break;
            }
            case 6: {
                string asig = leerLinea("Asignatura: ");
                string dni = leerDni("DNI: ");
 
                if (sistema.desmatricularEstudiante(asig, dni))
                    cout << "Estudiante desmatriculado." << endl;
                else
                    cout << "No se pudo desmatricular: el estudiante o la asignatura "
                         << "no existen, o no estaba matriculado." << endl;
                break;
            }
            case 7:
                cout << "\n";
                cout << "LISTA ESTUDIANTES: \n";
                cout << sistema.listarEstudiantes();
                break;
            case 8:
                cout << "\n";
                cout << "LISTA ASIGNATURAS: \n";
                cout << sistema.listarAsignaturas();
                break;
            case 9: {
                string dni = leerDni("DNI: ");
 
                if (!sistema.listarAsigEstudiante(dni))
                    cout << "No existe ningún estudiante con ese DNI." << endl;
                break;
            }
            case 10: {
                string dni1 = leerDni("DNI del primer estudiante: ");
                string dni2 = leerDni("DNI del segundo estudiante: ");
 
                vector<string> comunes = sistema.asignaturasComunes(dni1, dni2);
 
                if (comunes.empty())
                    cout << "No comparten ninguna asignatura (o algún DNI no existe)." << endl;
                else {
                    cout << "Comparten " << comunes.size() << " asignaturas:" << endl;
                    for (size_t i = 0; i < comunes.size(); i++)
                        cout << "  " << comunes[i] << endl;
                }
                break;
            }
            case 11: {
                string asig = leerLinea("Asignatura: ");
                string dni = leerDni("DNI: ");
                string convocatoria = leerLinea("Convocatoria: ");
                float nota = leerNumero<float>("Nota (0-10): ", 0, 10);
 
                if (sistema.calificar(asig, dni, nota, convocatoria))
                    cout << "Calificación registrada." << endl;
                else
                    cout << "No se pudo calificar: el estudiante no está matriculado en "
                         << "la asignatura, o ya tiene nota en esa convocatoria." << endl;
                break;
            }
            case 12: {
                string dni = leerDni("DNI: ");
 
                if (!sistema.listarExpediente(dni))
                    cout << "No existe ningún estudiante con ese DNI." << endl;
                break;
            }
            case 13: {
                string dni = leerDni("DNI: ");
                float media = sistema.notaMedia(dni);
 
                if (media < 0)
                    cout << "El estudiante no existe o no tiene calificaciones." << endl;
                else
                    cout << "Nota media: " << media << endl;
                break;
            }
            case 14:
                sistema.listarHistorial();
                break;
            case 15: {
                string dni = leerDni("DNI: ");
 
                if (sistema.listarHistorialEstudiante(dni) == 0)
                    cout << "Ese estudiante no tiene movimientos." << endl;
                break;
            }
            case 16: {
                int n = leerNumero<int>("¿Cuántos movimientos quieres ver?: ", 1, 1000);
                sistema.listarUltimos(n);
                break;
            }
        }
    } while (opcion != 0);
 
    cout << "Hasta pronto." << endl;
    return 0;

}