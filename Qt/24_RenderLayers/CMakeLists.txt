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

project(24_RenderLayers)

################################################################################
# Build the Tutorial/MathGeoms executables
################################################################################
set(SRC_RenderLayers
    ../24_RenderLayers/renderlayers.cpp
    )

add_executable(${24_RenderLayers_OUTPUT} WIN32 ${MOC_Gui} ${SRC_RenderLayers})
target_link_libraries(${24_RenderLayers_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${24_RenderLayers_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
#qt5_use_modules( ${24_RenderLayers_OUTPUT} Core Gui OpenGL Widgets )
################################################################################
