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

project(41_PostProcess)

################################################################################
# Build the Tutorial/PostProcess executables
################################################################################
set(SRC_PostProcess ./postprocess.cpp ./postprocess.h ./main.cpp)

set(MOC_Files ./postprocess.h)
vsn_qt_wrap_cpp(MOC_Gui ${MOC_Files})

set(RCC_Files_PostProcess ./postprocess.qrc)
vsn_qt_add_resources(RCC_Gui ${RCC_Files_PostProcess})

add_executable(${41_PostProcess_OUTPUT} WIN32 ${MOC_Gui} ${RCC_Gui} ${SRC_PostProcess})
target_link_libraries(${41_PostProcess_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${41_PostProcess_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
#qt5_use_modules( ${41_PostProcess_OUTPUT} Core Gui OpenGL Widgets )
###############################################################################
