#pragma once
#ifndef FAKED_DLL_HEADER
#define FAKED_DLL_HEADER

#define WIN32_LEAN_AND_MEAN 
#include <windows.h>

// right now we fake the powerprof.dll as that's not a dll that many other mods use
// this might be a bad idea, and could potentially have performance impacts, but if 
// that's the case then we'll find another dll we can use instead

#if !defined(_MSVC_TRADITIONAL) || _MSVC_TRADITIONAL
// reason why we just error out here instead of actually trying to support
// this is because it would mean having a lot of really ugly macros that 
// are both really hard to read, but also hard to maintain 
#error please enable the new preprocessor (/Zc:preprocessor), this will not compile without it
#endif

#define CREATE_EXTERNALS(name)                      \
    volatile extern FARPROC name##_var;             \
    __declspec(dllexport) void WINAPI name();

#define IMPLEMENT_DLL(name)                             \
    volatile FARPROC name##_var = NULL;                 \
    __declspec(naked) void __stdcall name() {   \
        __asm mov edi, edi __asm jmp name##_var         \
    }

#define INITIALIZE_DLL(name, dll) \
    name##_var = GetProcAddress(dll, #name);

#define DLL_FUNCTIONS(x, ...)\
    x(CallNtPowerInformation __VA_OPT__(,) __VA_ARGS__) \
    x(CanUserWritePwrScheme __VA_OPT__(,) __VA_ARGS__) \
    x(DeletePwrScheme __VA_OPT__(,) __VA_ARGS__) \
    x(DevicePowerClose __VA_OPT__(,) __VA_ARGS__) \
    x(DevicePowerEnumDevices __VA_OPT__(,) __VA_ARGS__) \
    x(DevicePowerOpen __VA_OPT__(,) __VA_ARGS__) \
    x(DevicePowerSetDeviceState __VA_OPT__(,) __VA_ARGS__) \
    x(EnumPwrSchemes __VA_OPT__(,) __VA_ARGS__) \
    x(GUIDFormatToGlobalPowerPolicy __VA_OPT__(,) __VA_ARGS__) \
    x(GUIDFormatToPowerPolicy __VA_OPT__(,) __VA_ARGS__) \
    x(GetActivePwrScheme __VA_OPT__(,) __VA_ARGS__) \
    x(GetCurrentPowerPolicies __VA_OPT__(,) __VA_ARGS__) \
    x(GetPwrCapabilities __VA_OPT__(,) __VA_ARGS__) \
    x(GetPwrDiskSpindownRange __VA_OPT__(,) __VA_ARGS__) \
    x(IsAdminOverrideActive __VA_OPT__(,) __VA_ARGS__) \
    x(IsPwrHibernateAllowed __VA_OPT__(,) __VA_ARGS__) \
    x(IsPwrShutdownAllowed __VA_OPT__(,) __VA_ARGS__) \
    x(IsPwrSuspendAllowed __VA_OPT__(,) __VA_ARGS__) \
    x(LoadCurrentPwrScheme __VA_OPT__(,) __VA_ARGS__) \
    x(MergeLegacyPwrScheme __VA_OPT__(,) __VA_ARGS__) \
    x(PowerApplyPowerRequestOverride __VA_OPT__(,) __VA_ARGS__) \
    x(PowerApplySettingChanges __VA_OPT__(,) __VA_ARGS__) \
    x(PowerCanRestoreIndividualDefaultPowerScheme __VA_OPT__(,) __VA_ARGS__) \
    x(PowerCleanupOverrides __VA_OPT__(,) __VA_ARGS__) \
    x(PowerClearUserAwayPrediction __VA_OPT__(,) __VA_ARGS__) \
    x(PowerCloseEnvironmentalMonitor __VA_OPT__(,) __VA_ARGS__) \
    x(PowerCloseLimitsMitigation __VA_OPT__(,) __VA_ARGS__) \
    x(PowerCloseLimitsPolicy __VA_OPT__(,) __VA_ARGS__) \
    x(PowerCreatePossibleSetting __VA_OPT__(,) __VA_ARGS__) \
    x(PowerCreateSetting __VA_OPT__(,) __VA_ARGS__) \
    x(PowerDebugDifPowerPolicies __VA_OPT__(,) __VA_ARGS__) \
    x(PowerDebugDifSystemPowerPolicies __VA_OPT__(,) __VA_ARGS__) \
    x(PowerDebugDumpPowerPolicy __VA_OPT__(,) __VA_ARGS__) \
    x(PowerDebugDumpPowerScheme __VA_OPT__(,) __VA_ARGS__) \
    x(PowerDebugDumpSystemPowerCapabilities __VA_OPT__(,) __VA_ARGS__) \
    x(PowerDebugDumpSystemPowerPolicy __VA_OPT__(,) __VA_ARGS__) \
    x(PowerDeleteScheme __VA_OPT__(,) __VA_ARGS__) \
    x(PowerDeterminePlatformRole __VA_OPT__(,) __VA_ARGS__) \
    x(PowerDeterminePlatformRoleEx __VA_OPT__(,) __VA_ARGS__) \
    x(PowerDuplicateScheme __VA_OPT__(,) __VA_ARGS__) \
    x(PowerEnumerate __VA_OPT__(,) __VA_ARGS__) \
    x(PowerEnumerateSettings __VA_OPT__(,) __VA_ARGS__) \
    x(PowerGetActiveScheme __VA_OPT__(,) __VA_ARGS__) \
    x(PowerGetActualOverlayScheme __VA_OPT__(,) __VA_ARGS__) \
    x(PowerGetAdaptiveStandbyDiagnostics __VA_OPT__(,) __VA_ARGS__) \
    x(PowerGetEffectiveOverlayScheme __VA_OPT__(,) __VA_ARGS__) \
    x(PowerGetOverlaySchemes __VA_OPT__(,) __VA_ARGS__) \
    x(PowerGetProfiles __VA_OPT__(,) __VA_ARGS__) \
    x(PowerGetUserAwayMinPredictionConfidence __VA_OPT__(,) __VA_ARGS__) \
    x(PowerGetUserConfiguredOverlayScheme __VA_OPT__(,) __VA_ARGS__) \
    x(PowerImportPowerScheme __VA_OPT__(,) __VA_ARGS__) \
    x(PowerInformationWithPrivileges __VA_OPT__(,) __VA_ARGS__) \
    x(PowerIsSettingRangeDefined __VA_OPT__(,) __VA_ARGS__) \
    x(PowerOpenSystemPowerKey __VA_OPT__(,) __VA_ARGS__) \
    x(PowerOpenUserPowerKey __VA_OPT__(,) __VA_ARGS__) \
    x(PowerPolicyToGUIDFormat __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadACDefaultIndex __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadACValue __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadACValueIndex __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadACValueIndexEx __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadDCDefaultIndex __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadDCValue __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadDCValueIndex __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadDCValueIndexEx __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadDescription __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadFriendlyName __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadIconResourceSpecifier __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadPossibleDescription __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadPossibleFriendlyName __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadPossibleValue __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadProfileAlias __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadSecurityDescriptor __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadSettingAttributes __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadValueIncrement __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadValueMax __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadValueMin __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReadValueUnitsSpecifier __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReapplyActiveScheme __VA_OPT__(,) __VA_ARGS__) \
    x(PowerRefreshProfileSettings __VA_OPT__(,) __VA_ARGS__) \
    x(PowerRegisterEnvironmentalMonitor __VA_OPT__(,) __VA_ARGS__) \
    x(PowerRegisterForEffectivePowerModeNotifications __VA_OPT__(,) __VA_ARGS__) \
    x(PowerRegisterLimitsMitigation __VA_OPT__(,) __VA_ARGS__) \
    x(PowerRegisterLimitsPolicy __VA_OPT__(,) __VA_ARGS__) \
    x(PowerRegisterSuspendResumeNotification __VA_OPT__(,) __VA_ARGS__) \
    x(PowerRemovePowerSetting __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReplaceDefaultPowerSchemes __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReportLimitsEvent __VA_OPT__(,) __VA_ARGS__) \
    x(PowerReportThermalEvent __VA_OPT__(,) __VA_ARGS__) \
    x(PowerRestoreACDefaultIndex __VA_OPT__(,) __VA_ARGS__) \
    x(PowerRestoreACProfileIndex __VA_OPT__(,) __VA_ARGS__) \
    x(PowerRestoreDCDefaultIndex __VA_OPT__(,) __VA_ARGS__) \
    x(PowerRestoreDCProfileIndex __VA_OPT__(,) __VA_ARGS__) \
    x(PowerRestoreDefaultPowerSchemes __VA_OPT__(,) __VA_ARGS__) \
    x(PowerRestoreIndividualDefaultPowerScheme __VA_OPT__(,) __VA_ARGS__) \
    x(PowerSetActiveOverlayScheme __VA_OPT__(,) __VA_ARGS__) \
    x(PowerSetActiveScheme __VA_OPT__(,) __VA_ARGS__) \
    x(PowerSetAlsBrightnessOffset __VA_OPT__(,) __VA_ARGS__) \
    x(PowerSetBrightnessAndTransitionTimes __VA_OPT__(,) __VA_ARGS__) \
    x(PowerSetUserAwayPrediction __VA_OPT__(,) __VA_ARGS__) \
    x(PowerSetUserConfiguredOverlayScheme __VA_OPT__(,) __VA_ARGS__) \
    x(PowerSettingAccessCheck __VA_OPT__(,) __VA_ARGS__) \
    x(PowerSettingAccessCheckEx __VA_OPT__(,) __VA_ARGS__) \
    x(PowerSettingRegisterNotification __VA_OPT__(,) __VA_ARGS__) \
    x(PowerSettingRegisterNotificationEx __VA_OPT__(,) __VA_ARGS__) \
    x(PowerSettingUnregisterNotification __VA_OPT__(,) __VA_ARGS__) \
    x(PowerUnregisterFromEffectivePowerModeNotifications __VA_OPT__(,) __VA_ARGS__) \
    x(PowerUnregisterSuspendResumeNotification __VA_OPT__(,) __VA_ARGS__) \
    x(PowerUpdateEnvironmentalMonitorState __VA_OPT__(,) __VA_ARGS__) \
    x(PowerUpdateEnvironmentalMonitorThresholds __VA_OPT__(,) __VA_ARGS__) \
    x(PowerUpdateLimitsMitigation __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWriteACDefaultIndex __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWriteACProfileIndex __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWriteACValueIndex __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWriteDCDefaultIndex __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWriteDCProfileIndex __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWriteDCValueIndex __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWriteDescription __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWriteFriendlyName __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWriteIconResourceSpecifier __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWritePossibleDescription __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWritePossibleFriendlyName __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWritePossibleValue __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWriteSecurityDescriptor __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWriteSettingAttributes __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWriteValueIncrement __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWriteValueMax __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWriteValueMin __VA_OPT__(,) __VA_ARGS__) \
    x(PowerWriteValueUnitsSpecifier __VA_OPT__(,) __VA_ARGS__) \
    x(ReadGlobalPwrPolicy __VA_OPT__(,) __VA_ARGS__) \
    x(ReadProcessorPwrScheme __VA_OPT__(,) __VA_ARGS__) \
    x(ReadPwrScheme __VA_OPT__(,) __VA_ARGS__) \
    x(SetActivePwrScheme __VA_OPT__(,) __VA_ARGS__) \
    x(SetSuspendState __VA_OPT__(,) __VA_ARGS__) \
    x(ValidatePowerPolicies __VA_OPT__(,) __VA_ARGS__) \
    x(WriteGlobalPwrPolicy __VA_OPT__(,) __VA_ARGS__) \
    x(WriteProcessorPwrSceme __VA_OPT__(,) __VA_ARGS__) \
    x(WritePwrScheme __VA_OPT__(,) __VA_ARGS__)

DLL_FUNCTIONS(CREATE_EXTERNALS)

#endif // FAKED_DLL_HEADER
