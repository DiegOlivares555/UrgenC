#ifndef CSV_H
#define CSV_H

#include "hashmap.h"
#include "paciente.h"

void cargarPacientes(HashMap *map, char *archivo);

void guardarPacientes(HashMap *map, char *archivo);

#endif