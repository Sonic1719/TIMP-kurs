CXX = g++
CXXFLAGS = -std=c++14 -Wall -Wextra -O2
LIBS = -lboost_program_options -lcryptopp -lpthread
TEST_LIBS = -lUnitTest++

CORE_SRCS = user_interface.cpp logger.cpp user_database.cpp authenticator.cpp data_processor.cpp communicator.cpp server.cpp errors.cpp
CORE_OBJS = $(CORE_SRCS:.cpp=.o)

SRCS = main.cpp $(CORE_SRCS)
OBJS = $(SRCS:.cpp=.o)
TARGET = server

TEST_SRCS = tests/main_test.cpp tests/user_interface_test.cpp tests/user_database_test.cpp tests/authenticator_test.cpp tests/data_processor_test.cpp tests/logger_test.cpp
TEST_OBJS = $(TEST_SRCS:.cpp=.o)
TEST_TARGET = run_tests

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS) $(LIBS)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(CORE_OBJS) $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) -o $(TEST_TARGET) $(CORE_OBJS) $(TEST_OBJS) $(LIBS) $(TEST_LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TEST_OBJS) $(TARGET) $(TEST_TARGET)
