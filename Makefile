# 컴파일러 설정
CXX = g++
CXXFLAGS = -Wall -O2 -std=c++11

# 빌드 대상 파일 이름
TARGET = sum-nbo
SRCS = main.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJS)
