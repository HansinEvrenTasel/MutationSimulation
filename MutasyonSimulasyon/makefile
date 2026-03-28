all: derle bagla calistir

derle:
	g++ -I ./include -o ./lib/main.o -c ./src/main.cpp
	g++ -I ./include -o ./lib/DNAList.o -c ./src/DNAList.cpp
	g++ -I ./include -o ./lib/Gen.o -c ./src/Gen.cpp
	g++ -I ./include -o ./lib/Kromozom.o -c ./src/Kromozom.cpp

bagla:
	g++ ./lib/Gen.o ./lib/Kromozom.o ./lib/DNAList.o ./lib/main.o -o ./bin/program

calistir:
	./bin/program
