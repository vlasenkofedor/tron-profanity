CC=clang++
CDEFINES=
SOURCES=Dispatcher.cpp Mode.cpp precomp.cpp profanity.cpp SpeedSample.cpp jsonxx.cpp
OBJECTS=$(SOURCES:.cpp=.o)
EXECUTABLE=profanity



# macOS uses -framework OpenCL, not -lOpenCL
LDFLAGS=-framework OpenCL -L/opt/homebrew/opt/openssl@3/lib -lcurl -lssl -lcrypto
# Remove -mcmodel=large and -mmmx which are x86 specific or unnecessary for ARM64
CFLAGS=-c -std=c++11 -Wall -O2 -I/opt/homebrew/opt/openssl@3/include -DOPENSSL_SUPPRESS_DEPRECATED


all: $(SOURCES) $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@

.cpp.o:
	$(CC) $(CFLAGS) $(CDEFINES) $< -o $@

clean:
	rm -rf *.o

