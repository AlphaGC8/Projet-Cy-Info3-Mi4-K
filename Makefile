all : crashTech

main.o : src/main.c include/age_data.h include/year_data.h include/crash_data.h
  gcc -o main.o -c src/main.c

age_data.o : src/age_data.c include/age_data.h
  gcc -o age_data.o -c src/age_data.c

year_data.o : src/year_data.c include/year_data.h
  gcc -o year_data.o -c src/year_data.c

crash_data.o : src/crash_data.c include/crash_data.h
  gcc -o crash_data.o -c src/crash_data.c

crashTech : main.o age_data.o year_data.o crash_data.o
  gcc main.o age_data.o year_data.o crash_data.o -o crashTech

clean :
  rm -f crashTech
  rm -f *.o
