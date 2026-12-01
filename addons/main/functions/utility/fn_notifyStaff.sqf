#include "\z\root_cyberwarfare\addons\main\script_component.hpp"
/*
 * Author: Root
 * Description: Shows a system chat message to Zeus and admins only. Sends to the requester when it is a
 *              curator or admin, else to every curator and admin. Never broadcasts to all players.
 *              Runs on the server; elsewhere it forwards itself to the server.
 *
 * Arguments:
 * 0: _message <STRING> - Message text
 * 1: _requester <NUMBER> - Owner ID of the requesting machine (0 = none) (default: 0)
 *
 * Return Value:
 * None
 *
 * Example:
 * ["Root Cyber Warfare: Building added", clientOwner] call Root_fnc_notifyStaff;
 *
 * Public: Yes
 */

params [
    ["_message", "", [""]],
    ["_requester", 0, [0]]
];

if (_message isEqualTo "") exitWith {};
if (!isServer) exitWith {
    [_message, _requester] remoteExecCall [QFUNC(notifyStaff), 2];
};

private _staff = [];
{
    private _unit = getAssignedCuratorUnit _x;
    if (!isNull _unit && {isPlayer _unit}) then {
        _staff pushBackUnique (owner _unit);
    };
} forEach allCurators;

{
    private _id = owner _x;
    if (admin _id > 0) then { _staff pushBackUnique _id; };
} forEach allPlayers;

if (hasInterface && {!isMultiplayer || {!isNull (getAssignedCuratorLogic player)} || {serverCommandAvailable "#kick"}}) then {
    _staff pushBackUnique 2;
};

_staff = _staff select {_x > 1};

private _targets = [_staff, [_requester]] select (_requester in _staff);
if (_targets isEqualTo []) exitWith {};

[_message] remoteExec ["systemChat", _targets];
