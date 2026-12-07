//--------------------------------------------------------------------------------------------------
//
//  File:       DisplayApplication.cpp
//
//  Project:    nImO
//
//  Contains:   The class definition for a JUCE application to display data from a channel.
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

#include "DisplayApplication.h"

#include "DisplayThread.h"
#include "DisplayMainWindow.h"

#include <nImOmainSupport.h>
#include <nImOserviceOptions.h>

//#include <odlEnable.h>
#include <odlInclude.h>

#if defined(__APPLE__)
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wunknown-pragmas"
# pragma clang diagnostic ignored "-Wdocumentation-unknown-command"
#endif // defined(__APPLE__)
/*! @file
 @brief The class definition for a JUCE application to display data from a channel. */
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

nImO::ReceiveQueue  gReceiveQueue;

#if defined(__APPLE__)
# pragma mark Local functions
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Class methods
#endif // defined(__APPLE__)

#if defined(__APPLE__)
# pragma mark Constructors and Destructors
#endif // defined(__APPLE__)

DisplayApplication::DisplayApplication
    (void) :
        inherited{}
{
    ODL_ENTER(); //####
    ODL_EXIT_P(this); //####
} // DisplayApplication::DisplayApplication

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

void
DisplayApplication::anotherInstanceStarted
    (CRef(juce::String) commandLine)
{
    ODL_OBJENTER(); //####
    NIMO_UNUSED_VAR_(commandLine);
    ODL_OBJEXIT(); //####
} // DisplayApplication::anotherInstanceStarted

const juce::String
DisplayApplication::getApplicationName
    (void)
{
    ODL_OBJENTER(); //####
    ODL_OBJEXIT_S(ProjectInfo::projectName); //####
    return ProjectInfo::projectName;
} // DisplayApplication::getApplicationName

const juce::String
DisplayApplication::getApplicationVersion
    (void)
{
    ODL_OBJENTER(); //####
    ODL_OBJEXIT_S(ProjectInfo::versionString); //####
    return ProjectInfo::versionString;
} // DisplayApplication::getApplicationVersion

