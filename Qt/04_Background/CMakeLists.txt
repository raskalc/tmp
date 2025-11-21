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

project(04_Background)

################################################################################
# Build the Tutorial/background executables
################################################################################
set(SRC_Background ../04_Background/background.cpp)

add_executable(${04_Background_OUTPUT} WIN32 ${MOC_Gui} ${SRC_Background})
target_link_libraries(${04_Background_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} qtvision ${STDLIB})

set_target_properties(${04_Background_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
