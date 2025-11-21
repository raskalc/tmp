################################################################################
#                                                                              #
#  Copyright (c) 2023, C3D Labs LLC                                            #
#  All rights reserved.                                                        #
#                                                                              #
#  This file is part of C3DVision Library                                      #
#  http://c3dlabs.com                                                          #
#                                                                              #
#  Exclusive rights to C3D Vision, any copies or components (parts) thereof    #
#  and other intellectual property belong to C3D Labs, LLC (the Rightholder).  #
#  The license rights and restrictions are regulated by the Agreement between  #
#  the User and the Rightholder.                                               #
#                                                                              #
################################################################################

cmake_minimum_required(VERSION 3.5)
project(C3DVision_Examples)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

if(MSVC)
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG_INIT} -D_DEBUG -D_DRAWGI /Zi /W4 /MP /bigobj")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE_INIT} -D_SECURE_SCL=0 /W4")
else()
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG_INIT} -D_DRAWGI -Wno-deprecated-declarations -fno-operator-names")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE_INIT} -D_SECURE_SCL=0 -Wno-deprecated-declarations -fno-operator-names")
endif()

# Unicode build
option(C3DVision_USING_UNICODE "Enable Unicode support" ON)

option(C3DVision_GUI_QT5_EXAMPLES "Build Qt5 support" ON)
option(C3DVision_GUI_QT6_EXAMPLES "Build Qt6 support" OFF)

if(NOT UNIX)
    option(C3DVision_GUI_MFC_EXAMPLES "Build MFC support" OFF)
endif()

set(Examples_OUTPUT "Examples")

# Libraries
if(NOT C3D_MATH_DIR)
    set(C3D_MATH_DIR ${CMAKE_SOURCE_DIR}/../Kernel)
endif()

if(NOT C3D_Vision_DIR)
    set(C3D_Vision_DIR ${CMAKE_SOURCE_DIR}/../Vision)
endif()

if(NOT C3DVision_USING_CONVERTER_PLAGINS)
    option(C3DVision_USING_CONVERTER_PLAGINS "Using converter plugins" OFF)
endif()

if(NOT C3D_CONVERTER_PLUGIN_DIR)
    set(C3D_CONVERTER_PLUGIN_DIR ${CMAKE_SOURCE_DIR}/../Plugins)
endif()

# Libraries
if(NOT C3D_Math_INCLUDE_DIR)
    set(C3D_Math_INCLUDE_DIR ${C3D_MATH_DIR}/Include)
endif()

if(NOT C3D_Vision_INCLUDE_DIR)
    set(C3D_Vision_INCLUDE_DIR ${C3D_Vision_DIR}/Include)
endif()

set(C3D_MATH_NAME c3d)
set(C3D_VIS_LIB c3dvision)

set(CONFIG_ "$(Configuration)")

if(UNIX)
    set(CONFIG_ "${CMAKE_BUILD_TYPE}")
endif()

# optimized "${C3D_MATH_DIR}/Release/"
link_directories("${C3D_MATH_DIR}/${CONFIG_}/")
# optimized "${C3D_Vision_DIR}/Release/"
link_directories("${C3D_Vision_DIR}/${CONFIG_}/")

#binary
set(EXAMPLES_BIN ${CMAKE_BINARY_DIR}/bin/)
if(CMAKE_RUNTIME_OUTPUT_DIRECTORY)
    set(EXAMPLES_BIN ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${EXAMPLES_BIN})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${EXAMPLES_BIN})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${EXAMPLES_BIN})

set(SHARED_DIR ${CMAKE_CURRENT_SOURCE_DIR}/Shared)
set(SRC_Shared
    ${SHARED_DIR}/scenegenerator.cpp
    ${SHARED_DIR}/scenegenerator.h
    )

if(C3DVision_USING_UNICODE)
    add_definitions(
        -DUNICODE
        -D_UNICODE
    )
endif(C3DVision_USING_UNICODE)

include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/Shared
    ${QT_USE_FILE}
)

if(UNIX)
    add_definitions(-std=c++14)
    set(STDLIB stdc++)
else()
    set(STDLIB "")
endif()

if(C3DVision_GUI_QT5_EXAMPLES OR C3DVision_GUI_QT6_EXAMPLES OR C3DVision_GUI_MFC_EXAMPLES OR C3DVision_SANDBOX)
    #copy external dll, lib, pdb Math and Vision
    file(COPY "${C3D_MATH_DIR}/Debug/" DESTINATION "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Debug")
    file(COPY "${C3D_MATH_DIR}/Release/" DESTINATION "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Release")
    file(COPY "${C3D_MATH_DIR}/Release/" DESTINATION "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/RelWithDebInfo")
    #copy converter plugin's files to bin folder
    if(C3DVision_USING_CONVERTER_PLAGINS)
        file(COPY "${C3D_CONVERTER_PLUGIN_DIR}/" DESTINATION "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Debug")
        file(COPY "${C3D_CONVERTER_PLUGIN_DIR}/" DESTINATION "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Release")
        file(COPY "${C3D_CONVERTER_PLUGIN_DIR}/" DESTINATION "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/RelWithDebInfo")
        add_definitions(-D_USE_PLUGINS_)
    endif()
    if(NOT "${C3D_Vision_DIR}" STREQUAL "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
        file(COPY "${C3D_Vision_DIR}/Debug/" DESTINATION "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Debug")
        file(COPY "${C3D_Vision_DIR}/Release/" DESTINATION "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Release")
        file(COPY "${C3D_Vision_DIR}/Release/" DESTINATION "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/RelWithDebInfo")
    endif()
endif()

###############################################################################
#  QT Examples
###############################################################################
if(C3DVision_GUI_QT5_EXAMPLES)
    set(DESIRED_QT_VERSION "5" CACHE STRING "")
    find_package(Qt5Core REQUIRED)
    find_package(Qt5Gui REQUIRED)
    find_package(Qt5OpenGL REQUIRED)
elseif(C3DVision_GUI_QT6_EXAMPLES)
    SET(DESIRED_QT_VERSION "6" CACHE STRING "")
    find_package(Qt6 REQUIRED COMPONENTS Core Gui OpenGL)
    qt_standard_project_setup()
endif()

if(C3DVision_GUI_QT5_EXAMPLES OR C3DVision_GUI_QT6_EXAMPLES OR C3DVision_SANDBOX)
    add_definitions(-D__USE_QT__)
    add_definitions(-DQT_NO_DEPRECATED_WARNINGS)

    set(QtVision_OUTPUT "qtvision")
    set(QtVision_DIR QtVision)
    add_subdirectory(QtVision)
endif()

if(C3DVision_GUI_QT5_EXAMPLES OR C3DVision_GUI_QT6_EXAMPLES)
    set(Examples_Qt_OUTPUT ${Examples_OUTPUT}/Qt)
    include_directories(${C3D_Math_INCLUDE_DIR}
        ${C3D_Vision_INCLUDE_DIR}
        ${QtVision_SOURCE_DIR}/Include)
    add_definitions(-DQT_NO_DEPRECATED_WARNINGS)
    add_subdirectory(Qt)
    add_definitions(-DNOMINMAX)
endif()

###############################################################################
#  MFC Examples
###############################################################################
if(C3DVision_GUI_MFC_EXAMPLES)
    set(MfcVision_OUTPUT "mfcvision")
    add_subdirectory(MfcVision)
    set(Examples_MFC_OUTPUT ${Examples_OUTPUT}/MFC/)
    add_subdirectory(MFC)
endif()
