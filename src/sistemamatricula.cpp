#include "sistemamatricula.h"
#include <iterator>
#include <utility>
#include <string>
#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

void SistemaMatriculas::registrar(const string& dni, const string& asig, const string& tipo){
    contadorMovimientos++;

    historial.push_back(HistorialMatriculas(dni, asig, tipo, to_string(contadorMovimientos)));

    if(historial.size() > MAX_HISTORIAL){
        historial.pop_front();      // descartamos el más antiguo
    }
}

bool SistemaMatriculas::darAltaEstudiante(const string& dni, const string& nombre, const string& apellidos){
    bool result = false;
    Estudiante nuevo(dni, nombre, apellidos);
    // El id ya está validado y con la letra en mayúscula: es la clave del map
    string id = nuevo.getId();

    if (!id.empty() && estudiantes.find(id) == estudiantes.end()) {
        pair<string,Estudiante> estudiante = make_pair(id, nuevo);

        estudiantes.insert(estudiante);

        result = true;
    }

    return result;
}

bool SistemaMatriculas::darBajaEstudiante(const string& dni){

    bool result = false;

    if(estudiantes.find(dni) != estudiantes.end()){
        // Eliminar al estudiante del sistema
        for(auto it = matriculas.begin(); it != matriculas.end(); it++){
            int correcto = it->second.erase(dni);

            if(correcto == 1){
                registrar(dni, it->first, "BAJA");
            }
        }
        expedientes.erase(dni);     // y su expediente
        estudiantes.erase(dni);

        result = true;
    }

    return result;
}

bool SistemaMatriculas::crearAsignatura(const string& asig){

    bool result = false;

    if(asignaturas.find(asig) == asignaturas.end()){
        // ? Depende de implementación de asignatura
        asignaturas.insert(asig);
        result = true;
    }

    return result;
}

bool SistemaMatriculas::eliminarAsignatura(const string& asig){

    bool result = false;

    if(asignaturas.find(asig) != asignaturas.end()){
        // Eliminar la asignatura y sus matrículas
        matriculas.erase(asig);
        asignaturas.erase(asig);

        // Y las calificaciones de esa asignatura de todos los expedientes
        for(auto it = expedientes.begin(); it != expedientes.end(); ++it){
            auto c = it->second.begin();

            while(c != it->second.end()){
                if(c->getAsignatura() == asig)
                    c = it->second.erase(c);    // erase devuelve el siguiente
                else
                    ++c;
            }
        }

        result = true;
    }

    return result;
}

bool SistemaMatriculas::matricularEstudiante(const string& asig, const string& dni){

    bool result = false;
    // Si esta dado de alta
    if((estudiantes.find(dni) != estudiantes.end())){

        // Busca la asignatura, si existe y no esta en matriculas la introduce
        if(matriculas.find(asig) == matriculas.end() && asignaturas.find(asig) != asignaturas.end())
            matriculas.insert(make_pair(asig,set<string>()));

        // Asigna un iterador a la asignatura
        map<string, set<string>>::iterator it = matriculas.find(asig);


        // Si la asignatura está le añade el estudiante
        if(it != matriculas.end()){

            if (it->second.find(dni) == it->second.end()) {
                it->second.insert(dni);
                registrar(dni, asig, "MATRICULA");
                result = true;
            }
        }
    }

    return result;
}

bool SistemaMatriculas::desmatricularEstudiante(const string& asig, const string& dni){

    bool result = false;

    if((estudiantes.find(dni) != estudiantes.end())){

        map<string, set<string>>::iterator  it = matriculas.find(asig);

        if(it != matriculas.end()){

            int correcto = it->second.erase(dni);

            if (correcto == 1) {
                registrar(dni, asig, "BAJA");
                result = true;
            }

        }
    }

    return result;
}


// * REVISAR TODOS ESTOS MÉTODOS
string SistemaMatriculas::listarEstudiantes() const{
    ostringstream oss;
    for(auto it = estudiantes.begin(); it != estudiantes.end(); it++){
        oss << it->second;
        oss << '\n';
    }

    return oss.str();
}

string SistemaMatriculas::listarAsignaturas() const{
    ostringstream oss;
    for(auto it = asignaturas.begin(); it != asignaturas.end(); it++){
        oss << *it;
        oss << '\n';
    }

    return oss.str();
}

// Devuelve false si el estudiante no existe
bool SistemaMatriculas::listarAsigEstudiante(const string& dni, ostream& os) const{
    bool result = false;

    auto itEst = estudiantes.find(dni);

    if(itEst != estudiantes.end()){
        os << "Asignaturas de " << itEst->second << ":" << endl;

        for(auto it = matriculas.begin(); it != matriculas.end(); ++it){
            if(it->second.find(dni) != it->second.end())
                os << "  " << it->first << endl;
        }

        result = true;
    }

    return result;
}

