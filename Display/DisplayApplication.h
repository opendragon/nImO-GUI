//--------------------------------------------------------------------------------------------------
//
//  File:       DisplayApplication.h
//
//  Project:    nImO
//
//  Contains:   The class declaration for a JUCE application to display data from a channel.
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

#if (! defined(DisplayApplication_H_))
# define DisplayApplication_H_   /* Header guard */

# include <Contexts/nImOsinkContext.h>
# include <JuceHeader.h>
# include <nImOreceiveFromMulticast.h>
# include <nImOserviceOptions.h>

# if defined(__APPLE__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wunknown-pragmas"
#  pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
# endif // defined(__APPLE__)
/*! @file
 @brief The class declaration for a JUCE application to display data from a channel. */
# if defined(__APPLE__)
#  pragma clang diagnostic pop
# endif // defined(__APPLE__)

// Forward declarations.
class DisplayMainWindow;
class DisplayThread;

/*! @brief A class for a JUCE application to display data from a channel. */
class DisplayApplication final : public juce::JUCEApplication
{
    public :
        // Public type definitions.

    protected :
        // Protected type definitions.

    private :
        // Private type definitions.

        /*! @brief The class that this class is derived from. */
        using inherited = juce::JUCEApplication;

        friend class DisplaySetUpCallback;

    public:
        // Public methods.

        /*! @brief The constructor. */
        DisplayApplication
            (void);

        /*! @brief Add a line of text to the window.
         @param[in] aLine The text to add. */
        void
        addLine
            (CPtr(char) aLine);

        /*! @brief Called when another copy of this application has been started.
         @param[in] commandLine The command line used to invoke the other copy of this application. */
        void
        anotherInstanceStarted
            (CRef(juce::String) commandLine)
            override;

        /*! @brief Return the application name.
         @return The application name. */
        const juce::String
        getApplicationName
            (void)
            override;

        /*! @brief Return the application version.
         @return The application version. */
        const juce::String
        getApplicationVersion
            (void)
            override;

        /*! @brief Return the application context.
         @return The application context. */
        inline Ptr(nImO::SinkContext)
        getContext
            (void)
        {
            return _ourContext.get();
        }

        /*! @brief Return the name of the associated node.
         @return The associated node name. */
        inline std::string
        getNodeName
            (void)
            const
        {
            return _nodeName;
        }

        /*! @brief Return the name of the embedded service.
         @return The embedded service name. */
        inline std::string
        getServiceName
            (void)
            const
        {
            return _serviceName;
        }

        /*! @brief Set up the internal state of this application.
         @param[in] commandLine The command line used to invoke this application. */
        void
        initialise
            (CRef(juce::String) commandLine)
            override;

        /*! @brief Return @c true if more than one copy of this application can run simultaneously.
         @return @c true if more than one copy of this application can be run. */
        bool
        moreThanOneInstanceAllowed
            (void)
            override;

        /*! @brief Perform any necessary cleanup operations when this application quits. */
        void
        shutdown
            (void)
            override;

        /*! @brief The system-standard request to quit this application has been received. */
        void
        systemRequestedQuit
            (void)
            override;

    private :
        // Private methods.

        /*! @brief Release channels and nodes for this application. */
        void
        cleanUp
            (void);

        /*! @brief Complete the set up of the operating conditions.
         @param[in] theBase The base name for the input channel.
         @param[in] theInType The type of values for the input channel.
         @return @c true if everything was set up. */
        bool
        finishSetUp
            (CRef(std::string)  theBase,
             CRef(std::string)  theInType);

        /*! @brief Set up the active context and connect to the Registry.
         @param[in] theOptions The options specified when launched.   */
        void
        setUpContextAndRegistry
            (/*!!const nImO::ServiceOptions theOptions*/);

        /*! @brief Clean up any asynchronous activities that is still active. */
        void
        stopActivity
            (void);

    public :
        // Public fields.

    protected :
        // Protected fields.

    private :
        // Private fields.

        /*! @brief The number of command-line arguments. */
        int _argc{0};

        /*! @brief An array of command-line arguments. */
        Handle(char)    _argv{nullptr};

        /*! @brief The thread that handles received messages. */
        std::unique_ptr<DisplayThread>  _displayThread;

        /*! @brief The name of the input channel. */
        std::string _inChannelPath;

        /*! @brief @c true if the input channel is valid. */
        bool    _inValid{false};

        /*! @brief The main window of this application. */
        std::unique_ptr<DisplayMainWindow> _mainWindow;

        /*! @brief The name of this service node. */
        std::string _nodeName;

        /*! @brief The context that manages asynchronous activities. */
        std::shared_ptr<nImO::SinkContext>  _ourContext;

        /*! @brief The name of the embedded service. */
        std::string _serviceName{"Display"s};

        /*! @brief The receiver for status messages. */
        std::shared_ptr<nImO::ReceiveFromMulticast> _statusReceiver;

        /*! @brief The connection to the Registry. */
        nImO::SpRegistryProxy   _theProxy;

}; // DisplayApplication

#endif // not defined(DisplayApplication_H_)
