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

project(60_AssemblySolver)

################################################################################
# Build the Tutorial/AssemblySolver executables
################################################################################
set(SRC_AssemblySolver
    ./assemblysolver.cpp
    ./assemblysolver.h
    ./assemblywidget.cpp
    ./assemblywidget.h
    ./prbase.cpp
    ./prbase.h
    ./prinsertItem.cpp
    ./prinsertItem.h
    ./prbinconstraint.cpp
    ./prbinconstraint.h
    ./prrotation.cpp
    ./prrotation.h
    ./reporter.cpp
    ./reporter.h
    ./main.cpp)

set(MOC_Files ./assemblywidget.h ./reporter.h)
vsn_qt_wrap_cpp(MOC_Gui ${MOC_Files})

set(RCC_Files_AssemblySolver ./assemblywidget.qrc)
vsn_qt_add_resources(RCC_Gui ${RCC_Files_AssemblySolver})

add_executable(${60_AssemblySolver_OUTPUT} WIN32 ${MOC_Gui} ${RCC_Gui} ${SRC_AssemblySolver} ${SRC_Shared})
target_link_libraries(${60_AssemblySolver_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${60_AssemblySolver_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
#qt5_use_modules( ${60_AssemblySolver_OUTPUT} Core Gui OpenGL Widgets )
###############################################################################
