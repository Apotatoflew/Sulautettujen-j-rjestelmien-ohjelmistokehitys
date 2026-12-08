cmake_minimum_required(VERSION 3.24.0)

set (This TimeParser)

project(${This} CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

enable_testing()

# Jos googletest-kansio on kopioitu esimerkkiprojektista tähän, käytetään sitä.
# Muuten googletest ladataan automaattisesti netistä.
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/googletest/CMakeLists.txt)
	add_subdirectory(googletest)
else()
	include(FetchContent)
	FetchContent_Declare(
		googletest
		URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
	)
	set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
	FetchContent_MakeAvailable(googletest)
endif()

set(Headers
	TimeParser.h
)
set(Sources
	TimeParser.cpp
)

add_library(${This} STATIC ${Sources} ${Headers})

add_subdirectory(test_cases)
