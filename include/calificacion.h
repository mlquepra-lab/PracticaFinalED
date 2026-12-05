#ifndef CALIFICACION
#define CALIFICACION

#include <string>


using namespace std;

class Calificacion{
    private:
        string dni;
        string asignatura;
        float nota;
        string convocatoria;
        
    public:
        Calificacion(string dni, string asignatura, float nota, string convocatoria);

        string getDni() const;
        string getAsignatura() const;
        float getNota() const;
        string getConvocatoria() const;

        void setNota(float nota);
        string mostrar() const;
}

#endif