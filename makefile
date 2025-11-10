make:
	g++ main.cpp menu.cpp character.cpp projectile.cpp -o sfml-app -lsfml-graphics -lsfml-window -lsfml-system
	./sfml-app
	make clean
clean:
	rm main.o
	rm menu.o
	rm sfml-app
	clear
build:

