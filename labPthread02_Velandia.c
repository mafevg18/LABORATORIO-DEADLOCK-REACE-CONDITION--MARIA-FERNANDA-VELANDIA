/***************************************************
* Pontificia Universidad Javeriana
* Autor: María Fernanda Velandia Gracia
* Fecha: 30/10/2025
* Materia: Sistemas Operativos
* Tema: Sincronización de hilos con mutex
* Descripción: Programa que crea varios hilos usando pthreads y sincroniza el acceso a una variable compartida mediante un mutex.
****************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
//Definicion del número de hilos
#define NTHREADS 10
//Declaración del mutex
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
int counter = 0;

//Función para cada hilo
void *thread_function(void *arg) {
    //Se obtiene el número de hilo
    int t = *((int *)(arg));
    // Se imprime el hilo y su identificador único
    printf("Thread number: %d | Thread ID %ld\n", t, pthread_self());
    //Se bloquea el acceso a la variable
    pthread_mutex_lock(&mutex1);
    counter++;
    //Se libera el mutex para los otros hilos
    pthread_mutex_unlock(&mutex1);
    return NULL;
}

int main() {
    pthread_t thread_id[NTHREADS];
    int i;
    //Creación de hilos
    for(i = 0; i < NTHREADS; i++) {
        pthread_create(&thread_id[i], NULL, thread_function, &i);
    }

    //Se imprime el valor final del contador
    printf("Final counter value: %d\n", counter);
    return 0;
}

/* Resultados:
Thread number: 3 | Thread ID 125915979839040
Thread number: 4 | Thread ID 125915971446336
Thread number: 4 | Thread ID 125915954660928
Thread number: 4 | Thread ID 125915963053632
Thread number: 8 | Thread ID 125915946268224
Thread number: 5 | Thread ID 125915809969728
Final counter value: 6
Thread number: 10 | Thread ID 125915937875520
Thread number: 29317 | Thread ID Thread number: 29317 | Thread ID 125915921090112
Thread number: 29317 | Thread ID 125915912697408
Thread number: 29317 | Thread ID 125915929482816
Thread number: 29317 | Thread ID 125915929482816
*/

/*Análisis:
Se crearon varios hilos y utilizamos mutex para proteger el acceso a la variable compartida(contador)la sincronización no fue completamente efectiva debido a un error en el paso de argumentos y a la falta de espera con pthread_join(). Algunos hilos imprimen valores incoherentes en su número de hilo, como “29317”, lo que ocurre porque todos los hilos reciben la misma dirección de memoria. Mientras los hilos se ejecutan, el valor de i en el bucle principal sigue cambiando, por lo que leen un número distinto al esperado, generando resultados erroneos.
El valor final del contador muestra que no todos los hilos alcanzaron a incrementat la variable compartida antes de que el programa terminara, ya que la función principal o esperó la finalización de los hilos creados, finalizando antes de que todos ejecutaran su función.
*/
