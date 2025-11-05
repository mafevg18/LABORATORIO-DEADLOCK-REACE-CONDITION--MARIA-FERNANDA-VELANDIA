/***************************************************
* Pontificia Universidad Javeriana
* Autor: María Fernanda Velandia Gracia
* Fecha: 30/10/2025
* Materia: Sistemas Operativos
* Tema: Creación y ejecución de hilos con pthreads
* Descripción: Programa que crea dos hilos con pthreads y muestra mensajes concurrentemente.
****************************************************/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <pthread.h>

//Función que será ejecutada por cada hilo
void *print_funcion(void *ptr){
	// Se recibe el mensaje
	char *mensaje;
	mensaje = (char *)ptr;
	// Imprimir el mensaje correspondiente al hilo
	printf("Mensaje desde funcion: %s \n", mensaje);

}

int main (int argc, char *argv[]){
	// Declaración de variables
	pthread_t hilo1, hilo2;
	// Definición de los mensajes
	char *mensaje01 = "soy el hilo 1";
	char *mensaje02 = "soy el hilo 2";
	//Creación de los hilos con pthread_create
	int men01 = pthread_create(&hilo1, NULL, print_funcion,(void * )mensaje01);
	int men02 = pthread_create(&hilo2, NULL, print_funcion,(void * )mensaje02);
	// Se imprimen los valores retornados
	printf("Hilo 1= %d\n", men01);
	printf("Hilo 2= %d\n", men02);
	return 0;
}

/*Resultados:
Hilo 1= 0
Mensaje desde funcion: soy el hilo 2 
Hilo 2= 0
*/

/*Análisis:
La salida muestra que ambos hilos fueron creados exitosamente, ya que las funciones pthread_create() devolvieron
el valor 0 para cada uno. Sin embargo, solo se imprimió el mensaje del hilo 2, lo que demuestra la concurrencia de 
la ejecucuión, aunque el hilo 1 fue creado primero, el sistema operativo planifica la ejecución en cualquier orden.
El programa principal finalizó antes que el hilo 1 alcanzara a ejecutar su mensaje. Esto se da porque la función pthread_join(),
que permite al proceso principal esperar la finalización de hilos. Por ende, el hilo 2 logró imprimir su salida mientras que el 
hilo 1 fue interrumpidó.
*/
