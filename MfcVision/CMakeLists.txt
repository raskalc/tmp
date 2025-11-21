################################################################################
#                                                                              #
#  Copyright (c) 2018, C3D Labs LLC                                            #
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
project(MfcVision)


set(MfcCore_SRC
    ./src/mfc_stdafx.cpp
    ./src/mfc_openglview.cpp
    ./src/mfc_openglwnd.cpp
    ./src/mfc_scenerenderer.cpp
    ./src/mfc_licensewnd.cpp
    ./src/mfc_exampleview.cpp
    ./src/mfc_exampletools.cpp
    )
source_group(\\Core FILES ${MfcCore_SRC})


set(MfcVision_INC
    ./include/mfc_stdafx.h
    ./include/mfc_openglview.h
    ./include/mfc_openglwnd.h
    ./include/mfc_scenerenderer.h
    ./include/mfc_scenerendererprivate.h
    ./include/mfc_exampleview.h
    ./include/mfc_exampletools.h
    ./include/mfc_licensewnd.h
    ./include/mfc_visiondef.h
    )
source_group(Include FILES ${MfcVision_INC})

set(MFC_SRC_Shared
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
    ${MfcVision_SOURCE_DIR}/include
    ${C3D_Math_INCLUDE_DIR}/
    ${C3D_Vision_INCLUDE_DIR}/
)

add_definitions(
    -D_WIN32_WINNT=0X0502
)

add_definitions(
    -D_BUILDMFCVISIONDLL
    -D__TEST_ONLY__
    -DOGLFT_NO_SOLID
    -DVSN_COMPILER_EXPLICIT_OVERRIDES
    -DNOMINMAX
    -D_AFXDLL
)

add_definitions(-DVSN_OS_WIN32 -DVSN_OS_WIN)

if(C3DVision_USING_UNICODE)
    add_definitions(
        -DUNICODE
        -D_UNICODE
    )
endif(C3DVision_USING_UNICODE)

if(C3DVision_WITH_VLD)
    add_definitions(
        -DENABLE_VLD
    )
endif(C3DVision_WITH_VLD)

set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG_INIT} -D_DEBUG -D_DRAWGI /Zi /W4 /MP /bigobj")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE_INIT} -D_SECURE_SCL=0 /W4")

add_library(${MfcVision_OUTPUT} SHARED ${MfcCore_SRC} ${MfcVision_INC} ${MFC_SRC_Shared})

target_link_libraries(
    ${MfcVision_OUTPUT}
    ${C3D_VIS_LIB}
    ${C3D_MATH_NAME}
)

#IF(MathTest_NAMES)
#  INSTALL(TARGETS ${MfcVision_OUTPUT}
#    RUNTIME DESTINATION ${MfcVision_VERSION}/${MfcVision_PLATFORM})
#  ADD_CUSTOM_COMMAND(TARGET ${MfcVision_OUTPUT}
#    POST_BUILD
#    COMMAND cmake -DBUILD_TYPE=$<CONFIGURATION> -P cmake_install.cmake)
#ENDIF(MathTest_NAMES)
