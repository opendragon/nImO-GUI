//--------------------------------------------------------------------------------------------------
//
//  File:       DisplayMainComponent.cpp
//
//  Project:    nImO
//
//  Contains:   The class definition for a GUI component that displays data from a channel.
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

#include "DisplayMainComponent.h"

#include "CheckRegistryComponent.h"
#include "DisplayApplication.h"

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief The class definition for a GUI component that displays data from a channel. */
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

DisplayMainComponent::DisplayMainComponent
    (Ptr(DisplayApplication)    theApp,
     CRef(nImO::SimpleLambda)   cleanUpFunctor,
     CRef(nImO::BoolLambda)     launchFunctor) :
        inherited{}, _menuBar{std::make_unique<DisplayMenuBar>(this)}, _textArea{new juce::TextEditor}, _theApp{theApp},
        _theCleaner{cleanUpFunctor}, _theLauncher{launchFunctor}
{
    _textArea->setMultiLine(true, false);
    _textArea->setJustification(juce::Justification::topLeft);
    _textArea->setScrollbarsShown(true);
    _textArea->setPopupMenuEnabled(true);
    _textArea->setColour(juce::TextEditor::backgroundColourId, juce::Colours::ivory);
    _textArea->setColour(juce::TextEditor::textColourId, juce::Colours::black);
    _textArea->setWantsKeyboardFocus(true);
    _textArea->setReadOnly(true);
    addAndMakeVisible(_menuBar.get());
    addAndMakeVisible(_textArea);
} // DisplayMainComponent::DisplayMainComponent

DisplayMainComponent::~DisplayMainComponent
    (void)
{
} // DisplayMainComponent::~DisplayMainComponent

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

void
DisplayMainComponent::addLine
    (CPtr(char) aLine)
{
//!!    bool    okToAdd;

#if 0
    if (_includeFilterActive)
    {
        okToAdd = std::regex_match(aLine, _includeFilter);
    }
    else
    {
        okToAdd = true;
    }
    if (okToAdd && _excludeFilterActive)
    {
        okToAdd = (! std::regex_match(aLine, _excludeFilter));
    }
#endif//0
//!!    if (okToAdd)
    {
        // first check if aLine can be used.
        const juce::MessageManagerLock  mml{juce::Thread::getCurrentThread()};

        if (mml.lockWasGained())
        {
            _textArea->insertTextAtCaret(aLine);
            _textArea->insertTextAtCaret("\n");
            _textArea->moveCaretToEnd();
        }
    }
} // DisplayMainComponent::addLine

#if 0
bool
DisplayMainComponent::checkFilterValidity
    (CRef(juce::String) toBeChecked,
     const bool         caseInsensitive)
{
    auto    result{false};

    if (toBeChecked.isEmpty())
    {
        result = true;
    }
    else
    {
        std::regex  testPattern;

        try
        {
            auto    flags{std::regex_constants::ECMAScript};

            if (caseInsensitive)
            {
                flags |= std::regex_constants::icase;
            }
            testPattern.assign(toBeChecked.toRawUTF8(), flags);
            result = true;
        }
        catch (...)
        {
            result = false;
        }
    }
    return result;
} // DisplayMainComponent::checkFilterValidity
#endif//0

