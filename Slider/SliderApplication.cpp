//--------------------------------------------------------------------------------------------------
//
//  File:       SliderApplication.cpp
//
//  Project:    nImO
//
//  Contains:   The class definition for a JUCE GUI application to send SIGNAL data to a channel.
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

#include "SliderApplication.h"

#include "SliderThread.h"
#include "SliderMainWindow.h"

#include <Containers/nImOstringBuffer.h>
#include <JuceHeader.h>
#include <nImOchannelName.h>
#include <nImOmainSupport.h>
#include <nImOregistryCommands.h>
#include <nImOserviceOptions.h>
#include <nImOstopInputCallback.h>

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief The class definition for a JUCE GUI application to send SIGNAL data to a channel. */
#if defined(__APPLE__)
# pragma clang diagnostic pop
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Namespace references
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Private structures, constants and variables
#endif // defined(__APPLE__)

/*! @brief The shared queue for incoming messages. */
static nImO::ReceiveQueue   gReceiveQueue;

/*! @brief A class to provide values that are used to handling callbacks that perform a run loop. */
class SliderRunCallback final : public nImO::CallbackWithVoid
{

    public :
        // Public type definitions.

    protected :
        // Protected type definitions.

    private :
        // Private type definitions.

        /*! @brief The class that this class is derived from. */
        using inherited = CallbackWithVoid;

    public :
        // Public methods.

        /*! @brief The constructor.
         @param[in] context The active context.
         @param[in] mainWindow The main window of the application.
         @param[in] nodeName The name of the active node.
         @param[in] theProxy The connection to the Registry.
         @param[in] waitForConnections Delay the main loop until there is a connection if @c true.
         @param[in] inChannelPath The path for the input channel. */
        SliderRunCallback
            (std::shared_ptr<nImO::SourceContext>   context,
             Ptr(SliderMainWindow)                  mainWindow,
             CRef(std::string)                      nodeName,
             nImO::SpRegistryProxy                  theProxy,
             const bool                             waitForConnections,
             CRef(std::string)                      outChannelPath);

        /*! @brief The destructor. */
        ~SliderRunCallback
            (void)
            override;

    protected :
        // Protected methods.

    private :
        // Private methods.

        /*! @brief Process the callback.
         @return @c true on success. */
        bool
        operator()
            (void)
            override;

    public :
        // Public fields.

    protected :
        // Protected fields.

    private :
        // Private fields.

        /*! @brief The active context. */
        std::shared_ptr<nImO::SourceContext>    _context;

        /*! @brief The path for the output channerl. */
        std::string _outChannelPath;

        /*! @brief The main window of the application. */
        Ptr(SliderMainWindow)  _mainWindow;

        /*! @brief The name of the active node. */
        std::string _nodeName;

        /*! @brief The connection to the Registry. */
        nImO::SpRegistryProxy   _theProxy;

        /*! @brief If @c true then don't start the main loop until a connection has been made. */
        bool    _waitForConnections;

}; // SliderRunCallback

SliderRunCallback::SliderRunCallback
    (std::shared_ptr<nImO::SourceContext>   context,
     Ptr(SliderMainWindow)                  mainWindow,
     CRef(std::string)                      nodeName,
     nImO::SpRegistryProxy                  theProxy,
     const bool                             waitForConnections,
     CRef(std::string)                      outChannelPath) :
        inherited{}, _context{context}, _outChannelPath{outChannelPath},
        _mainWindow{mainWindow}, _nodeName{nodeName}, _theProxy{theProxy},
        _waitForConnections{waitForConnections}
{
    ODL_ENTER(); //####
    ODL_P2(context.get(), theProxy.get()); //####
    ODL_S2s(nodeName, outChannelPath); //####
    ODL_EXIT_P(this); //####
} // SliderRunCallback::SliderRunCallback

SliderRunCallback::~SliderRunCallback
    (void)
{
    ODL_OBJENTER(); //####
    ODL_OBJEXIT(); //####
} // SliderRunCallback::~SliderRunCallback

