all: server client

server: server.c
	mkdir -p bin
	cc server.c -o bin/server 

client: client.c
	mkdir -p bin
	cc client.c -o bin/client 

clean: 
	rm bin/*


