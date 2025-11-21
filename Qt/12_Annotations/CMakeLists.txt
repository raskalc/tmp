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

project(12_Annotations)

################################################################################
# Build the Example/Annotations executables
################################################################################
set(SRC_Annotations ./annotations.cpp ./annotations.h ./inputpprocess.cpp ./inputpprocess.h ./main.cpp)

set(MOC_Files ./annotations.h)
vsn_qt_wrap_cpp(MOC_Model ${MOC_Files})

set(RCC_Files_Model ./annotations.qrc)
vsn_qt_add_resources(RCC_Gui ${RCC_Files_Model})

add_executable(${12_Annotations_OUTPUT} WIN32 ${MOC_Model} ${RCC_Gui} ${SRC_Annotations} ${SRC_Shared})
target_link_libraries(${12_Annotations_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})
set_target_properties(${12_Annotations_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
