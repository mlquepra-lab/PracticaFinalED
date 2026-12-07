PRÁCTICA FINAL. SISTEMA DE MATRÍCULAS
=====================================

Aplicación en C++14 que gestiona estudiantes, asignaturas y matrículas, con
expedientes académicos, historial de movimientos y un menú interactivo.


INTEGRANTES
-----------

- Integrante 1: Pablo Galiano Segura
- Integrante 2: Marco Isidro Sadler Polo
- Integrante 3: Manuel Luis Quero Prados


REPARTO DEL TRABAJO
-------------------

Cada integrante empezó por una parte, pero después revisamos y ajustamos el
código entre los tres para que el resultado fuera coherente.

Integrante 1
- Implementó la clase Estudiante y el módulo utils.
- Colaboró en SistemaMatriculas y documentó esas tres partes.
- Colaboró en el main y en este README.
- Hizo las pruebas para detectar errores y los corrigió.

Integrante 2
- Implementó la clase Asignatura.
- Documentó con Doxygen Estudiante, SistemaMatriculas, HistorialMatriculas
  y Calificacion.
- Colaboró en este README.

Integrante 3
- Implementó SistemaMatriculas, HistorialMatriculas y Calificacion.
- Escribió el main (menú interactivo).
- Analizó la eficiencia de los métodos añadidos.
- Colaboró en la documentación y se encargó del apartado de uso de LLM.
- Redactó este README.


ESTRUCTURA DEL PROYECTO
-----------------------

include/             Cabeceras (.h) documentadas con Doxygen
src/                 Implementación (.cpp), main.cpp y estudiante_prueba.cpp
data/                Ficheros de ejemplo para las pruebas
doc/                 Documentación generada y uso_llm.dox
Makefile             Compilación con make
CMakeLists.txt       Compilación alternativa con CMake


COMPILACIÓN Y USO
-----------------

Requiere g++ con soporte de C++14 y, para la documentación, doxygen.

    make               compila todo; los ejecutables quedan en bin/
    ./bin/main         menú interactivo
    make doc           genera la documentación HTML en doc/html/
    make clean         borra obj/ y bin/

También se puede compilar con CMake:

    cmake -B build
    cmake --build build

El programa bin/estudiante_prueba lee estudiantes desde entrada.txt (con
casos válidos y errores recuperables), los guarda en un set<Estudiante> y
escribe la lista ordenada y normalizada en lista.txt. Ambos ficheros de
ejemplo están en data/.


DISEÑO Y ESTRUCTURAS DE DATOS
-----------------------------

Notación

- n: estudiantes del sistema.
- a: asignaturas del sistema.
- m: estudiantes matriculados en una asignatura.
- M: total de matrículas (suma de los m de todas las asignaturas).
- k: calificaciones de un estudiante.
- E: calificaciones de todo el sistema.
- h: tamaño del historial (como máximo 1000).
- L: longitud de una cadena.

Las claves son cadenas, así que cada comparación cuesta O(L). Lo omitimos en
los costes de los contenedores para simplificar y solo lo escribimos en los
métodos que recorren una cadena (lectura, normalización).


Qué estructura usamos para cada dato y por qué

1) estudiantes: map<string, Estudiante> (DNI -> estudiante)
   Por qué la elegimos: buscar, insertar y borrar por DNI en O(log n). Los
   listados salen ordenados sin ordenar cada vez. El DNI es la clave porque
   es el identificador único.
   Alternativas descartadas:
   - set<Estudiante>: su orden es por apellidos y nombre, así que localizar a
     alguien por DNI exigiría recorrerlo entero, O(n).
   - unordered_map: buscaría en O(1) medio, pero habría que ordenar para cada
     listado.

2) asignaturas: set<Asignatura>
   Por qué la elegimos: garantiza asignaturas únicas y ordenadas.
   Asignatura::operator< compara solo el nombre, así que dos con el mismo
   nombre son la misma. No hay valor asociado, por eso basta un set.
   Alternativa descartada:
   - vector: buscar sería O(a) y habría que evitar duplicados a mano.

3) matriculas: map<string, set<string>> (asignatura -> DNIs)
   Por qué la elegimos: el set evita matrículas duplicadas y comprueba si
   alguien está matriculado en O(log m). El map da acceso directo a la
   asignatura y los listados salen ordenados.
   Alternativa descartada:
   - vector<string> por asignatura: comprobar o borrar una matrícula sería
     O(m) y habría que evitar duplicados a mano.

4) expedientes: unordered_map<string, list<Calificacion>>
   Por qué la elegimos: acceso medio O(1) por DNI. No necesita orden porque
   ya lo aporta estudiantes. La list añade al final en O(1) y borra en medio
   en O(1) con iterador, que es lo que hace eliminarAsignatura.
   Alternativas descartadas:
   - map: pagaría O(log n) sin aprovechar el orden.
   - vector de calificaciones: borrar en medio es O(n).

