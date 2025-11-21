################################################################################
#                                                                              #
#  Copyright (c) 2016, C3D Labs LLC                                            #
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

project(11_Materials)

################################################################################
# Build the Example/Materials executables
################################################################################
set(SRC_Materials ./materials.cpp ./materials.h ./main.cpp)

set(MOC_Files ./materials.h)
vsn_qt_wrap_cpp(MOC_Materials ${MOC_Files})


set(RCC_Files ./materials.qrc)
vsn_qt_add_resources(RCC_Gui_Materials ${RCC_Files})

# Generate code from ui files
set(UI_Files ./properties.ui)
vsn_qt_wrap_ui(UI_Prop ${UI_Files})

include_directories(${CMAKE_CURRENT_BINARY_DIR})
add_executable(${11_Materials_OUTPUT} WIN32 ${MOC_Materials} ${RCC_Gui_Materials} ${UI_Prop} ${SRC_Materials} ${SRC_Shared})
target_link_libraries(${11_Materials_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})
set_target_properties(${11_Materials_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
