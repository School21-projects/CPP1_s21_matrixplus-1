CC = g++
CPPFLAGS = -Wall -Werror -Wextra -std=c++17 -pedantic
GCOV_FLAGS = --coverage -lgcov -fprofile-arcs -ftest-coverage
GTEST_LIBS = -lgtest -lgtest_main -lpthread

SRC = s21_matrix_oop.cpp
OBJ = s21_matrix_oop.o
TEST_SRC = tests/s21_matrix_test.cpp

all: s21_matrix_oop.a

s21_matrix_oop.a: $(OBJ)
	@ar rcs s21_matrix_oop.a $(OBJ)

$(OBJ): $(SRC) s21_matrix_oop.h
	@$(CC) $(CPPFLAGS) -c $(SRC) -o $(OBJ)

test: clean s21_matrix_oop.a
	$(CC) $(CPPFLAGS) $(GCOV_FLAGS) $(SRC) $(TEST_SRC) -o test $(GTEST_LIBS) -L. s21_matrix_oop.a
	./test

gcov_report: clean s21_matrix_oop.a
	$(CC) $(CPPFLAGS) $(GCOV_FLAGS) $(SRC) $(TEST_SRC) -o test $(GTEST_LIBS) -L. s21_matrix_oop.a
	./test
	lcov --capture --directory . --output-file test.info --no-external --ignore-errors mismatch
	genhtml test.info --output-directory report
	xdg-open report/index.html || open report/index.html

clean:
	rm -rf *.o *.a test *.gcno *.gcda *.gco *.gch report test.info

style:
	cppcheck --enable=all --suppress=missingIncludeSystem ./
	clang-format -n -style=google *.cpp *.h ./tests/*.cpp

valgrind:
	$(CC) $(CPPFLAGS) $(GCOV_FLAGS) $(SRC) $(TEST_SRC) -o test $(GTEST_LIBS) -L. s21_matrix_oop.a
	valgrind --tool=memcheck --leak-check=yes ./test

rebuild: clean all