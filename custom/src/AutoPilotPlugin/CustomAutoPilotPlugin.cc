/****************************************************************************
*
* (c) 2009-2024 QGROUNDCONTROL PROJECT <http://www.qgroundcontrol.org>
*
* QGroundControl is licensed according to the terms in the file
* COPYING.md in the root of the source code directory.
*
****************************************************************************/

#include "CustomAutoPilotPlugin.h"
#include "ParameterManager.h"
#include "QGCCorePlugin.h"
#include "Vehicle.h"

#include "APMAirframeComponent.h"
#include "APMFlightModesComponent.h"
#include "APMMotorComponent.h"
#include "APMPowerComponent.h"
#include "APMRadioComponent.h"
#include "APMSafetyComponent.h"
#include "APMSensorsComponent.h"
#include "APMTuningComponent.h"

CustomAutoPilotPlugin::CustomAutoPilotPlugin(Vehicle *vehicle, QObject *parent)
    : APMAutoPilotPlugin(vehicle, parent)
{
    // Whenever we go on/out of advanced mode the available list of settings pages will change
    (void) connect(QGCCorePlugin::instance(), &QGCCorePlugin::showAdvancedUIChanged, this, &CustomAutoPilotPlugin::_advancedChanged);
}

void CustomAutoPilotPlugin::_advancedChanged(bool)
{
    _components.clear();
    emit vehicleComponentsChanged();
}

const QVariantList &CustomAutoPilotPlugin::vehicleComponents()
{
    if (!_components.isEmpty() || _incorrectParameterVersion)
        return _components;

    if (!_vehicle)
    {
        qWarning() << "Internal error";
        return _components;
    }

    const bool showAdvanced = QGCCorePlugin::instance()->showAdvancedUI();
    if (!_vehicle->parameterManager()->parametersReady())
    {
        qWarning() << "Call to vehicleCompenents prior to parametersReady";
        return _components;
    }

    if (showAdvanced)
    {
        _airframeComponent = new APMAirframeComponent(_vehicle, this);
        _airframeComponent->setupTriggerSignals();
        _components.append(QVariant::fromValue(reinterpret_cast<VehicleComponent*>(_airframeComponent)));

        _sensorsComponent = new APMSensorsComponent(_vehicle, this);
        _sensorsComponent->setupTriggerSignals();
        _components.append(QVariant::fromValue(reinterpret_cast<VehicleComponent*>(_sensorsComponent)));

        _radioComponent = new APMRadioComponent(_vehicle, this);
        _radioComponent->setupTriggerSignals();
        _components.append(QVariant::fromValue(reinterpret_cast<VehicleComponent*>(_radioComponent)));

        _flightModesComponent = new APMFlightModesComponent(_vehicle, this);
        _flightModesComponent->setupTriggerSignals();
        _components.append(QVariant::fromValue(reinterpret_cast<VehicleComponent*>(_flightModesComponent)));

        _powerComponent = new APMPowerComponent(_vehicle, this);
        _powerComponent->setupTriggerSignals();
        _components.append(QVariant::fromValue(reinterpret_cast<VehicleComponent*>(_powerComponent)));

        _motorComponent = new APMMotorComponent(_vehicle, this);
        _motorComponent->setupTriggerSignals();
        _components.append(QVariant::fromValue(reinterpret_cast<VehicleComponent*>(_motorComponent)));

        _tuningComponent = new APMTuningComponent(_vehicle, this);
        _tuningComponent->setupTriggerSignals();
        _components.append(QVariant::fromValue(reinterpret_cast<VehicleComponent*>(_tuningComponent)));
    }

    _safetyComponent = new APMSafetyComponent(_vehicle, this);
    _safetyComponent->setupTriggerSignals();
    _components.append(QVariant::fromValue(reinterpret_cast<VehicleComponent*>(_safetyComponent)));

    return _components;
}
