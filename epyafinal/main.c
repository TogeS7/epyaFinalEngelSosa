#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#define MAX_TAREAS 100

typedef struct {
    char titulo[100];
    char descripcion[250];
    int estado;
    int dificultad;
    char vencimiento[11];
    char creacion[11];
    char ultimaEdicion[11];
} Tarea;

Tarea tareas[MAX_TAREAS];
int totalTareas = 0;

//prototipo comp
void mostrarMenu();
void verMisTareas();
void mostrarMenuVerTareas();
void mostrarListadoTareas(Tarea tareas[], int total);
void mostrarDetallesTarea(Tarea* t);
void editarTarea(Tarea* t);
const char* obtenerEstado(int estado);
const char* obtenerDificultad(int dificultad);
void buscarTareaPorTitulo();
int contieneTexto(const char* texto, const char* clave);
void limpiarBuffer();
void agregarTarea();
void mostrarTareasPorEstado(int estado);
void guardarTareas();
void cargarTareas();
void ordenarTareasPorTitulo();
void obtenerFechaActual(char* buffer);
int leerEnteroEnRango(int min, int max, int valorDefault);

int main() {
    int opcion;

    cargarTareas(); 

    do {
        mostrarMenu();
        printf("> ");
        if (scanf("%d", &opcion) != 1) {
            printf("\nEntrada invalida. Debes ingresar un numero entre 0 y 4.\n");
            limpiarBuffer();
            continue;
        }
        switch (opcion) {
            case 1: verMisTareas(); break;
            case 2: buscarTareaPorTitulo(); break;
            case 3: agregarTarea(); break;
            case 4: ordenarTareasPorTitulo();
                    guardarTareas();
                    printf("\nTareas ordenadas alfabeticamente.\n");
                    break;
            case 0: printf("Saliendo...\n"); break;
            default: printf("Opcion invalida. Intenta de nuevo.\n"); break;
        }
    } while (opcion != 0);

    return 0;
}

void mostrarMenu() {
  printf("\nHola Olivia!\n");
printf("Que deseas hacer?\n\n");
    printf("[1] Ver Mis Tareas.\n");
    printf("[2] Buscar una Tarea.\n");
    printf("[3] Agregar una Tarea.\n");
    printf("[4] Ordenar tareas por titulo.\n");
    printf("[0] Salir.\n\n");
}

void mostrarMenuVerTareas() {
    printf("\nQue tareas deseas ver?\n\n");
    printf("[1] Todas\n[2] Pendientes\n[3] En curso\n[4] Terminadas\n[0] Volver\n\n");
}

void verMisTareas() {
    int opcion;
    do {
        mostrarMenuVerTareas();
        printf("> ");
        if (scanf("%d", &opcion) != 1) {
            printf("\nEntrada invalida.\n");
            limpiarBuffer();
            continue;
        }
        switch (opcion) {
            case 1: mostrarListadoTareas(tareas, totalTareas); break;
            case 2: mostrarTareasPorEstado(0); break;
            case 3: mostrarTareasPorEstado(1); break;
            case 4: mostrarTareasPorEstado(2); break;
            case 0: printf("\nVolviendo al menu principal...\n"); break;
            default: printf("\nOpcion invalida. Intenta de nuevo.\n"); break;
        }
    } while (opcion != 0);
}

void mostrarListadoTareas(Tarea tareas[], int total) {
    int opcion;
    do {
        printf("\nEstas son todas tus tareas.\n\n");
        for (int i = 0; i < total; i++) printf("[%d] %s\n", i + 1, tareas[i].titulo);
        printf("\nDeseas ver los detalles de alguna? (0 para volver)\n> ");
        if (scanf("%d", &opcion) != 1) {
            printf("Entrada invalida.\n"); limpiarBuffer(); continue;
        }
        if (opcion == 0) break;
        if (opcion > 0 && opcion <= total) mostrarDetallesTarea(&tareas[opcion - 1]);
        else printf("Numero fuera de rango.\n");
    } while (1);
}


