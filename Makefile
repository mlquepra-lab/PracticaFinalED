#
# Makefile de la Práctica Final de Estructuras de Datos
#
# make                    -> compila todo (ejecutables en bin/)
# make doc                -> genera la documentación con Doxygen en doc/
# make clean              -> borra objetos, ejecutables y la carpeta build/
# make tgz                -> limpia y crea ../practicafinal.tgz
#

CXX      = g++
CXXFLAGS = -std=c++14 -Wall -Wextra -g -Iinclude

SRC = src
OBJ = obj
BIN = bin

# Programas: cada uno tiene su main (están en src/)
PROGRAMAS = main estudiante_prueba

# Módulos: todos los .cpp de src/ menos los que tienen main
OBJ_PROGRAMAS = $(addprefix $(OBJ)/,$(addsuffix .o,$(PROGRAMAS)))
MODULOS = $(filter-out $(OBJ_PROGRAMAS),$(patsubst $(SRC)/%.cpp,$(OBJ)/%.o,$(wildcard $(SRC)/*.cpp)))

all: $(addprefix $(BIN)/,$(PROGRAMAS))

$(BIN)/%: $(OBJ)/%.o $(MODULOS) | $(BIN)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(OBJ)/%.o: $(SRC)/%.cpp | $(OBJ)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(OBJ) $(BIN):
	mkdir -p $@

# Doxyfile.in usa @CMAKE_SOURCE_DIR@; aquí lo sustituimos por la carpeta actual
doc: | $(OBJ)
	sed 's#@CMAKE_SOURCE_DIR@#$(CURDIR)#g' Doxyfile.in > $(OBJ)/Doxyfile
	doxygen $(OBJ)/Doxyfile

clean:
	rm -rf $(OBJ) $(BIN) build

tgz: clean
	cd .. && tar zcvf practicafinal.tgz $(notdir $(CURDIR))

.PHONY: all doc clean tgz
.PRECIOUS: $(OBJ)/%.o

-include $(wildcard $(OBJ)/*.d)