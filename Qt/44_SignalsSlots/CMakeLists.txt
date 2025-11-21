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

project(44_SignalsSlots)

################################################################################
# Build the Tutorial/Triangle executables
################################################################################
set(SRC_SignalsSlots ../44_SignalsSlots/signalsslots.cpp)

add_executable(${44_SignalsSlots_OUTPUT}  ${SRC_SignalsSlots})
target_link_libraries(${44_SignalsSlots_OUTPUT} ${C3D_VIS_LIB} ${C3D_MATH_LIB} ${STDLIB})

set_target_properties(${44_SignalsSlots_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
