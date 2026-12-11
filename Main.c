#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "Arbolito.h"

#define TAM_LINEA 128
#define PESO_MAXIMO 100000.0f

int entrada_terminada = 0;

int leer_linea(const char *mensaje, char *linea, int tamano)
{
    int caracter;
    int longitud;

    printf("%s", mensaje);

    if (fgets(linea, tamano, stdin) == NULL)
    {
        entrada_terminada = 1;
        return 0;
    }

    longitud = strlen(linea);
    if (longitud > 0 && linea[longitud - 1] == '\n')
    {
        linea[longitud - 1] = '\0';
        return 1;
    }

    while ((caracter = getchar()) != '\n' && caracter != EOF)
    {
    }
    printf("La entrada es demasiado larga\n");
    return 0;
}

int leer_entero(const char *mensaje, int minimo, int maximo)
{
    char linea[TAM_LINEA];
    char *final;
    long valor;

    while (entrada_terminada == 0)
    {
        if (leer_linea(mensaje, linea, TAM_LINEA) == 0)
        {
            continue;
        }

        valor = strtol(linea, &final, 10);
        if (final != linea && *final == '\0' && valor >= minimo && valor <= maximo)
        {
            return (int)valor;
        }
        printf("Entrada invalida, digite un entero entre %d y %d\n", minimo, maximo);
    }

    return minimo;
}

float leer_peso(const char *mensaje)
{
    char linea[TAM_LINEA];
    char *final;
    float valor;

    while (entrada_terminada == 0)
    {
        if (leer_linea(mensaje, linea, TAM_LINEA) == 0)
        {
            continue;
        }

        valor = strtof(linea, &final);
        if (final != linea && *final == '\0' && valor > 0 && valor <= PESO_MAXIMO)
        {
            return valor;
        }
        printf("Entrada invalida, digite un peso mayor que 0 y hasta %.0f\n", PESO_MAXIMO);
    }

    return 1;
}

void leer_puerto(const char *mensaje, char *destino)
{
    char linea[TAM_LINEA];

    while (entrada_terminada == 0)
    {
        if (leer_linea(mensaje, linea, TAM_LINEA) == 0)
        {
            continue;
        }

        if (linea[strspn(linea, " ")] == '\0')
        {
            printf("El puerto no puede estar vacio\n");
        }
        else if (strlen(linea) >= TAM_PUERTO)
        {
            printf("El puerto debe tener maximo %d caracteres\n", TAM_PUERTO - 1);
        }
        else
        {
            strcpy(destino, linea);
            return;
        }
    }

    strcpy(destino, "Sin destino");
}

int leer_estado()
{
    printf("1. Recibido\n2. En almacenamiento\n3. Listo para embarque\n4. Despachado\n");
    return leer_entero("Elija el estado: ", RECIBIDO, DESPACHADO);
}

void mostrar_menu()
{
    printf("\n Terminal maritima de Buenaventura la gran ciudad \n");
    printf("1. Registrar contenedor\n");
    printf("2. Buscar contenedor\n");
    printf("3. Actualizar estado\n");
    printf("4. Ver recorrido preorden\n");
    printf("5. Ver inventario ordenado (inorden)\n");
    printf("6. Ver recorrido postorden\n");
    printf("7. Contar contenedores\n");
    printf("8. Calcular peso total\n");
    printf("9. Eliminar contenedor\n");
    printf("10. Consultar por intervalo de ID\n");
    printf("11. Ver el anterior y posterior del ID\n");
    printf("0. Salir\n");
}

nodo *registrar(nodo *raiz)

{
    nodo *nuevo;
    float peso;
    char puerto[TAM_PUERTO];
    int estado;
    int id;

    id = generar_id(raiz);
    if (id == 0)
    {
        printf("Ya estan registrados los %d identificadores posibles\n", ID_MAXIMO - ID_MINIMO + 1);
        return raiz;
    }

    peso = leer_peso("Peso en toneladas: ");
    leer_puerto("Puerto de destino: ", puerto);
    estado = leer_estado();

    if (entrada_terminada == 1)
    {
        return raiz;
    }

    nuevo = crear_contenedor(id, peso, puerto, estado);
    if (nuevo == NULL)
    {
        printf("No hay memoria\n");
        return raiz;
    }

    raiz = insertar(raiz, nuevo);
    printf("Contenedor registrado con el ID %d\n", id);
    return raiz;
}

void consultar(nodo *raiz)
{
    nodo *encontrado;
    int id;

    if (raiz == NULL)
    {
        printf("No hay contenedores todavia\n");
        return;
    }

    id = leer_entero("Digite el ID a buscar: ", ID_MINIMO, ID_MAXIMO);
    encontrado = buscar(raiz, id);

    if (encontrado == NULL)
    {
        printf("No existe un contenedor con ese ID\n");
    }
    else
    {
        mostrar_contenedor(encontrado);
    }
}

