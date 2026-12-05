#include <iostream>
#include <fstream>
#include <set>
#include <string>
#include "estudiante.h"

using namespace std;

int main() {
    const string ficheroEntrada = "entrada.txt";
    const string ficheroSalida = "lista.txt";

    // 1. Creamos un archivo de prueba con casos válidos y errores recuperables
    ofstream fOutPrueba(ficheroEntrada);
    if (!fOutPrueba) {
        cerr << "Error al crear " << ficheroEntrada << endl;
        return 1;
    }

    fOutPrueba << "   garcía   lópez  ,   ana   maría    11111111b   \n";
    fOutPrueba << "martínez, carlos 22222222j\n";
    fOutPrueba << ", sofía 33333333p\n";
    fOutPrueba << "álvarez, pedro 99999999A\n";
    fOutPrueba << "   ruiz   sánchez ,  lucía   44444444A\n";
    fOutPrueba << "linea_incompleta\n";
    fOutPrueba.close();

    // 2. Leemos los estudiantes construyendo cada objeto directamente desde fIn
    ifstream fIn(ficheroEntrada);
    if (!fIn) {
        cerr << "Error al abrir " << ficheroEntrada << endl;
        return 1;
    }

    set<Estudiante> listaEstudiantes;

    while ((fIn >> ws).peek() != EOF) {
        listaEstudiantes.insert(Estudiante(fIn));
    }
    fIn.close();

    // 3. Escribimos la lista ya ordenada y normalizada en el archivo de salida
    ofstream fOut(ficheroSalida);
    if (!fOut) {
        cerr << "Error al crear " << ficheroSalida << endl;
        return 1;
    }

    cout << "=== Estudiantes procesados y ordenados ===" << endl;
    for (const Estudiante& est : listaEstudiantes) {
        cout << est << endl;   // Muestra por consola
        fOut << est << "\n";   // Guarda en lista.txt
    }
    fOut.close();

    cout << "\nLista guardada correctamente en '" << ficheroSalida << "'." << endl;

    return 0;
}