OPTIONS = -Wall -Wfatal-errors -O3

WL_Test.exe: WL_Driver.o WL_Data.o WL_Greedy.o
	g++ -o WL_Test.exe WL_Driver.o WL_Data.o WL_Greedy.o 

WL_Data.o: WL_Data.cc WL_Data.hh
	g++ $(OPTIONS) -c WL_Data.cc

WL_Greedy.o: WL_Greedy.cc WL_Greedy.hh WL_Data.hh
	g++ $(OPTIONS) -c WL_Greedy.cc

WL_Driver.o: WL_Driver.cc WL_Data.hh
	g++ $(OPTIONS) -c WL_Driver.cc

clean:
	rm -f WL_Data.o WL_Greedy.o WL_Driver.o WL_Test.exe
