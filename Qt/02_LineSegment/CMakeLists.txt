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

project(02_LineSegment)

################################################################################
# Build the Tutorial/linesegment executables
################################################################################
set(SRC_LineSegment ../02_LineSegment/linesegment.cpp)

add_executable(${02_LineSegment_OUTPUT} WIN32 ${MOC_Gui} ${SRC_LineSegment})
target_link_libraries(${02_LineSegment_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} qtvision ${STDLIB})

set_target_properties(${02_LineSegment_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
