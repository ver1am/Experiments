# Компілятор
CXX = g++
CXXFLAGS = -std=c++17 -Wall

# Бібліотеки для OpenGL та Windows
LDFLAGS = -lopengl32 -lgdi32

# Назва готового виконуваного файлу
TARGET = game.exe

# Папка для об'єктних файлів
BUILD_DIR = .comp

# Список ваших .cpp файлів
SRCS = main.cpp render.cpp engine.cpp images.cpp window.cpp

# Перетворюємо список вихідних файлів у шляхи всередині папки .comp
OBJS = $(addprefix $(BUILD_DIR)/, $(SRCS:.cpp=.o))

# Головна ціль
all: $(BUILD_DIR) $(TARGET)

# Створення папки .comp, якщо її не існує
$(BUILD_DIR):
	mkdir $(BUILD_DIR)

# Зборка фінального .exe файлу
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Правило компіляції: складає .o файли всередину .comp/
$(BUILD_DIR)/%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Повне очищення (видаляє папку .comp та exe)
clean:
	rm -rf $(BUILD_DIR) $(TARGET)