void agregarTarea() {
    if (totalTareas >= MAX_TAREAS) {
        printf("\nNo se pueden agregar mas tareas.\n"); 
        return;
    }

    Tarea nueva;
    char buffer[256];

    limpiarBuffer();
    printf("\nCreando nueva tarea:\n\n");

    printf("1. Titulo: ");
    fgets(nueva.titulo, 100, stdin);
    nueva.titulo[strcspn(nueva.titulo, "\n")] = '\0';

    printf("2. Descripcion: ");
    fgets(nueva.descripcion, 250, stdin);
    nueva.descripcion[strcspn(nueva.descripcion, "\n")] = '\0';

    printf("3. Estado ([0] Pendiente, [1] En curso, [2] Terminada, [3] Cancelada): ");

   nueva.estado = leerEnteroEnRango(0, 3, 0);

    printf("4. Dificultad (1-3, ENTER = facil): ");

   nueva.dificultad = leerEnteroEnRango(1, 3, 1);

    printf("5. Vencimiento (dd/mm/aaaa): ");
    fgets(nueva.vencimiento, 11, stdin);
    nueva.vencimiento[strcspn(nueva.vencimiento, "\n")] = '\0';

    obtenerFechaActual(nueva.creacion);
    obtenerFechaActual(nueva.ultimaEdicion);

    tareas[totalTareas++] = nueva;
    guardarTareas();

    printf("\nDatos guardados! Presiona ENTER para continuar...");
    getchar();
}

