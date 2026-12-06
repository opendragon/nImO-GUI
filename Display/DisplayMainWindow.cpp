//--------------------------------------------------------------------------------------------------
//
//  File:       DisplayMainWindow.cpp
//
//  Project:    nImO
//
//  Contains:   The class definition for a GUI window to display data from a channel.
//
//  Written by: Norman Jaffe
//
//  Copyright:  (c) 2026 by OpenDragon.
//
//              All rights reserved. Redistribution and use in source and binary forms, with or
//              without modification, are permitted provided that the following conditions are met:
//                * Redistributions of source code must retain the above copyright notice, this list
//                  of conditions and the following disclaimer.
//                * Redistributions in binary form must reproduce the above copyright notice, this
//                  list of conditions and the following disclaimer in the documentation and / or
//                  other materials provided with the distribution.
//                * Neither the name of the copyright holders nor the names of its contributors may
//                  be used to endorse or promote products derived from this software without
//                  specific prior written permission.
//
//              THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY
//              EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
//              OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT
//              SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
//              INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED
//              TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
//              BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
//              CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
//              ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
//              DAMAGE.
//
//  Created:    2026-12-02
//
//--------------------------------------------------------------------------------------------------

#include <JuceHeader.h>
#include <Contexts/nImOsearchContext.h>

#include "DisplayMainWindow.h"
#include "DisplayMainComponent.h"

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief The class definition for a GUI window to display data from a channel. */
#if defined(__APPLE__)
# pragma clang diagnostic pop
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Namespace references
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Private structures, constants and variables
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Global constants and variables
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Local functions
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Class methods
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Constructors and Destructors
#endif // defined(__APPLE__)

DisplayMainWindow::DisplayMainWindow
    (CRef(juce::String)         name,
     Ptr(DisplayApplication)    theApp,
     CRef(nImO::SimpleLambda)   cleanUpFunctor,
     CRef(nImO::BoolLambda)     launchFunctor) :
        inherited{name, juce::Desktop::getInstance().getDefaultLookAndFeel().findColour(inherited::backgroundColourId), inherited::allButtons},
        _theApp{theApp}, _theMainComponent{new DisplayMainComponent{_theApp, cleanUpFunctor, launchFunctor}}
{
    auto    mainDisplay{getParentMonitorArea()};
    auto    height{mainDisplay.getHeight()};
    auto    width{mainDisplay.getWidth()};
    auto    minHeight{height / 8};
    auto    minWidth{width / 8};
    auto    initialHeight{minHeight};
    auto    initialWidth{minWidth};

    setUsingNativeTitleBar(true);
    setContentOwned(_theMainComponent, true);
    setResizable(true, true);
    setResizeLimits(minWidth, minHeight, width, height);
    centreWithSize(initialWidth, initialHeight);
    setDropShadowEnabled(true);
    setVisible(true);
    _theMainComponent->checkForRegistry();
} // DisplayMainWindow::DisplayMainWindow

DisplayMainWindow::~DisplayMainWindow
    (void)
{
} // DisplayMainWindow::~DisplayMainWindow

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

void
DisplayMainWindow::addLine
    (CPtr(char) aLine)
{
    _theMainComponent->addLine(aLine);
} // DisplayMainWindow::addLine

void
DisplayMainWindow::closeButtonPressed
    (void)
{
    juce::JUCEApplication::getInstance()->systemRequestedQuit();
} // DisplayMainWindow::closeButtonPressed

#if 0
bool
DisplayMainWindow::getEnableTracking
    (void)
    const
{
    return _theMainComponent->getEnableTracking();
} // DisplayMainWindow::getEnableTracking

bool
DisplayMainWindow::getWatchForLogMessages
    (void)
    const
{
    return _theMainComponent->getWatchForLogMessages();
} // DisplayMainWindow::getWatchForLogMessages

bool
DisplayMainWindow::getWatchForRegistrySearchMessages
    (void)
    const
{
    return _theMainComponent->getWatchForRegistrySearchMessages();
} // DisplayMainWindow::getWatchForRegistrySearchMessages

bool
DisplayMainWindow::getWatchForStatusMessages
    (void)
    const
{
    return _theMainComponent->getWatchForStatusMessages();
} // DisplayMainWindow::getWatchForStatusMessages
#endif//0

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
