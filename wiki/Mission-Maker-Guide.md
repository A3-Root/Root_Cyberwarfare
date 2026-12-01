# Mission Maker Guide

This guide covers programmatic device registration and advanced scripting for Root's Cyber Warfare, enabling mission makers to create dynamic cyber warfare scenarios with SQF code.

## Table of Contents

- [Introduction](#introduction)
- [Getting Started](#getting-started)
- [Device Registration Functions](#device-registration-functions)
  - [Add Hacking Tools](#add-hacking-tools)
  - [Register Hackable Laptop](#register-hackable-laptop)
  - [Register Buildings (Doors/Lights)](#register-buildings-doorslights)
  - [Register Vehicles](#register-vehicles)
  - [Register Custom Devices](#register-custom-devices)
  - [Register Databases/Files](#register-databasesfiles)
  - [Register GPS Trackers](#register-gps-trackers)
  - [Register Power Generators](#register-power-generators)
  - [Copy Device Links](#copy-device-links)
  - [Clear Broken Device Links](#clear-broken-device-links)
- [Cipher Functions](#cipher-functions)
- [Network Scanning](#network-scanning)
- [Rubberducky Credentials](#rubberducky-credentials)
- [Access Control Patterns](#access-control-patterns)
- [Practical Examples](#practical-examples)
- [initServer.sqf Template](#initserversqf-template)
- [Advanced Techniques](#advanced-techniques)

## Introduction

While Zeus and 3DEN modules provide visual configuration, **programmatic registration** offers:

- **Dynamic registration**: Create devices during gameplay based on events
- **Conditional logic**: Register devices based on mission conditions
- **Randomization**: Create unpredictable scenarios
- **Complex access control**: Fine-grained permissions
- **Integration**: Tie cyber warfare into existing mission systems

All registration functions should be called **on the server** (use `remoteExec` if calling from client).

---

## Getting Started

### Where to Put Code

**initServer.sqf** (Recommended for mission initialization)
```sqf
// This file runs only on the server when the mission starts
// Place initial device registration here

// Example:
[_laptop1, "/network/tools", 0, "HackingStation", ""] call Root_fnc_addHackingToolsZeusMain;
[_building1, 0, [], false, false] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
```

**Triggered Scripts** (For dynamic registration)
```sqf
// In a trigger or script:
if (someCondition) then {
    [_newVehicle, 0, [_laptop1], "NewTarget", true, false, false, true, true, false, false, 3]
        remoteExec ["Root_fnc_addVehicleZeusMain", 2];
};
```

**Functions** (For reusable code)
```sqf
// In functions\fn_setupCyberWarfare.sqf:
params ["_laptops", "_buildings"];

{
    [_x, "/tools", 0, "", ""] call Root_fnc_addHackingToolsZeusMain;
} forEach _laptops;

{
    [_x, 0, _laptops apply {netId _x}, false, false] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
} forEach _buildings;
```

### Important Notes

1. **Server execution**: All registration functions must run on the server
   - If calling from client or uncertain context: `remoteExec ["FunctionName", 2]`
   - If already on server: `call FunctionName`

2. **netId vs object**: Some parameters require `netId` (string), others require object reference
   - `linkedComputers` parameter: Array of `netId` strings
   - `_computer` parameter: Object reference

3. **Timing**: Registration can occur anytime, but typically:
   - Mission start: `initServer.sqf`
   - Player joins: `onPlayerConnected` handler
   - Mission events: Triggers, scripts

---

## Device Registration Functions

### Add Hacking Tools

**Function:** `Root_fnc_addHackingToolsZeusMain`

**Description:** Installs hacking tools on an AE3 laptop or USB stick. If the tools are on a USB drive, the laptop gains the desktop Hacking Tools menu and a `Hackerman.exe` launcher in each AE3 user's `Desktop` folder only while that drive is mounted.

**Syntax:**
```sqf
[_computer, _path, _execUserId, _laptopName, _backdoorPrefix] call Root_fnc_addHackingToolsZeusMain;
```

**Parameters:**

| Index | Name | Type | Default | Description |
|-------|------|------|---------|-------------|
| 0 | `_computer` | OBJECT | (required) | Laptop or USB object |
| 1 | `_path` | STRING | `"/rubberducky/tools"` | Tool installation path. No trailing `/`. |
| 2 | `_execUserId` | NUMBER | `0` | User ID for feedback messages |
| 3 | `_laptopName` | STRING | `""` | Custom display name for laptop |
| 4 | `_backdoorPrefix` | STRING | `""` | Backdoor function prefix (leave empty for normal use) |

**Examples:**
```sqf
// Basic installation
[_laptop1, "/network/tools", 0, "MainHackingStation", ""] call Root_fnc_addHackingToolsZeusMain;

// Multiple laptops with loop
{
    [_x, "/tools", 0, "", ""] call Root_fnc_addHackingToolsZeusMain;
} forEach [_laptop1, _laptop2, _laptop3];

// With backdoor access (testing/admin)
[_adminLaptop, "/admin/tools", 0, "AdminConsole", "backdoor_"] call Root_fnc_addHackingToolsZeusMain;
```

**Returns:** None (feedback message to Zeus and admins via `Root_fnc_notifyStaff`)

**Notes:**
- Must be called before registering devices
- Backdoor prefix enables admin access (bypasses all permissions)
- Can be called on the same laptop multiple times (overwrites previous installation)
- Only installs the toolset - does not by itself mark the laptop as a link target. Combine with `Root_fnc_registerHackableLaptopZeusMain` for laptops that must both work and receive device links.
- Accepts an optional 6th `_silent <BOOLEAN>` parameter (default `false`) to suppress the "tools installed" systemChat feedback - used internally when seeding a Rubberducky.

---

### Register Hackable Laptop

**Function:** `Root_fnc_registerHackableLaptopZeusMain`

**Description:** Marks a laptop as a hackable station (a valid link target and access holder) without installing the hacking toolset. Combine with `Root_fnc_addHackingToolsZeusMain` for laptops that need to both hold links and run commands. A laptop registered this way stays inert until tools are present (installed directly, or via a mounted hacking-tools/Rubberducky USB).

**Syntax:**
```sqf
[_entity, _execUserId, _customLaptopName] remoteExec ["Root_fnc_registerHackableLaptopZeusMain", 2];
```

**Parameters:**

| Index | Name | Type | Default | Description |
|-------|------|------|---------|-------------|
| 0 | `_entity` | OBJECT | (required) | Laptop object to register |
| 1 | `_execUserId` | NUMBER | `0` | User ID for feedback (resolves to owner if `0`) |
| 2 | `_customLaptopName` | STRING | `""` | Display label for linking dialogs. Falls back to the object's configured display name if empty. |

**Examples:**
```sqf
// Register a laptop as a link target, no tools yet
[_laptop1, 0, "HQ_Terminal"] remoteExec ["Root_fnc_registerHackableLaptopZeusMain", 2];

// Register multiple laptops
{
    [_x, 0, ""] remoteExec ["Root_fnc_registerHackableLaptopZeusMain", 2];
} forEach [_laptop1, _laptop2, _laptop3];
```

**Returns:** None (feedback message to Zeus and admins via `Root_fnc_notifyStaff`)

**Notes:**
- Sets `ROOT_CYBERWARFARE_HACKABLE_LAPTOP` and `ROOT_CYBERWARFARE_PLATFORM_NAME` on the object
- Refreshes tool availability immediately in case tools are already present
- Devices can be linked to a registered-but-tool-less laptop; the links simply won't be usable until tools arrive

---

### Register Buildings (Doors/Lights)

**Functions:** `Root_fnc_addDoorsZeusMain` (doors) and `Root_fnc_addLightsZeusMain` (lights). These replace the old combined `Root_fnc_addDeviceZeusMain`, which has been removed.

**Description:** Registers building doors, or lights, as hackable devices. Both functions support **direct mode** (single object) and **radius mode** (batch-register everything of that kind within a radius of a position).

**Syntax (Doors, direct mode):**
```sqf
[_targetObject, _execUserId, _linkedComputers, _availableToFutureLaptops, _makeUnbreachable] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
```

**Syntax (Doors, radius mode):**
```sqf
[_centerPosition, _radius, _execUserId, _linkedComputers, _availableToFutureLaptops, _makeUnbreachable] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
```

**Syntax (Lights, direct mode):**
```sqf
[_targetObject, _execUserId, _linkedComputers, _availableToFutureLaptops] remoteExec ["Root_fnc_addLightsZeusMain", 2];
```

**Syntax (Lights, radius mode):**
```sqf
[_centerPosition, _radius, _execUserId, _linkedComputers, _availableToFutureLaptops] remoteExec ["Root_fnc_addLightsZeusMain", 2];
```

**Parameters (Doors, direct mode):**

| Index | Name | Type | Default | Description |
|-------|------|------|---------|-------------|
| 0 | `_targetObject` | OBJECT | (required) | Building object |
| 1 | `_execUserId` | NUMBER | `0` | User ID for feedback |
| 2 | `_linkedComputers` | ARRAY | `[]` | Array of computer netIds (NOT objects) |
| 3 | `_availableToFutureLaptops` | BOOLEAN | `false` | Auto-grant access to future laptops |
| 4 | `_makeUnbreachable` | BOOLEAN | `false` | Prevent ACE breaching |

**Parameters (Doors, radius mode):** same as above, but index 0/1 are `_centerPosition` (`[x, y, z]`) and `_radius` (meters), shifting the remaining indices by one.

**Parameters (Lights):** identical to Doors but without `_makeUnbreachable` (lights have no breach state).

**Display name:** last parameter `_customName` (doors direct index 10, radius 11; lights direct 7, radius 9). Shown in the terminal and desktop instead of the vanilla name. Full lists: [API Reference](API-Reference).

**Examples:**
```sqf
// Public building (all laptops)
[_building1, 0, [], true, false] remoteExec ["Root_fnc_addDoorsZeusMain", 2];

// Private building (specific laptops)
[_building2, 0, [netId _laptop1, netId _laptop2], false, false] remoteExec ["Root_fnc_addDoorsZeusMain", 2];

// Unbreachable building (future laptops only)
[_building3, 0, [], true, true] remoteExec ["Root_fnc_addDoorsZeusMain", 2];

// Register multiple buildings
{
    [_x, 0, [netId _laptop1], false, true] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
} forEach [_building1, _building2, _building3];

// Radius mode - register every building's doors within 500m of a marker
[getMarkerPos "baseMarker", 500, 0, [], true, false] remoteExec ["Root_fnc_addDoorsZeusMain", 2];

// Building labelled "Waste Facility"
[_cementWorks, 0, [], true, false, true, 0, [], 2, -1, "Waste Facility"] remoteExec ["Root_fnc_addDoorsZeusMain", 2];

// Light registration
[_streetLamp1, 0, [], true] remoteExec ["Root_fnc_addLightsZeusMain", 2];

// Radius mode - register every light within 300m of a marker
[getMarkerPos "townMarker", 300, 0, [], true] remoteExec ["Root_fnc_addLightsZeusMain", 2];
```

**Auto-Detection:**
- **Buildings**: All doors are automatically detected and registered
- **Lights**: Single light device registered per lamp

**Returns:** None (feedback message to Zeus and admins via `Root_fnc_notifyStaff`)

**Notes:**
- Automatically generates unique 4-digit device ID (1000-9999)
- `linkedComputers` must be netId strings, not object references
- Get netId with: `netId _laptop`
- Unbreachable flag (doors only) prevents ACE explosive breaching and lockpicking
- Radius mode is detected automatically: pass a position array (`[x, y, z]`) as the first parameter and a number as the second to trigger it

---

### Register Vehicles

**Function:** `Root_fnc_addVehicleZeusMain`

**Description:** Registers vehicles or drones as hackable. Auto-detects drone vs vehicle based on parameters.

**Syntax (Drones - 4 parameters):**
```sqf
[_drone, _execUserId, _linkedComputers, _availableToFutureLaptops] remoteExec ["Root_fnc_addVehicleZeusMain", 2];
```

**Syntax (Vehicles - 24 parameters):**
```sqf
[_vehicle, _execUserId, _linkedComputers, _vehicleName, _allowFuel, _allowSpeed, _allowBrakes, _allowLights, _allowEngine, _allowAlarm, _availableToFutureLaptops, _powerCost, _fuelMinPercent, _fuelMaxPercent, _speedMinValue, _speedMaxValue, _brakesMinDecel, _brakesMaxDecel, _lightsMaxToggles, _lightsCooldown, _engineMaxToggles, _engineCooldown, _alarmMinDuration, _alarmMaxDuration] remoteExec ["Root_fnc_addVehicleZeusMain", 2];
```

**Parameters (Drones):**

| Index | Name | Type | Default | Description |
|-------|------|------|---------|-------------|
| 0 | `_drone` | OBJECT | (required) | Drone/UAV object |
| 1 | `_execUserId` | NUMBER | `0` | User ID for feedback |
| 2 | `_linkedComputers` | ARRAY | `[]` | Array of computer netIds |
| 3 | `_availableToFutureLaptops` | BOOLEAN | `false` | Auto-grant access to future laptops |

**Parameters (Vehicles):**

| Index | Name | Type | Default | Description |
|-------|------|------|---------|-------------|
| 0 | `_vehicle` | OBJECT | (required) | Vehicle object |
| 1 | `_execUserId` | NUMBER | `0` | User ID for feedback |
| 2 | `_linkedComputers` | ARRAY | `[]` | Array of computer netIds |
| 3 | `_vehicleName` | STRING | (required) | Display name |
| 4 | `_allowFuel` | BOOLEAN | `false` | Enable fuel/battery control |
| 5 | `_allowSpeed` | BOOLEAN | `false` | Enable speed boost control |
| 6 | `_allowBrakes` | BOOLEAN | `false` | Enable brake control |
| 7 | `_allowLights` | BOOLEAN | `false` | Enable lights control |
| 8 | `_allowEngine` | BOOLEAN | `true` | Enable engine control |
| 9 | `_allowAlarm` | BOOLEAN | `false` | Enable car alarm control |
| 10 | `_availableToFutureLaptops` | BOOLEAN | `false` | Auto-grant access to future laptops |
| 11 | `_powerCost` | NUMBER | `2` | Power cost in Wh per action |
| 12 | `_fuelMinPercent` | NUMBER | `0` | Minimum fuel percentage (0-100%) |
| 13 | `_fuelMaxPercent` | NUMBER | `100` | Maximum fuel percentage (0-100%) |
| 14 | `_speedMinValue` | NUMBER | `-50` | Minimum speed boost in km/h (-100 to 100) |
| 15 | `_speedMaxValue` | NUMBER | `50` | Maximum speed boost in km/h (-100 to 100) |
| 16 | `_brakesMinDecel` | NUMBER | `1` | Minimum deceleration rate in m/s² (0.5-20) |
| 17 | `_brakesMaxDecel` | NUMBER | `10` | Maximum deceleration rate in m/s² (0.5-20) |
| 18 | `_lightsMaxToggles` | NUMBER | `-1` | Maximum light toggles (-1 = unlimited) |
| 19 | `_lightsCooldown` | NUMBER | `0` | Cooldown between light toggles (seconds) |
| 20 | `_engineMaxToggles` | NUMBER | `-1` | Maximum engine toggles (-1 = unlimited) |
| 21 | `_engineCooldown` | NUMBER | `0` | Cooldown between engine toggles (seconds) |
| 22 | `_alarmMinDuration` | NUMBER | `1` | Minimum alarm duration (seconds) |
| 23 | `_alarmMaxDuration` | NUMBER | `30` | Maximum alarm duration (seconds) |

**Examples:**
```sqf
// Drone (4 parameters)
[_uav1, 0, [], true] remoteExec ["Root_fnc_addVehicleZeusMain", 2];

// Drone with specific laptop access
[_uav2, 0, [netId _laptop1], false] remoteExec ["Root_fnc_addVehicleZeusMain", 2];

// Vehicle with full control and default limits
[_enemyCar, 0, [], "Enemy Sedan", true, true, false, true, true, false, true, 2, 0, 100, -50, 50, 1, 10, -1, 0, -1, 0, 1, 30]
    remoteExec ["Root_fnc_addVehicleZeusMain", 2];

// Vehicle with limited control (fuel and engine only) and tight fuel limits
[_truck1, 0, [netId _laptop1], "Supply Truck", true, false, false, false, true, false, false, 5, 20, 80, -50, 50, 1, 10, -1, 0, -1, 0, 1, 30]
    remoteExec ["Root_fnc_addVehicleZeusMain", 2];
// Limits: Fuel 20-80%, Engine unlimited toggles

// High-value target with expensive operations and strict limits
[_commanderVehicle, 0, [], "HVT Transport", true, true, true, true, true, true, true, 10, 0, 50, -30, 30, 2, 8, 5, 10, 3, 5, 2, 20]
    remoteExec ["Root_fnc_addVehicleZeusMain", 2];
// Limits: Fuel 0-50%, Speed -30 to 30 km/h, Brakes 2-8 m/s², Lights max 5 toggles/10s cooldown, Engine max 3 toggles/5s cooldown, Alarm 2-20s

// Register all vehicles in an array with custom speed limits
{
    [_x, 0, [netId _laptop1], "Enemy Vehicle", true, true, false, true, true, false, false, 3, 10, 90, -40, 40, 1, 10, 10, 5, 5, 3, 1, 30]
        remoteExec ["Root_fnc_addVehicleZeusMain", 2];
} forEach [_car1, _car2, _car3];
// Limits: Fuel 10-90%, Speed -40 to 40 km/h, Lights max 10 toggles/5s cooldown, Engine max 5 toggles/3s cooldown
```

**Returns:** None (feedback message to Zeus and admins via `Root_fnc_notifyStaff`)

**Notes:**
- Function auto-detects drone vs vehicle based on parameter count (4 vs 24)
- Drones use `changedrone` and `disabledrone` commands
- Vehicles use `vehicle` command with enabled actions only
- Power cost applies to each individual vehicle action
- All limit parameters are optional with sensible defaults
- Operations outside configured limits are rejected with detailed error messages
- Toggle counters reset on vehicle respawn
- Cooldown timers prevent rapid toggling of lights/engine
- Backward compatible: old 12-element arrays still work with default limit values

---

### Register Custom Devices

**Function:** `Root_fnc_addCustomDeviceZeusMain`

**Description:** Registers custom scripted devices with user-defined activation/deactivation code.

**Syntax:**
```sqf
[_targetObject, _execUserId, _linkedComputers, _customName, _activationCode, _deactivationCode, _availableToFutureLaptops] remoteExec ["Root_fnc_addCustomDeviceZeusMain", 2];
```

**Parameters:**

| Index | Name | Type | Default | Description |
|-------|------|------|---------|-------------|
| 0 | `_targetObject` | OBJECT | (required) | Object representing the device |
| 1 | `_execUserId` | NUMBER | `0` | User ID for feedback |
| 2 | `_linkedComputers` | ARRAY | `[]` | Array of computer netIds |
| 3 | `_customName` | STRING | `"Custom Device"` | Display name |
| 4 | `_activationCode` | STRING | `""` | SQF code for activation |
| 5 | `_deactivationCode` | STRING | `""` | SQF code for deactivation |
| 6 | `_availableToFutureLaptops` | BOOLEAN | `false` | Auto-grant access to future laptops |

**Code Context:**
In activation/deactivation code, `_this` is:
```sqf
_this = [_deviceObject, "activate"|"deactivate"]
```

**Examples:**
```sqf
// Simple alarm system
[
    _alarmBox,
    0,
    [netId _laptop1],
    "Base Alarm",
    "playSound3D ['a3\sounds_f\sfx\alarm.wss', _this select 0, false, getPosASL (_this select 0), 5, 1, 300];",
    "hint 'Alarm deactivated.';",
    false
] remoteExec ["Root_fnc_addCustomDeviceZeusMain", 2];

// Generator with light control
[
    _generator,
    0,
    [],
    "Power Generator",
    "
        private _device = _this select 0;
        private _lights = nearestObjects [_device, ['Lamps_base_F'], 100];
        {_x switchLight 'ON';} forEach _lights;
        _device setVariable ['lightsOn', true, true];
    ",
    "
        private _device = _this select 0;
        private _lights = nearestObjects [_device, ['Lamps_base_F'], 100];
        {_x switchLight 'OFF';} forEach _lights;
        _device setVariable ['lightsOn', false, true];
    ",
    true
] remoteExec ["Root_fnc_addCustomDeviceZeusMain", 2];

// Objective trigger
[
    _terminal,
    0,
    [netId _laptop1],
    "Mainframe Terminal",
    "
        'ObjectiveHack' call BIS_fnc_taskSetState 'SUCCEEDED';
        hint 'Objective complete: Mainframe hacked!';
    ",
    "",
    false
] remoteExec ["Root_fnc_addCustomDeviceZeusMain", 2];

// Spawner device
[
    _spawner,
    0,
    [],
    "Reinforcement Caller",
    "
        private _device = _this select 0;
        private _pos = getPosATL _device;
        private _group = createGroup east;
        for '_i' from 1 to 5 do {
            _group createUnit ['O_Soldier_F', _pos, [], 10, 'FORM'];
        };
        hint 'Enemy reinforcements incoming!';
    ",
    "",
    true
] remoteExec ["Root_fnc_addCustomDeviceZeusMain", 2];
```

**Returns:** None (feedback message to Zeus and admins via `Root_fnc_notifyStaff`)

**Notes:**
- Code executes in scheduled environment (can use `sleep`, `waitUntil`, etc.)
- Code runs on the server
- Use `remoteExec` within code for client-side effects
- Device object is accessible: `_this select 0`
- Can store persistent state in device variables: `_device setVariable ["key", value, true]`

---

### Register Databases/Files

**Function:** `Root_fnc_addDatabaseZeusMain`

**Description:** Registers downloadable files with optional code execution.

**Syntax:**
```sqf
[_fileObject, _filename, _filesize, _filecontent, _execUserId, _linkedComputers, _executionCode, _availableToFutureLaptops, _isEncrypted, _encryptionAlgorithm, _encryptionKey, _encryptionOptions, _requestedId, _accessMode, _virtualSize] remoteExec ["Root_fnc_addDatabaseZeusMain", 2];
```

Parameters 8-13 (encryption, fixed ID, access mode) are optional. Parameter 14, `_virtualSize` (`"800MB"`, `"1.5GB"` or bytes), gives the file a size: the download then takes as long as that size needs at the downloader's AE3 network speed (which can be set per wifi network, computer and user with the AE3 **Network Speed** module), and `_filesize` is ignored. The downloaded file keeps the size for later copies.

**Parameters:**

| Index | Name | Type | Default | Description |
|-------|------|------|---------|-------------|
| 0 | `_fileObject` | OBJECT | (required) | Object "storing" the file |
| 1 | `_filename` | STRING | (required) | File name (with or without extension) |
| 2 | `_filesize` | NUMBER | (required) | Download time in seconds |
| 3 | `_filecontent` | STRING | (required) | File contents (shown with `cat` command) |
| 4 | `_execUserId` | NUMBER | `0` | User ID for feedback |
| 5 | `_linkedComputers` | ARRAY | `[]` | Array of computer netIds |
| 6 | `_executionCode` | STRING | `""` | Optional SQF code executed on download |
| 7 | `_availableToFutureLaptops` | BOOLEAN | `false` | Auto-grant access to future laptops |

**Examples:**
```sqf
// Simple intel file
[
    _server1,
    "enemy_positions.txt",
    10,
    "Alpha Squad: Grid 045-182\nBravo Squad: Grid 112-209",
    0,
    [netId _laptop1],
    "",
    false
] remoteExec ["Root_fnc_addDatabaseZeusMain", 2];

// File with objective trigger
[
    _mainframe,
    "classified_intel.dat",
    20,
    "TOP SECRET\n==========\nOperation Codename: BLACKOUT\nTarget: Power Grid Alpha",
    0,
    [],
    "
        hint 'Intel downloaded! New objective unlocked.';
        'IntelObjective' call BIS_fnc_taskSetState 'SUCCEEDED';
        'SabotageObjective' call BIS_fnc_taskSetState 'ASSIGNED';
    ",
    true
] remoteExec ["Root_fnc_addDatabaseZeusMain", 2];

// Multiline content with formatting
private _content = "ENEMY CONVOY SCHEDULE\n";
_content = _content + "=====================\n\n";
_content = _content + "Convoy Alpha: 0800 hrs - Route 7\n";
_content = _content + "Convoy Bravo: 1200 hrs - Highway 12\n";
_content = _content + "Convoy Charlie: 1600 hrs - Coastal Road";

[
    _computerTerminal,
    "convoy_schedule.txt",
    15,
    _content,
    0,
    [netId _laptop1, netId _laptop2],
    "",
    false
] remoteExec ["Root_fnc_addDatabaseZeusMain", 2];

// Dynamic file with spawn trigger
[
    _database,
    "activation_codes.txt",
    30,
    "Activation Code: ALPHA-BRAVO-CHARLIE-123",
    0,
    [],
    "
        private _pos = getMarkerPos 'spawnMarker';
        private _veh = createVehicle ['O_MRAP_02_F', _pos, [], 0, 'NONE'];
        hint 'Download complete. Enemy QRF dispatched to your location!';
    ",
    true
] remoteExec ["Root_fnc_addDatabaseZeusMain", 2];
```

**Returns:** None (feedback message to Zeus and admins via `Root_fnc_notifyStaff`)

**Notes:**
- Download time is real seconds
- File saved to `/home/user/Downloads/<filename>` on laptop
- Execution code runs after download completes
- Players read files with `cat /home/user/Downloads/<filename>`
- Content supports newlines (`\n`) and special characters

---

### Register GPS Trackers

**Function:** `Root_fnc_addGPSTrackerZeusMain`

**Description:** Attaches GPS trackers to objects for real-time position tracking.

**Syntax:**
```sqf
[_targetObject, _execUserId, _linkedComputers, _trackerName, _trackingTime, _updateFrequency, _customMarker, _availableToFutureLaptops, _allowRetracking, _lastPingTimer, _powerCost, _sysChat, _ownersSelection] remoteExec ["Root_fnc_addGPSTrackerZeusMain", 2];
```

**Parameters:**

| Index | Name | Type | Default | Description |
|-------|------|------|---------|-------------|
| 0 | `_targetObject` | OBJECT | (required) | Object to track |
| 1 | `_execUserId` | NUMBER | `0` | User ID for feedback |
| 2 | `_linkedComputers` | ARRAY | `[]` | Array of computer netIds |
| 3 | `_trackerName` | STRING | `"Target_GPS"` | Display name and default marker name |
| 4 | `_trackingTime` | NUMBER | `60` | Maximum tracking duration (seconds) |
| 5 | `_updateFrequency` | NUMBER | `5` | Position update interval (seconds) |
| 6 | `_customMarker` | STRING | `""` | Custom marker name (optional) |
| 7 | `_availableToFutureLaptops` | BOOLEAN | `false` | Auto-grant access to future laptops |
| 8 | `_allowRetracking` | BOOLEAN | `true` | Allow tracking again after completion |
| 9 | `_lastPingTimer` | NUMBER | `30` | Last ping marker duration (seconds) |
| 10 | `_powerCost` | NUMBER | `2` | Power cost in Wh to start tracking |
| 11 | `_sysChat` | BOOLEAN | `true` | Show system chat message |
| 12 | `_ownersSelection` | ARRAY | `[[], [], []]` | Marker visibility: `[[sides], [groups], [players]]` |
| 13 | `_requestedId` | NUMBER | `0` | Fixed device ID, `0` = auto-assign |
| 14 | `_accessMode` | NUMBER | `0` | `ACCESS_MODE_UNASSIGNED` / `_LINKED` / `_PUBLIC` |
| 15 | `_hidden` | BOOLEAN | `false` | Tracker appears in no listing; its identifier is the only way in |
| 16 | `_requestedIdentifier` | STRING | `""` | Identifier to use; blank or already-used draws a fresh one |
| 17 | `_planterUid` | STRING | `""` | Player credited with planting it (gets the diary record) |

**Tracker Identifiers:**

Every tracker is given an 8-character identifier (alphabet without `I`, `O`, `0`, `1`) and the server
logs it. Entering the identifier on a laptop bypasses access control, so a hidden tracker needs no
links at all:

```sqf
// A tracker nothing lists, reachable only by the code the briefing hands out
[_hvtVehicle, 2, [], "HVT_Convoy", 600, 10, "", false, true, 30, 10, false, [[], [], []], 0, 0, true, "D34FNDUM"]
    remoteExec ["Root_fnc_addGPSTrackerZeusMain", 2];
```

The identifier map is server-only; resolve a code with `[_code] call Root_fnc_resolveGpsIdentifier` on
the server. Hidden tracker IDs are broadcast as `ROOT_CYBERWARFARE_GPS_HIDDEN_IDS` so listings can
exclude them, without the codes ever leaving the server.

**Marker Visibility Format:**
```sqf
_ownersSelection = [[sides], [groups], [players]]

// Examples:
[[], [], []]                      // Everyone
[[west], [], []]                  // Only BLUFOR
[[west, independent], [], []]     // BLUFOR and Independent
[[], [group player], []]          // Only specific group
[[], [], [player1, player2]]      // Only specific players
```

**Examples:**
```sqf
// Basic tracking (all laptops, all players see markers)
// Parameters 9 and 10 are REQUIRED (lastPingTimer=30, powerCost=10)
[
    _enemyCommander,
    0,
    [],
    "HVT_Commander",
    120,
    5,
    "",
    true,
    false,
    30,
    10,
    true,
    [[], [], []]
] remoteExec ["Root_fnc_addGPSTrackerZeusMain", 2];

// Private tracking (specific laptop, BLUFOR only)
[
    _enemyVehicle,
    0,
    [netId _laptop1],
    "Enemy_APC",
    180,
    10,
    "Enemy APC Position",
    false,
    true,
    60,
    5,
    true,
    [[west], [], []]
] remoteExec ["Root_fnc_addGPSTrackerZeusMain", 2];

// Long-duration tracking with retracking
[
    _supplyTruck,
    0,
    [],
    "Supply_Convoy",
    300,
    15,
    "",
    true,
    true,
    120,
    3,
    true,
    [[], [], []]
] remoteExec ["Root_fnc_addGPSTrackerZeusMain", 2];

// Track multiple targets
{
    [
        _x,
        0,
        [netId _laptop1],
        format ["Target_%1", _forEachIndex],
        90,
        5,
        "",
        false,
        false,
        30,
        8,
        true,
        [[west], [], []]
    ] remoteExec ["Root_fnc_addGPSTrackerZeusMain", 2];
} forEach [_target1, _target2, _target3];
```

**Returns:** None (feedback message to Zeus and admins via `Root_fnc_notifyStaff`)

**Notes:**
- Marker colors configured via CBA settings (see [Configuration](Configuration))
- Tracking creates two markers: Active Ping (updates) and Last Ping (final position)
- If target is destroyed, tracking status changes to "Dead"
- Players can physically search for and disable trackers

---

### Register Power Generators

**Function:** `Root_fnc_addPowerGeneratorZeusMain`

**Description:** Creates power generators that control lights within a radius.

**Syntax:**
```sqf
[_targetObject, _execUserId, _linkedComputers, _generatorName, _radius, _allowExplosionOverload, _explosionType, _excludedClassnames, _availableToFutureLaptops, _powerCost] remoteExec ["Root_fnc_addPowerGeneratorZeusMain", 2];
```

**Parameters:**

| Index | Name | Type | Default | Description |
|-------|------|------|---------|-------------|
| 0 | `_targetObject` | OBJECT | (required) | Object representing generator |
| 1 | `_execUserId` | NUMBER | `0` | User ID for feedback |
| 2 | `_linkedComputers` | ARRAY | `[]` | Array of computer netIds |
| 3 | `_generatorName` | STRING | `"Power Generator"` | Display name |
| 4 | `_radius` | NUMBER | `50` | Effect radius in meters |
| 5 | `_allowExplosionOverload` | BOOLEAN | `false` | Create explosion on overload action |
| 6 | `_explosionType` | STRING | `"ClaymoreDirectionalMine_Remote_Ammo_Scripted"` | Ammo classname for explosion |
| 7 | `_excludedClassnames` | ARRAY | `[]` | Light classnames to exclude |
| 8 | `_availableToFutureLaptops` | BOOLEAN | `false` | Auto-grant access to future laptops |
| 9 | `_powerCost` | NUMBER | `10` | Power cost in Wh per operation |

**Examples:**
```sqf
// Basic power grid
[
    _generator1,
    0,
    [],
    "Base Power Grid",
    200,
    false,
    "HelicopterExploSmall",
    [],
    true,
    15
] remoteExec ["Root_fnc_addPowerGeneratorZeusMain", 2];

// Dangerous generator with explosion on overload
[
    _unstableGenerator,
    0,
    [netId _laptop1],
    "Unstable Generator",
    100,
    true,
    "Bo_GBU12_LGB",
    [],
    false,
    20
] remoteExec ["Root_fnc_addPowerGeneratorZeusMain", 2];

// Generator with excluded lights
[
    _cityGenerator,
    0,
    [],
    "City Power",
    500,
    true,
    "HelicopterExploSmall",
    ["Land_LampDecor_F", "Land_LampHalogen_F"],
    true,
    10
] remoteExec ["Root_fnc_addPowerGeneratorZeusMain", 2];

// Register generators at multiple locations
{
    private _name = format ["Generator_%1", _forEachIndex + 1];
    [
        _x,
        0,
        [netId _laptop1],
        _name,
        300,
        true,
        "HelicopterExploSmall",
        [],
        false,
        15
    ] remoteExec ["Root_fnc_addPowerGeneratorZeusMain", 2];
} forEach [_gen1, _gen2, _gen3];
```

**Returns:** None (feedback message to Zeus and admins via `Root_fnc_notifyStaff`)

**Notes:**
- Controls all lights (class `Lamps_base_F`) within radius
- Excluded classnames are not affected by on/off/overload
- Overload permanently destroys the generator object
- Explosion creates damage, visual, and audio effects

---

### Copy Device Links

**Function:** `Root_fnc_copyDeviceLinksZeusMain`

**Description:** Copies all device access permissions from one laptop to another.

**Syntax:**
```sqf
[_sourceComputerNetId, _targetComputerNetId, _execUserId] remoteExec ["Root_fnc_copyDeviceLinksZeusMain", 2];
```

**Parameters:**

| Index | Name | Type | Default | Description |
|-------|------|------|---------|-------------|
| 0 | `_sourceComputerNetId` | STRING | (required) | Source laptop's netId |
| 1 | `_targetComputerNetId` | STRING | (required) | Target laptop's netId |
| 2 | `_execUserId` | NUMBER | `0` | User ID for feedback |

**Examples:**
```sqf
// Copy permissions from laptop1 to laptop2
[netId _laptop1, netId _laptop2, 0] remoteExec ["Root_fnc_copyDeviceLinksZeusMain", 2];

// Copy to multiple targets
{
    [netId _sourceLaptop, netId _x, 0] remoteExec ["Root_fnc_copyDeviceLinksZeusMain", 2];
} forEach [_laptop2, _laptop3, _laptop4];

// Dynamic copying based on condition
if (playerSide == west) then {
    [netId _bluforMasterLaptop, netId _playerLaptop, 0] remoteExec ["Root_fnc_copyDeviceLinksZeusMain", 2];
};
```

**Returns:** None (feedback message to Zeus and admins via `Root_fnc_notifyStaff`)

**Notes:**
- Only copies **private link access**, not backdoor or public access
- Additive operation (doesn't remove existing permissions from target)
- Both laptops must have hacking tools installed
- Uses netId strings, not object references

---

### Clear Broken Device Links

**Function:** `Root_fnc_clearBrokenDeviceLinks`

**Description:** Runs one immediate cleanup sweep removing device/link entries whose underlying object (laptop or device) no longer exists. Works regardless of whether the automatic background cleanup loop is enabled (see [Configuration](Configuration#cleanup-settings)), and applies no "strike grace" delay - candidates are dropped the moment their object can't be resolved.

**Syntax:**
```sqf
private _removed = call Root_fnc_clearBrokenDeviceLinks;
// or from a client:
[] remoteExec ["Root_fnc_clearBrokenDeviceLinks", 2];
```

**Parameters:** None

**Returns:** `<NUMBER>` - Count of entries removed

**Example:**
```sqf
private _removed = call Root_fnc_clearBrokenDeviceLinks;
systemChat format ["Cleared %1 broken device link(s).", _removed];
```

**Notes:**
- Equivalent to the Zeus "Clear Broken Device Links" module
- Safe to run at any time - only removes references that genuinely no longer resolve
- The periodic background version of this logic is `Root_fnc_runDeviceLinkCleanup`, gated by the `ROOT_CYBERWARFARE_CLEANUP_ENABLED`/`_CLEANUP_TIME`/`_CLEANUP_STRIKE_GRACE` CBA settings

---

## Device Identifiers

Every device registered by an add function or module automatically gets an 8-character identifier (shown in the Zeus feedback message and the server RPT). Players can type it in place of the device ID. By default the code grants access by itself; it can be made a plain alias.

```sqf
// Custom code that grants access (credential)
[1, 1004, "VAULTDR1", true] call Root_fnc_setDeviceIdentifier;      // by type + id (1 = door)
// By object: every registration of the object gets a code, the requested one goes to the first
[_vaultBuilding, 0, "VAULTDR1", true] call Root_fnc_setDeviceIdentifier;
// Alias only: the code names the device, normal link/public access still required
[_generator, 0, "GRIDNORTH", false] call Root_fnc_setDeviceIdentifier;

// Read a code (server), e.g. to write it into an intel file
private _code = [1, 1004] call Root_fnc_getDeviceIdentifier;
[_laptop, "/home/user/notes.txt", format ["Vault door code: %1", _code]] call AE3_filesystem_fnc_device_writeFile;
```

`Root_fnc_setDeviceIdentifier` waits up to 60 s for an object to be registered, so it can run right after the add call. Eden/Zeus: **Device Identifier** module. The *Device identifiers* CBA setting turns the feature off.

## SSH Takeover

Players can SSH (AE3 `ssh`) from their laptop into another computer and run the hacking commands there. Inside the session:

- Devices linked to the remote computer are reachable, in addition to the operator's own links.
- Hacking tools may be on either computer (tools on the operator's laptop are found in their install folder).
- The operator's laptop battery pays power costs.

This makes headless AE3 servers useful as "control computers": link doors/cameras/generators to a server inside the enemy network and let players reach it over SSH instead of linking the devices to the players' laptops.

```sqf
// Server inside the enemy base network controls the base doors
[_baseBuilding, 0, [netId _baseServer], false, false, true, 0, [], 1] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
```

## Cipher Functions

**Function:** `Root_fnc_cipherProcess`

**Description:** Runs a classical cipher (encrypt/decrypt/bruteforce) against text - the same engine backing the player-facing `crypto`/`crack` commands and the Zeus Cipher Tools module. Useful for pre-encrypting intel content when registering a database/file.

**Syntax:**
```sqf
[_algorithm, _mode, _text, _options] call Root_fnc_cipherProcess;
```

**Parameters:**

| Index | Name | Type | Description |
|-------|------|------|-------------|
| 0 | `_algorithm` | STRING | One of: `morse`, `spelling`, `affine`, `rot`, `vigenere`, `bacon`, `alpha_sub`, `railfence`, `base32`, `base64`, `ascii85`, `unicode`, `integer` (or `"all"` for bruteforce mode) |
| 1 | `_mode` | STRING | `"encrypt"`, `"decrypt"`, or `"bruteforce"` |
| 2 | `_text` | STRING | Input text |
| 3 | `_options` | HASHMAP | Algorithm-specific options (e.g. `["key", "LEMON"]`, `["variant", 13]`, `["rails", 3]`) |

**Example:**
```sqf
private _options = createHashMap;
_options set ["key", "LEMON"];
private _cipherText = ["vigenere", "encrypt", "attack at dawn", _options] call Root_fnc_cipherProcess;

// Register the encrypted text as a downloadable file
[_server, "orders.enc", 10, _cipherText, 0, [], "", true] remoteExec ["Root_fnc_addDatabaseZeusMain", 2];
```

**Returns:** `<STRING>` (encrypt/decrypt) or `<ARRAY>` of ranked candidate strings (bruteforce)

**Notes:**
- `Root_fnc_cipherOptionsFromText` can parse a `crypto`/`crack`-style CLI option string (e.g. `"-k=LEMON --variant=13"`) into the options hashmap this function expects
- `Root_fnc_cipherRegister` (called once automatically in `XEH_postInit.sqf`) is what wires these ciphers into AE3's own file-encryption algorithm list and registers the `RootCW_Crypto`/`RootCW_Crack` desktop apps - mission makers don't need to call it themselves

---

## Network Scanning

**Function:** `Root_fnc_scanNetwork`

**Description:** Builds the same subnet snapshot the `netscan` terminal command and NetScan desktop app show - IP, host type, external SSH exposure, interface, and a breakdown of hackable devices reachable through each host (limited to what the laptop can actually access).

**Syntax:**
```sqf
private _rows = [_computer] call Root_fnc_scanNetwork;
```

**Parameters:**

| Index | Name | Type | Description |
|-------|------|------|-------------|
| 0 | `_computer` | OBJECT | The scanning laptop |

**Returns:** `<ARRAY>` of `[ip, deviceType, sshAllowed, interface, deviceBreakdown]` rows

**Example:**
```sqf
private _rows = [_laptop] call Root_fnc_scanNetwork;
{
    _x params ["_ip", "_type", "_ssh", "_iface", ["_breakdown", []]];
    systemChat format ["%1 (%2) - SSH: %3", _ip, _type, _ssh];
} forEach _rows;
```

**Notes:**
- `Root_fnc_scanNetworkCli` drives the full `netscan` terminal command (printing to the owning client and optionally exporting to a file) - use `scanNetwork` directly only if you need the raw data in a script
- `Root_fnc_hasHackingToolsAvailable` checks whether a laptop has tools installed or a qualifying USB mounted, if you need to gate mission logic on tool availability

---

## Rubberducky Credentials

A **Rubberducky** is a placeable/Arsenal USB item (`ROOT_Rubberducky_Object`) pre-seeded with the hacking toolset - a "USB drop" for players to find and plug in. When connected, it can also auto-inject a known login account onto the laptop.

**Function:** `Root_fnc_setRubberduckyCredentials`

**Description:** Runtime API to change the Rubberducky default-login behavior (mirrors the CBA settings in [Configuration](Configuration#rubberducky-settings)).

**Syntax:**
```sqf
[_enabled, _username, _password] call Root_fnc_setRubberduckyCredentials;
```

**Parameters:**

| Index | Name | Type | Description |
|-------|------|------|-------------|
| 0 | `_enabled` | BOOLEAN (or `nil`) | Whether connecting a Rubberducky adds a login. `nil` leaves the current setting unchanged. |
| 1 | `_username` | STRING (or `nil`) | Account username. `nil` leaves it unchanged. |
| 2 | `_password` | STRING (or `nil`) | Account password. `nil` leaves it unchanged. |

**Example:**
```sqf
// Change the default Rubberducky login for this mission
[true, "admin", "correcthorse"] call Root_fnc_setRubberduckyCredentials;
```

**Notes:**
- `Root_fnc_seedRubberducky` (server) is what pre-installs tools on a placed Rubberducky object once its filesystem exists - not normally called directly by mission makers
- `Root_fnc_seedRubberduckyCredentials` runs automatically whenever a hacking-tools USB is plugged into a laptop - it skips silently if an account with the configured username already exists
- Disable entirely by setting `_enabled` to `false`, or via the `ROOT_CYBERWARFARE_RUBBERDUCKY_CREDS_ENABLED` CBA setting

---

## Access Control Patterns

### Pattern 1: Public Access (All Laptops)

All laptops can access the device immediately.

```sqf
// Register device with public access
[_building1, 0, [], true, false] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
// availableToFutureLaptops = true, linkedComputers = []
```

**Use Case:** Training missions, cooperative scenarios, open access

---

### Pattern 2: Private Access (Specific Laptops)

Only specified laptops can access the device.

```sqf
// Register device with private access
private _laptopNetIds = [netId _laptop1, netId _laptop2];
[_vehicle1, 0, _laptopNetIds, "TargetVehicle", true, true, false, true, true, false, false, 3]
    remoteExec ["Root_fnc_addVehicleZeusMain", 2];
// linkedComputers = laptop netIds, availableToFutureLaptops = false
```

**Use Case:** Team-specific devices, competitive scenarios, segmented access

---

### Pattern 3: Future Access Only

Only laptops added AFTER device registration get access (current laptops excluded).

```sqf
// Register device
[_building1, 0, [], true, false] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
// linkedComputers = [], availableToFutureLaptops = true

// Laptops that existed BEFORE this registration are excluded
// Laptops added AFTER will have access
```

**Use Case:** Progressive missions, dynamic access grants, new player advantages

---

### Pattern 4: Mixed Access (Specific + Future)

Specific laptops get immediate access, future laptops also get access.

```sqf
// Register device with mixed access
[_file1, "intel.txt", 10, "Content", 0, [netId _laptop1], "", true]
    remoteExec ["Root_fnc_addDatabaseZeusMain", 2];
// linkedComputers = [laptop1], availableToFutureLaptops = true

// laptop1: immediate access (linked)
// Future laptops: automatic access
// Current laptops (except laptop1): excluded
```

**Use Case:** VIP laptop + public access, founder advantages

---

### Pattern 5: Backdoor Access (Admin/Debug)

Laptop bypasses all permission checks.

```sqf
// Install tools with backdoor
[_adminLaptop, "/admin/tools", 0, "AdminConsole", "backdoor_"] call Root_fnc_addHackingToolsZeusMain;
// backdoorPrefix = "backdoor_"

// This laptop now has access to ALL devices, regardless of registration
```

**Use Case:** Testing, debugging, admin control, mission recovery

---

### Pattern 6: Dynamic Access (Event-Based)

Grant access based on mission events.

```sqf
// Initial registration (no access)
[_secretVault, 0, [], false, false] remoteExec ["Root_fnc_addDoorsZeusMain", 2];

// Later, when player completes objective:
if ("KeycardObjective" call BIS_fnc_taskCompleted) then {
    // Manually add access to player's laptop
    private _linkCache = missionNamespace getVariable ["ROOT_CYBERWARFARE_LINK_CACHE", createHashMap];
    private _laptopNetId = netId _playerLaptop;
    private _existingLinks = _linkCache getOrDefault [_laptopNetId, []];
    _existingLinks pushBack [1, _vaultDeviceId]; // Device type 1 = doors, device ID from registration
    _linkCache set [_laptopNetId, _existingLinks];
    missionNamespace setVariable ["ROOT_CYBERWARFARE_LINK_CACHE", _linkCache, true];

    hint "Access granted: Secret Vault unlocked!";
};
```

**Use Case:** Quest/objective-based access, progressive unlocks, earned permissions

---

## Practical Examples

### Example 1: Complete Mission Setup

```sqf
// initServer.sqf

// Setup laptops
private _bluforLaptops = [laptop_blufor_1, laptop_blufor_2];
private _opforLaptops = [laptop_opfor_1];

// Install hacking tools
{
    [_x, "/network/tools", 0, "BLUFOR Station", ""] call Root_fnc_addHackingToolsZeusMain;
} forEach _bluforLaptops;

{
    [_x, "/network/tools", 0, "OPFOR Station", ""] call Root_fnc_addHackingToolsZeusMain;
} forEach _opforLaptops;

// Register buildings (team-specific)
private _bluforBuildingNetIds = _bluforLaptops apply {netId _x};
private _opforBuildingNetIds = _opforLaptops apply {netId _x};

{
    [_x, 0, _bluforBuildingNetIds, false, true] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
} forEach [building_blufor_1, building_blufor_2];

{
    [_x, 0, _opforBuildingNetIds, false, true] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
} forEach [building_opfor_1, building_opfor_2];

// Register vehicles
[
    vehicle_blufor_1,
    0,
    _opforBuildingNetIds,
    "BLUFOR Transport",
    true, true, false, true, true, false,
    false,
    5
] remoteExec ["Root_fnc_addVehicleZeusMain", 2];

// GPS trackers
[
    hvt_target,
    0,
    _bluforBuildingNetIds,
    "HVT_Tracker",
    180,
    10,
    "",
    false,
    false,
    60,
    15,
    true,
    [[west], [], []]
] remoteExec ["Root_fnc_addGPSTrackerZeusMain", 2];
```

---

### Example 2: Random Device Distribution

```sqf
// Randomly assign devices to laptops

private _allLaptops = [laptop1, laptop2, laptop3];
private _allBuildings = [building1, building2, building3, building4, building5];

// Each building gets access from 1-2 random laptops
{
    private _building = _x;
    private _numLaptops = 1 + (floor random 2); // 1 or 2
    private _assignedLaptops = _allLaptops call BIS_fnc_arrayShuffle;
    _assignedLaptops resize _numLaptops;
    private _laptopNetIds = _assignedLaptops apply {netId _x};

    [_building, 0, _laptopNetIds, false, false] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
} forEach _allBuildings;
```

---

### Example 3: Progressive Unlock System

```sqf
// Devices unlock as objectives complete

// Register all devices initially with no access
{
    [_x, 0, [], false, true] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
} forEach [tier1_building, tier2_building, tier3_building];

// When objective 1 completes, grant access to tier1
"Objective1" call BIS_fnc_taskCompleted; // Example trigger
[netId masterLaptop, netId tier1Laptop, 0] remoteExec ["Root_fnc_copyDeviceLinksZeusMain", 2];
hint "Tier 1 Access Granted!";

// Similar for other tiers...
```

---

### Example 4: File Download Chain

```sqf
// Files that unlock subsequent files

// File 1 (public)
[
    server1,
    "access_log.txt",
    5,
    "Recent Access: User 'admin' - IP 192.168.1.50",
    0,
    [],
    "
        hint 'Clue found! Check server at 192.168.1.50';
        missionNamespace setVariable ['file1Downloaded', true, true];
    ",
    true
] remoteExec ["Root_fnc_addDatabaseZeusMain", 2];

// File 2 (unlocked by file 1's execution code)
[
    server2,
    "admin_credentials.txt",
    10,
    "Username: admin\nPassword: hunter2",
    0,
    [],
    "
        hint 'Credentials acquired! Access granted to mainframe.';
        missionNamespace setVariable ['file2Downloaded', true, true];
    ",
    false
] remoteExec ["Root_fnc_addDatabaseZeusMain", 2];

// Monitor and grant access when file1 downloaded
[] spawn {
    waitUntil {missionNamespace getVariable ["file1Downloaded", false]};
    sleep 2;
    // Grant access to file 2 (via linking)
    // ... linking code here ...
};
```

---

## initServer.sqf Template

Here's a complete template for a cyber warfare mission:

```sqf
/*
 * initServer.sqf
 * Root's Cyber Warfare Mission Template
 */

// ===========================
// 1. INSTALL HACKING TOOLS
// ===========================

private _bluforLaptops = [laptop_blufor_1];
private _opforLaptops = [laptop_opfor_1];

{
    [_x, "/network/tools", 0, "BLUFOR Laptop", ""] call Root_fnc_addHackingToolsZeusMain;
} forEach _bluforLaptops;

{
    [_x, "/network/tools", 0, "OPFOR Laptop", ""] call Root_fnc_addHackingToolsZeusMain;
} forEach _opforLaptops;

// ===========================
// 2. REGISTER BUILDINGS
// ===========================

// BLUFOR base (private to BLUFOR laptops)
private _bluforNetIds = _bluforLaptops apply {netId _x};
{
    [_x, 0, _bluforNetIds, false, true] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
} forEach [blufor_hq, blufor_barracks];

// OPFOR base (private to OPFOR laptops)
private _opforNetIds = _opforLaptops apply {netId _x};
{
    [_x, 0, _opforNetIds, false, true] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
} forEach [opfor_hq, opfor_barracks];

// Neutral buildings (public)
{
    [_x, 0, [], true, false] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
} forEach [civilian_building_1, civilian_building_2];

// ===========================
// 3. REGISTER VEHICLES
// ===========================

// BLUFOR vehicles (hackable by OPFOR)
{
    [
        _x,
        0,
        _opforNetIds,
        "BLUFOR Vehicle",
        true, true, false, true, true, false,
        false,
        3
    ] remoteExec ["Root_fnc_addVehicleZeusMain", 2];
} forEach [blufor_truck_1, blufor_apc_1];

// OPFOR vehicles (hackable by BLUFOR)
{
    [
        _x,
        0,
        _bluforNetIds,
        "OPFOR Vehicle",
        true, false, false, true, true, false,
        false,
        3
    ] remoteExec ["Root_fnc_addVehicleZeusMain", 2];
} forEach [opfor_truck_1];

// ===========================
// 4. REGISTER GPS TRACKERS
// ===========================

// BLUFOR HVT (trackable by OPFOR)
[
    blufor_commander,
    0,
    _opforNetIds,
    "BLUFOR_Commander",
    120,
    5,
    "",
    false,
    false,
    30,
    10,
    true,
    [[east], [], []]
] remoteExec ["Root_fnc_addGPSTrackerZeusMain", 2];

// ===========================
// 5. REGISTER CUSTOM DEVICES
// ===========================

// Alarm system
[
    alarm_box_1,
    0,
    _bluforNetIds,
    "Base Alarm",
    "playSound3D ['a3\\sounds_f\\sfx\\alarm.wss', _this select 0, false, getPosASL (_this select 0), 5, 1, 300];",
    "hint 'Alarm deactivated.';",
    false
] remoteExec ["Root_fnc_addCustomDeviceZeusMain", 2];

// ===========================
// 6. REGISTER DATABASES
// ===========================

// Intel file
[
    intel_terminal,
    "enemy_intel.txt",
    15,
    "CLASSIFIED INTEL\n===============\nEnemy convoy: Route 7, 0800 hrs",
    0,
    _bluforNetIds,
    "hint 'Intel downloaded!'; 'IntelObjective' call BIS_fnc_taskSetState 'SUCCEEDED';",
    false
] remoteExec ["Root_fnc_addDatabaseZeusMain", 2];

// ===========================
// 7. REGISTER POWER GRIDS
// ===========================

// Base power generator
[
    generator_1,
    0,
    [],
    "Main Power Grid",
    300,
    true,
    "HelicopterExploSmall",
    [],
    true,
    15
] remoteExec ["Root_fnc_addPowerGeneratorZeusMain", 2];

// ===========================
// END OF SETUP
// ===========================

systemChat "Cyber Warfare systems initialized.";
```

---

## Advanced Techniques

### Technique 1: Delayed Registration

Register devices after a delay or trigger:

```sqf
// Spawn new hackable vehicle after 5 minutes
[] spawn {
    sleep 300;
    private _veh = createVehicle ["O_MRAP_02_F", getMarkerPos "spawnPoint", [], 0, "NONE"];
    [
        _veh,
        0,
        [netId laptop1],
        "New Target",
        true, false, false, true, true, false,
        false,
        5
    ] remoteExec ["Root_fnc_addVehicleZeusMain", 2];
    hint "New hackable vehicle detected!";
};
```

---

### Technique 2: Conditional Registration

Register based on player choice or mission state:

```sqf
// Register different devices based on player faction
if (playerSide == west) then {
    [building_opfor, 0, [netId playerLaptop], false, false] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
} else {
    [building_blufor, 0, [netId playerLaptop], false, false] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
};
```

---

### Technique 3: Device Lifecycle Management

Remove access or deactivate devices:

```sqf
// Disable a device by removing it from all caches
private _deviceId = 1234;
private _deviceType = 1; // Doors

// Remove from device cache
private _deviceCache = missionNamespace getVariable ["ROOT_CYBERWARFARE_DEVICE_CACHE", createHashMap];
private _doors = _deviceCache getOrDefault ["doors", []];
_doors = _doors select {(_x select 0) != _deviceId};
_deviceCache set ["doors", _doors];
missionNamespace setVariable ["ROOT_CYBERWARFARE_DEVICE_CACHE", _deviceCache, true];

// Remove from link cache
private _linkCache = missionNamespace getVariable ["ROOT_CYBERWARFARE_LINK_CACHE", createHashMap];
{
    private _links = _y;
    _links = _links select {!(_x isEqualTo [_deviceType, _deviceId])};
    _linkCache set [_x, _links];
} forEach _linkCache;
missionNamespace setVariable ["ROOT_CYBERWARFARE_LINK_CACHE", _linkCache, true];

hint format ["Device %1 disabled.", _deviceId];
```

---

### Technique 4: Bulk Registration

Register many devices efficiently:

```sqf
// Register all buildings in a trigger area
private _buildings = nearestObjects [getMarkerPos "baseMarker", ["House"], 500];
{
    [_x, 0, [netId laptop1], false, false] remoteExec ["Root_fnc_addDoorsZeusMain", 2];
} forEach _buildings;

systemChat format ["Registered %1 buildings.", count _buildings];
```

---

**Need lower-level details?** Check the [API Reference](API-Reference) for complete function signatures and the [Architecture](Architecture) guide for internal data structures, or ask in [Discord](https://discord.gg/77th-jsoc-official).