void cambiar_estado(nodo *raiz)
{
    int id;
    int estado;

    if (raiz == NULL)
    {
        printf("No hay contenedores todavia\n");
        return;
    }

    id = leer_entero("Digite el ID a actualizar: ", ID_MINIMO, ID_MAXIMO);
    if (buscar(raiz, id) == NULL)
    {
        printf("No existe un contenedor con ese ID\n");
        return;
    }

    estado = leer_estado();
    if (entrada_terminada == 1)
    {
        return;
    }

    actualizar_estado(raiz, id, estado);
    printf("Estado actualizado!\n");
}

void ver_recorrido(nodo *raiz, int tipo)
{
    if (raiz == NULL)
    {
        printf("No hay contenedores todavia\n");
        return;
    }

    if (tipo == 1)
    {
        printf("\nRecorrido preorden\n");
        preorden(raiz);
    }
    else if (tipo == 2)
    {
        printf("\nInventario ordenado por ID (inorden)\n");
        inorden(raiz);
    }
    else
    {
        printf("\nRecorrido postorden\n");
        postorden(raiz);
    }
}

nodo *retirar(nodo *raiz)
{
    int id;

    if (raiz == NULL)
    {
        printf("No hay contenedores todavia\n");
        return raiz;
    }

    id = leer_entero("Digite el ID a eliminar: ", ID_MINIMO, ID_MAXIMO);
    if (buscar(raiz, id) == NULL)
    {
        printf("No existe un contenedor con ese ID\n");
        return raiz;
    }

    raiz = eliminar(raiz, id);
    printf("Contenedor eliminado!\n");
    return raiz;
}

void consultar_rango(nodo *raiz)
{
    int minimo;
    int maximo;
    int cantidad = 0;
    float peso = 0;

    if (raiz == NULL)
    {
        printf("No hay contenedores todavia\n");
        return;
    }

    minimo = leer_entero("ID minimo del intervalo: ", ID_MINIMO, ID_MAXIMO);
    maximo = leer_entero("ID maximo del intervalo: ", ID_MINIMO, ID_MAXIMO);

    if (minimo > maximo)
    {
        printf("El ID minimo no puede ser mayor que el maximo\n");
        return;
    }

    printf("\nContenedores entre %d y %d\n", minimo, maximo);
    consultar_intervalo(raiz, minimo, maximo, &cantidad, &peso);

    if (cantidad == 0)
    {
        printf("No hay contenedores en ese intervalo\n");
    }
    else
    {
        printf("Cantidad: %d | Peso acumulado: %.2f t\n", cantidad, peso);
    }
}

void ver_vecinos(nodo *raiz)
{
    const nodo *anterior;
    const nodo *posterior;
    int id;

    if (raiz == NULL)
    {
        printf("No hay contenedores todavia\n");
        return;
    }

    id = leer_entero("Digite el ID de referencia: ", ID_MINIMO, ID_MAXIMO);
    anterior = buscar_anterior(raiz, id);
    posterior = buscar_posterior(raiz, id);

    if (anterior == NULL)
    {
        printf("No existe un contenedor anterior al ID %d\n", id);
    }
    else
    {
        printf("Anterior: ");
        mostrar_contenedor(anterior);
    }

    if (posterior == NULL)
    {
        printf("No existe un contenedor posterior al ID %d\n", id);
    }
    else
    {
        printf("Posterior: ");
        mostrar_contenedor(posterior);
    }
}

int main()
{
    nodo *raiz = NULL;
    int opcion;

    srand((unsigned int)time(NULL));

    do
    {
        mostrar_menu();
        opcion = leer_entero("Elija una opcion: ", 0, 11);

        switch (opcion)
        {
        case 1:
            raiz = registrar(raiz);
            break;
        case 2:
            consultar(raiz);
            break;
        case 3:
            cambiar_estado(raiz);
            break;
        case 4:
            ver_recorrido(raiz, 1);
            break;
        case 5:
            ver_recorrido(raiz, 2);
            break;
        case 6:
            ver_recorrido(raiz, 3);
            break;
        case 7:
            printf("Contenedores registrados: %d\n", contar_contenedores(raiz));
            break;
        case 8:
            printf("Peso total: %.2f toneladas\n", peso_total(raiz));
            break;
        case 9:
            raiz = retirar(raiz);
            break;
        case 10:
            consultar_rango(raiz);
            break;
        case 11:
            ver_vecinos(raiz);
            break;
        }
    } while (opcion != 0);

    raiz = liberar_arbol(raiz);
    printf("Memoria liberada. Hasta luego!\n");
    return 0;
}