5) historial: deque<HistorialMatriculas>
   Por qué la elegimos: push_back y pop_front en O(1) para añadir
   movimientos y descartar el más antiguo, y acceso por índice en O(1), que
   usa listarUltimos.
   Alternativas descartadas:
   - list: no tiene acceso por índice, así que listarUltimos tendría que
     recorrerla.
   - vector: pop_front costaría O(h).

6) Resultado de asignaturasComunes: vector<string>
   Por qué la elegimos: se rellena con push_back en O(1) amortizado y se
   recorre en orden. No hace falta buscar en él.
   Alternativa descartada:
   - set: la salida ya sale ordenada porque se recorre matriculas, así que no
     aporta nada.


Decisiones concretas

- Normalización de nombres. Estudiante y Asignatura ponen la primera letra de
  cada palabra en mayúscula y el resto en minúsculas, y Estudiante valida el
  DNI con su letra, para que no haya duplicados por escribir distinto.

- Orden de estudiantes. Estudiante::operator< ordena por apellidos, nombre y
  DNI.

- Resultados con bool. Las operaciones del sistema devuelven bool, que basta
  para saber si se realizaron.

- Historial con contador. Cada movimiento lleva un número de orden en lugar
  de una fecha real, y solo se guardan los últimos 1000 (MAX_HISTORIAL).

- Expedientes tras una baja. Al dar de baja a un estudiante se elimina su
  expediente. Al eliminar una asignatura se eliminan sus calificaciones.


ANÁLISIS DE EFICIENCIA
----------------------

Contenedores usados

set / map (árbol equilibrado)
  Búsqueda O(log n), inserción O(log n), borrado O(log n).
  Los usamos en estudiantes, asignaturas y matriculas. Recorrido ordenado en
  O(n).

unordered_map
  Búsqueda O(1) medio y O(n) en el peor caso, inserción O(1) medio, borrado
  O(1) medio.
  Lo usamos en expedientes. Sin orden.

list
  Búsqueda O(n), inserción O(1) al final, borrado O(1) con iterador.
  La usamos para las calificaciones de un estudiante. Sin acceso por índice.

deque
  Búsqueda O(n), inserción O(1) en los extremos, borrado O(1) en los
  extremos.
  Lo usamos en historial. Acceso por índice en O(1).

vector
  Búsqueda O(n), inserción O(1) amortizado al final, borrado O(n).
  Lo usamos en el resultado de asignaturasComunes y en las palabras de utils.
  Memoria contigua.


Inserción y búsqueda en set y en map

Ambos son árboles equilibrados, así que insertar y buscar cuestan O(log n) en
los dos. La diferencia está en lo que guardan: el set solo guarda la clave,
y el map guarda además un valor asociado. Por eso usamos set cuando basta con
saber si algo existe (asignaturas, las matrículas de cada asignatura) y map
cuando necesitamos llegar a un dato a partir de su clave (estudiantes por
DNI, matriculas por asignatura).

Con un millón de elementos, un árbol equilibrado necesita alrededor de 20
comparaciones por operación.


Métodos de SistemaMatriculas

- darAltaEstudiante: O(L + log n).
  Valida y normaliza el DNI y los nombres, y hace un find y un insert en el
  map.

- darBajaEstudiante: O(log n + a log m + k).
  Hay que quitarlo del set de cada asignatura, porque matriculas está
  indexada por asignatura. Además borra su expediente (O(k)). Es el método
  más costoso del alta/baja.

- crearAsignatura: O(log a).
  find e insert en el set.

- eliminarAsignatura: O(log a + m + n + E).
  Borra su set de matrículas (O(m)) y recorre los expedientes para quitar sus
  calificaciones. Cada borrado en la list es O(1).

- matricularEstudiante: O(L + log n + log a + log m).
  Normaliza el nombre de la asignatura, busca en los tres contenedores y hace
  una inserción en el set de la asignatura.

- desmatricularEstudiante: O(log n + log a + log m).
  Igual que matricular, con un erase.

- listarEstudiantes: O(n).
  Recorrido ordenado del map.

- listarAsignaturas: O(a).
  Recorrido ordenado del set.

- listarAsigEstudiante: O(log n + a log m).
  Hay que mirar en cada asignatura si está matriculado.

- asignaturasComunes: O(a log m).
  Dos búsquedas por asignatura.

- calificar: O(log a + log m + k).
  La comprobación de convocatoria repetida recorre las k calificaciones del
  estudiante. El acceso al expediente es O(1) medio.

- listarExpediente: O(log n + k).
  Una búsqueda en estudiantes, otra O(1) medio en expedientes, y un recorrido
  de la lista.

