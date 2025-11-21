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

project(03_BasicsGeoms)

################################################################################
# Build the Tutorial/BasicsGeoms executables
################################################################################
set(SRC_BasicsGeoms ../03_BasicsGeoms/basicsgeoms.cpp)

add_executable(${03_BasicsGeoms_OUTPUT} WIN32 ${MOC_Gui} ${SRC_BasicsGeoms})
target_link_libraries(${03_BasicsGeoms_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})
set_target_properties(${03_BasicsGeoms_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
