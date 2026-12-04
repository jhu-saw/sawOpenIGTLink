// SPDX-License-Identifier: MIT OR LicenseRef-CISST
// Copyright (c) 2020 Johns Hopkins University

// Authors: Anton Deguet
// Created on: 2020-03-24

#ifndef _mtsIGTLCRTKBridge_h
#define _mtsIGTLCRTKBridge_h

#include <set>

// cisst include
#include <sawOpenIGTLink/mtsIGTLBridge.h>
#include <cisstMultiTask/mtsDelayedConnections.h>

// Always include last!
#include <sawOpenIGTLink/sawOpenIGTLinkExport.h>

class CISST_EXPORT mtsIGTLCRTKBridge: public mtsIGTLBridge
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION_ONEARG, CMN_LOG_ALLOW_DEFAULT);

public:
    inline mtsIGTLCRTKBridge(const std::string & componentName, const double & period):
        mtsIGTLBridge(componentName, period) {}

    inline mtsIGTLCRTKBridge(const mtsTaskPeriodicConstructorArg & arg):
        mtsIGTLBridge(arg) {}

    void ConfigureJSON(const Json::Value & jsonConfig) override;

    void BridgeInterfaceProvided(const std::string & componentName,
                                 const std::string & interfaceName,
                                 const std::string & nameSpace);

    /*! Connect all components created and used so far. */
    inline virtual void Connect(void) {
        mConnections.Connect();
    }

protected:
    //! ros node
    std::string mNamespace;
    mtsDelayedConnections mConnections;

    void GetCRTKCommand(const std::string & fullCommand,
                        std::string & crtkCommand);

    //! Explict list of CRTK commands to bridge
    std::set<std::string> mBridgeOnly;
    bool ShouldBeBridged(const std::string & command);
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsIGTLCRTKBridge);

#endif // _mtsIGTLCRTKBridge_h
