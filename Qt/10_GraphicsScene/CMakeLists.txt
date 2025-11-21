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

project(10_GraphicsScene)

################################################################################
# Build the Example/GraphicsScene executables
################################################################################
set(SRC_GraphicsScene
    ./qtgraphicsscene.cpp
    ./qtgraphicsscene.h
    ./qtgraphicsview.cpp
    ./qtgraphicsview.h
    )

set(MOC_Files
    ./qtgraphicsview.h
    ./qtgraphicsscene.h
    )
vsn_qt_wrap_cpp(MOC_Scene ${MOC_Files})

add_executable(${10_GraphicsScene_OUTPUT} WIN32 ${MOC_Scene} ${SRC_GraphicsScene})
target_link_libraries(${10_GraphicsScene_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})
set_target_properties(${10_GraphicsScene_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
