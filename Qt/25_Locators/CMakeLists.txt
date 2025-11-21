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

project(25_Locators)


################################################################################
# Build the Example/Selection executables
################################################################################
set(SRC_Locators ./locators.cpp ./locators.h ./main.cpp)

set(MOC_Files ./locators.h)
vsn_qt_wrap_cpp(MOC_Locators ${MOC_Files})

set(RCC_Files ./locators.qrc)
vsn_qt_add_resources(RCC_Gui_Locators ${RCC_Files})

include_directories(${CMAKE_CURRENT_BINARY_DIR})
add_executable(${25_Locators_OUTPUT} WIN32 ${MOC_Locators} ${RCC_Gui_Locators} ${SRC_Locators})
target_link_libraries(${25_Locators_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${25_Locators_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
