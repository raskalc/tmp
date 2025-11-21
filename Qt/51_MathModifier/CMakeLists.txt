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

project(51_MathModifier)

################################################################################
# Build the Tutorial/AssemblySolver executables
################################################################################

set(SRC_Selection ./simpleEditorWidget.cpp ./simpleEditorWidget.h ./main.cpp ./breprecognizer.h ./breprecognizer.cpp ./faceremover.h ./faceremover.cpp ./directmodeler.h ./directmodeler.cpp)

set(MOC_Files ./simpleEditorWidget.h)
vsn_qt_wrap_cpp(MOC_Selection ${MOC_Files})

set(RCC_Files ./simpleEditorWidget.qrc)
vsn_qt_add_resources(RCC_Gui_Selection ${RCC_Files})

include_directories(${CMAKE_CURRENT_BINARY_DIR} ${C3D_Math_INCLUDE_DIR} ${C3D_Vision_INCLUDE_DIR} ${QtVision_SOURCE_DIR}/Include)
add_executable(${51_MathModifier_OUTPUT} WIN32 ${MOC_Selection} ${RCC_Gui_Selection} ${SRC_Selection} ${SRC_Shared})
target_link_libraries(${51_MathModifier_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

add_definitions(-DQT_NO_DEPRECATED_WARNINGS)

set_property(TARGET ${51_MathModifier_OUTPUT} PROPERTY CXX_STANDARD 14)

set_target_properties(${51_MathModifier_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
#qt5_use_modules( ${51_MathModifier_OUTPUT} Core Gui OpenGL Widgets )
###############################################################################
