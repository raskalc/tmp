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

project(40_TriadGeometry)

################################################################################
# Build the Tutorial/TriadGeometry executables
################################################################################
set(SRC_TriadGeom
    ../40_TriadGeometry/main.cpp
    ../40_TriadGeometry/triadgeometry.cpp
    ../40_TriadGeometry/triadgeometry.h
    )

set(MOC_Files ./triadgeometry.h)
vsn_qt_wrap_cpp(MOC_TriadGeom ${MOC_Files})

add_executable(${40_TriadGeometry_OUTPUT} WIN32 ${MOC_TriadGeom} ${MOC_Gui} ${SRC_TriadGeom})
target_link_libraries(${40_TriadGeometry_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${40_TriadGeometry_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
#qt5_use_modules( ${40_TriadGeometry_OUTPUT} Core Gui OpenGL Widgets )
################################################################################
