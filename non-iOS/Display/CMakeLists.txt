#--------------------------------------------------------------------------------------------------
#
#  File:       non-iOS/Display/CMakeLists.txt
#
#  Project:    nImO
#
#  Contains:   The CMAKE definitions for the Display application.
#
#  Written by: Norman Jaffe
#
#  Copyright:  (c) 2026 by OpenDragon.
#
#              All rights reserved. Redistribution and use in source and binary forms, with or
#              without modification, are permitted provided that the following conditions are met:
#                * Redistributions of source code must retain the above copyright notice, this list
#                  of conditions and the following disclaimer.
#                * Redistributions in binary form must reproduce the above copyright notice, this
#                  list of conditions and the following disclaimer in the documentation and / or
#                  other materials provided with the distribution.
#                * Neither the name of the copyright holders nor the names of its contributors may
#                  be used to endorse or promote products derived from this software without
#                  specific prior written permission.
#
#              THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY
#              EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
#              OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT
#              SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
#              INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED
#              TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
#              BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
#              CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
#              ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
#              DAMAGE.
#
#  Created:    2026-11-30
#
#--------------------------------------------------------------------------------------------------

set(THIS_SOURCE_DIR ${PROJECT_SOURCE_DIR}/../Display)

set(THIS_TARGET nImOdisplay)

project(${THIS_TARGET} VERSION 1.0.0 LANGUAGES CXX C)

if(WIN32)
    set(VERS_RESOURCE ${THIS_TARGET}.rc)
    configure_file(${THIS_SOURCE_DIR}/${THIS_TARGET}.rc.in ${THIS_TARGET}.rc)
else()
    set(VERS_RESOURCE "")
endif()

juce_add_gui_app(${THIS_TARGET}
                PRODUCT_NAME "${THIS_TARGET}"
                COMPANY_NAME "OpenDragon"
                COMPANY_WEBSITE "http://www.opendragon.com"
                COMPANY_COPYRIGHT "Copyright (c) 2026 by OpenDragon"
                FOLDER "${THIS_SOURCE_DIR}"
                ICON_BIG "${THIS_SOURCE_DIR}/displayIconBig.jpg"
                LOCAL_NETWORK_PERMISSION_ENABLED TRUE
                LOCAL_NETWORK_PERMISSION_TEXT "${THIS_TARGET} needs local network access in order to connect to nImO services."
                NETWORK_MULTICAST_ENABLED TRUE)

juce_generate_juce_header(${THIS_TARGET})

target_sources(${THIS_TARGET} PRIVATE
                ${THIS_SHARED_DIR}/CheckRegistryComponent.cpp
                ${THIS_SOURCE_DIR}/DisplayApplication.cpp
                ${THIS_SOURCE_DIR}/DisplayMain.cpp
                ${THIS_SOURCE_DIR}/DisplayMainComponent.cpp
                ${THIS_SOURCE_DIR}/DisplayMainWindow.cpp
                ${THIS_SOURCE_DIR}/DisplayMenuBar.cpp
                ${THIS_SOURCE_DIR}/DisplayThread.cpp
                ${THIS_SHARED_DIR}/MeasurableLabel.cpp
                ${VERS_RESOURCE})

target_include_directories(${THIS_TARGET} PRIVATE ${THIS_SOURCE_DIR} ${THIS_SHARED_DIR})

target_link_libraries(${THIS_TARGET} PRIVATE
                        juce::juce_core
                        juce::juce_data_structures
                        juce::juce_events
                        juce::juce_graphics
                        juce::juce_gui_basics
                        juce::juce_gui_extra
                        ${Boost_LIBRARIES}
                        ${nImO_LIBRARY}
                        ${odl_LIBRARY})

set_target_properties(${THIS_TARGET}
                        PROPERTIES
                        MACOSX_BUNDLE TRUE
                        MACOSX_BUNDLE_INFO_PLIST ${THIS_SOURCE_DIR}/Info-app.plist)

fix_app_dynamic_libs("${THIS_TARGET}_artefacts/${CMAKE_BUILD_TYPE}/" ${THIS_TARGET})
