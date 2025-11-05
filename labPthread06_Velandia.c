/***************************************************
* Pontificia Universidad Javeriana
* Autor: María Fernanda Velandia Gracia
* Fecha: 30/10/2025
* Materia: Sistemas Operativos
* Tema: Creación y sincronización de hilos con pthreads
* Descripción: Programa que crea 20 hilos para calcular el cuadrado de los números del 1 al 20 y acumula su suma total evitando condiciones de carrera mediante el uso de mutex.
****************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>


int acumulado =0;
//bloqueo CC: condicion de carrera
	pthread_mutex_t bloqueoCC = PTHREAD_MUTEX_INITIALIZER;

//Función que ejecuta cada hilo, calcula el cuadrado	
void *cuadrados(void *x){
	int xi = (intptr_t)x;
	//Bloqueo para acceso al acumulador
	pthread_mutex_lock(&bloqueoCC);
	acumulado +=xi*xi;
	//Desbloqueo del recurso compartido
	pthread_mutex_unlock(&bloqueoCC);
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
1000 Valor suma cuadrados = 2870 
*/

/*Análisis:
El programa calcula correctamente la suma de los cuadrados del 1 al 20, obteniendo siempre el valor 2870 incluso tras 1000 ejecuciones. Esto demuestra que el uso del mutex fue totalmente efectivo para evitar condiciones de carrera en el acceso a la variable compartida acumulado. Cada hilo entra de manera exclusiva, realiza su operación (acumulado += xi*xi) y luego libera el bloqueo, garantizando que las actualizaciones sean seguras y consistentes.

El hecho de que todas las ejecuciones arrojen el mismo resultado confirma que la sincronización con pthread_mutex_lock() y pthread_mutex_unlock() asegura un comportamiento estable del programa, independientemente del orden en que el sistema operativo planifique la ejecución de los hilos.
*/
