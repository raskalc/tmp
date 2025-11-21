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
project(50_Workshop)
cmake_minimum_required(VERSION 3.5)

#set(CMAKE_AUTOMOC ON)

################################################################################
# Build the Workshop executables
################################################################################
set(SRC_Propbrowser
    ./propbrowser/propertybrowser.cpp
    ./propbrowser/propertybrowser.h
    ./propbrowser/propertymanager.cpp
    ./propbrowser/propertymanager.h
    ./propbrowser/propertymanagerprivate.h
    ./propbrowser/editorfactory.cpp
    ./propbrowser/editorfactory.h
    ./propbrowser/editorfactoryprivate.h
    ./propbrowser/variantproperty.cpp
    ./propbrowser/variantproperty.h
    ./propbrowser/treepropertybrowser.cpp
    ./propbrowser/treepropertybrowser.h
    ./propbrowser/treepropertybrowserprivate.h
    ./propbrowser/buttonpropertybrowser.cpp
    ./propbrowser/buttonpropertybrowser.h
    ./propbrowser/groupboxpropertybrowser.cpp
    ./propbrowser/groupboxpropertybrowser.h
    ./propbrowser/propertybrowserutils.cpp
    ./propbrowser/propertybrowserutilsprivate.h
    )
source_group(Propbrowser FILES ${SRC_Propbrowser})

set(SRC_Application
    ./application/mainwindow.cpp
    ./application/mainwindow.h
    ./application/scenewidget.cpp
    ./application/scenewidget.h
    ./application/scenedocument.cpp
    ./application/scenedocument.h
    ./application/modeltree.cpp
    ./application/modeltree.h
    ./application/modeleditor.h
    ./application/modeleditor.cpp
    ./application/propertyeditor.cpp
    ./application/propertyeditor.h
    ./application/resource.cpp
    ./application/resource.h
    ./application/main.cpp
    )
source_group(Application FILES ${SRC_Application})

set(MOC_Files
    ./application/mainwindow.h
    ./application/scenewidget.h
    ./application/scenedocument.h
    ./application/modeltree.h
    ./application/propertyeditor.h
    ./propbrowser/propertybrowser.h
    ./propbrowser/editorfactory.h
    ./propbrowser/buttonpropertybrowser.h
    ./propbrowser/propertymanager.h
    ./propbrowser/treepropertybrowser.h
    ./propbrowser/variantproperty.h
    ./propbrowser/editorfactoryprivate.h
    ./propbrowser/treepropertybrowserprivate.h
    ./propbrowser/groupboxpropertybrowser.h
    ./propbrowser/propertymanagerprivate.h
    ./propbrowser/propertybrowserutilsprivate.h
    )
vsn_qt_wrap_cpp(MOC_Gui ${MOC_Files})

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/application ${CMAKE_CURRENT_SOURCE_DIR}/propbrowser)

set(RCC_Files_Workshop ./workshop.qrc)
vsn_qt_add_resources(RCC_Gui ${RCC_Files_Workshop})

add_executable(${50_Workshop_OUTPUT} WIN32 ${MOC_Gui} ${RCC_Gui} ${SRC_Application} ${SRC_Propbrowser} ${SRC_Shared})
target_link_libraries(${50_Workshop_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${50_Workshop_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
