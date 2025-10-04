CC = gcc
FLAGS = -Wall -Werror -Wextra -std=c11

all: s21_grep

s21_grep:
	$(CC) $(FLAGS) s21_grep.c -o s21_grep

style:
	cp -r ../../materials/linters/.clang-format .
	clang-format -n -style=google *.h *.c
	@rm -rf .clang-format

run_tests:
	cd tests && chmod +x ./test.sh && ./test.sh

clean:
	rm -f *.o s21_grep

rebuild: clean all tests