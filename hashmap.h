#ifndef HASHMAP_H
#define HASHMAP_H

#define TABLE_SIZE 101

typedef struct Nodo {
    char rut[20];
    void *dato;
    struct Nodo *sig;
} Nodo;

typedef struct {
    Nodo *tabla[TABLE_SIZE];
} HashMap;

HashMap *crearHashMap();

void insertar(HashMap *map, char *rut, void *dato);

void *buscar(HashMap *map, char *rut);

void liberarHashMap(HashMap *map);

#endif