void
DisplayApplication::initialise
    (CRef(juce::String) commandLine)
{
    NIMO_UNUSED_VAR_(commandLine);
    ODL_OBJENTER(); //####
    auto            appNameAsString{std::string{getApplicationName().toRawUTF8()}};
    auto            appNameLength{appNameAsString.size()};
    const auto      params{JUCEApplication::getCommandLineParameterArray()};
    int             argc{params.size() + 1};
    Handle(char)    argv{new Ptr(char)[argc]};

    *argv = new char[appNameLength + 1];
    strcpy(*argv, appNameAsString.c_str());
    for (int ii{0}; ii < (argc - 1); ++ii)
    {
        auto    aParam{params[ii]};
        auto    aParamLength{aParam.length()};

        if (0 < aParamLength)
        {
            auto        aParamAsString{std::string{aParam.toRawUTF8()}};
            auto        workingLength{aParamAsString.size()};
            Ptr(char)   newArg{new char[workingLength + 1]};

            strcpy(newArg, aParamAsString.c_str());
            argv[ii + 1] = newArg;
        }
        else
        {
            argv[ii + 1] = nullptr;
        }
    }
    std::string             progName{*argv};
    nImO::DescriptorVector  argumentList;
    nImO::ServiceOptions    optionValues;
    int                     exitCode{0};

    ODL_INIT(progName.c_str(), kODLoggingOptionIncludeProcessID | //####
             kODLoggingOptionIncludeThreadID | kODLoggingOptionEnableThreadSupport | //####
             kODLoggingOptionWriteToStderr); //####
    ODL_ENTER(); //####
    nImO::Initialize();
    nImO::ReportVersions();
    if (nImO::ProcessServiceOptions(argc, argv, argumentList, "Display messages"s, "nImOdisplay", 2026, nImO::kCopyrightName, optionValues,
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
            _nodeName = nImO::ConstructNodeName(optionValues._node, optionValues._randomNodeName, _serviceName, optionValues._tag,
                                                ! optionValues._suppressStandardSuffix);
optionValues._logging = true;
            _ourContext = std::make_shared<nImO::SinkContext>(argc, argv, _serviceName, optionValues._logging, _nodeName);
            auto    cleanup{[this]
                            (void)
                              {
                                  if (_ourContext)
                                  {
                                      _ourContext->stopInputQueue();
                                  }
                              }};

            nImO::SetBreakHandler(cleanup);
            _ourContext->setChannelLimits(1, 0);
            _mainWindow.reset(new DisplayMainWindow{appNameAsString.c_str(), this, _ourContext, cleanup,
                                                    [this]
                                                    (const bool doLaunch)
                                                    {
                                                        if (doLaunch)
                                                        {
                                                            setUpContextAndRegistry();
                                                        }
                                                        else
                                                        {
                                                            systemRequestedQuit();
                                                        }
                                                    }});
            // Create the thread and pass it the window??
//            _displayThread.reset(new DisplayThread{"Display", gReceiveQueue, _mainWindow.get()});
//            _displayThread->startThread();
        }
        catch (CRef(std::string) fault)
        {
            std::cerr << "Exception: " << fault << "\n";
            exitCode = -1;
        }
        catch (...)
        {
            ODL_LOG("Exception caught"); //####
            exitCode = -1;
        }
    }
#if 0
    if (ourContext->findTheRegistry(registryConnection))
    {
        auto    proxy{nImO::RegistryProxy::create(ourContext, registryConnection)};
        auto    statusWithBool{proxy->isNodePresent(nodeName)};

        if (statusWithBool.first.first)
        {
            if (statusWithBool.second)
            {
                ourContext->report(nodeName + " already running."s);
                std::cerr << nodeName << " already running.\n";
                exitCode = 1;
            }
            else
            {
                statusWithBool = proxy->addNode(nodeName, argc, argv, nImO::ServiceType::OutputService,
                                                ourContext->getCommandConnection());
                if (statusWithBool.first.first)
                {
                    if (statusWithBool.second)
                    {
                        bool        inValid{false};
                        std::string inChannelPath;
                        auto        basePath{optionValues._base};

                        if (! basePath.empty())
                        {
                            if ('/' != basePath[0])
                            {
                                basePath = "/"s + basePath;
                            }
                        }
                        if (nImO::ChannelName::generatePath(basePath, nImO::ChannelName::ChannelType::Input, 1, 1, inChannelPath))
                        {
                            statusWithBool = proxy->addChannel(nodeName, inChannelPath, false, optionValues._inType,
                                                               nImO::TransportType::kAny);
                            if (statusWithBool.first.first)
                            {
                                if (statusWithBool.second)
                                {
                                    ourContext->addInputChannel(inChannelPath);
                                    inValid = true;
                                }
                                else
                                {
                                    ourContext->report(inChannelPath + " already registered."s);
                                    std::cerr << inChannelPath << " already registered.\n";
                                    exitCode = 1;
                                }
                            }
                            else
                            {
                                std::cerr << "Problem with 'addChannel': " << statusWithBool.first.second << ".\n";
                                exitCode = 1;
                            }
                        }
                        else
                        {
                            std::cerr << "Invalid channel path '" << basePath << "'.\n";
                            exitCode = 1;
                        }
                        if (0 == exitCode)
                        {
                            bool    isInSignal{nImO::kSignalType == optionValues._inType};

                            if (optionValues._waitForConnections)
                            {
                                auto    inChannel{ourContext->getInputChannel(inChannelPath)};

                                std::cout << "Waiting for connection.\n";
                                ourContext->report("Waiting for connection."s);
                                for ( ; nImO::gKeepRunning; )
                                {
                                    boost::this_thread::yield();
                                    if (inChannel->isConnected())
                                    {
                                        break;

                                    }
                                }
                            }




                            if (nImO::gKeepRunning)
                            {
                                ourContext->report("Waiting for messages."s);
//                                std::cout << longName << " ready.\n";
//                                std::cout.flush();
                            }
                            for ( ; nImO::gKeepRunning; )
                            {
                                boost::this_thread::yield();
                                auto    nextData{ourContext->getNextMessage()};

                                if (nImO::gKeepRunning)
                                {
                                    if (nextData)
                                    {
                                        auto                contents{nextData->_receivedMessage};
                                        bool                okSoFar;
                                        nImO::StringBuffer  buff;

                                        contents->printToStringBuffer(buff);
                                        auto    valString{buff.getString()};

                                        if (isInSignal)
                                        {
                                            okSoFar = ((nullptr != contents->asNumber()) || (nullptr != contents->asLogical()));
                                        }
                                        else
                                        {
                                            okSoFar = true;
                                        }
                                        if (okSoFar)
                                        {
                                            std::cout << valString << "\n";
                                        }
                                        else
                                        {
                                            std::cout << "Non-numeric or non-logical seen '" << valString << "'.\n";
                                        }
                                    }
                                }
                            }
                            if (! nImO::gPendingStop)
                            {
                                bool    alreadyReported{false};

                                nImO::gKeepRunning = true; // So that the call to 'removeConnection' won't fail...
                                nImO::CloseConnection(ourContext, nodeName, proxy, inChannelPath, false, alreadyReported);
                            }
//                            std::cout << longName << " done.\n";
//                            std::cout.flush();
                        }
                        if (inValid)
                        {
                            nImO::gKeepRunning = true; // So that the call to 'removeChannel' won't fail...
                            statusWithBool = proxy->removeChannel(nodeName, inChannelPath);
                            if (statusWithBool.first.first)
                            {
                                if (! statusWithBool.second)
                                {
                                    ourContext->report(inChannelPath + " already unregistered."s);
                                    std::cerr << inChannelPath << " already unregistered.\n";
                                    exitCode = 1;
                                }
                            }
                            else
                            {
                                std::cerr << "Problem with 'removeChannel': " << statusWithBool.first.second << ".\n";
                                exitCode = 1;
                            }
                        }
                        if (! nImO::gPendingStop)
                        {
                            nImO::gKeepRunning = true; // So that the call to 'removeNode' won't fail...
                            statusWithBool = proxy->removeNode(nodeName);
                            if (statusWithBool.first.first)
                            {
                                if (! statusWithBool.second)
                                {
                                    ourContext->report(nodeName + " already unregistered."s);
                                    std::cerr << nodeName << " already unregistered.\n";
                                    exitCode = 1;
                                }
                            }
                            else
                            {
                                std::cerr << "Problem with 'removeNode': " << statusWithBool.first.second << ".\n";
                                exitCode = 1;
                            }
                        }
                    }
                    else
                    {
                        ourContext->report(nodeName + " already registered."s);
                        std::cerr << nodeName << " already registered.\n";
                        exitCode = 1;
                    }
                }
                else
                {
                    std::cerr << "Problem with 'addNode': " << statusWithBool.first.second << ".\n";
                    exitCode = 1;
                }
            }
        }
        else
        {
            std::cerr << "Problem with 'isNodePresent': " << statusWithBool.first.second << ".\n";
            exitCode = 1;
        }
    }
    else
    {
        ourContext->report("Registry not found."s);
        exitCode = 2;
    }
#endif//0
    if (0 != exitCode)
    {
        if (_ourContext)
        {
            _ourContext->report("Exiting."s);
        }
        shutdown();
    }
    ODL_OBJEXIT(); //####
} // DisplayApplication::initialise

