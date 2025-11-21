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

project(20_SceneViews)

################################################################################
# Build the Tutorial/SceneModifier executables
################################################################################
set(SRC_SceneViews ./sceneeditor.h ./sceneeditor.cpp ./main.cpp)

set(MOC_Files ./sceneeditor.h)
vsn_qt_wrap_cpp(MOC_Gui ${MOC_Files})

set(RCC_Files_SceneViews ./sceneview.qrc)
vsn_qt_add_resources(RCC_Gui ${RCC_Files_SceneViews})

add_executable(${20_SceneViews_OUTPUT} WIN32 ${MOC_Gui} ${RCC_Gui} ${SRC_SceneViews})
target_link_libraries(${20_SceneViews_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})
set_target_properties(${20_SceneViews_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
