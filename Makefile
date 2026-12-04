CC = gcc
CFLAGS = -Wall

crashTech: main.o year_data.o age_data.o
	$(CC) -o crashTech main.o year_data.o age_data.o

main.o: main.c year_data.h age_data.h
	$(CC) $(CFLAGS) -c main.c

year_data.o: year_data.c year_data.h
	$(CC) $(CFLAGS) -c year_data.c

age_data.o: age_data.c age_data.h
	$(CC) $(CFLAGS) -c age_data.c

clean:
	rm -f *.o crashTech
