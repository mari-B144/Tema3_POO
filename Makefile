CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET   = cinematograf
SRCS     = main.cpp Bilet.cpp Sala.cpp Proiectie.cpp ProiectieVIP.cpp Cinematograf.cpp
OBJS     = $(SRCS:.cpp=.o)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(OBJS) cinema.log

rebuild: clean $(TARGET)

.PHONY: clean rebuild run