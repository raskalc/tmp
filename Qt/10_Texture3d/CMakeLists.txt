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

project(10_Texture3d)

################################################################################
# Build the Example/Texture3d executables
################################################################################
set(SRC_Texture3d ./texture3d.cpp ./texture3d.h ./gui.cpp ./gui.h ./main.cpp)

set(MOC_Files ./texture3d.h)
vsn_qt_wrap_cpp(MOC_Texture3d ${MOC_Files})

set(RCC_Files_Texture3d ./texture3d.qrc)
vsn_qt_add_resources(RCC_Gui ${RCC_Files_Texture3d})

add_executable(${10_Texture3d_OUTPUT} WIN32 ${MOC_Texture3d} ${RCC_Gui} ${SRC_Texture3d} ${SRC_Shared})
target_link_libraries(${10_Texture3d_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${10_Texture3d_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
