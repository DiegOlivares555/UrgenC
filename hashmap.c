#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hashmap.h"

unsigned int hash(char *key)
{
    unsigned int h = 0;

    while (*key)
    {
        h = h * 31 + *key;
        key++;
    }

    return h % TABLE_SIZE;
}

HashMap *crearHashMap()
{
    HashMap *map = malloc(sizeof(HashMap));

    for (int i = 0; i < TABLE_SIZE; i++)
        map->tabla[i] = NULL;

    return map;
}

void insertar(HashMap *map, char *rut, void *dato)
{
    unsigned int indice = hash(rut);

    Nodo *nuevo = malloc(sizeof(Nodo));

    strcpy(nuevo->rut, rut);
    nuevo->dato = dato;

    nuevo->sig = map->tabla[indice];
    map->tabla[indice] = nuevo;
}

void *buscar(HashMap *map, char *rut)
{
    unsigned int indice = hash(rut);

    Nodo *aux = map->tabla[indice];

    while (aux != NULL)
    {
        if (strcmp(aux->rut, rut) == 0)
            return aux->dato;

        aux = aux->sig;
    }

    return NULL;
}

void liberarHashMap(HashMap *map)
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        Nodo *aux = map->tabla[i];

        while (aux)
        {
            Nodo *temp = aux;
            aux = aux->sig;
            free(temp);
        }
    }

    free(map);
}