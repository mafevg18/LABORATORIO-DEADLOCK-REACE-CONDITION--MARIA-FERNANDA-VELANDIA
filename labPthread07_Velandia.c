/***************************************************
* Pontificia Universidad Javeriana
* Autor: María Fernanda Velandia Gracia
* Fecha: 30/10/2025
* Materia: Sistemas Operativos
* Tema: Comunicación y sincronización entre hilos con variables de condición
* Descripción: Programa que crea dos hilos, uno que asigna un valor y otro que lo reporta, utilizando pthreads.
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
void *reportar(void* nousados){
    
    /*
    pthread_mutex_lock(&mutex);
    while (!notificar)
    {
        pthread_cond_wait(&var_cond, &mutex);
    }
    */
    //Imprime el valor
    printf("El valor es: %d\n", valor);
    /*
    pthread_mutex_unlock(&mutex);
    */
    return NULL;
}

//FUnción del hilo "asignar"
void *asignar(void* nousados){
    
    valor = 20;
    /*
    pthread_mutex_lock(&mutex);
    notificar = true;
    pthread_cond_signal(&var_cond);
    pthread_mutex_unlock(&mutex);
    */
    return NULL;
}


int main(int argc, char *argv[]){
    //Identificador de hilos
    pthread_t reporte, asigne;
    //Creación de hilos
    pthread_create(&reporte, NULL, reportar, NULL);
    pthread_create(&asigne, NULL, asignar, NULL);
    
    void * nousado;
    pthread_join(reporte, &nousado);
    pthread_join(asigne, &nousado);
      
    return 0;
}

/*Resultados:
965 El valor es: 100
35 El valor es: 20
*/

/*Análisis:
La salida muestra dos comportamientos distintos: en 965 ejecuciones, el programa imprimió “El valor es: 100”, mientras que en 35 ejecuciones mostró “El valor es: 20”. Esta variabilidad evidencia la existencia de una condición de carrera, provocada porque el programa no usa las variables de condición ni el mutex que originalmente estaban definidos en el código.Los hilos reportar y asignar se ejecutan sin coordinación, y el orden en que el sistema operativo los planifica determina el resultado.
*/
