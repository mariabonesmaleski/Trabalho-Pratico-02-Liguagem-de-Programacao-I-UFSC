GCC = gcc
LIMPAR = rm
SRC = ./src/
INCLUDE = ./include/
OBJETOS = ./objs/
EXECUTAVEL = trabalho_02

all: $(SRC)main.c menus.o utils.o listas.o relatorios.o
	$(GCC) $(SRC)main.c $(OBJETOS)menus.o $(OBJETOS)utils.o $(OBJETOS)listas.o $(OBJETOS)relatorios.o -o $(EXECUTAVEL)

menus.o: $(SRC)menus.c  $(INCLUDE)menus.h
	$(GCC) -c $(SRC)menus.c -o $(OBJETOS)menus.o

utils.o: $(SRC)utils.c $(INCLUDE)utils.h
	$(GCC) -c $(SRC)utils.c -o $(OBJETOS)utils.o

listas.o: $(SRC)listas.c $(INCLUDE)listas.h
	$(GCC) -c $(SRC)listas.c -o $(OBJETOS)listas.o

relatorios.o: $(SRC)relatorios.c $(INCLUDE)relatorios.h
	$(GCC) -c $(SRC)relatorios.c -o $(OBJETOS)relatorios.o

remover:
	$(LIMPAR) $(EXECUTAVEL) $(OBJETOS)* 