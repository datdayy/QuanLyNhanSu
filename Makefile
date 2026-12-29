CXX      := g++
CXXFLAGS := -std=c++11 -Wall -Wextra -Wpedantic -Iinclude
SANFLAGS := -g -fsanitize=address,undefined

CORE_SRCS := src/NhanVien.cpp \
             src/NVFullTime.cpp \
             src/NVPartTime.cpp \
             src/NVQuanLy.cpp \
             src/NVSale.cpp \
             src/QuanLyNhanSu.cpp

APP_BIN  := build/quanly_nhansu
TEST_BIN := build/test_runner

.PHONY: all test sanitize clean

all: $(APP_BIN)

$(APP_BIN): $(CORE_SRCS) src/main.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(CORE_SRCS) src/main.cpp -o $(APP_BIN)

test: $(CORE_SRCS) tests/test_runner.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(CORE_SRCS) tests/test_runner.cpp -o $(TEST_BIN)
	./$(TEST_BIN)

sanitize: $(CORE_SRCS) tests/test_runner.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(SANFLAGS) $(CORE_SRCS) tests/test_runner.cpp -o $(TEST_BIN)_asan
	./$(TEST_BIN)_asan

clean:
	rm -rf build test_*.csv data/bang_luong_xuat.csv
