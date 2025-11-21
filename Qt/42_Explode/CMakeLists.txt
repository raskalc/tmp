################################################################################
#                                                                              #
#  Copyright (c) 2023, C3D Labs LLC                                            #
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

project(42_Explode)

################################################################################
# Build the Tutorial/Explode executables
################################################################################
set(SRC_Explode ./explodesimple.cpp ./explodesimple.h ./explodewidget.cpp ./explodewidget.h ./main.cpp)

set(MOC_Files ./explodesimple.h ./explodewidget.h)
vsn_qt_wrap_cpp(MOC_Gui ${MOC_Files})

set(RCC_Files_Explode ./explodewidget.qrc)
vsn_qt_add_resources(RCC_Gui ${RCC_Files_Explode})

add_executable(${42_Explode_OUTPUT} WIN32 ${MOC_Gui} ${RCC_Gui} ${SRC_Explode} ${SRC_Shared})
target_link_libraries(${42_Explode_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${42_Explode_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
#qt5_use_modules( ${42_Explode_OUTPUT} Core Gui OpenGL Widgets )

