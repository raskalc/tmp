################################################################################
#                                                                              #
#  Copyright (c) 2019, C3D Labs LLC                                            #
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

project(23_Selection)

################################################################################
# Build the Example/Selection executables
################################################################################
set(SRC_Selection ./graphtree.cpp ./graphtree.h ./selection.cpp ./selection.h ./main.cpp)

set(MOC_Files ./selection.h ./graphtree.h)
vsn_qt_wrap_cpp(MOC_Selection ${MOC_Files})

set(RCC_Files ./selection.qrc)
vsn_qt_add_resources(RCC_Gui_Selection ${RCC_Files})

include_directories(${CMAKE_CURRENT_BINARY_DIR})
add_executable(${23_Selection_OUTPUT} WIN32 ${MOC_Selection} ${RCC_Gui_Selection} ${SRC_Selection} ${SRC_Shared})
target_link_libraries(${23_Selection_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${23_Selection_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
