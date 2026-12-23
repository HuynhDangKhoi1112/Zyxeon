cmake_minimum_required(VERSION 3.23)

project(Zyxeon)

add_executable(Program)

target_sources(Program
	PRIVATE src/main.cpp
)

include(CTest)

if(BUILD_TESTING)
	add_executable(LexerTests src/test/lexer.cpp)
	target_compile_features(LexerTests PRIVATE cxx_std_17)
	add_test(NAME LexerTests COMMAND LexerTests)

	add_executable(ParserTests src/test/parser.cpp)
	target_compile_features(ParserTests PRIVATE cxx_std_17)
	add_test(NAME ParserTests COMMAND ParserTests)
endif()
