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

project(14_SectionPlane)

################################################################################
# Build the Tutorial/BasicsGeoms executables
################################################################################
set(SRC_SectionPlane
    ../14_SectionPlane/sectionplane.cpp
    ../14_SectionPlane/sectionplane.h
    ../14_SectionPlane/controller.cpp
    ../14_SectionPlane/controller.h
    ../14_SectionPlane/main.cpp
    )
set(MOC_Files ../14_SectionPlane/sectionplane.h)
vsn_qt_wrap_cpp(MOC_Gui ${MOC_Files})

set(RCC_Files ./SectionPlane.qrc)
vsn_qt_add_resources(RCC_Gui_SectionPlane ${RCC_Files})

add_executable(${14_SectionPlane_OUTPUT} WIN32 ${MOC_Gui} ${SRC_SectionPlane} ${RCC_Gui_SectionPlane} ${SRC_Shared})
target_link_libraries(${14_SectionPlane_OUTPUT} ${C3D_MATH_LIB} ${C3D_VIS_LIB} ${QtVision_OUTPUT} ${STDLIB})

set_target_properties(${14_SectionPlane_OUTPUT} PROPERTIES FOLDER ${Examples_OUTPUT}/Qt)
###############################################################################
