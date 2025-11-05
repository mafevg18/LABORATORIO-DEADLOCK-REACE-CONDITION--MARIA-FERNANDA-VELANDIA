/***************************************************
* Pontificia Universidad Javeriana
* Autor: María Fernanda Velandia Gracia
* Fecha: 30/10/2025
* Materia: Sistemas Operativos
* Tema: Sincronización de hilos con mutex
* Descripción: Programa que crea tres hilos concurrentes,los cuales ejecutan una función protegida por un mutex para evitar condiciones de carrera.
****************************************************/

#include <stdio.h>
#include <pthread.h>
#include <string.h>
#include <stdlib.h>

//Declaración variables
pthread_t tid[3];
int counter;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void* compute(void* arg) {
    unsigned long i = 0;
    //Bloquea el mutex para un solo hilo
    pthread_mutex_lock(&lock);	
    counter += 1;
    printf("\nJob %d has started\n", counter);

    for (i = 0; i < 0xFFFFFFFF; i++);
    
    printf("\nJob %d has finished\n", counter);
    //Libera el mutex para que el otro hilo entre
    pthread_mutex_unlock(&lock);

    return NULL;
}

int main(void) {
    int i = 0;
    int error;
    //Creación de hilos
    while (i < 3) {
        error = pthread_create(&(tid[i]), NULL, &compute, NULL);
        if (error != 0)
            printf("\nThread can't be created: [%s]\n", strerror(error));
        i++;
    }

    pthread_join(tid[0], NULL);
    pthread_join(tid[1], NULL);
    pthread_join(tid[2], NULL);

    return 0;
}

/* Resultados:
Job 1 has started

Job 1 has finished

Job 2 has started

Job 2 has finished

Job 3 has started

Job 3 has finished
*/

/*Análisis:
El uso del mutex logró una sincronización completa y correcta entre los tres hilos. Cada hilo entra a la función compute() de forma exclusiva, impidiendo que más de uno ejecute el bloque protegido al mismo tiempo. Esto se aprecia en el orden secuencial de los mensajes: primero se muestra que el Job 1 inicia y termina, luego Job 2 y finalmente Job 3, sin superposición o mezcla de impresiones.
El incremento del contador se realiza también de manera controlada dentro del mutex, garantizando que cada hilo trabaje con un valor único y actualizado. En consecuencia, no se presentan condiciones de carrera, y el flujo del programa mantiene un comportamiento predecible y ordenado, a pesar de la concurrencia. Esta salida confirma que la sincronización con mutex se implementó correctamente, asegurando exclusión mutua y consistencia en el acceso a los recursos compartidos.
*/


