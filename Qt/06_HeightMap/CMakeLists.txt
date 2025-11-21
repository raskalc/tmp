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

project(06_HeightMap)

################################################################################
# Build the Tutorial/HeightMap executables
################################################################################
set(SRC_MathGeom
    ../06_HeightMap/heightmap.cpp
    ../06_HeightMap/heightmap.h
    )

set(MOC_Files ./heightmap.h)
vsn_qt_wrap_cpp(MOC_HeightMap ${MOC_Files})

set(RCC_Icons ../06_HeightMap/heightmap.qrc)
vsn_qt_add_resources(RCC_Gui ${RCC_Icons})

add_executable(${06_HeightMap_OUTPUT} WIN32 ${MOC_HeightMap} ${MOC_Gui} ${SRC_MathGeom} ${RCC_Gui})
target_link_libraries(${06_HeightMap_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${06_HeightMap_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
################################################################################
