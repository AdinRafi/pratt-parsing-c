# Compiler
CC = gcc
# Cari di google gcc flags
CFLAGS = -Wall -Werror -O0 -std=c99
# Sama
TEST_FLAGS = -Wall -Werror -Og -g -std=c99

# $ itu nilai dari variabel
# wildcard mencari semua yang sama dengan pola yang diberikan
# % menyamakan nama file
# $@ nilai target
# $< nilai argumen/dependensi pertama

# Kalau ingin tahu lebih lanjut cari di google

# nama program
TARGET = calc
# nama test program
TEST_TARGET = $(TARGET)_test

SOURCES = $(wildcard *.c) # ambil semua file .c di folder
 
OBJECTS = $(SOURCES:.c=.o) # rubah semua file .c ke .o
TEST_OBJECTS = $(SOURCES:.c=_test.o) # sama tapi _test.o

.PHONY: all test clean # Memberitahu kalau ini itu bukan file tapi perintah

$(TARGET): $(OBJECTS) # (make calc) untuk panggil dan membutuhkan objects
	$(CC) $(CFLAGS) $(OBJECTS) -o $@ 

$(TEST_TARGET): $(TEST_OBJECTS) # (make calc) untuk panggil dan membutuhkan objects
	$(CC) $(TEST_FLAGS) $(TEST_OBJECTS) -o $@ 

# Membuat file .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Membuat file _test.o
%_test.o: %.c
	$(CC) $(TEST_FLAGS) -c $< -o $@

# (make test) untuk run test program dan butuh test program
test: $(TEST_TARGET)
	$(TEST_TARGET).exe

# (make all) untuk lakukan semua perintah sebelumnya (make test, make calc)
all: $(TARGET) test

# (make clean) untuk membersihkan semua file .exe _test.o dan .o
clean:
	del /Q $(TARGET).exe $(TEST_TARGET).exe *.o