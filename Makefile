all : crashTech
	$(info $(E)              ____----------- _____)
	$(info $(E)\~~~~~~~~~~/~_--~~~------~~~~~     \)
	$(info $(E) `---`\  _-~      |                   \)
	$(info $(E)   _-~  <_         |                     \[])
	$(info $(E) / ___     ~~--[""] |      ________-------'_)
	$(info $(E)> /~` \    |-.   `\~~.~~~~~                _ ~ - _)
	$(info $(E) ~|  ||\%  |       |    ~  ._                ~ _   ~ ._)
	$(info $(E)   `_//|_%  \      |          ~  .              ~-_   /\)
	$(info $(E)          `--__     |    _-____  /\               ~-_ \/.)
	$(info $(E)               ~--_ /  ,/ -~-_ \ \/          _______---~/)
	$(info $(E)                   ~~-/._<   \ \`~~~~~~~~~~~~~     ##--~/)
	$(info $(E)                         \    $(RP) |`------##---~~~~-~  $(RP) $(RP))
	$(info $(E)                          ~-_/_/                  ~~ ~~)

main.o : src/main.c include/main.h include/age_data.h include/year_data.h include/crash_data.h include/bibliotheque.h
	gcc -o main.o -c src/main.c

age_data.o : src/age_data.c include/age_data.h include/bibliotheque.h include/bricabrac.h
	gcc -o age_data.o -c src/age_data.c

year_data.o : src/year_data.c include/year_data.h include/bibliotheque.h include/bricabrac.h
	gcc -o year_data.o -c src/year_data.c

crash_data.o : src/crash_data.c include/crash_data.h include/bibliotheque.h include/bricabrac.h
	gcc -o crash_data.o -c src/crash_data.c

bricabrac.o : src/bricabrac.c include/bibliotheque.h
	gcc -o bricabrac.o -c src/bricabrac.c

crashTech : main.o age_data.o year_data.o crash_data.o bricabrac.o
	gcc main.o age_data.o year_data.o crash_data.o bricabrac.o -o crashTech

clean :
	rm -f crashTech
	rm -f *.o
