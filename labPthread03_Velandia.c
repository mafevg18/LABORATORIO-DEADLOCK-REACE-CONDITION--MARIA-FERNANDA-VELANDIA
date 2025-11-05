/***************************************************
* Pontificia Universidad Javeriana
* Autor: María Fernanda Velandia Gracia
* Fecha: 30/10/2025
* Materia: Sistemas Operativos
* Tema: Sincronización de hilos con variables de condición y mutex
* Descripción: Programa que utiliza dos hilos para incrementar un contador compartido, controlando su ejecución mediante el uso de mutex y variables de condición.
****************************************************/

#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>

//Inicialización de mutex
pthread_mutex_t count_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t condition_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condition_cond = PTHREAD_COND_INITIALIZER;

//Declaración de variables
int count = 0;
#define COUNT_DONE 15
#define COUNT_HALT1 4
#define COUNT_HALT2 11
//Función del primer hilo
void *count01() {
    for(;;) {
    	//Bloquea el mutex
        pthread_mutex_lock(&condition_mutex);
        while( count >= COUNT_HALT1 && count <= COUNT_HALT2 ) {
            pthread_cond_wait(&condition_cond, &condition_mutex);
        }
        //Libera el mutex
        pthread_mutex_unlock(&condition_mutex);
	//Bloquea el mutex principal
        pthread_mutex_lock(&count_mutex);
        count++;
        printf("Counter value functionCount == 01 ==: %d\n", count);
        pthread_mutex_unlock(&count_mutex);
	//SI llega al límite el hilo finaliza
        if(count >= COUNT_DONE) return NULL;
    }
}
//FUnción del segundo hilo
void *count02() {
    for(;;) {
    	//Bloquea el mutex
        pthread_mutex_lock(&condition_mutex);
        if( count < COUNT_HALT1 || count > COUNT_HALT2 ) {
            pthread_cond_signal(&condition_cond);
        }
        //Libera el mutex
        pthread_mutex_unlock(&condition_mutex);
	//Bloquea el mutex principal
        pthread_mutex_lock(&count_mutex);
	count++;
        printf("Counter value functionCount == 02 ==: %d\n", count);
        pthread_mutex_unlock(&count_mutex);

        if(count >= COUNT_DONE) return NULL;
    }
}

int main() {
    //Declaración identificadores
    pthread_t thread1, thread2;
    //Creación de hilos
    pthread_create(&thread1, NULL, &count01, NULL);
    pthread_create(&thread2, NULL, &count02, NULL);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    exit(0);
}

/*Resultados:
Counter value functionCount == 01 ==: 1
Counter value functionCount == 01 ==: 2
Counter value functionCount == 01 ==: 3
Counter value functionCount == 01 ==: 4
Counter value functionCount == 02 ==: 5
Counter value functionCount == 02 ==: 6
Counter value functionCount == 02 ==: 7
Counter value functionCount == 02 ==: 8
Counter value functionCount == 02 ==: 9
Counter value functionCount == 02 ==: 10
Counter value functionCount == 02 ==: 11
Counter value functionCount == 02 ==: 12
Counter value functionCount == 02 ==: 13
Counter value functionCount == 02 ==: 14
Counter value functionCount == 02 ==: 15
Counter value functionCount == 01 ==: 16
*/

/*Análisis:
La sincronización entre hilos mediante mutex y variables de condición. Al inicio, el hilo 1 (count01) incrementa el contador hasta alcanzar el valor 4, momento en el que entra en espera debido a la condición definida (COUNT_HALT1 = 4 y COUNT_HALT2 = 11). Desde ese punto, la ejecución pasa al hilo 2 (count02), que continúa incrementando el contador mientras el valor de count esté dentro del rango bloqueado para el hilo 1. Este comportamiento se observa en la secuencia de impresiones, donde después del valor 4, solo el hilo 2 sigue ejecutando hasta llegar al valor 15.

Una vez que el contador supera el valor límite (COUNT_HALT2 = 11), el hilo 2 envía una señal con pthread_cond_signal() que permite al hilo 1 retomar su ejecución. Finalmente, el hilo 1 realiza el último incremento hasta 16, completando el ciclo antes de que ambos hilos finalicen. En conjunto, la salida confirma que la sincronización entre mutex y variables de condición funciona correctamente: se evita que ambos hilos modifiquen la variable compartida simultáneamente, y se establece un control ordenado sobre cuándo cada hilo puede actuar según el valor del contador.
*/
