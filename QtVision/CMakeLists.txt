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
project(QtVision)

include(${CMAKE_CURRENT_SOURCE_DIR}/CMake/VsnQtCoreDeploySupport.cmake)

set(C3DVision_NEED_QT5 OFF)
if (C3DVision_GUI_QT5_EXAMPLES OR C3DVision_SANDBOX)
  set(C3DVision_NEED_QT5 ON)
endif()

if(C3DVision_NEED_QT5)
    set(DESIRED_QT_VERSION "5" CACHE STRING "")
    find_package(Qt5 COMPONENTS Core Gui OpenGL)
elseif(C3DVision_GUI_QT6_EXAMPLES)
    set(DESIRED_QT_VERSION "6" CACHE STRING "")
    find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets OpenGLWidgets OpenGL)
    qt_standard_project_setup()
endif()

set(QtCore_SRC
    ./src/qt_openglwidget.cpp
    ./src/qt_openglwindow.cpp
    ./src/qt_openglcontext.cpp
    ./src/qt_aboutscenewidget.cpp
    ./src/qt_licensewnd.cpp
    ./src/qt_cursors.cpp
    ./src/qt_headsuptoolbar.cpp
    ./src/qt_colorbutton.cpp
    ./src/qt_theme.cpp
    ./src/qt_c3dstyle.cpp
    ./src/qt_stylehelper.cpp
    ./src/qt_global.cpp
    ./src/qt_hostosinfo.cpp
    )
source_group(\\Core FILES ${QtCore_SRC})

set(MOC_Files
    ./Include/qt_openglwidget.h
    ./Include/qt_openglwindow.h
    ./Include/qt_aboutscenewidget.h
    ./Include/qt_licensewnd.h
    ./Include/qt_headsuptoolbar.h
    ./Include/qt_colorbutton.h
    ./Include/qt_theme.h
    ./Include/qt_c3dstyle.h
    )
vsn_qt_wrap_cpp(MOC_Gui ${MOC_Files})

set(RCC_Files_Vision ./src/qt_openglwidget.qrc)
vsn_qt_add_resources(RCC_Gui ${RCC_Files_Vision})

set(QtVision_INC
    ./Include/qt_openglwidget.h
    ./Include/qt_openglcontext.h
    ./Include/qt_openglwindow.h
    ./Include/qt_visiondef.h
    ./Include/qt_resstream.h
    ./Include/qt_aboutscenewidget.h
    ./Include/qt_licensewnd.h
    ./Include/qt_cursors.h
    ./Include/qt_headsuptoolbar.h
    ./Include/qt_colorbutton.h
    ./Include/qt_global.h
    ./Include/qt_theme.h
    ./Include/qt_c3dstyle.h
    ./Include/qt_stylehelper.h
    ./Include/qt_hostosinfo.h
    ./Include/qt_osspecificaspects.h
    )
source_group(Include FILES ${QtVision_INC})

set(QT_SRC_Shared
    ${SHARED_DIR}/readwritelic.cpp
    ${SHARED_DIR}/readwritelic.h
    )

if(MathTest_NAMES)
    string(REPLACE "Source" "Revisions" MATH_INSTALL_DIR ${CMAKE_SOURCE_DIR})
else()
    string(REPLACE "Source" "Install" MATH_INSTALL_DIR ${CMAKE_SOURCE_DIR})
endif()

include_directories(
    ${VLD_INCLUDE_DIRS}
    ${C3D_Math_INCLUDE_DIR}
    ${C3D_Vision_INCLUDE_DIR}
)

if(MSVC)
    add_definitions(
        -D_WIN32_WINNT=0X0502
    )
endif()

add_definitions(
    -D_BUILDQTVISIONDLL
    -D__TEST_ONLY__
    -DOGLFT_NO_QT
    -DOGLFT_NO_SOLID
    -DVSN_COMPILER_EXPLICIT_OVERRIDES
    -DNOMINMAX
)

if(UNIX)
    add_definitions(
        -DVSN_OS_UNIX
    )
    #  ADD_DEFINITIONS(-D_GLIBCXX_USE_CXX11_ABI=0)
else()
    add_definitions(
        -DVSN_OS_WIN32
        -DVSN_OS_WIN
    )
endif()

