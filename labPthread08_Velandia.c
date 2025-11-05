/***************************************************
* Pontificia Universidad Javeriana
* Autor: María Fernanda Velandia Gracia
* Fecha: 30/10/2025
* Materia: Sistemas Operativos
* Tema: Comunicación y sincronización entre hilos con pthread_cond
* Descripción: Programa que crea dos hilos donde uno asigna un valor y otro lo reporta, sincronizados mediante variables de condición y mutex.
****************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>
#include <stdbool.h>

//Variables globales
int valor = 100;
bool notificar = false;

//Variables de sincronización
pthread_cond_t var_cond = PTHREAD_COND_INITIALIZER;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
//Función del hilo "reportar"
void *reportar(void* nousados) {
    //Bloquea el mutex
    pthread_mutex_lock(&mutex);
    while (!notificar) {
        pthread_cond_wait(&var_cond, &mutex);
    }
    //Imprime el valor actualizado
    printf("El valor es: %d\n", valor);
    //Libera el mutex
    pthread_mutex_unlock(&mutex);
    return NULL;
}
//Función del hilo "asignar"
void *asignar(void* nousados) {
    valor = 20;
    //Bloquea el acceso
    pthread_mutex_lock(&mutex);
    notificar = true;
    pthread_cond_signal(&var_cond);
    //Libera el mutex
    pthread_mutex_unlock(&mutex);
    return NULL;
}

int main(int argc, char *argv[]) {
    //Identificador de los hilos
    pthread_t reporte, asigne;
    //Creación de los hilos
    pthread_create(&reporte, NULL, reportar, NULL);
    pthread_create(&asigne, NULL, asignar, NULL);
    void *nousado;
    pthread_join(reporte, &nousado);
    pthread_join(asigne, &nousado);
}

/*Resultados:
   1000 El valor es: 20
*/

/*Análisis:
La salida muestra que, tras 1000 ejecuciones, el resultado fue siempre el mismo:
“El valor es: 20”, lo que evidencia que la comunicación y sincronización entre hilos mediante pthread_cond y pthread_mutex funciona correctamente. En este programa, el hilo reportar espera la señal de condición (pthread_cond_wait) antes de acceder a la variable compartida valor, garantizando que solo la lea después de que el hilo asignar haya actualizado su valor y enviado la notificación.
El hecho de que el resultado sea constante en todas las ejecuciones demuestra que no existen condiciones de carrera ni lecturas prematuras, ya que la variable de condición y el mutex coordinan de forma precisa el flujo de los hilos.
*/
