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

project(32_Widgets)

################################################################################
# Build the Tutorial/Widgets executables
################################################################################
set(SRC_Example
    main.cpp
    utils.h
    utils.cpp
    view.h
    view.cpp
    nurbseditor.h
    nurbseditor.cpp
    extrudeeditor.h
    extrudeeditor.cpp
    objectseditor.h
    objectseditor.cpp
    )

set(RCC_Example resources.qrc)
vsn_qt_add_resources(RCC_Gui ${RCC_Example})

set(MOC_Files qexampletools.h view.h nurbseditor.h extrudeeditor.h objectseditor.h)
vsn_qt_wrap_cpp(MOC_Gui ${MOC_Files})

add_executable(${32_Widgets_OUTPUT} WIN32 ${MOC_Gui} ${SRC_Example} ${RCC_Gui})
target_link_libraries(${32_Widgets_OUTPUT} ${Vision_OUTPUT} ${QtVision_OUTPUT} ${Math_OUTPUT} ${STDLIB})

set_target_properties(${32_Widgets_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
#qt5_use_modules( ${32_Widgets_OUTPUT} Core Gui OpenGL Widgets )
################################################################################