bool
SliderRunCallback::operator()
    (void)
{
    ODL_OBJENTER(); //####
    if (_waitForConnections)
    {
        auto    outChannel{_context->getOutputChannel(_outChannelPath)};

        _context->report("Waiting for connection."s);
        for ( ; nImO::gKeepRunning; )
        {
            boost::this_thread::yield();
            if (outChannel->isConnected())
            {
                break;

            }
        }
    }
    if (nImO::gKeepRunning)
    {
        _context->report("Waiting for messages."s);
    }
    for ( ; nImO::gKeepRunning; )
    {
        boost::this_thread::yield();
#if 0
        auto    nextData{_context->getNextMessage()};

        if (nImO::gKeepRunning)
        {
            if (nextData)
            {
                auto                contents{nextData->_receivedMessage};
                nImO::StringBuffer  buff;

                contents->printToStringBuffer(buff);
                auto    valString{buff.getString()};

                _mainWindow->addLine(valString);
            }
        }
#endif//0
    }
    ODL_OBJEXIT_B(true); //####
    return true;
} // SliderRunCallback::operator()

/*! @brief A class to provide values that are used to handling callbacks that completes the application set up. */
class SliderSetUpCallback final : public nImO::CallbackWithVoid
{

    public :
        // Public type definitions.

    protected :
        // Protected type definitions.

    private :
        // Private type definitions.

        /*! @brief The class that this class is derived from. */
        using inherited = CallbackWithVoid;

        friend class SliderLaunchCallback;

    public :
        // Public methods.

        /*! @brief The constructor.
         @param[in] theApp The owning application.
         @param[in] context The active context.
         @param[in] theBase The base name for the input channel.
         @param[in] theInType The type of values for the input channel. */
        SliderSetUpCallback
            (Ptr(SliderApplication)                 theApp,
             std::shared_ptr<nImO::SourceContext>   context,
             CRef(std::string)                      theBase);

        /*! @brief The destructor. */
        ~SliderSetUpCallback
            (void)
            override;

    protected :
        // Protected methods.

    private :
        // Private methods.

        /*! @brief Process the callback.
         @return @c true on success. */
        bool
        operator()
            (void)
            override;

    public :
        // Public fields.

    protected :
        // Protected fields.

    private :
        // Private fields.

        /*! @brief The active context. */
        std::shared_ptr<nImO::SourceContext>    _context;

        /*! @brief The owning application. */
        Ptr(SliderApplication) _theApp;

        /*! @brief The base name for the output channel. */
        std::string _theBase;

}; // SliderSetUpCallback

SliderSetUpCallback::SliderSetUpCallback
    (Ptr(SliderApplication)                 theApp,
     std::shared_ptr<nImO::SourceContext>   context,
     CRef(std::string)                      theBase) :
        inherited{}, _context{context}, _theApp{theApp}, _theBase{theBase}
{
    ODL_ENTER(); //####
    ODL_P2(theApp, context.get()); //####
    ODL_S1s(theBase); //####
    ODL_EXIT_P(this); //####
} // SliderSetUpCallback::SliderSetUpCallback

SliderSetUpCallback::~SliderSetUpCallback
    (void)
{
    ODL_OBJENTER(); //####
    ODL_OBJEXIT(); //####
} // SliderSetUpCallback::~SliderSetUpCallback

bool
SliderSetUpCallback::operator()
    (void)
{
    ODL_OBJENTER(); //####
    bool    okSoFar{false};

    try
    {
        if (_theApp->finishSetUp(_theBase))
        {
            okSoFar = true;
        }
    }
    catch (CRef(std::exception) except)
    {
        ODL_S1(except.what()); //####
        std::cerr << "Exception: " << except.what() << '\n';
    }
    catch (...)
    {
        _context->report("!!! Exception !!!"s);
    }
    ODL_OBJEXIT_B(okSoFar);
    return okSoFar;
} // SliderSetUpCallback::operator()

/*! @brief A class to provide values that are used to handling callbacks that launches the Registry. */
class SliderLaunchCallback final : public nImO::CallbackWithVoid
{

    public :
        // Public type definitions.

    protected :
        // Protected type definitions.

    private :
        // Private type definitions.

        /*! @brief The class that this class is derived from. */
        using inherited = CallbackWithVoid;

    public :
        // Public methods.

