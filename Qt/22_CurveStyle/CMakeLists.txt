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

project(22_CurveStyle)

################################################################################
# Build the Tutorial/MathGeoms executables
################################################################################
set(SRC_MathGeom ./curvestyle.cpp)

add_executable(${22_CurveStyle_OUTPUT} WIN32 ${MOC_Gui} ${SRC_MathGeom})
target_link_libraries(${22_CurveStyle_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${22_CurveStyle_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
################################################################################