void editarTarea(Tarea* t) {
    char buffer[256];

    printf("\nEditando tarea: %s\n\n", t->titulo);
    printf("- Deja en blanco para mantener.\n- Escribe un solo espacio para vaciar el campo.\n\n");
    limpiarBuffer();

    printf("1. Descripcion:\n> ");
    fgets(buffer, 256, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    if (strlen(buffer) > 0) {
        if (strcmp(buffer, " ") == 0) t->descripcion[0] = '\0';
        else strcpy(t->descripcion, buffer);
    }

  printf("2. Estado ([0] Pend, [1] Curso, [2] Term, [3] Canc): \n> ");
t->estado = leerEnteroEnRango(0, 3, t->estado);

printf("3. Dificultad (1-3):\n> ");
t->dificultad = leerEnteroEnRango(1, 3, t->dificultad);

    printf("4. Vencimiento (dd/mm/aaaa):\n> ");
    fgets(buffer, 256, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    if (strlen(buffer) > 0) {
        if (strcmp(buffer, " ") == 0) t->vencimiento[0] = '\0';
        else strncpy(t->vencimiento, buffer, 10);
    }

    obtenerFechaActual(t->ultimaEdicion);
    guardarTareas();

    printf("\nDatos guardados!\nPresiona ENTER para continuar...");
    getchar();
}

void buscarTareaPorTitulo() {
    char clave[100];
    Tarea* resultados[MAX_TAREAS];
    int totalResultados = 0, opcion;

    limpiarBuffer();
    printf("\nBuscar titulo:\n> ");
    fgets(clave, 100, stdin);
    clave[strcspn(clave, "\n")] = '\0';

    for (int i = 0; i < totalTareas; i++)
        if (contieneTexto(tareas[i].titulo, clave)) resultados[totalResultados++] = &tareas[i];

    if (totalResultados == 0) {
        printf("\nNo hay coincidencias. Presiona ENTER para continuar..."); getchar(); return;
    }

    do {
        printf("\nResultados:\n\n");
        for (int i = 0; i < totalResultados; i++) printf("[%d] %s\n", i + 1, resultados[i]->titulo);
        printf("\nVer detalles (numero) o 0 para volver:\n> ");
        if (scanf("%d", &opcion) != 1) { limpiarBuffer(); continue; }
        if (opcion == 0) break;
        if (opcion > 0 && opcion <= totalResultados) mostrarDetallesTarea(resultados[opcion - 1]);
        else printf("Numero fuera de rango.\n");
    } while (1);
}


void mostrarTareasPorEstado(int estado) {
    Tarea* filtradas[MAX_TAREAS];
    int cantidad = 0;
    for (int i = 0; i < totalTareas; i++)
        if (tareas[i].estado == estado) filtradas[cantidad++] = &tareas[i];

    if (cantidad == 0) {
        printf("\nNo hay tareas con ese estado.\nPresiona ENTER para continuar...");
        limpiarBuffer(); getchar(); return;
    }

    int opcion;
    do {
        printf("\nTareas encontradas:\n\n");
        for (int i = 0; i < cantidad; i++) printf("[%d] %s\n", i + 1, filtradas[i]->titulo);
        printf("\nDeseas ver los detalles de alguna? (0 para volver)\n> ");
        if (scanf("%d", &opcion) != 1) { printf("Entrada invalida.\n"); limpiarBuffer(); continue; }
        if (opcion == 0) break;
        if (opcion > 0 && opcion <= cantidad) mostrarDetallesTarea(filtradas[opcion - 1]);
        else printf("Numero fuera de rango.\n");
    } while (1);
}

void mostrarDetallesTarea(Tarea* t) {
    char opcion;
    printf("\nTarea seleccionada:\n\n  %s\n\n  %s\n\n  Estado: %s\n  Dificultad: %s\n  Vencimiento: %s\n  Creacion: %s\n  Ultima edicion: %s\n",
           t->titulo,
           strlen(t->descripcion) > 0 ? t->descripcion : "[Sin descripcion]",
           obtenerEstado(t->estado),
           obtenerDificultad(t->dificultad),
           strlen(t->vencimiento) > 0 ? t->vencimiento : "Sin Datos",
           strlen(t->creacion) > 0 ? t->creacion : "Sin Datos",
           strlen(t->ultimaEdicion) > 0 ? t->ultimaEdicion : "Sin Datos");
    printf("\nEditar (E) o volver (0)?\n> ");
    scanf(" %c", &opcion);
    if (opcion == 'E' || opcion == 'e') editarTarea(t);
    else printf("\nVolviendo...\n");
}

void guardarTareas() {
    FILE *f = fopen("tareas.dat", "wb");
    if (f == NULL) {
        printf("Error al guardar archivo.\n");
        return;
    }
    fwrite(&totalTareas, sizeof(int), 1, f);
    fwrite(tareas, sizeof(Tarea), totalTareas, f);
    fclose(f);
}

void cargarTareas() {
    FILE *f = fopen("tareas.dat", "rb");
    if (f == NULL) return; 
    fread(&totalTareas, sizeof(int), 1, f);
    fread(tareas, sizeof(Tarea), totalTareas, f);
    fclose(f);
}

void ordenarTareasPorTitulo() {
    for (int i = 0; i < totalTareas - 1; i++) {
        for (int j = i + 1; j < totalTareas; j++) {
            if (stricmp(tareas[i].titulo, tareas[j].titulo) > 0) { 
                Tarea aux = tareas[i];
                tareas[i] = tareas[j];
                tareas[j] = aux;
            }
        }
    }
}
void obtenerFechaActual(char* buffer) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(buffer, "%02d/%02d/%04d",
            tm.tm_mday,
            tm.tm_mon + 1,
            tm.tm_year + 1900);
}

const char* obtenerEstado(int estado) {
    if (estado == 0) return "Pendiente";
    if (estado == 1) return "En curso";
    if (estado == 2) return "Terminada";
    if (estado == 3) return "Cancelada";
    return "Sin Datos";
}

const char* obtenerDificultad(int dificultad) {
    if (dificultad == 1) return "[*..]";
    if (dificultad == 2) return "[**.]";
    if (dificultad == 3) return "[***]";
    return "Sin Datos";
}

int contieneTexto(const char* texto, const char* clave) {
    char copiaTexto[100], copiaClave[100];
    strncpy(copiaTexto, texto, sizeof(copiaTexto));
    strncpy(copiaClave, clave, sizeof(copiaClave));
    for (int i = 0; copiaTexto[i]; i++) copiaTexto[i] = tolower(copiaTexto[i]);
    for (int i = 0; copiaClave[i]; i++) copiaClave[i] = tolower(copiaClave[i]);
    return strstr(copiaTexto, copiaClave) != NULL;
}

void limpiarBuffer() {
    while (getchar() != '\n');
}

int leerEnteroEnRango(int min, int max, int valorDefault) {
    char buffer[256];
    fgets(buffer, sizeof(buffer), stdin);

    int n = atoi(buffer);

    if (n >= min && n <= max)
        return n;

    return valorDefault;
}