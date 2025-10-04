CC = gcc
FLAGS = -Wall -Werror -Wextra -std=c11

all: s21_cat

s21_cat:
	$(CC) $(FLAGS) s21_cat.c -o s21_cat
style:
	cp -r ../../materials/linters/.clang-format .
	clang-format -n -style=google *.h *.c
	@rm -rf .clang-format

run_tests:
	cd tests && chmod +x ./test.sh && ./test.sh

clean:
	rm -f *.o s21_cat

rebuild: clean all tests