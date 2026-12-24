cmake_minimum_required(VERSION 3.23)

project(Zyxeon)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_program(LLVM_CONFIG_EXECUTABLE llvm-config REQUIRED)
execute_process(COMMAND ${LLVM_CONFIG_EXECUTABLE} --includedir
	OUTPUT_VARIABLE LLVM_INCLUDE_DIR OUTPUT_STRIP_TRAILING_WHITESPACE)
execute_process(COMMAND ${LLVM_CONFIG_EXECUTABLE} --libdir
	OUTPUT_VARIABLE LLVM_LIBRARY_DIR OUTPUT_STRIP_TRAILING_WHITESPACE)
execute_process(COMMAND ${LLVM_CONFIG_EXECUTABLE} --libs all --system-libs
	OUTPUT_VARIABLE LLVM_LIBRARIES OUTPUT_STRIP_TRAILING_WHITESPACE)
separate_arguments(LLVM_LIBRARIES NATIVE_COMMAND "${LLVM_LIBRARIES}")
list(TRANSFORM LLVM_LIBRARIES REPLACE "^-l" "")

add_executable(zyxc)

target_sources(zyxc
	PRIVATE src/main.cpp
)

target_include_directories(zyxc SYSTEM PRIVATE ${LLVM_INCLUDE_DIR})
target_link_directories(zyxc PRIVATE ${LLVM_LIBRARY_DIR})
target_link_libraries(zyxc PRIVATE ${LLVM_LIBRARIES})

include(CTest)

if(BUILD_TESTING)

endif()
