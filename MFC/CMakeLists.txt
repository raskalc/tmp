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

project(Examples)


################################################################################
# Build the Example/Test executables
################################################################################

if(C3DVision_GUI_MFC_EXAMPLES)
    include_directories(${CMAKE_CURRENT_SOURCE_DIR} Common)

    ###############################################################################
    # MFC_Example
    include_directories(${C3D_Math_INCLUDE_DIR}
        ${C3D_Vision_INCLUDE_DIR}
        ${MfcVision_SOURCE_DIR}/Include)


    include_directories(Common ${QT_USE_FILE})

    if(C3DVision_USING_UNICODE)
        add_definitions(-DUNICODE -D_UNICODE)
    endif(C3DVision_USING_UNICODE)

    ###############################################################################
    # Cube
    set(Cube_OUTPUT "Cube")
    add_subdirectory(Cube)
    ###############################################################################
    # Viewer
    set(Viewer_OUTPUT "Viewer")
    add_subdirectory(Viewer)
    ###############################################################################
endif()



