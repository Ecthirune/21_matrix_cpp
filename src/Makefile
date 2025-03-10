COMPILER = g++ -std=c++17
CFLAGS = -Wall -Werror -Wextra
TESTFLAGS = -lgtest -g -fno-elide-constructors
LIBTARGET = s21_matrix_oop.a
LIBTARGET_TEST = s21_matrix_oop_test.a
SRC = s21_matrix_oop.cc
OBJ = $(SRC:.cc=.o)
TEST_SRC = tests/main.cc 
TEST_EXE = test_runner.out
OBJ_TEST = $(TEST_SRC:.cc=.o)

.PHONY: all test clean s21_matrix_oop.a
.DEFAULT_GOAL := all

all: $(LIBTARGET) $(LIBTARGET_TEST) test 

s21_matrix_oop.a: $(LIBTARGET)

$(OBJ): $(SRC)
	$(COMPILER) $(CFLAGS) -c $(SRC)

$(OBJ_TEST): $(TEST_SRC)
	$(COMPILER) -D MEMORY_TEST $(CFLAGS) -c $(TEST_SRC) -o $(OBJ_TEST)

$(LIBTARGET): $(OBJ)
	ar rcs $(LIBTARGET) $(OBJ)
	ranlib $(LIBTARGET)

$(LIBTARGET_TEST): $(OBJ) $(OBJ_TEST)
	ar rcs $(LIBTARGET_TEST) $(OBJ_TEST)
	ranlib $(LIBTARGET_TEST)

test: $(OBJ) $(OBJ_TEST) $(LIBTARGET)
	$(COMPILER) $(CFLAGS) $(OBJ_TEST) -o $(TEST_EXE) $(LIBTARGET) $(TESTFLAGS)
	./$(TEST_EXE)

clean:
	rm -rf $(OBJ) $(OBJ_TEST) $(LIBTARGET) $(LIBTARGET_TEST) $(TEST_EXE) tests/*.info tests/*.gcda tests/*.gcno tests/*.out *.o tests/report/

OS := $(shell uname -s)
ifeq ($(OS), Linux)
    ifneq (,$(findstring Microsoft,$(shell uname -r)))
        OPEN := explorer.exe
    else
        OPEN := xdg-open
        
    endif
else ifeq ($(OS), Darwin)
    OPEN := open
endif

gcov_report:
	@mkdir tests/report -p
	$(COMPILER) tests/main.cc -c
	$(COMPILER) --coverage s21_matrix_oop.cc main.o -o tests/test.out $(TESTFLAGS)
	./tests/test.out
	lcov -t "test" -o tests/test.info -c -d ./tests
	lcov --remove tests/test.info '/usr/include/*' '*tests*' -o tests/filtered_coverage.info
	genhtml -o tests/report/ tests/filtered_coverage.info
	@printf "\033[0;33m Opening tests/report/index.html \e[m \n"
	@if [ "$(OS)" = "Linux" ]; then \
		if [ -n "$$(grep -i microsoft /proc/version)" ]; then \
			WIN_PATH=$$(wslpath -w "tests/report/index.html"); \
			explorer.exe "$$WIN_PATH"; \
		else \
			xdg-open "report/index.html"; \
		fi; \
	elif [ "$(OS)" = "Darwin" ]; then \
		open "tests/report/index.html"; \
	else \
		echo "Unsupported OS: $(OS)"; \
		exit 1; \
	fi
