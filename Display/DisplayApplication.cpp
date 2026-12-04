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
#include <nImOstandardOptions.h>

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
} // DisplayApplication::DisplayApplication

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

void
DisplayApplication::anotherInstanceStarted
    (CRef(juce::String) commandLine)
{
    NIMO_UNUSED_VAR_(commandLine);
} // DisplayApplication::anotherInstanceStarted

const juce::String
DisplayApplication::getApplicationName
    (void)
{
    return ProjectInfo::projectName;
} // DisplayApplication::getApplicationName

const juce::String
DisplayApplication::getApplicationVersion
    (void)
{
    return ProjectInfo::versionString;
} // DisplayApplication::getApplicationVersion

void
DisplayApplication::initialise
    (CRef(juce::String) commandLine)
{
    NIMO_UNUSED_VAR_(commandLine);
    auto    appNameAsString{std::string{getApplicationName().toRawUTF8()}};
    auto    appNameLength{appNameAsString.size()};

    _mainWindow.reset(new DisplayMainWindow{appNameAsString.c_str()});
#if 0
    const auto      params{JUCEApplication::getCommandLineParameterArray()};
    int             argc{params.size() + 1};
    Handle(char)    argv;

    argv = new Ptr(char)[argc];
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
    nImO::StandardOptions   optionValues;
    int                     exitCode{0};

    ODL_INIT(progName.c_str(), kODLoggingOptionIncludeProcessID | //####
             kODLoggingOptionIncludeThreadID | kODLoggingOptionEnableThreadSupport | //####
             kODLoggingOptionWriteToStderr); //####
    ODL_ENTER(); //####
    nImO::Initialize();
    nImO::ReportVersions();
    // WRONG WRONG WRONG This is a service!!!
    if (nImO::ProcessStandardOptions(argc, argv, argumentList, "Watch nImO"s, "Display"s, 2026, nImO::kCopyrightName, optionValues, nullptr,
                                     nImO::kSkipExpandedOption | nImO::kSkipFlavoursOption | nImO::kSkipLoggingOption | nImO::kSkipMachineOption))
    {
        nImO::LoadConfiguration(optionValues._configFilePath);
        try
        {
            nImO::SetSignalHandlers(nImO::CatchSignal);
            nImO::SetBreakHandler([]
                                  (void)
                                    {
                                        gReceiveQueue.stop();
                                        gDisplayThreadStop = true;
                                        ODL_B1(gDisplayThreadStop); //####
                                    });
            _sinkContext.reset(new nImO::SinkContext{"Display"s, optionValues._logging});
            ODL_P1(_searchContext.get()); //####
            auto    loggingConnection{_sinkContext->getLoggingInfo()};
            auto    registrySearchConnection{_sinkContext->getRegistrySearchInfo()};
            auto    statusConnection{_sinkContext->getStatusInfo()};

            _logReceiver.reset(new nImO::ReceiveFromMulticast{_searchContext->getService(), loggingConnection, gReceiveQueue, nImO::kMessageFromLog});
            _registrySearchReceiver.reset(new nImO::ReceiveFromMulticast{_searchContext->getService(), registrySearchConnection, gReceiveQueue, nImO::kMessageFromRegistrySearch});
            _statusReceiver.reset(new nImO::ReceiveFromMulticast{_searchContext->getService(), statusConnection, gReceiveQueue, nImO::kMessageFromStatus});
            ODL_P3(_logReceiver.get(), _registrySearchReceiver.get(), _statusReceiver.get()); //####
            _displayThread.reset(new DisplayThread{"Display", gReceiveQueue, _mainWindow.get()});
            _displayThread->startThread();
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
    else
    {
        exitCode = -1;
    }
    if (0 != exitCode)
    {
        shutdown();
    }
#endif//0
} // DisplayApplication::initialise

bool
DisplayApplication::moreThanOneInstanceAllowed
    (void)
{
    return true;
} // DisplayApplication::moreThanOneInstanceAllowed

void
DisplayApplication::shutdown
    (void)
{
    stopActivity();
//!!    _mainWindow = nullptr;
} // DisplayApplication::shutdown

void
DisplayApplication::stopActivity
    (void)
{
    nImO::gKeepRunning = false;
    gReceiveQueue.stop();
//!!    _logReceiver->stop();
//!!    _registrySearchReceiver->stop();
//!!    _statusReceiver->stop();
} // DisplayApplication::stopActivity

void
DisplayApplication::systemRequestedQuit
    (void)
{
    stopActivity();
    quit();
} // DisplayApplication::systemRequestedQuit

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
