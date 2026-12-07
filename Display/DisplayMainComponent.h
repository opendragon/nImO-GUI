//--------------------------------------------------------------------------------------------------
//
//  File:       DisplayMainComponent.h
//
//  Project:    nImO
//
//  Contains:   The class declaration for a GUI component that displays data from a channel.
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

#if (! defined(DisplayMainComponent_H_))
# define DisplayMainComponent_H_   /* Header guard */

# include <JuceHeader.h>
# include <Contexts/nImOserviceContext.h>
# include <regex>
# include "DisplayMenuBar.h"

# if defined(__APPLE__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wunknown-pragmas"
#  pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
# endif // defined(__APPLE__)
/*! @file
 @brief The class declaration for a GUI component that displays data from a channel. */
# if defined(__APPLE__)
#  pragma clang diagnostic pop
# endif // defined(__APPLE__)

// Forward declarations.
namespace nImO
{
    class SearchContext;
}; // nImO

class DisplayApplication;

/*! @brief A class to provide a GUI component that displays data from a channel. */
class DisplayMainComponent final : public juce::Component
{
    public :
        // Public type definitions.

    protected :
        // Protected type definitions.

    private :
        // Private type definitions.

        /*! @brief The class that this class is derived from. */
        using inherited = juce::Component;

    public:
        // Public methods.

        /*! @brief The constructor.
         @param[in] theApp The owning application.
         @param[in] theContext The active context.
         @param[in] cleanUpFunctor A lambda function to handle cleaup after an error.
         @param[in] launchFunctor A lambda function to handle launching the Registry. */
        DisplayMainComponent
            (Ptr(DisplayApplication)    theApp,
             nImO::SpServiceContext     theContext,
             CRef(nImO::SimpleLambda)   cleanUpFunctor = [](void){},
             CRef(nImO::BoolLambda)     launchFunctor = [](const bool){});

        /*! @brief The destructor. */
        ~DisplayMainComponent
            (void)
            override;

        /*! @brief Add a line of text to the text area.
         @param[in] aLine The text to add. */
        void
        addLine
            (CPtr(char) aLine);

        void
        checkForRegistry
            (void);

        /*! @brief Clear the text area. */
        void
        clearTextArea
            (void);

        /*! @brief Display an 'about' description. */
        void
        doAbout
            (void);

        /*! @brief Called when the component has been resized. */
        void
        resized
            (void)
            override;

    protected :
        // Protected methods.

    private :
        // Private methods.

    public :
        // Public fields.

    protected :
        // Protected fields.

    private :
        // Private fields.

        /*! @brief If @c false, the Registry has not yet been searched for. */
        bool    _askedAboutRegistry{false};

        /*! @brief The menu bar for the component. */
        std::unique_ptr<DisplayMenuBar> _menuBar;

        /*! @brief A message box that is used for alerts. */
        juce::ScopedMessageBox  _messageBox;

        /*! @brief The collected messages. */
        Ptr(juce::TextEditor)   _textArea;

        /*! @brief The owning application. */
        Ptr(DisplayApplication) _theApp;

        /*! @brief A lambda function to handle cleaup after an error. */
        nImO::SimpleLambda  _theCleaner;

        /*! @brief The active context. */
        nImO::SpServiceContext     _theContext;

        /*! @brief A lambda function to handle launching the Registry. */
        nImO::BoolLambda    _theLauncher;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DisplayMainComponent)

}; // DisplayMainComponent

#endif // not defined(DisplayMainComponent_H_)
