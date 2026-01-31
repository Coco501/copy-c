cp: cp.c 
	gcc -O2 -Wextra -Wall -Werror -o cp cp.c

debug: cp.c 
	gcc -g -O0 -Wextra -Wall -Werror -o cp cp.c

nowarn: cp.c 
	gcc -O2 -Werror -o cp cp.c

clean:
	rm -rf cp
