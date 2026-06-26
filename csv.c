#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "csv.h"

void cargarPacientes(HashMap *map, char *archivo)
{
    FILE *fp = fopen(archivo, "r");

    if (fp == NULL)
    {
        printf("No se pudo abrir el archivo %s.\n", archivo);
        return;
    }

    char linea[256];

    fgets(linea, sizeof(linea), fp); 

    while (fgets(linea, sizeof(linea), fp))
    {
        if (linea[0] == '\n' || linea[0] == '\0') {
            continue;
        }

        Paciente *p = malloc(sizeof(Paciente));

        char *token = strtok(linea, ",");
        if (token == NULL) {
            free(p);
            continue;
        }
        strcpy(p->rut, token);

        token = strtok(NULL, ",");
        if (token == NULL) {
            free(p);
            continue;
        }
        strcpy(p->nombre, token);

        token = strtok(NULL, ",");
        if (token == NULL) {
            free(p);
            continue;
        }
        p->edad = atoi(token);

        token = strtok(NULL, ",\n");
        p->factorRiesgo = (token != NULL) ? atoi(token) : 0;

        insertar(map, p->rut, p);
    }

    fclose(fp);
}

void guardarPacientes(HashMap *map, char *archivo)
{
    FILE *fp = fopen(archivo, "w");

    if (fp == NULL)
        return;

    fprintf(fp, "rut,nombre,edad,factorRiesgo\n");

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        Nodo *aux = map->tabla[i];

        while (aux)
        {
            Paciente *p = (Paciente *)aux->dato;

            fprintf(fp, "%s,%s,%d,%d\n",
                p->rut,
                p->nombre,
                p->edad,
                p->factorRiesgo);
            aux = aux->sig;
        }
    }

    fclose(fp);
}