- notaMedia: O(k).
  Un acceso O(1) medio al unordered_map y un recorrido de la lista.

- registrar (interno): O(1).
  push_back y, si se pasa del tope, pop_front.

- listarHistorial: O(h).
  Al ser h <= 1000, está acotado.

- listarHistorialEstudiante: O(h).
  Recorrido del deque filtrando por DNI.

- listarUltimos(n): O(min(n, h)).
  Se salta directamente al inicio gracias al acceso por índice.

- operator>>: O(L (log n + log a + log m)).
  Para L líneas: una inserción en asignaturas o en estudiantes, y otra en
  matriculas, por línea.

- operator<<: O(a + M log n).
  Recorre las asignaturas y, para cada matrícula, busca el estudiante con
  find en el map (en lugar de recorrerlos todos).


Clases auxiliares y utils

- extraerPalabras: O(L). Una pasada a la cadena.
- procesarPalabra: O(L). Una pasada a la palabra.
- transformarPalabras: O(L). Procesa y concatena cada palabra, sin repetir
  recorridos.
- Estudiante::setNombre y setApellidos: O(L). Llaman a extraerPalabras y
  transformarPalabras.
- Estudiante::setId: O(1). El DNI tiene longitud fija (9 caracteres).
- Estudiante::operator>> y operator<<: O(L). Una pasada a la línea.
- Estudiante::operator<: O(L). Compara apellidos, nombre y DNI.
- Asignatura::setNombre y operator>>: O(L). Normalización con las funciones
  de utils.
- Asignatura::operator<: O(L). Compara solo el nombre.
- Calificacion y HistorialMatriculas: O(1). Constructores y getters: solo
  guardan datos. mostrar construye una cadena de tamaño fijo más los datos.


Impacto en la escalabilidad

- Búsquedas, altas y matrículas. Crecen de forma logarítmica con n, a y m,
  así que el sistema aguanta bien un aumento grande de estudiantes.

- Métodos que recorren las asignaturas. darBajaEstudiante,
  listarAsigEstudiante y asignaturasComunes son los más sensibles al número
  de asignaturas, porque matriculas está indexada por asignatura y no por
  estudiante. Si el sistema tuviera miles de asignaturas, se podría mantener
  un índice inverso (estudiante -> asignaturas) a cambio de más memoria y de
  mantenerlo sincronizado.

- Eliminar una asignatura. Recorre todos los expedientes. Es poco frecuente
  y no lo hemos optimizado, pero si fuera un problema se podría guardar un
  índice asignatura -> estudiantes con calificaciones.

- Expedientes. Usamos unordered_map porque solo se accede por DNI y no hace
  falta orden. El peor caso O(n) por colisiones es poco realista con DNIs de
  9 caracteres, y el reajuste de la tabla se amortiza. En estudiantes
  preferimos map para tener los listados ordenados sin ordenar cada vez.

- Historial. Está acotado a 1000 movimientos, así que su coste y su memoria
  no crecen con el uso del sistema.

- Memoria. Es lineal en el tamaño de los datos: O(n + a + M + E + h). Cada
  matrícula guarda una copia del DNI del estudiante.


MÉTODOS ADICIONALES
-------------------

- Compañeros de asignatura. asignaturasComunes devuelve las asignaturas en
  las que coinciden dos estudiantes.

- Expediente académico. calificar, listarExpediente y notaMedia. Validan que
  el estudiante esté matriculado, que la nota esté entre 0 y 10 y que no se
  repita la convocatoria.

- Historial de matrículas. listarHistorial, listarHistorialEstudiante y
  listarUltimos.


PRUEBAS
-------

- estudiante_prueba comprueba la lectura de estudiantes con espacios de más,
  mayúsculas y minúsculas, tildes, apellido vacío, DNI con la letra en
  minúscula y líneas incompletas.

- El menú del main se probó a mano con altas, bajas, matrículas, notas
  repetidas, DNI inválidos y entrada vacía.

Limitaciones conocidas

- La normalización de utils no convierte a mayúscula las letras con tilde ni
  la ñ (por ejemplo, "álvarez" se queda en minúscula). Está comprobado en
  estudiante_prueba.

- Si el DNI no es válido, el estudiante se queda con el id vacío y
  SistemaMatriculas no lo da de alta.


DOCUMENTACIÓN
-------------

La documentación se genera con Doxygen (make doc) y queda en
doc/html/index.html. Incluye la página sobre el uso de LLM
(doc/uso_llm.dox).


USO DE LLM
----------

Usamos Claude (Anthropic) como apoyo para revisar código, localizar errores,
resolver dudas sobre contenedores y organizar el menú y la documentación. El
diseño, las clases y las funcionalidades adicionales los planteó el equipo, y
revisamos y adaptamos cada sugerencia antes de incorporarla. El detalle está
en doc/uso_llm.dox.