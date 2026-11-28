CXX = g++ -g -std=c++20 -Wall -pedantic

BUILD_DIR = build
TEMPLATE_DIR = .template
INCLUDE_HPP = hpp/include.hpp
OUT = utms.out

ifeq ($(OS),Windows_NT)
	LDLIBS += -l Ws2_32
endif

all: $(BUILD_DIR) $(OUT)

$(OUT): $(BUILD_DIR)/main.o $(BUILD_DIR)/handlers.o $(BUILD_DIR)/response.o $(BUILD_DIR)/request.o $(BUILD_DIR)/utilities.o $(BUILD_DIR)/strutils.o $(BUILD_DIR)/server.o $(BUILD_DIR)/route.o $(BUILD_DIR)/template_parser.o $(BUILD_DIR)/main.o $(BUILD_DIR)/Utms.o $(BUILD_DIR)/User.o $(BUILD_DIR)/Student.o $(BUILD_DIR)/Student.o $(BUILD_DIR)/Course.o $(BUILD_DIR)/functions.o $(BUILD_DIR)/Professor.o
	$(CXX) $^ $(LDLIBS) -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/template_parser.o: utils/template_parser.cpp utils/template_parser.hpp utils/request.cpp utils/request.hpp utils/utilities.hpp utils/utilities.cpp utils/strutils.hpp utils/strutils.cpp
	$(CXX) -c $< -o $@

$(BUILD_DIR)/response.o: utils/response.cpp utils/response.hpp utils/include.hpp
	$(CXX) -c $< -o $@

$(BUILD_DIR)/request.o: utils/request.cpp utils/request.hpp utils/include.hpp utils/utilities.hpp
	$(CXX) -c $< -o $@

$(BUILD_DIR)/utilities.o: utils/utilities.cpp utils/utilities.hpp utils/strutils.hpp
	$(CXX) -c $< -o $@

$(BUILD_DIR)/strutils.o: utils/strutils.cpp utils/strutils.hpp
	$(CXX) -c $< -o $@

$(BUILD_DIR)/server.o: server/server.cpp server/server.hpp server/route.hpp utils/utilities.hpp utils/strutils.hpp utils/response.hpp utils/request.hpp utils/include.hpp utils/template_parser.hpp utils/template_parser.cpp
	$(CXX) -c $< -o $@

$(BUILD_DIR)/route.o: server/route.cpp server/route.hpp utils/utilities.hpp utils/response.hpp utils/request.hpp utils/include.hpp
	$(CXX) -c $< -o $@

$(BUILD_DIR)/handlers.o: cpp/handlers.cpp hpp/handlers.hpp server/server.hpp utils/utilities.hpp utils/response.hpp utils/request.hpp utils/include.hpp
	$(CXX) -c $< -o $@

$(BUILD_DIR)/main.o: cpp/main.cpp server/server.hpp utils/utilities.hpp utils/response.hpp utils/request.hpp utils/include.hpp
	$(CXX) -c $< -o $@

$(BUILD_DIR)/Utms.o: cpp/Utms.cpp hpp/Utms.hpp $(INCLUDE_HPP)
	$(CXX) -c $< -o $@

$(BUILD_DIR)/User.o: cpp/User.cpp hpp/User.hpp $(INCLUDE_HPP)
	$(CXX) -c $< -o $@

$(BUILD_DIR)/Student.o: cpp/Student.cpp hpp/Student.hpp $(INCLUDE_HPP)
	$(CXX) -c $< -o $@

$(BUILD_DIR)/Professor.o: cpp/Professor.cpp hpp/Professor.hpp $(INCLUDE_HPP)
	$(CXX) -c $< -o $@

$(BUILD_DIR)/Course.o: cpp/Course.cpp hpp/Course.hpp $(INCLUDE_HPP)
	$(CXX) -c $< -o $@

$(BUILD_DIR)/functions.o: cpp/functions.cpp hpp/functions.hpp $(INCLUDE_HPP)
	$(CXX) -c $< -o $@

.PHONY: all clean
clean:
	rm -rf $(BUILD_DIR) $(TEMPLATE_DIR) *.o *.out &> /dev/null
