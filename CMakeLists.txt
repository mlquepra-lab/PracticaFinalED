cmake_minimum_required(VERSION 3.13)
project(PracticaFinalED)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra)

include_directories(include)

# Módulos (clases): todos los .cpp de src/ menos los que tienen main.
# Los .cpp nuevos que se añadan a src/ se compilan sin tocar este fichero.
file(GLOB MODULOS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)
list(REMOVE_ITEM MODULOS
  ${CMAKE_SOURCE_DIR}/src/main.cpp
  ${CMAKE_SOURCE_DIR}/src/estudiante_prueba.cpp)

# Programa principal (menú interactivo)
if (EXISTS ${CMAKE_SOURCE_DIR}/src/main.cpp)
  add_executable(main
    src/main.cpp
    ${MODULOS})
endif()

# Prueba de lectura y escritura de estudiantes
if (EXISTS ${CMAKE_SOURCE_DIR}/src/estudiante_prueba.cpp)
  add_executable(estudiante_prueba
    src/estudiante_prueba.cpp
    ${MODULOS})
endif()

# check if Doxygen is installed
find_package(Doxygen)
if (DOXYGEN_FOUND)
    # set input and output files
    set(DOXYGEN_IN ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in)
    set(DOXYGEN_OUT ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile)

    # request to configure the file
    configure_file(${DOXYGEN_IN} ${DOXYGEN_OUT} @ONLY)
    message("Doxygen build started")

    # note the option ALL which allows to build the docs together with the application
    add_custom_target( doc_doxygen ALL
            COMMAND ${DOXYGEN_EXECUTABLE} ${DOXYGEN_OUT}
            WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
            COMMENT "Generating API documentation with Doxygen"
            VERBATIM )
else (DOXYGEN_FOUND)
    message("Doxygen need to be installed to generate the doxygen documentation")
endif (DOXYGEN_FOUND)