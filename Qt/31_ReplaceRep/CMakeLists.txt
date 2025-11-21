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

project(31_ReplaceRep)

################################################################################
# Build the Example/ReplaceRep executables
################################################################################
set(SRC_ReplaceRep ./replacerep.cpp ./replacerep.h)

set(MOC_Files ./replacerep.h)
vsn_qt_wrap_cpp(MOC_ReplaceRep ${MOC_Files})

add_executable(${31_ReplaceRep_OUTPUT} WIN32 ${MOC_ReplaceRep} ${SRC_ReplaceRep})
target_link_libraries(${31_ReplaceRep_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})
set_target_properties(${31_ReplaceRep_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
