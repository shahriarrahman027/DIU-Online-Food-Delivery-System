foodApp: main.c admin.c user.c database.c
	gcc main.c admin.c user.c database.c -o foodApp

run: foodApp
	./foodApp

clean:
	rm -f foodApp