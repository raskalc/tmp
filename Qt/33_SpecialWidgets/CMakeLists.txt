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

project(33_SpecialWidgets)

################################################################################
# Build the Example/ModelLoading executables
################################################################################
set(SRC_Model ./specialgravitypointwidget.cpp ./specialgravitypointwidget.h
    ./specialrectanglewidget.cpp ./specialrectanglewidget.h
    ./specialhotpointwidget.cpp ./specialhotpointwidget.h
    ./specialplacementwidget.cpp ./specialplacementwidget.h ./main.cpp)

set(MOC_Files ./specialgravitypointwidget.h ./specialrectanglewidget.h ./specialhotpointwidget.h ./specialplacementwidget.h)
vsn_qt_wrap_cpp(MOC_Model ${MOC_Files})

add_executable(${33_SpecialWidgets_OUTPUT} WIN32 ${MOC_Model} ${RCC_Gui} ${SRC_Model})
target_link_libraries(${33_SpecialWidgets_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${33_SpecialWidgets_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
