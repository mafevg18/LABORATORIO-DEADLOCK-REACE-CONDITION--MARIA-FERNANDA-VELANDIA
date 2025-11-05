/***************************************************
* Pontificia Universidad Javeriana
* Autor: María Fernanda Velandia Gracia
* Fecha: 30/10/2025
* Materia: Sistemas Operativos
* Tema: Creación y sincronización de hilos con pthreads
* Descripción: Programa que crea 20 hilos para calcular el cuadrado de los números del 1 al 20 y acumula su suma total.
****************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>

//Variable global de hilos
int acumulado =0;

//Función de cada hilo
void *cuadrados(void *x){
int xi = (intptr_t)x;
acumulado +=xi*xi;
return NULL;
}
int main (){
//Arreglo de hilos
pthread_t WorkersTh[20];
	//Creación de los hilos
	for (int i=0; i<20;i++)
	pthread_create(&WorkersTh[i], NULL, &cuadrados,(void * )(intptr_t)(i+1));

	for(int i=0;i<20;i++){
	void *acumulado;
	pthread_join(WorkersTh[i], &acumulado);
		
	}
	//Se imprime el resultado final
	printf("Valor suma cuadrados = %d \n", acumulado);
	return 0;
    
}

/*Resultados:
Valor suma cuadrados = 2870 
*/

/*Análisis:
La salida muestra que el valor final de la suma de los cuadrados es 2870, lo cual corresponde al resultado correcto de la operación 1²+2²+3²+...+20² = 2870. Esto indica que, en esta ejecución, los 20 hilos lograron actualizar la variable global acumulado sin producir errores visibles. Sin embargo, este resultado correcto es circunstancial, ya que el programa no utiliza mecanismos de sincronización como mutex para proteger el acceso concurrente a la variable compartida.
*/
