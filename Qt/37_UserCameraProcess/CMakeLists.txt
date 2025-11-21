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

project(37_UserCameraProcess)

################################################################################
# Build the Tutorial/UserCameraProcess executables
################################################################################
set(SRC_UserCameraProcess ./usercameraprocess.cpp ./usercameraprocess.h ./main.cpp)

set(MOC_Files ./usercameraprocess.h)
vsn_qt_wrap_cpp(MOC_Gui ${MOC_Files})

#SET(RCC_Files_UserCameraProcess ./usercameraprocess.qrc)
vsn_qt_add_resources(RCC_Gui ${RCC_Files_UserCameraProcess})

add_executable(${37_UserCameraProcess_OUTPUT} WIN32 ${MOC_Gui} ${RCC_Gui} ${SRC_UserCameraProcess})
target_link_libraries(${37_UserCameraProcess_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${37_UserCameraProcess_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
#qt5_use_modules( ${37_UserCameraProcess_OUTPUT} Core Gui OpenGL Widgets )
###############################################################################