        /*! @brief The constructor.
         @param[in] theApp The owning application.
         @param[in] context The active context.
         @param[in] setter The function to complete the setup. */
        SliderLaunchCallback
            (Ptr(SliderApplication)                 theApp,
             std::shared_ptr<nImO::SourceContext>   context,
             Ptr(SliderSetUpCallback)               setter = nullptr);

        /*! @brief The destructor. */
        ~SliderLaunchCallback
            (void)
            override;

    protected :
        // Protected methods.

    private :
        // Private methods.

        /*! @brief Process the callback.
         @return @c true on success. */
        bool
        operator()
            (void)
            override;

    public :
        // Public fields.

    protected :
        // Protected fields.

    private :
        // Private fields.

        /*! @brief The active context. */
        std::shared_ptr<nImO::SourceContext>    _context;

        /*! @brief The function to complete the setup. */
        Ptr(SliderSetUpCallback)   _setter;

        /*! @brief The owning application. */
        Ptr(SliderApplication) _theApp;

}; // SliderLaunchCallback

SliderLaunchCallback::SliderLaunchCallback
    (Ptr(SliderApplication)                 theApp,
     std::shared_ptr<nImO::SourceContext>   context,
     Ptr(SliderSetUpCallback)               setter) :
        inherited{}, _context{context}, _setter{setter}, _theApp{theApp}
{
    ODL_ENTER(); //####
    ODL_P3(theApp, context.get(), setter); //####
    ODL_EXIT_P(this); //####
} // SliderLaunchCallback::SliderLaunchCallback

SliderLaunchCallback::~SliderLaunchCallback
    (void)
{
    ODL_OBJENTER(); //####
    ODL_OBJEXIT(); //####
} // SliderLaunchCallback::~SliderLaunchCallback

bool
SliderLaunchCallback::operator()
    (void)
{
    ODL_OBJENTER(); //####
    bool    okSoFar{false};

    try
    {
        if (_context->findAndLaunchTheRegistry())
        {
            _theApp->addLine("*** Registry launched ***"s);
            nImO::EnableWaitForRegistry();
            if (nullptr == _setter)
            {
                okSoFar = true;
            }
            else
            {
                // Watch for the signal from the Registry that it's active.
                for ( ; nImO::gKeepRunning; )
                {
                    boost::this_thread::yield();
                    if (gReceiveQueue.hasMessage())
                    {
                        auto    nextData{gReceiveQueue.getNextMessage()};

                        if (auto asMap{nextData->_receivedMessage->asMap()}; nullptr == asMap)
                        {
                            // 'old' style or a status message
                            if (auto asArray{nextData->_receivedMessage->asArray()}; nullptr == asArray)
                            {
                                if (auto asString{nextData->_receivedMessage->asString()}; nullptr != asString)
                                {
                                    auto    mess{asString->getValue()};

                                    if (nImO::kRegistryActiveStatus == mess)
                                    {
                                        break;

                                    }
                                }
                            }
                        }
                    }
                }
                if (nImO::gKeepRunning)
                {
                    if ((*_setter)())
                    {
                        _theApp->addLine("*** Registry found ***"s);
                        okSoFar = true;
                    }
                    else
                    {
                        _context->report("Problem during setup."s);
                    }
                }
            }
        }
        else
        {
            _context->report("Failure to launch the Registry."s);
        }
    }
    catch (CRef(std::exception) except)
    {
        ODL_S1(except.what()); //####
        std::cerr << "Exception: " << except.what() << '\n';
    }
    catch (...)
    {
        _context->report("!!! Exception !!!"s);
    }
    ODL_OBJEXIT_B(okSoFar);
    return okSoFar;
} // SliderLaunchCallback::operator()

/*! @brief A class to provide values that are used to handling callbacks that stop the input queue. */
class SliderStopInputCallback final : public nImO::StopInputCallback
{

    public :
        // Public type definitions.

    protected :
        // Protected type definitions.

    private :
        // Private type definitions.

        /*! @brief The class that this class is derived from. */
        using inherited = nImO::StopInputCallback;

    public :
        // Public methods.

        /*! @brief The constructor.
         @param[in] context The owning context. */
        inline SliderStopInputCallback
            (Ptr(nImO::InputOutputContext)  context) :
                inherited{context}
        {
        }

    protected :
        // Protected methods.

    private :
        // Private methods.

        /*! @brief Process the callback.
         @return @c true on success. */
        bool
        operator()
            (void)
            override;

