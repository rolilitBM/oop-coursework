cmake_minimum_required(VERSION 3.15)
project(oop_coursework)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

add_executable(oop_coursework
    main.cpp
    base_element.cpp
    base_element.hpp
    image.cpp
    image.hpp
    text_element.cpp
    text_element.hpp
    guide_line.cpp
    guide_line.hpp
    i_scalable.hpp
    i_interpolator.hpp
    interpolators.cpp
    interpolators.hpp
    exceptions.hpp
    duration.hpp
    animation_tools.hpp
    math_utils.hpp
    layer_group.hpp
    project.cpp
    project.hpp
    source_file.cpp
    source_file.hpp
)
