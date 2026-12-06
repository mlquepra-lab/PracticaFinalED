#include <iostream>
#include <sstream>
#include <string>
#include "sistemamatricula.h"

using namespace std;

string leerLinea(const string& mensaje){
    string linea;
    cout << mensaje;
    getline(cin, linea);
    return linea;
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
         << " 10. Ver si dos alumnos son compañeros\n"
         << " 11. Buscar estudiantes que empiecen por una letra\n"
         << " 12. Buscar asignaturas que empiecen por una letra\n"
         << " 13. Consultar expediente academico de un estudiante\n"
         << " 14. Consultar el historial de matriculas\n"
         << " 0. Salir\n";
}

int main(){
    SistemaMatriculas sistema;
    const int MIN = 0;
    const int MAX = 9;
    int opcion;
    bool correcto = false;

    do{
        mostrarMenu();

        while(!correcto && cin){

        }

    }

}