// * Implementar << y >> 
/*
    FORMATO PARA EL OPERADOR << y >>

    Asignatura n_estudiantes
        estudiante 1 (Formato << estudiante normal)
        estudiante 2
        estudiante 3

    Asignatura2 n_estudiantes
        estudiante 1
        estudiante 2
        estudiante 3


    Y así (Se puede hacer sin lo del número y tal?) -> Usar tabuladores

*/
istream& operator>>(istream &is, SistemaMatriculas &sm){
    string linea;
    Asignatura asig("aux");
    Estudiante es("aux", "aux", "aux");
    while(getline(is, linea)){
        istringstream iss(linea);

        // Si el primer caracter no es tab
        if(linea.empty()){

        }
        else if(linea[0]!='\t'){
            // Usamos flujo de string para inicializar    
            iss >> asig;
            sm.asignaturas.insert(asig);
            sm.matriculas[asig.getNombre()];
        }
        else{
            iss >> es;
            sm.estudiantes.insert(es);
            sm.matriculas[asig.getNombre()].insert(es.getId());
        }
    }

    return is;  
}

ostream& operator<<(ostream &os, const SistemaMatriculas &sm)
{
    bool encontrado = false;
    map<string, set<string>>::const_iterator it;
    for(it=sm.matriculas.begin();it!=sm.matriculas.end();it++){
        // Añadimos el nombre de la asignatura.
        os << it->first << '\n';
        // Añadimos estudiante.
        set<string>::const_iterator it_id;
        for (it_id = it->second.begin(); it_id != it->second.end(); ++it_id){
            encontrado = false;
            set<Estudiante>::const_iterator it_est;

            for (it_est = sm.estudiantes.begin();!encontrado && (it_est != sm.estudiantes.end()); ++it_est){
                if (it_est->getId() == *it_id) {
                    os << '\t' << *it_est << '\n';
                    encontrado = true;
                }
            }
        }
    }

    return os;
}

vector<string> SistemaMatriculas::asignaturasComunes(const string& dni1, const string& dni2) const{
    vector<string> comunes;

    for(auto it=matriculas.begin(); it != matriculas.end(); it++){
        if(it->second.find(dni1) != it->second.end() && it->second.find(dni2) != it->second.end()){
                    comunes.push_back(it->first);
        }
    }

    return comunes;
}


bool SistemaMatriculas::calificar(const string& asig, const string& dni, float nota, const string& convocatoria){
    bool result=false;

    auto it=matriculas.find(asig);

    if(it != matriculas.end() && it->second.find(dni) != it->second.end() && nota >= 0 && nota <= 10){
        bool repetida = false;

        for(auto it2 = expedientes[dni].begin(); it2 != expedientes[dni].end() && !repetida; ++it2){
            if(it2->getAsignatura() == asig && it2->getConvocatoria() == convocatoria){
                repetida = true;
            }
        }

        if(!repetida){
            expedientes[dni].push_back(Calificacion(dni, asig, nota, convocatoria));
            result = true;
        }
    }

    return result;
}
        

bool SistemaMatriculas::listarExpediente(const string& dni, ostream& os = cout) const{
    bool result = false;

    auto it = estudiantes.find(dni);

    if(it != estudiantes.end()){
        os << "Expediente de " << it->second << ":" << endl;

        auto it2 = expedientes.find(dni);    // en un método const no se puede usar operator[]

        if(it2 == expedientes.end() || it2->second.empty())
            os << "  (sin calificaciones)" << endl;
        else
            for(auto it3 = it2->second.begin(); it3 != it2->second.end(); ++it3)
                os << "  " << it3->mostrar() << endl;

        result = true;
    }

    return result;

}

// -1 si no tiene calificaciones
float SistemaMatriculas::notaMedia(const string& dni) const{
    float media = -1;

    auto it = expedientes.find(dni);

    if(it != expedientes.end() && !it->second.empty()){
        float suma = 0;
        for(auto it2 = it->second.begin(); it2 != it->second.end(); ++it2)
            suma += it2->getNota();
        media = suma / it->second.size();
    }

    return media;
}

void SistemaMatriculas::listarHistorial(ostream& os) const{
    for(auto it = historial.begin(); it != historial.end(); ++it){
        os << it->mostrar() << endl;

    }
}

// Devuelve cuántos movimientos tiene ese estudiante
int SistemaMatriculas::listarHistorialEstudiante(const string& dni, ostream& os) const{
    int cont = 0;

    for(auto it = historial.begin(); it != historial.end(); ++it){
        if(it->getDni() == dni){
            os << it->mostrar() << endl;
            cont++;
        }
    }

    return cont;
}

// Los n movimientos más recientes (aquí se aprovecha el acceso por índice del deque)
void SistemaMatriculas::listarUltimos(size_t num, ostream& os) const{
    size_t inicio = 0;

    if(num < historial.size()){
        inicio = historial.size() - num;
    }

    for(size_t i = inicio; i < historial.size(); i++){
        os << historial[i].mostrar() << endl;
    }
        
}