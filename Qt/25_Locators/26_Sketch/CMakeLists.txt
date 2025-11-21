################################################################################
#                                                                              #
#  Copyright (c) 2019, C3D Labs LLC                                            #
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

project(26_Sketch)

################################################################################
# Build the Tutorial/MathGeoms executables
################################################################################
set(SRC_Example
        main.cpp
        view.h
        view.cpp
        editor.h
        editor.cpp
    )

set(RCC_Example resources.qrc)
vsn_qt_add_resources(RCC_Gui ${RCC_Example})

set(MOC_Files qexampletools.h view.h editor.h)
vsn_qt_wrap_cpp(MOC_Gui ${MOC_Files})

add_executable(${26_Sketch_OUTPUT} WIN32 ${MOC_Gui} ${SRC_Example} ${RCC_Gui})
target_link_libraries(${26_Sketch_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${26_Sketch_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
#qt5_use_modules( ${26_Sketch_OUTPUT} Core Gui OpenGL Widgets )
################################################################################
