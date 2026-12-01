class CfgFunctions {
	class Root {
		tag = "Root";

		class Eden {
			file = "\z\root_cyberwarfare\addons\main\functions\3den";
			class 3denAddCustomDevice {};
			class 3denAddDatabase {};
			class 3denAddDoors {};
			class 3denAddGPSTracker {};
			class 3denAddHackingTools {};
			class 3denAddLights {};
			class 3denAddPowerGenerator {};
			class 3denAddVehicle {};
			class 3denAdjustPowerCost {};
			class 3denLinkDevices {};
			class 3denDeviceIdentifier {};
			class 3denRegisterHackableLaptop {};
		};

		class Core {
			file = "\z\root_cyberwarfare\addons\main\functions\core";
			class addHackingToolsZeusMain {};
			class hackSshConnectMain {};
			class hackSshDisconnectMain {};
			class cleanupDeviceLinks {};
			class createDiaryEntry {};
			class initBreachIntegration {};
			class initSettings {};
			class isDeviceAccessible {};
			class gridLabel {};
			class listDevicesInSubnet {};
			class registerHackableLaptopZeusMain {};
			class removeHackingTools {};
			class renameHackableLaptopMain {};
			class seedRubberducky {};
			class seedRubberduckyCredentials {};
			class scanNetwork {};
			class scanNetworkCli {};
			class scanNetworkPrint {};
			class ewoSyncBackpacks {};
			class ewoStartCharging {};
			class ewoStopCharging {};
			class ewoChargeTick {};
			class ewoGetInventoryLaptops {};
			class ewoLaptopBattery {};
			class ewoSetLaptopBattery {};
			class ewoLaptopDisplayName {};
			class ewoWifiSet {};
			class ewoRouterProxy {};
			class ewoConnectPower {};
			class ewoDisconnectPower {};
			class ewoNotify {};
		};

		class Cipher {
			file = "\z\root_cyberwarfare\addons\main\functions\cipher";
			class cipherOptionsFromText {};
			class cipherProcess {};
			class cipherRegister {};
			class os_crack {};
			class os_crypto {};
		};

		class Custom {
			file = "\z\root_cyberwarfare\addons\main\functions\custom";
			class addCustomDeviceZeusMain {};
			class customDevice {};
		};

		class Database {
			file = "\z\root_cyberwarfare\addons\main\functions\database";
			class addDatabaseZeusMain {};
			class downloadDatabase {};
			class getDatabaseTransfer {};
		};

		class Devices {
			file = "\z\root_cyberwarfare\addons\main\functions\devices";
			class addDoorsZeusMain {};
			class addLightsZeusMain {};
			class changeDoorState {};
			class setDoorState {};
			class getDoorState {};
			class changeLightState {};
		};

		class GUI {
			file = "\z\root_cyberwarfare\addons\main\functions\gui";
			class gui_registerApps {};
			class gui_requestDevices {};
			class gui_sendDeviceList {};
			class gui_buildListApp {};
			class gui_identifierAdd {};
			class gui_identifierText {};
			class gui_resolveIdentifier {};
			class gui_doorAction {};
			class gui_lightAction {};
			class gui_droneAction {};
			class gui_powergridAction {};
			class gui_databaseAction {};
			class gui_customAction {};
			class gui_vehicleAction {};
			class gui_gpsAction {};
			class gui_pushExtApps {};
			class gui_syncHackermanDesktop {};
			class gui_appDoors {};
			class gui_appLights {};
			class gui_appDrones {};
			class gui_appPowergrid {};
			class gui_appDatabases {};
			class gui_appCustom {};
			class gui_appVehicles {};
			class gui_appGps {};
			class gui_appGpsMap {};
		};

		class GPS {
			file = "\z\root_cyberwarfare\addons\main\functions\gps";
			class aceAttachGPSTracker {};
			class addGPSTrackerZeusMain {};
			class disableGPSTracker {};
			class disableGPSTrackerServer {};
			class displayGPSPosition {};
			class generateGpsIdentifier {};
			class gpsTrackerClient {};
			class gpsTrackerServer {};
			class isLaptopOnline {};
			class logTrackerToDiary {};
			class registerGpsIdentifier {};
			class resolveGpsIdentifier {};
			class revealLaptopLocations {};
			class searchForGPSTracker {};
			class zeusTrackerMarker {};
		};

		class PowerGenerator {
			file = "\z\root_cyberwarfare\addons\main\functions\powergenerator";
			class addPowerGeneratorZeusMain {};
			class powerGeneratorLights {};
			class powerGridControl {};
			class getPowerGridObjects {};
		};

		class Utility {
			file = "\z\root_cyberwarfare\addons\main\functions\utility";
			class addComputerDeviceLinks {};
			class applyDeviceAccess {};
			class getHackSession {};
			class getDevicePowerComputer {};
			class hasDeviceLink {};
			class hackSessionSweep {};
			class manageHackSweep {};
			class cacheDeviceLinks {};
			class setDeviceLinksMain {};
			class runDeviceLinkCleanup {};
			class clearBrokenDeviceLinks {};
			class setRubberduckyCredentials {};
			class syncDeviceData {};
			class checkPowerAvailable {};
			class consumePower {};
			class copyDeviceLinksZeusMain {};
			class detectBuildingDoors {};
			class getDoorPositions {};
			class getAccessibleDevices {};
			class getBatteryStatus {};
			class localizeDeviceState {};
			class getDroneCost {};
			class getComputerIdentifier {};
			class getComputerIdentifiers {};
			class getSessionComputers {};
			class getPowerComputer {};
			class registerDeviceIdentifier {};
			class unregisterDeviceIdentifier {};
			class resolveDeviceIdentifier {};
			class getDeviceIdentifier {};
			class findDevicesByObject {};
			class setDeviceIdentifier {};
			class resolveDeviceArg {};
			class identifierOverview {};
			class revokeIdentifierAccess {};
			class dropIdentifierGrants {};
			class clearIdentifierGrants {};
			class getLaptopUid {};
			class getObjectsInTriggerArea {};
			class getObjectsInArea {};
			class logicArea {};
			class getModuleObjects {};
			class getPlayerFromComputer {};
			class getUserConfirmation {};
			class resolveDeviceId {};
			class getRegisteredDevices {};
			class getRegisteredLaptops {};
			class hasHackingToolsAvailable {};
			class isRegisteredLaptop {};
			class registerLaptopStation {};
			class setDeviceAccessMain {};
			class notifyStaff {};
			class localSoundBroadcast {};
			class removePower {};
			class syncHackermanFs {};
			class syncHackingToolAvailability {};
		};

		class Vehicle {
			file = "\z\root_cyberwarfare\addons\main\functions\vehicle";
			class addVehicleZeusMain {};
			class applyVehicleBrakes {};
			class getVehicleDrivetrain {};
			class releaseVehicleSpeedLock {};
			class changeDroneFaction {};
			class changeVehicleParams {};
			class disableDrone {};
		};

		class Zeus {
			file = "\z\root_cyberwarfare\addons\main\functions\zeus";
			class cipherZeus {};
			class addDoorsZeus {};
			class addLightsZeus {};
			class addCustomDeviceZeus {};
			class addDatabaseZeus {};
			class addGPSTrackerZeus {};
			class addVehicleZeus {};
			class addPowerGeneratorZeus {};
			class modifyPowerZeus {};
			class addHackingToolsZeus {};
			class registerHackableLaptopZeus {};
			class copyDeviceLinksZeus {};
			class hiddenTrackersDialog {};
			class hiddenTrackersZeus {};
			class deviceIdentifierZeus {};
			class showIdentifierZeus {};
			class hiddenTrackersZeusMain {};
			class manageDeviceAccessZeus {};
			class warnUnreachableDevice {};
			class manageDeviceLinksZeus {};
			class clearBrokenDeviceLinksZeus {};
			class clearBrokenDeviceLinksZeusMain {};
		};
	};
};
