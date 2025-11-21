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

project(16_PixelCulling)

################################################################################
# Build the Tutorial/PixelCulling executables
################################################################################
set(SRC_PixelCulling ./pixelculling.cpp ./pixelculling.h ./main.cpp)

set(MOC_Files ./pixelculling.h)
vsn_qt_wrap_cpp(MOC_Gui ${MOC_Files})

#SET(RCC_Files_PixelCulling ./pixelculling.qrc)
#VSN_QT_ADD_RESOURCES(RCC_Gui ${RCC_Files_PixelCulling})

add_executable(${16_PixelCulling_OUTPUT} WIN32 ${MOC_Gui} ${RCC_Gui} ${SRC_PixelCulling})
target_link_libraries(${16_PixelCulling_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${16_PixelCulling_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
