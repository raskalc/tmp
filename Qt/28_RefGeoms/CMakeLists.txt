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

project(28_RefGeoms)

################################################################################
# Build the Tutorial/refgeoms executables
################################################################################
set(SRC_RefGeoms ./refgeoms.cpp)

add_executable(${28_RefGeoms_OUTPUT} WIN32 ${SRC_RefGeoms})
target_link_libraries(${28_RefGeoms_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${28_RefGeoms_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
#qt5_use_modules( ${28_RefGeoms_OUTPUT} Core Gui OpenGL Widgets )
###############################################################################
