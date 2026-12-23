cmake_minimum_required(VERSION 3.23)

project(Zyxeon)

add_executable(zyxc)

target_sources(zyxc
	PRIVATE src/main.cpp
)

include(CTest)

if(BUILD_TESTING)

endif()
