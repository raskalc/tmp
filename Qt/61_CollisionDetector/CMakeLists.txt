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

project(61_CollisionDetector)

################################################################################
# Build the Tutorial/CollisionDetector executables
################################################################################
SET(SRC_CollisionDetector
    ./cdetectorwidget.cpp 
    ./cdetectorwidget.h
    ./collisiondetector.cpp
    ./collisiondetector.h
    ./prbase.cpp
    ./prbase.h
    ./prcheckcollisions.cpp
    ./prcheckcollisions.h
    ./prdistancemeasure.cpp
    ./prdistancemeasure.h
    ./prinsertItem.cpp
    ./prinsertItem.h
    ./prreposition.cpp
    ./prreposition.h
    ./reporter.cpp
    ./reporter.h
    ./main.cpp)

SET(MOC_Files ./cdetectorwidget.h ./reporter.h)
VSN_QT_WRAP_CPP(MOC_Gui ${MOC_Files})

SET(RCC_Files_CollisionDetector ./cdetectorwidget.qrc)
VSN_QT_ADD_RESOURCES(RCC_Gui ${RCC_Files_CollisionDetector})

ADD_EXECUTABLE(${61_CollisionDetector_OUTPUT} WIN32 ${MOC_Gui} ${RCC_Gui} ${SRC_CollisionDetector} ${SRC_Shared})
TARGET_LINK_LIBRARIES(${61_CollisionDetector_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

SET_TARGET_PROPERTIES(${61_CollisionDetector_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
