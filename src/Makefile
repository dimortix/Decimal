CC = gcc
AR = ar rcs
CFLAGS = -Wall -Wextra -Werror -std=c11 -g
GCOV_FLAGS = -fprofile-arcs -ftest-coverage

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S), Darwin)
	TEST_FLAGS = -lcheck -lm -pthread
	OPEN_CMD = open
	GCOV_CMD = gcov
else
	TEST_FLAGS = -lcheck -lm -pthread
	OPEN_CMD = xdg-open
	GCOV_CMD = gcov
endif

SOURCES = s21_utils.c s21_arithmetic.c s21_compare.c
OBJECTS = $(SOURCES:.c=.o)

TEST_SOURCES = test_s21_decimal.c
TEST_OBJECTS = $(TEST_SOURCES:.c=.o)

LIBRARY = s21_decimal.a
TEST_EXEC = s21_test
TEST_EXEC_GCOV = $(TEST_EXEC)_gcov

.PHONY: all clean test gcov_report valgrind leaks clang

all: $(LIBRARY)

%.o: %.c s21_decimal.h
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBRARY): $(OBJECTS)
	$(AR) $@ $^

test: $(TEST_EXEC)
	./$(TEST_EXEC)

$(TEST_EXEC): $(TEST_OBJECTS) $(OBJECTS)
	$(CC) $(CFLAGS) $^ -o $@ $(TEST_FLAGS)

$(TEST_EXEC_GCOV): $(SOURCES) $(TEST_SOURCES)
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $^ -o $@ $(TEST_FLAGS)

clang:
	cp ../materials/linters/.clang-format .
	clang-format -n *.c *.h
	rm ./.clang-format

leaks: $(TEST_EXEC) $(TEST_EXEC_GCOV)
	@echo "Проверка утечек с помощью leaks (обычный тест)"
	leaks -atExit -- ./$(TEST_EXEC) || true
	@echo "Проверка утечек с помощью leaks (тест с gcov)"
	leaks -atExit -- ./$(TEST_EXEC_GCOV) || true

valgrind: $(TEST_EXEC) $(TEST_EXEC_GCOV)
	@echo "Проверка утечек с помощью valgrind (обычный тест)"
	valgrind --log-file=valgrind_test.log --leak-check=full --show-leak-kinds=all ./$(TEST_EXEC) || true
	@echo "Проверка утечек с помощью valgrind (тест с gcov)"
	valgrind --log-file=valgrind_gcov.log --leak-check=full --show-leak-kinds=all ./$(TEST_EXEC_GCOV) || true

gcov_report: $(TEST_EXEC_GCOV)
	@echo "Запуск тестов с флагами покрытия"
	-./$(TEST_EXEC_GCOV)
	@echo "Создание отчета о покрытии"
	for file in $(SOURCES); do \
		base_name=$$(basename $$file .c); \
		if [ -f $(TEST_EXEC_GCOV)-$$base_name.gcno ]; then \
			cp $(TEST_EXEC_GCOV)-$$base_name.gcno $$base_name.gcno; \
		fi; \
		if [ -f $(TEST_EXEC_GCOV)-$$base_name.gcda ]; then \
			cp $(TEST_EXEC_GCOV)-$$base_name.gcda $$base_name.gcda; \
		fi; \
	done
	$(GCOV_CMD) $(SOURCES)
	lcov -t "s21_decimal" -o s21_decimal.info -c -d . --ignore-errors unused --exclude '/usr/*'
	genhtml -o report s21_decimal.info
	@echo "========================================"
	@echo "Отчет о покрытии успешно сгенерирован!"
	@echo "Открыть в браузере: file://$(shell pwd)/report/index.html"
	@echo "========================================"
	@echo "Открытие отчета в браузере..."
	$(OPEN_CMD) report/index.html

clean:
	rm -f *.o *.a *.gcno *.gcda *.gcov *.info $(TEST_EXEC) $(TEST_EXEC_GCOV)
	rm -rf report
	rm -f valgrind_test.log valgrind_gcov.log