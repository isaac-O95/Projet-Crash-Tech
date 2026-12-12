# Compilation du programme
crashTech:
	gcc -Wall -Wextra main.c year_data.c age_data.c crash_data.c avl.c -o crashTech

# Nettoyage des fichiers generes
clean:
	rm -f crashTech crashTech.exe *.o

.PHONY: crashTech clean
