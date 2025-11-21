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

project(13_PickingPrimitive)

################################################################################
# Build the Example/PickingPrimitive executables
################################################################################
set(SRC_PickingPrimitive ./pickingprimitive.cpp ./pickingprimitive.h ./main.cpp)

set(MOC_Files ./pickingprimitive.h)
vsn_qt_wrap_cpp(MOC_PickingPrimitive ${MOC_Files})

set(RCC_Files ./pickingprimitive.qrc)
vsn_qt_add_resources(RCC_Gui_PickingPrimitive ${RCC_Files})

include_directories(${CMAKE_CURRENT_BINARY_DIR})
add_executable(${13_PickingPrimitive_OUTPUT} WIN32 ${MOC_PickingPrimitive} ${RCC_Gui_PickingPrimitive} ${SRC_PickingPrimitive} ${SRC_Shared})
target_link_libraries(${13_PickingPrimitive_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${13_PickingPrimitive_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
