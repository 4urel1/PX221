all: perceptron

perceptron: main.o dataset.o perceptron.o
	gcc -Wall -Wextra main.o dataset.o perceptron.o -o perceptron -lm

main.o: src/main.c include/dataset.h include/perceptron.h
	gcc -Wall -Wextra -Iinclude -c src/main.c -o main.o

dataset.o: src/dataset.c include/dataset.h 
	gcc -Wall -Wextra -Iinclude -c src/dataset.c  -o dataset.o

perceptron.o: src/perceptron.c include/perceptron.h include/dataset.h
	gcc -Wall -Wextra -Iinclude -c src/perceptron.c -o perceptron.o

clean:
	rm -f main.o dataset.o perceptron.o perceptron