void
DisplayMainComponent::checkForRegistry
    (void)
{
    if (! _askedAboutRegistry)
    {
        _askedAboutRegistry = true;
        // _theApp is available... can reference context, et cetera
        // First, a quick check for the registry



        // Check for the Registry - if not found, ask if it should be launched or if we should quit.
        juce::DialogWindow::LaunchOptions   options;
        auto                                panel{std::make_unique<CheckRegistryComponent>(_theLauncher)};

        panel->setSize(CheckRegistryComponent::kPreferredWidth, CheckRegistryComponent::kPreferredHeight);
        options.dialogTitle = "Searching for Registry";
        options.componentToCentreAround = this;
        options.content.setOwned(panel.release());
        options.useNativeTitleBar = false;
        options.resizable = false;
        options.launchAsync();

#if 0
        nImO::DisableWaitForRegistry(true);
        std::string thisService{"Display"s};

        auto        statusConnection{ourContext->getStatusInfo()};

        ourContext->setTag(thisService + "-"s + ourContext->getRegistryName());
        nImO::ServiceContext::addStandardHandlers(ourContext, false); // false means WAIT!
        if (ourContext->findTheRegistry())
        {
            ourContext->report("Registry already running."s);
            std::cerr << "Registry already running.\n";
        }
#endif//0
        // If not found, display the form that asks whether to launch or quit [CheckRegistryComponent]
        // If launch requested, do a findAndLaunchTheRegistry - if it fails, report it and quit
#if 0
        if (_autoLaunchRegistry)
        {
            if (! _theContext->findAndLaunchTheRegistry(nImO::kDoCerrStringCallback))
            {
                _messageBox = juce::AlertWindow::showScopedAsync(juce::MessageBoxOptions().withIconType(juce::MessageBoxIconType::WarningIcon).
                                                                            withTitle("No Registry found").
                                                                            withMessage("The Registry could not be located.\nThe application must exit.").
                                                                            withButton("OK"),
                                                                 []
                                                                 (const int)
                                                                 {
                                                                    JUCEApplication::getInstance()->systemRequestedQuit();
                                                                 });
            }
        }
        else
        {
        }
#endif//0
    }
} // DisplayMainComponent::checkForRegistry

void
DisplayMainComponent::clearTextArea
    (void)
{
    _textArea->clear();
} // DisplayMainComponent::clearTextArea

#if 0
void
DisplayMainComponent::collectFilter
    (const bool forInclude)
{
    _filterDialogIsOpen = true;
    juce::DialogWindow::LaunchOptions   options;
    auto                                panel{std::make_unique<DisplayFilterComponent>(this, forInclude)};

    panel->setSize(500, 120);
    options.dialogTitle = (forInclude ? "Text inclusion filter" : "Text exclusion filter");
    options.componentToCentreAround = this;
    options.content.setOwned(panel.release());
    options.useNativeTitleBar = false;
    options.resizable = false;
    options.launchAsync();
} // DisplayMainComponent::collectFilter
#endif//0

void
DisplayMainComponent::doAbout
    (void)
{
    juce::AlertWindow::showAsync(juce::MessageBoxOptions().withIconType(juce::MessageBoxIconType::InfoIcon).
                                 withTitle("Display").withMessage("This application displays received messages.").
                                 withButton("OK"), nullptr);
} // DisplayMainComponent::doAbout

void
DisplayMainComponent::resized
    (void)
{
    _menuBar->setSize(getWidth(), MENU_BAR_HEIGHT_);
    _textArea->setSize(getWidth(), getHeight() - MENU_BAR_HEIGHT_);
    _textArea->setTopLeftPosition(0, MENU_BAR_HEIGHT_);
} // DisplayMainComponent::resized

#if 0
void
DisplayMainComponent::setExcludeFilter
    (CRef(juce::String) newFilter,
     const bool         caseInsensitive)
{
    if (newFilter.isEmpty())
    {
        _rawExcludeFilter.clear();
        _excludeFilterCaseInsensitive = caseInsensitive;
        _excludeFilterActive = false;
    }
    else
    {
        auto    flags{std::regex_constants::ECMAScript};

        if (caseInsensitive)
        {
            flags |= std::regex_constants::icase;
        }
        try
        {
            _excludeFilter.assign(newFilter.toRawUTF8(), flags);
            _rawExcludeFilter = newFilter;
            _excludeFilterCaseInsensitive = caseInsensitive;
            _excludeFilterActive = true;
        }
        catch (...)
        {
        }
    }
} // DisplayMainComponent::setExcludeFilter

void
DisplayMainComponent::setIncludeFilter
    (CRef(juce::String) newFilter,
     const bool         caseInsensitive)
{
    if (newFilter.isEmpty())
    {
        _rawIncludeFilter.clear();
        _includeFilterCaseInsensitive = caseInsensitive;
        _includeFilterActive = false;
    }
    else
    {
        auto    flags{std::regex_constants::ECMAScript};

        if (caseInsensitive)
        {
            flags |= std::regex_constants::icase;
        }
        try
        {
            _includeFilter.assign(newFilter.toRawUTF8(), flags);
            _includeFilterActive = true;
            _includeFilterCaseInsensitive = caseInsensitive;
            _rawIncludeFilter = newFilter;
        }
        catch (...)
        {
        }
    }
} // DisplayMainComponent::setIncludeFilter
#endif//0

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
