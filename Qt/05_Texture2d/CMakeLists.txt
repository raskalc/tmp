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

project(05_Texture2d)

################################################################################
# Build the Example/texture2d executables
################################################################################
set(SRC_Texture ./texture2d.cpp)

set(RCC_Files_Model ./texture2d.qrc)
vsn_qt_add_resources(RCC_Gui ${RCC_Files_Model})

add_executable(${05_Texture2d_OUTPUT} WIN32 ${MOC_Gui} ${SRC_Texture} ${RCC_Gui})
target_link_libraries(${05_Texture2d_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})
set_target_properties(${05_Texture2d_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
