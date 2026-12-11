#ifndef ARBOLITO_H
#define ARBOLITO_H

#define ID_MINIMO 1
#define ID_MAXIMO 100
#define TAM_PUERTO 50

#define RECIBIDO 1
#define EN_ALMACENAMIENTO 2
#define LISTO_PARA_EMBARQUE 3
#define DESPACHADO 4


typedef struct nodo nodo;

struct nodo
{
    int id;
    float peso;
    char puerto[TAM_PUERTO];
    int estado;
    nodo *izq;
    nodo *der;
};

const char *nombre_estado(int estado);
void mostrar_contenedor(const nodo *contenedor);

nodo *crear_contenedor(int id, float peso, const char *puerto, int estado);
int generar_id(nodo *raiz);
nodo *insertar(nodo *raiz, nodo *nuevo);
nodo *buscar(nodo *raiz, int id);
int actualizar_estado(nodo *raiz, int id, int estado);
nodo *eliminar(nodo *raiz, int id);

void preorden(const nodo *raiz);
void inorden(const nodo *raiz);
void postorden(const nodo *raiz);

int contar_contenedores(const nodo *raiz);
float peso_total(const nodo *raiz);
void consultar_intervalo(const nodo *raiz, int minimo, int maximo, int *cantidad, float *peso);
const nodo *buscar_anterior(const nodo *raiz, int id);
const nodo *buscar_posterior(const nodo *raiz, int id);

nodo *liberar_arbol(nodo *raiz);

#endif