    public :
        // Public fields.

    protected :
        // Protected fields.

    private :
        // Private fields.

}; // SliderStopInputCallback

bool
SliderStopInputCallback::operator()
    (void)
{
    ODL_OBJENTER(); //####
    bool    result{true};

    inherited::operator()();
    juce::JUCEApplication::getInstance()->systemRequestedQuit();
    ODL_OBJEXIT_B(result); //####
    return result;
} // SliderStopInputCallback::operator()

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

SliderApplication::SliderApplication
    (void) :
        inherited{}
{
    ODL_ENTER(); //####
    ODL_EXIT_P(this); //####
} // SliderApplication::SliderApplication

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

void
SliderApplication::addLine
    (CPtr(char) aLine)
{
    ODL_OBJENTER(); //####
    ODL_S1(aLine); //####
    if (nullptr != _mainWindow)
    {
        _mainWindow->addLine(aLine);
    }
    ODL_OBJEXIT(); //####
} // SliderApplication::addLine

void
SliderApplication::addLine
    (const std::string &    aLine)
{
    ODL_OBJENTER(); //####
    ODL_S1s(aLine); //####
    if (nullptr != _mainWindow)
    {
        _mainWindow->addLine(aLine);
    }
    ODL_OBJEXIT(); //####
} // SliderApplication::addLine

void
SliderApplication::anotherInstanceStarted
    (CRef(juce::String) commandLine)
{
    NIMO_UNUSED_VAR_(commandLine);
    ODL_OBJENTER(); //####
    ODL_S1s(commandLine.toStdString()); //####
    ODL_OBJEXIT(); //####
} // SliderApplication::anotherInstanceStarted

void
SliderApplication::cleanUp
    (void)
{
    ODL_OBJENTER(); //####
    if (_theProxy)
    {
        if (! nImO::gPendingStop)
        {
            bool    alreadyReported{false};

            nImO::gKeepRunning = true; // So that the call to 'removeConnection' won't fail...
            nImO::CloseConnection(_ourContext, _nodeName, _theProxy, _outChannelPath, false, alreadyReported);
        }
        nImO::BoolOrFailure localStatusWithBool;

        if (_outValid)
        {
            nImO::gKeepRunning = true; // So that the call to 'removeChannel' won't fail...
            localStatusWithBool = _theProxy->removeChannel(_nodeName, _outChannelPath);
            if (localStatusWithBool.first.first)
            {
                if (! localStatusWithBool.second)
                {
                    _ourContext->report(_outChannelPath + " already unregistered."s);
                }
            }
            else
            {
                _ourContext->report(_outChannelPath + " could not be removed: "s + localStatusWithBool.first.second);
            }
        }
        if (! nImO::gPendingStop)
        {
            nImO::gKeepRunning = true; // So that the call to 'removeNode' won't fail...
            localStatusWithBool = _theProxy->removeNode(_nodeName);
            if (localStatusWithBool.first.first)
            {
                if (! localStatusWithBool.second)
                {
                    _ourContext->report(_nodeName + " already unregistered."s);
                }
            }
            else
            {
                _ourContext->report(_nodeName + " could not be removed: "s + localStatusWithBool.first.second);
            }
        }
    }
    ODL_OBJEXIT(); //####
} // SliderApplication::cleanUp

