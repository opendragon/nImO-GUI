//--------------------------------------------------------------------------------------------------
//
//  File:       ManagerApplication.cpp
//
//  Project:    nImO
//
//  Contains:   The class definition for a JUCE application to control a nImO installation.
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

#include "ManagerApplication.h"
#include "ManagerThread.h"
#include "ManagerMainWindow.h"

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
 @brief The class definition for a JUCE application to control a #nImO installation. */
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

ManagerApplication::ManagerApplication
    (void) :
        inherited{}
{
} // ManagerApplication::ManagerApplication

#if defined(__APPLE__)
# pragma mark Actions and Accessors
#endif // defined(__APPLE__)

void
ManagerApplication::anotherInstanceStarted
    (CRef(juce::String) commandLine)
{
    NIMO_UNUSED_VAR_(commandLine);
} // ManagerApplication::anotherInstanceStarted

const juce::String
ManagerApplication::getApplicationName
    (void)
{
    return ProjectInfo::projectName;
} // ManagerApplication::getApplicationName

const juce::String
ManagerApplication::getApplicationVersion
    (void)
{
    return ProjectInfo::versionString;
} // ManagerApplication::getApplicationVersion

void
ManagerApplication::initialise
    (CRef(juce::String) commandLine)
{
    NIMO_UNUSED_VAR_(commandLine);
#if 0
    auto    appNameAsString{std::string{getApplicationName().toRawUTF8()}};
    auto    appNameLength{appNameAsString.size()};

    _mainWindow.reset(new ManagerMainWindow{appNameAsString.c_str()});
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
            auto    aParamAsString{std::string{aParam.toRawUTF8()}};
            auto    workingLength{aParamAsString.size()};
            auto    newArg{new char[workingLength + 1]};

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
    if (nImO::ProcessStandardOptions(argc, argv, argumentList, "Watch nImO"s, "Manager"s, 2026, nImO::kCopyrightName, optionValues, nullptr,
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
                                        gManagerThreadStop = true;
                                        ODL_B1(gManagerThreadStop); //####
                                    });
            if (nImO::ForceLogging())
            {
                optionValues._logging = true;
            }
            _searchContext.reset(new nImO::SearchContext{"Manager"s, optionValues._logging});
            ODL_P1(_searchContext.get()); //####
            auto    loggingConnection{_searchContext->getLoggingInfo()};
            auto    registrySearchConnection{_searchContext->getRegistrySearchInfo()};
            auto    statusConnection{_searchContext->getStatusInfo()};

            _logReceiver.reset(new nImO::ReceiveFromMulticast{_searchContext->getService(), loggingConnection, gReceiveQueue, nImO::kMessageFromLog});
            _registrySearchReceiver.reset(new nImO::ReceiveFromMulticast{_searchContext->getService(), registrySearchConnection, gReceiveQueue, nImO::kMessageFromRegistrySearch});
            _statusReceiver.reset(new nImO::ReceiveFromMulticast{_searchContext->getService(), statusConnection, gReceiveQueue, nImO::kMessageFromStatus});
            ODL_P3(_logReceiver.get(), _registrySearchReceiver.get(), _statusReceiver.get()); //####
            _manageThread.reset(new ManagerThread{"Manager", gReceiveQueue, _mainWindow.get()});
            _manageThread->startThread();
        }
        catch (CRef(std::string) fault)
        {
            ODL_S1s(fault); //####
            std::cerr << "Exception: " << fault << "\n";
            exitCode = -1;
        }
        catch (CRef(std::exception) except)
        {
            ODL_S1(except.what()); //####
            std::cerr << "Exception: " << except.what() << '\n';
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
} // ManagerApplication::initialise

bool
ManagerApplication::moreThanOneInstanceAllowed
    (void)
{
    return true;
} // ManagerApplication::moreThanOneInstanceAllowed

void
ManagerApplication::shutdown
    (void)
{
    stopActivity();
//!!    _mainWindow = nullptr;
} // ManagerApplication::shutdown

void
ManagerApplication::stopActivity
    (void)
{
    nImO::gKeepRunning = false;
    gReceiveQueue.stop();
//!!    _logReceiver->stop();
//!!    _registrySearchReceiver->stop();
//!!    _statusReceiver->stop();
} // ManagerApplication::stopActivity

void
ManagerApplication::systemRequestedQuit
    (void)
{
    stopActivity();
    quit();
} // ManagerApplication::systemRequestedQuit

#if defined(__APPLE__)
# pragma mark Global functions
#endif // defined(__APPLE__)