if(MSVC)
    if(C3DVision_USING_UNICODE)
        add_definitions(
            -DUNICODE
            -D_UNICODE
        )
    endif(C3DVision_USING_UNICODE)
endif()

if(C3DVision_WITH_VLD)
    add_definitions(
        -DENABLE_VLD
    )
endif(C3DVision_WITH_VLD)

#ADD_DEFINITIONS(
#    -D__USE_QT__
#)

if(C3DVision_WITH_INSTALLER)
    if(DEFINED ENV{C3DVision_INSTALL_PREFIX})
        add_definitions(
            -DQT_VISION_STATIC
            -DQT_VISION_EXPORT
        )
    endif()
endif()

if(MSVC)
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG_INIT} -D_DEBUG -D_DRAWGI /Zi /W4 /MP /bigobj")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE_INIT} -D_SECURE_SCL=0 /W4")
else()
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG_INIT} -std=c++11 -D_DEBUG -D_DRAWGI -Wno-deprecated-declarations -fno-operator-names")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE_INIT} -std=c++11 -D_SECURE_SCL=0 -Wno-deprecated-declarations -fno-operator-names")
endif()

# метод сборки библиотеки
set(QtVisionBuildMethod SHARED)
if(C3DVision_WITH_INSTALLER)
    if(DEFINED ENV{C3DVision_INSTALL_PREFIX})
        set(QtVisionBuildMethod STATIC)
    endif()
endif()

add_library(${QtVision_OUTPUT} ${QtVisionBuildMethod}
    ${QtCore_SRC}
    ${QtVision_INC}
    ${MOC_Gui}
    ${RCC_Gui}
    ${QT_SRC_Shared}
    )

target_include_directories(${QtVision_OUTPUT} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Include)

if(C3DVision_GUI_QT5_EXAMPLES)
    set(C3DVision_GUI_QT6_EXAMPLES OFF)
    cmake_dependent_option(C3DVision_GUI_QT6_EXAMPLES
        C3DVision_GUI_QT5_EXAMPLES ON
        C3DVision_GUI_QT6_EXAMPLES OFF
        )
elseif(C3DVision_GUI_QT6_EXAMPLES)
    set(C3DVision_GUI_QT5_EXAMPLES OFF)
    cmake_dependent_option(C3DVision_GUI_QT5_EXAMPLES
        C3DVision_GUI_QT6_EXAMPLES ON
        C3DVision_GUI_QT5_EXAMPLES OFF
        )
endif()

if(C3DVision_NEED_QT5)
    qt5_use_modules(${QtVision_OUTPUT} Core Gui OpenGL Widgets)
elseif(C3DVision_GUI_QT6_EXAMPLES)
    target_link_libraries(
        ${QtVision_OUTPUT}
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::OpenGL
        Qt6::OpenGLWidgets
    )
endif()

if(UNIX)
    set(CMAKE_SHARED_LINKER_FLAGS "-static-libgcc -static-libstdc++")
endif()

target_link_libraries(
    ${QtVision_OUTPUT}
    ${C3D_VIS_LIB}
    ${C3D_MATH_NAME}
)

if(NOT ${C3DVision_INSTALL_DIR} STREQUAL "")
    install(TARGETS ${QtVision_OUTPUT}
        CONFIGURATIONS Release
        RUNTIME DESTINATION ${C3DVision_INSTALL_DIR}/Release
        LIBRARY DESTINATION ${C3DVision_INSTALL_DIR}/Release
        ARCHIVE DESTINATION ${C3DVision_INSTALL_DIR}/Release)
    install(TARGETS ${QtVision_OUTPUT}
        CONFIGURATIONS Debug
        RUNTIME DESTINATION ${C3DVision_INSTALL_DIR}/Debug
        LIBRARY DESTINATION ${C3DVision_INSTALL_DIR}/Debug
        ARCHIVE DESTINATION ${C3DVision_INSTALL_DIR}/Debug)
    install(DIRECTORY ${QtVision_SOURCE_DIR}/Include DESTINATION ${C3DVision_INSTALL_DIR}
        FILES_MATCHING PATTERN "*.h")
    add_custom_command(TARGET ${QtVision_OUTPUT}
        POST_BUILD
        COMMAND cmake -DBUILD_TYPE=$<CONFIGURATION> -P cmake_install.cmake)
endif()
