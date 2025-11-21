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

project(Cube)
################################################################################
# Build the Example/Cube executables
################################################################################
add_executable(${Cube_OUTPUT} WIN32
    ../Common/stdafx.cpp
    ../Common/stdafx.h
    ../Cube/cube.cpp
    ../Cube/cubeview.cpp
    ../Cube/cubeview.h)

target_link_libraries(${Cube_OUTPUT} ${Vision_OUTPUT} ${MfcVision_OUTPUT} ${Math_OUTPUT})
set_target_properties(${Cube_OUTPUT} PROPERTIES COMPILE_FLAGS -D_AFXDLL FOLDER ${Examples_MFC_OUTPUT})
if(C3DVision_USING_UNICODE)
    set_target_properties(${Cube_OUTPUT} PROPERTIES LINK_FLAGS /ENTRY:wWinMainCRTStartup)
endif()
###############################################################################
