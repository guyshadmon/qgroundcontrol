/****************************************************************************
*
* (c) 2009-2024 QGROUNDCONTROL PROJECT <http://www.qgroundcontrol.org>
*
* QGroundControl is licensed according to the terms in the file
* COPYING.md in the root of the source code directory.
*
****************************************************************************/

#pragma once

#include "APMFirmwarePlugin.h"

class AutoPilotPlugin;
class CustomCameraManager;
class Vehicle;

class CustomFirmwarePlugin : public APMFirmwarePlugin
{
    Q_OBJECT

public:
    CustomFirmwarePlugin();

    // FirmwarePlugin overrides
    AutoPilotPlugin *autopilotPlugin(Vehicle *vehicle) const final;
    const QVariantList &toolIndicators(const Vehicle *vehicle) final;

private:
    QVariantList _toolIndicatorList;
};
