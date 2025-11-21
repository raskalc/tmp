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

project(35_Fonts)

################################################################################
# Build the Example/Fonts executables
################################################################################
set(SRC_Fonts ./scene.h ./scene.cpp ./fonts.cpp)

set(MOC_Files ./scene.h)
vsn_qt_wrap_cpp(MOC_Model ${MOC_Files})

add_executable(${35_Fonts_OUTPUT} WIN32 ${MOC_Model} ${SRC_Fonts})
target_link_libraries(${35_Fonts_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${35_Fonts_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
#qt5_use_modules( ${35_Fonts_OUTPUT} Core Gui OpenGL Widgets )
###############################################################################
