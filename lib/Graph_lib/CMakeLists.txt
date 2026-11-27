cmake_minimum_required(VERSION 3.20)

set(TARGET "graph_lib")

set(HEADERS
    fltk.h
    Graph.h
    GUI.h
    Point.h 
    Simple_window.h 
    Window.h  
)

set(SOURCES
    Graph.cpp
    GUI.cpp
    Window.cpp
)

project(${TARGET} CXX)

set(FLTK_SKIP_FLUID True)
set(FLTK_SKIP_FORMS True)

find_package(FLTK CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

add_library(${TARGET} ${HEADERS} ${SOURCES})


target_link_libraries(${TARGET} PUBLIC ${FLTK_LIBRARIES} ${OPENGL_LIBRARIES})

install(TARGETS ${TARGET})
