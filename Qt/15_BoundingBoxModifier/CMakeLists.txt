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

project(15_BoundingBoxModifier)

################################################################################
# Build the Tutorial/BasicsGeoms executables
################################################################################
set(SRC_BoundingBoxModifier
    ../15_BoundingBoxModifier/boundingboxmodifier.cpp
    ../15_BoundingBoxModifier/main.cpp
    )
set(MOC_Files ../15_BoundingBoxModifier/boundingboxmodifier.h)
vsn_qt_wrap_cpp(MOC_Gui ${MOC_Files})

set(RCC_Files ./boundingboxmodifier.qrc)
vsn_qt_add_resources(RCC_Gui_BoundingBoxModifier ${RCC_Files})

add_executable(${15_BoundingBoxModifier_OUTPUT} WIN32 ${MOC_Gui} ${SRC_BoundingBoxModifier} ${RCC_Gui_BoundingBoxModifier} ${SRC_Shared})
target_link_libraries(${15_BoundingBoxModifier_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${15_BoundingBoxModifier_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
