#ifndef HIS_MATRICULA
#define HIS_MATRICULA

#include <string>

using namespace std;

class HistorialMatriculas{
    private:
        string dni;
        string asignatura;
        string tipoMovimiento;
        string fecha;
    public:
        HistorialMatriculas(string dni, string asignatura,string tipoMovimiento, string fecha);

        string getDni() const;
        string getAsignatura() const;
        string getTipoMovimiento() const;
        string getFecha() const;

        string mostrar() const;
};

#endif