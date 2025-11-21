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

project(45_OpenGLWindow)

################################################################################
# Build the Tutorial/Explode executables
################################################################################
set(SRC_OpenGLWindow ./main.cpp)

#SET(MOC_Files ./explodewidget.h ./explodemanager.h ./explodetree.h)
#VSN_QT_WRAP_CPP(MOC_Gui ${MOC_Files})

set(RCC_Files_OpenGLWindow ./openglwindow.qrc)
vsn_qt_add_resources(RCC_Gui ${RCC_Files_OpenGLWindow})

add_executable(${45_OpenGLWindow_OUTPUT} WIN32 ${MOC_Gui} ${RCC_Gui} ${SRC_OpenGLWindow})
target_link_libraries(${45_OpenGLWindow_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${45_OpenGLWindow_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
#qt5_use_modules( ${45_OpenGLWindow_OUTPUT} Core Gui OpenGL Widgets )

