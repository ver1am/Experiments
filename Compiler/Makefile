# Компилятор и флаги
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

# Имя итогового исполняемого файла
TARGET = program

# Находим все .cpp файлы и автоматически создаем список .o файлов
SRCS = $(wildcard *.cpp)
OBJS = $(SRCS:.cpp=.o)

# Главная цель по умолчанию
all: $(TARGET)

# Линковка всех объектных файлов в один бинарник
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

# Правило для компиляции каждого .cpp в .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Очистка сгенерированных файлов
clean:
	rm -f $(TARGET) *.o