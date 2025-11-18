CXX=g++
CXXFLAGS=-g -Wall -std=c++11
OFLAG=-c -fPIC
OBJS=string.o string-array.o ip.o port.o
EXEC=firewall.exe

$(EXEC): main.o libfirewall.so libinput.so
	$(CXX) $(CXXFLAGS) -o $(EXEC) main.o -L. -linput -lfirewall
	rm -rf *.o

main.o: main.cpp
	$(CXX) $(CXXFLAGS) $(OFLAG) main.cpp

libfirewall.so: $(OBJS)
	$(CXX) -shared -o libfirewall.so $(OBJS)

port.o: port.cpp port.h string.cpp string.h
	$(CXX) $(CXXFLAGS) $(OFLAG) port.cpp

ip.o: ip.cpp ip.h string.cpp string.h
	$(CXX) $(CXXFLAGS) $(OFLAG) ip.cpp

string.o: string.cpp string.h string-array.cpp string-array.h
	$(CXX) $(CXXFLAGS) $(OFLAG) string.cpp

string-array.o: string.cpp string.h string-array.cpp string-array.h
	$(CXX) $(CXXFLAGS) $(OFLAG) string-array.cpp

clean:
	rm -rf *.o libfirewall.so $(EXEC)
