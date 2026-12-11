#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Arbolito.h"

const char *nombre_estado(int estado)
{
    if (estado == RECIBIDO)
    {
        return "Recibido";
    }
    if (estado == EN_ALMACENAMIENTO)
    {
        return "En almacenamiento";
    }
    if (estado == LISTO_PARA_EMBARQUE)
    {
        return "Listo para embarque";
    }
    if (estado == DESPACHADO)
    {
        return "Despachado";
    }
    return "Desconocido";
}

void mostrar_contenedor(const nodo *contenedor)
{
    printf("ID: %3d | Peso: %.2f t | Destino: %s | Estado: %s\n",
           contenedor->id,
           contenedor->peso,
           contenedor->puerto,
           nombre_estado(contenedor->estado));
}

nodo *crear_contenedor(int id, float peso, const char *puerto, int estado)
{
    nodo *nuevo = (nodo *)malloc(sizeof(nodo));

    if (nuevo == NULL)
    {
        return NULL;
    }

    nuevo->id = id;
    nuevo->peso = peso;
    strncpy(nuevo->puerto, puerto, TAM_PUERTO - 1);
    nuevo->puerto[TAM_PUERTO - 1] = '\0';
    nuevo->estado = estado;
    nuevo->izq = NULL;
    nuevo->der = NULL;

    return nuevo;
}

int generar_id(nodo *raiz)
{
    int id;
    int posibles = ID_MAXIMO - ID_MINIMO + 1;

    if (contar_contenedores(raiz) >= posibles)
    {
        return 0;
    }

    do
    {
        id = ID_MINIMO + rand() % posibles;
    } while (buscar(raiz, id) != NULL);

    return id;
}

nodo *insertar(nodo *raiz, nodo *nuevo)
{
    if (raiz == NULL)
    {
        return nuevo;
    }

    if (nuevo->id < raiz->id)
    {
        raiz->izq = insertar(raiz->izq, nuevo);
    }
    else if (nuevo->id > raiz->id)
    {
        raiz->der = insertar(raiz->der, nuevo);
    }

    return raiz;
}

nodo *buscar(nodo *raiz, int id)
{
    if (raiz == NULL || raiz->id == id)
    {
        return raiz;
    }

    if (id < raiz->id)
    {
        return buscar(raiz->izq, id);
    }

    return buscar(raiz->der, id);
}

int actualizar_estado(nodo *raiz, int id, int estado)
{
    nodo *contenedor = buscar(raiz, id);

    if (contenedor == NULL)
    {
        return 0;
    }

    contenedor->estado = estado;
    return 1;
}

nodo *eliminar(nodo *raiz, int id)
{
    nodo *hijo;
    nodo *sucesor;

    if (raiz == NULL)
    {
        return NULL;
    }

    if (id < raiz->id)
    {
        raiz->izq = eliminar(raiz->izq, id);
    }
    else if (id > raiz->id)
    {
        raiz->der = eliminar(raiz->der, id);
    }
    else
    {
        if (raiz->izq == NULL)
        {
            hijo = raiz->der;
            free(raiz);
            return hijo;
        }

        if (raiz->der == NULL)
        {
            hijo = raiz->izq;
            free(raiz);
            return hijo;
        }

        sucesor = raiz->der;
        while (sucesor->izq != NULL)
        {
            sucesor = sucesor->izq;
        }

        raiz->id = sucesor->id;
        raiz->peso = sucesor->peso;
        strcpy(raiz->puerto, sucesor->puerto);
        raiz->estado = sucesor->estado;

        raiz->der = eliminar(raiz->der, sucesor->id);
    }

    return raiz;
}

void preorden(const nodo *raiz)
{
    if (raiz == NULL)
    {
        return;
    }

    mostrar_contenedor(raiz);
    preorden(raiz->izq);
    preorden(raiz->der);
}

void inorden(const nodo *raiz)
{
    if (raiz == NULL)
    {
        return;
    }

    inorden(raiz->izq);
    mostrar_contenedor(raiz);
    inorden(raiz->der);
}

void postorden(const nodo *raiz)
{
    if (raiz == NULL)
    {
        return;
    }

    postorden(raiz->izq);
    postorden(raiz->der);
    mostrar_contenedor(raiz);
}

int contar_contenedores(const nodo *raiz)
{
    if (raiz == NULL)
    {
        return 0;
    }

    return 1 + contar_contenedores(raiz->izq) + contar_contenedores(raiz->der);
}

float peso_total(const nodo *raiz)
{
    if (raiz == NULL)
    {
        return 0;
    }

    return raiz->peso + peso_total(raiz->izq) + peso_total(raiz->der);
}

void consultar_intervalo(const nodo *raiz, int minimo, int maximo, int *cantidad, float *peso)
{
    if (raiz == NULL)
    {
        return;
    }

    if (raiz->id > minimo)
    {
        consultar_intervalo(raiz->izq, minimo, maximo, cantidad, peso);
    }

    if (raiz->id >= minimo && raiz->id <= maximo)
    {
        mostrar_contenedor(raiz);
        *cantidad = *cantidad + 1;
        *peso = *peso + raiz->peso;
    }

    if (raiz->id < maximo)
    {
        consultar_intervalo(raiz->der, minimo, maximo, cantidad, peso);
    }
}

const nodo *buscar_anterior(const nodo *raiz, int id)
{
    const nodo *candidato;

    if (raiz == NULL)
    {
        return NULL;
    }

    if (raiz->id >= id)
    {
        return buscar_anterior(raiz->izq, id);
    }

    candidato = buscar_anterior(raiz->der, id);
    if (candidato != NULL)
    {
        return candidato;
    }

    return raiz;
}

const nodo *buscar_posterior(const nodo *raiz, int id)
{
    const nodo *candidato;

    if (raiz == NULL)
    {
        return NULL;
    }

    if (raiz->id <= id)
    {
        return buscar_posterior(raiz->der, id);
    }

    candidato = buscar_posterior(raiz->izq, id);
    if (candidato != NULL)
    {
        return candidato;
    }

    return raiz;
}

nodo *liberar_arbol(nodo *raiz)
{
    if (raiz == NULL)
    {
        return NULL;
    }

    liberar_arbol(raiz->izq);
    liberar_arbol(raiz->der);
    free(raiz);

    return NULL;
}