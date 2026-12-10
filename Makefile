escalonador: src/*.c src/*.h
	gcc -Wall -Wextra -std=c99 src/*.c -o escalonador

run: escalonador
	./escalonador

clean:
	rm -f escalonador
