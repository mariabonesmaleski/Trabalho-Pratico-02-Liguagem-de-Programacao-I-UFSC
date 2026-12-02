GCC = gcc
LIMPAR = rm
SRC = ./src/
INCLUDE = ./include/
OBJETOS = ./objs/
EXECUTAVEL = trabalho_02

all: $(SRC)main.c menus.o utils.o
	$(GCC) $(SRC)main.c $(OBJETOS)menus.o $(OBJETOS)utils.o -o $(EXECUTAVEL)

menus.o: $(SRC)menus.c  $(INCLUDE)menus.h
	$(GCC) -c $(SRC)menus.c -o $(OBJETOS)menus.o

utils.o: $(SRC)utils.c $(INCLUDE)utils.h
	$(GCC) -c $(SRC)utils.c -o $(OBJETOS)utils.o

remover:
	$(LIMPAR) $(EXECUTAVEL) $(OBJETOS)* 