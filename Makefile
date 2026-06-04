server:
	clang++ -std=c++20 -Wall -Wextra -Werror -o server server.cpp

run: server
	./server

clean:
	rm -f server