bool
DisplayApplication::moreThanOneInstanceAllowed
    (void)
{
    ODL_OBJENTER(); //####
    ODL_OBJEXIT_B(true); //####
    return true;
} // DisplayApplication::moreThanOneInstanceAllowed

void
DisplayApplication::setUpContextAndRegistry
    (void)
{
    ODL_OBJENTER(); //####
    _ourContext->report("setUpContextAndRegistry");
    ODL_OBJEXIT(); //####
}

void
DisplayApplication::shutdown
    (void)
{
    ODL_OBJENTER(); //####
    stopActivity();
    _mainWindow = nullptr;
    ODL_OBJEXIT(); //####
} // DisplayApplication::shutdown

void
DisplayApplication::stopActivity
    (void)
{
    ODL_OBJENTER(); //####
    nImO::gKeepRunning = false;
    gReceiveQueue.stop();
//!!    _logReceiver->stop();
//!!    _registrySearchReceiver->stop();
//!!    _statusReceiver->stop();
    ODL_OBJEXIT(); //####
} // DisplayApplication::stopActivity

void
DisplayApplication::systemRequestedQuit
    (void)
{
    ODL_OBJENTER(); //####
    stopActivity();
    quit();
    ODL_OBJEXIT(); //####
} // DisplayApplication::systemRequestedQuit

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
