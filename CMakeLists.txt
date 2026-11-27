cmake_minimum_required(VERSION 3.16)
project(levy_curve CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


find_program(FLTK_CONFIG fltk-config)


execute_process(COMMAND ${FLTK_CONFIG} --cxxflags
    OUTPUT_VARIABLE FLTK_CXXFLAGS
    OUTPUT_STRIP_TRAILING_WHITESPACE)

execute_process(COMMAND ${FLTK_CONFIG} --ldflags --use-images
    OUTPUT_VARIABLE FLTK_LDFLAGS
    OUTPUT_STRIP_TRAILING_WHITESPACE
    RESULT_VARIABLE FLTK_LD_RESULT)


separate_arguments(FLTK_CXXFLAGS_LIST UNIX_COMMAND "${FLTK_CXXFLAGS}")
separate_arguments(FLTK_LDFLAGS_LIST UNIX_COMMAND "${FLTK_LDFLAGS}")



set(GRAPH_LIB_DIR ${CMAKE_SOURCE_DIR}/lib/Graph_lib)

add_library(graph_lib STATIC
    ${GRAPH_LIB_DIR}/Graph.cpp
    ${GRAPH_LIB_DIR}/Window.cpp
    ${GRAPH_LIB_DIR}/GUI.cpp
    ${GRAPH_LIB_DIR}/Simple_window.h
)

target_include_directories(graph_lib PUBLIC ${GRAPH_LIB_DIR})
target_compile_options(graph_lib PUBLIC ${FLTK_CXXFLAGS_LIST})


add_library(fractal_lib STATIC
    ${CMAKE_SOURCE_DIR}/lib/poly/poly.cpp
    ${CMAKE_SOURCE_DIR}/lib/vec/vec2d.cpp
)

target_include_directories(fractal_lib PUBLIC ${CMAKE_SOURCE_DIR}/lib)
target_link_libraries(fractal_lib PUBLIC graph_lib)


add_executable(levy_curve ${CMAKE_SOURCE_DIR}/homework/levy_curve.cpp)

target_compile_options(levy_curve PRIVATE ${FLTK_CXXFLAGS_LIST})
target_link_libraries(levy_curve PRIVATE fractal_lib ${FLTK_LDFLAGS_LIST})