bool
SliderApplication::finishSetUp
    (CRef(std::string)  theBase)
{
    ODL_OBJENTER(); //####
    ODL_S1s(theBase); //####
    int                 exitCode{0};
    nImO::Connection    registryConnection;

    try
    {
        if (_ourContext->findTheRegistry(registryConnection))
        {
            _theProxy = nImO::RegistryProxy::create(_ourContext, registryConnection);
            auto    statusWithBool{_theProxy->isNodePresent(_nodeName)};

            if (statusWithBool.first.first)
            {
                if (statusWithBool.second)
                {
                    _ourContext->report(_nodeName + " already running."s);
                    exitCode = 1;
                }
                else
                {
                    statusWithBool = _theProxy->addNode(_nodeName, _argc, _argv, nImO::ServiceType::OutputService,
                                                        _ourContext->getCommandConnection());
                    if (statusWithBool.first.first)
                    {
                        if (statusWithBool.second)
                        {
                            auto    basePath{theBase};

                            if (! basePath.empty())
                            {
                                if ('/' != basePath[0])
                                {
                                    basePath = "/"s + basePath;
                                }
                            }
                            if (nImO::ChannelName::generatePath(basePath, nImO::ChannelName::ChannelType::Output, 1, 1, _outChannelPath))
                            {
                                statusWithBool = _theProxy->addChannel(_nodeName, _outChannelPath, true, nImO::kSignalType,
                                                                       nImO::TransportType::kAny);
                                if (statusWithBool.first.first)
                                {
                                    if (statusWithBool.second)
                                    {
                                        _ourContext->addOutputChannel(_outChannelPath);
                                        _outValid = true;
                                        if (! _sliderThread->startThread())
                                        {
                                            _ourContext->report("Thread could not be started."s);
                                        }
                                    }
                                    else
                                    {
                                        _ourContext->report(_outChannelPath + " already registered."s);
                                        exitCode = 1;
                                    }
                                }
                                else
                                {
                                    _ourContext->report(_outChannelPath + " could not be added: "s + statusWithBool.first.second);
                                    exitCode = 1;
                                }
                            }
                            else
                            {
                                _ourContext->report(basePath + " invalid."s);
                                exitCode = 1;
                            }
                        }
                        else
                        {
                            _ourContext->report(_nodeName + " already registered."s);
                            exitCode = 1;
                        }
                    }
                    else
                    {
                        _ourContext->report(_nodeName + " could not be added: "s + statusWithBool.first.second);
                        exitCode = 1;
                    }
                }
            }
            else
            {
                _ourContext->report(_nodeName + ": "s + statusWithBool.first.second);
                exitCode = 1;
            }
        }
        else
        {
            _ourContext->report("Registry not found."s);
            exitCode = 2;
        }
    }
    catch (CRef(std::exception) except)
    {
        ODL_S1(except.what()); //####
        std::cerr << "Exception: " << except.what() << '\n';
        exitCode = -1;
    }
    catch (...)
    {
        _ourContext->report("!!! Exception !!!"s);
        exitCode = -1;
    }
    ODL_OBJEXIT_B(0 == exitCode); //####
    return (0 == exitCode);
} // SliderApplication::finishSetUp

const juce::String
SliderApplication::getApplicationName
    (void)
{
    ODL_OBJENTER(); //####
    ODL_OBJEXIT_S(ProjectInfo::projectName); //####
    return ProjectInfo::projectName;
} // SliderApplication::getApplicationName

const juce::String
SliderApplication::getApplicationVersion
    (void)
{
    ODL_OBJENTER(); //####
    ODL_OBJEXIT_S(ProjectInfo::versionString); //####
    return ProjectInfo::versionString;
} // SliderApplication::getApplicationVersion

