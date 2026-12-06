//--------------------------------------------------------------------------------------------------
//
//  File:       CheckRegistryComponent.h
//
//  Project:    nImO
//
//  Contains:   The class declaration for a GUI component to manage launching the Registry.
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

#if (! defined(CheckRegistryComponent_H_))
# define CheckRegistryComponent_H_   /* Header guard */

# include <JuceHeader.h>
# include "MeasurableLabel.h"
# include <Contexts/nImOsearchContext.h>

# if defined(__APPLE__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wunknown-pragmas"
#  pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
# endif // defined(__APPLE__)
/*! @file
 @brief The class declaration for a GUI component to manage launching the Registry. */
# if defined(__APPLE__)
#  pragma clang diagnostic pop
# endif // defined(__APPLE__)

// Forward declarations.
//class WatcherMainComponent;

/*! @brief A class to provide a GUI component to manage launching the Registry. */
class CheckRegistryComponent final : public juce::Component,
                                    public juce::TextButton::Listener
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
         @param[in] launchFunction The function to invoke when 'launch' has been selected. */
        CheckRegistryComponent
            (nImO::BoolLambda   launchFunction = [](const bool){});

        /*! @brief The destructor. */
        ~CheckRegistryComponent
            (void)
            override;

        /*! @brief Called when a button in the component has been clicked.
         @param[in] button The button that was clicked. */
        void
        buttonClicked
            (Ptr(juce::Button)  button)
            override;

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

        /*! @brief The preferred height for the component. */
        static constexpr int    kPreferredHeight{100};

        /*! @brief The preferred width for the component. */
        static constexpr int    kPreferredWidth{300};

    protected :
        // Protected fields.

    private :
        // Private fields.

        /*! @brief If @c true, launch the Registry when exiting. */
        bool    _doLaunch{false};

        /*! @brief The explaining label. */
        MeasurableLabel _explainLabel;

        /*! @brief The 'Launch' button. */
        juce::TextButton    _launchButton;

        /*! @brief The function to execute when 'launch' is requested. */
        nImO::BoolLambda    _launchFunction;

        /*! @brief The 'Quit' button. */
        juce::TextButton    _quitButton;

        /*! @brief The active context of the application. */
        Ptr(nImO::SearchContext)    _theContext;

        /*! @brief The tooltip window for the component. */
        juce::TooltipWindow _tipWindow;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CheckRegistryComponent)

}; // CheckRegistryComponent

#endif // not defined(CheckRegistryComponent_H_)
