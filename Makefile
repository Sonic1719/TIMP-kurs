CXX = g++
CXXFLAGS = -std=c++14 -Wall -Wextra -O2
LIBS = -lboost_program_options -lcryptopp -lpthread

SRCS = main.cpp user_interface.cpp logger.cpp user_database.cpp authenticator.cpp data_processor.cpp communicator.cpp server.cpp errors.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = server

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS) $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)



