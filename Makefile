##########################################
# Pontificia Universidad Javeriana
# Autor: María Fernanda Velandia Gracia
# Fecha: 30/10/2025
# Materia: Sistemas Operativos
# Descripción: Automatización para la compilación de programas para Posix
##########################################

GCC = gcc
FLAGS = -lpthread
MODULO =

PROGRAMAS = labPthread01_Velandia labPthread02_Velandia labPthread03_Velandia labPthread04_Velandia labPthread05_Velandia labPthread06_Velandia labPthread07_Velandia labPthread08_Velandia

labPthread01_Velandia:
	$(GCC) $@.c -o $@ $(FLAGS)
labPthread02_Velandia:
	$(GCC) $@.c -o $@ $(FLAGS)
labPthread03_Velandia:
	$(GCC) $@.c -o $@ $(FLAGS)
labPthread04_Velandia:
	$(GCC) $@.c -o $@ $(FLAGS)
labPthread05_Velandia :
	$(GCC) $@.c -o $@ $(FLAGS)
labPthread06_Velandia :
	$(GCC) $@.c -o $@ $(FLAGS)
labPthread07_Velandia:
	$(GCC) $@.c -o $@ $(FLAGS)
labPthread08_Velandia:
	$(GCC) $@.c -o $@ $(FLAGS)
clean:
	$(RM) $(PROGRAMAS)
