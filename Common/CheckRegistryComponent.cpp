//--------------------------------------------------------------------------------------------------
//
//  File:       CheckRegistryComponent.cpp
//
//  Project:    nImO
//
//  Contains:   The class definition for a GUI component to manage launching the Registry.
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
//  Created:    2026-12-05
//
//--------------------------------------------------------------------------------------------------

#include "CheckRegistryComponent.h"

#include <Contexts/nImOsearchContext.h>

//#include <odlEnable.h>
#include <odlInclude.h>

#define BUTTON_HEIGHT_  25

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief The class definition for a GUI component to manage launching the Registry. */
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

CheckRegistryComponent::CheckRegistryComponent
    (Ptr(nImO::CallbackWithVoid)    launchFunction) :
        inherited{}, _explainLabel{"ExplainLabel", "The Registry was not found. Launch it?"},
        _launchButton{"Launch", "Launch the Registry"}, _launchFunction{launchFunction},
        _quitButton{"Quit", "Leave the application"}, _tipWindow{this}
{
    ODL_ENTER(); //####
    ODL_P1(launchFunction); //####
    _launchButton.addListener(this);
    _launchButton.changeWidthToFitText(BUTTON_HEIGHT_);
    _launchButton.setTooltip("Launch the Registry and return");
    _quitButton.addListener(this);
    _quitButton.changeWidthToFitText(BUTTON_HEIGHT_);
    _quitButton.setTooltip("Quit the application");
    _explainLabel.setColour(juce::Label::textColourId, juce::Colours::black);
    _explainLabel.setEditable(false);
    addAndMakeVisible(&_launchButton);
    addAndMakeVisible(&_quitButton);
    addAndMakeVisible(&_explainLabel);
    ODL_EXIT_P(this); //####
} // CheckRegistryComponent::CheckRegistryComponent

CheckRegistryComponent::~CheckRegistryComponent
    (void)
{
    ODL_OBJENTER(); //####
    if (_doLaunch)
    {
        if (nullptr != _launchFunction)
        {
            if (! (*_launchFunction)())
            {
                juce::JUCEApplication::getInstance()->systemRequestedQuit();
            }
        }
    }
    else
    {
        juce::JUCEApplication::getInstance()->systemRequestedQuit();
    }
    ODL_OBJEXIT(); //####
} // CheckRegistryComponent::~CheckRegistryComponent

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

void
CheckRegistryComponent::buttonClicked
    (Ptr(juce::Button)  button)
{
    ODL_OBJENTER(); //####
    if (&_launchButton == button)
    {
        _doLaunch = true;
    }
    else
    {
        if (&_quitButton == button)
        {
            _doLaunch = false;
        }
    }
    auto    containingDialog{reinterpret_cast<juce::DialogWindow *>(getTopLevelComponent())};

    if (nullptr != containingDialog)
    {
        containingDialog->exitModalState();
    }
    ODL_OBJEXIT(); //####
} // CheckRegistryComponent::buttonClicked

void
CheckRegistryComponent::resized
    (void)
{
    ODL_OBJENTER(); //####
    auto    launchWidth{_launchButton.getWidth()};
    auto    quitWidth{_quitButton.getWidth()};
    auto    remainingWidth{getWidth() - (launchWidth + quitWidth)};
    auto    horizGap{remainingWidth / 3};
    auto    vertGap{10};
    auto    margin{10};
    auto    topMargin{15};
    auto    labelWidth{_explainLabel.getTextWidth()};

    _explainLabel.setBounds(margin, topMargin, labelWidth, BUTTON_HEIGHT_);
    _launchButton.setTopLeftPosition(horizGap, _explainLabel.getBottom() + vertGap);
    _quitButton.setTopLeftPosition(_launchButton.getRight() + horizGap, _launchButton.getY());
    ODL_OBJEXIT(); //####
} // CheckRegistryComponent::resized

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