void
SliderApplication::initialise
    (CRef(juce::String) commandLine)
{
    NIMO_UNUSED_VAR_(commandLine);
    auto        appNameAsString{std::string{getApplicationName().toRawUTF8()}};
    auto        appNameLength{appNameAsString.size()};
    const auto  params{JUCEApplication::getCommandLineParameterArray()};

    _argc = params.size() + 1;
    _argv = new Ptr(char)[_argc];
    *_argv = new char[appNameLength + 1];
    strcpy(*_argv, appNameAsString.c_str());
    for (int ii{0}; ii < (_argc - 1); ++ii)
    {
        auto    aParam{params[ii]};
        auto    aParamLength{aParam.length()};

        if (0 < aParamLength)
        {
            auto    aParamAsString{std::string{aParam.toRawUTF8()}};
            auto    workingLength{aParamAsString.size()};
            auto    newArg{new char[workingLength + 1]};

            strcpy(newArg, aParamAsString.c_str());
            _argv[ii + 1] = newArg;
        }
        else
        {
            _argv[ii + 1] = nullptr;
        }
    }
    std::string             progName{*_argv};
    nImO::DescriptorVector  argumentList;
    nImO::ServiceOptions    optionValues;

    ODL_INIT(progName.c_str(), kODLoggingOptionIncludeProcessID | //####
             kODLoggingOptionIncludeThreadID | kODLoggingOptionEnableThreadSupport | //####
             kODLoggingOptionWriteToStderr); //####
    ODL_OBJENTER(); //####
    ODL_P1(&commandLine); //####
    ODL_S1s(commandLine.toStdString()); //####
    nImO::Initialize();
    nImO::ReportVersions();
    if (nImO::ProcessServiceOptions(_argc, _argv, argumentList, "Slider messages"s, "nImOslider", 2026, nImO::kCopyrightName, optionValues,
                                    nImO::kSkipAutolaunchOption | nImO::kSkipBaseOption | nImO::kSkipDescribeOption | nImO::kSkipExpandedOption |
                                    nImO::kSkipInTypeOption | nImO::kSkipMissingOption | nImO::kSkipNodeOption | nImO::kSkipOutTypeOption |
                                    nImO::kSkipRandomNodeOption | nImO::kSkipSignalOption | nImO::kSkipTagOption | nImO::kSkipWaitOption))
    {
        try
        {
            nImO::CheckArgumentDescriptions(argumentList);
            nImO::LoadConfiguration(optionValues._configFilePath);
            if (optionValues._suppressTerminalKill)
            {
                nImO::SetSignalHandlers(nImO::IgnoreSignal);
            }
            else
            {
                nImO::SetSignalHandlers(nImO::CatchSignal);
            }
            if (nImO::ForceLogging())
            {
                optionValues._logging = true;
            }
            _nodeName = nImO::ConstructNodeName(optionValues._node, optionValues._randomNodeName, _serviceName, optionValues._tag,
                                                ! optionValues._suppressStandardSuffix);
            _ourContext = std::make_shared<nImO::SourceContext>(_argc, _argv, _serviceName, optionValues._logging, _nodeName);
            auto    cleanup{new SliderStopInputCallback{_ourContext.get()}};

            nImO::SetBreakHandler(cleanup);
            _ourContext->setChannelLimits(0, 1);
            nImO::AddInputOutputHandlers(_ourContext, argumentList, true, cleanup);
            auto    setUpCallback{new SliderSetUpCallback{this, _ourContext, optionValues._base}};
            auto    launchCallback{new SliderLaunchCallback{this, _ourContext, setUpCallback}};
            auto    statusConnection{_ourContext->getStatusInfo()};

            _statusReceiver.reset(new nImO::ReceiveFromMulticast{_ourContext->getService(), statusConnection, gReceiveQueue});
            _mainWindow.reset(new SliderMainWindow{appNameAsString.c_str(), _ourContext, setUpCallback, launchCallback});
            // create thread but don't start
            _sliderThread.reset(new SliderThread{"Slider", new SliderRunCallback{_ourContext, _mainWindow.get(), _nodeName, _theProxy,
                                                                                    optionValues._waitForConnections, _outChannelPath}});
        }
        catch (CRef(std::string) fault)
        {
            ODL_S1s(fault); //####
            std::cerr << "Exception: " << fault << "\n";
            throw;

        }
        catch (CRef(std::exception) except)
        {
            ODL_S1(except.what()); //####
            std::cerr << "Exception: " << except.what() << '\n';
            throw;

        }
        catch (...)
        {
            ODL_LOG("Exception caught"); //####
            throw;

        }
    }
    ODL_OBJEXIT(); //####
} // SliderApplication::initialise

bool
SliderApplication::moreThanOneInstanceAllowed
    (void)
{
    ODL_OBJENTER(); //####
    ODL_OBJEXIT_B(true); //####
    return true;
} // SliderApplication::moreThanOneInstanceAllowed

void
SliderApplication::shutdown
    (void)
{
    ODL_OBJENTER(); //####
    stopActivity();
    _mainWindow = nullptr;
    ODL_OBJEXIT(); //####
} // SliderApplication::shutdown

void
SliderApplication::stopActivity
    (void)
{
    ODL_OBJENTER(); //####
    nImO::gKeepRunning = false;
    _statusReceiver->stop();
    gReceiveQueue.stop();
    cleanUp();
    ODL_OBJEXIT(); //####
} // SliderApplication::stopActivity

void
SliderApplication::systemRequestedQuit
    (void)
{
    ODL_OBJENTER(); //####
    stopActivity();
    quit();
    ODL_OBJEXIT(); //####
} // SliderApplication::systemRequestedQuit

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
