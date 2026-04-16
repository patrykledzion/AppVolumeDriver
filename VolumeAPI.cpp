#include <iostream>
#include <windows.h>
#include <audioclient.h>
#include <mmdeviceapi.h>
#include <audiopolicy.h>
#include <winbase.h>
#include <psapi.h>
#include <wchar.h>
#include "VolumeAPI.h"


VolumeAPI::VolumeAPI() = default;
VolumeAPI* VolumeAPI::s_instance = NULL;

void VolumeAPI::_getDefaultAudioDevice(IMMDevice** out)
{
    HRESULT coinit = CoInitialize(NULL);

    const CLSID mmDeviceEnumerator = __uuidof(MMDeviceEnumerator);
    const IID immDeviceEnumerator = __uuidof(IMMDeviceEnumerator);
    IMMDeviceEnumerator* enumerator = NULL;

    HRESULT result = CoCreateInstance(
        mmDeviceEnumerator, NULL,
        CLSCTX_ALL, immDeviceEnumerator,
        (void**)&enumerator
    );
    enumerator->GetDefaultAudioEndpoint(eRender, eConsole, out);
}

void VolumeAPI::_getAudioSessionManager(IMMDevice* device, IAudioSessionManager2** out)
{
    HRESULT res = device->Activate(
        __uuidof(IAudioSessionManager2),
        CLSCTX_ALL,
        NULL,
        (void**)out
    );

    int x = 3;
}

void VolumeAPI::_getAudioInterfaceForPPID(DWORD PPID, IAudioSessionEnumerator* sessionEnumerator, ISimpleAudioVolume** audioVolume)
{
    int sessionCount = -1;
    sessionEnumerator->GetCount(&sessionCount);
    
    for (int i = 0;i < sessionCount;i++)
    {
        IAudioSessionControl2* sessionControl;
        sessionEnumerator->GetSession(i, (IAudioSessionControl**)&sessionControl);

        DWORD sessionPPID;
        LPWSTR sessionId = NULL;
        sessionControl->GetProcessId(&sessionPPID);
        sessionControl->GetSessionIdentifier(&sessionId);
        ISimpleAudioVolume* vol = NULL;
        if (PPID == sessionPPID)
        {
            sessionControl->QueryInterface(
                __uuidof(ISimpleAudioVolume),
                (void**)&vol
            );
            *audioVolume = vol;
            return;
        }
    }
}

void VolumeAPI::_getPIDs(wchar_t* path, std::queue<DWORD>* PPIDs)
{
    DWORD processes[1024];
    DWORD size;

    EnumProcesses(
        processes,
        1024,
        &size
    );

    int enumerator = 0;
    for (int i = 0;i < 1024;i++)
    {
        DWORD pid = processes[i];
        HANDLE process = OpenProcess(
            PROCESS_QUERY_INFORMATION | PROCESS_VM_READ,
            FALSE,
            pid
        );
        
        DWORD pathSize = 1024;
        wchar_t procPath[1024];
        QueryFullProcessImageNameW(
            process,
            0,
            procPath,
            &pathSize
        );

        if (lstrcmpiW(procPath, path) == 0)
        {
            PPIDs->push(pid);
        }
    }
}

VolumeAPI* VolumeAPI::createVolumeAPI()
{
    if (VolumeAPI::s_instance)
    {
        return VolumeAPI::s_instance;
    }

    s_instance = new VolumeAPI();
    return s_instance;
}

float VolumeAPI::getAppVolume(wchar_t* path)
{
    IMMDevice* device = NULL;
    IAudioSessionManager2* sessionManager = NULL;
    IAudioSessionEnumerator* sessionEnumerator = NULL;
    ISimpleAudioVolume* audioVolume = NULL;

    int sessionCount = -1;

    _getDefaultAudioDevice(&device);
    _getAudioSessionManager(device, &sessionManager);
    sessionManager->GetSessionEnumerator(&sessionEnumerator);

    std::queue<DWORD> appIds;
    _getPIDs(path, &appIds);

    while (!appIds.empty())
    {
        DWORD appId = appIds.front();
        _getAudioInterfaceForPPID(appId, sessionEnumerator, (ISimpleAudioVolume**)&audioVolume);
        if (audioVolume != NULL)
        {
            float volume = 0;
            audioVolume->GetMasterVolume(&volume);
            return volume;
        }
            
        appIds.pop();
    }

    return 0.0f;
}

void VolumeAPI::setAppVolume(wchar_t* path, float volume)
{
    IMMDevice* device = NULL;
    IAudioSessionManager2* sessionManager = NULL;
    IAudioSessionEnumerator* sessionEnumerator = NULL;
    ISimpleAudioVolume* audioVolume = NULL;

    int sessionCount = -1;

    _getDefaultAudioDevice(&device);
    _getAudioSessionManager(device, &sessionManager);
    sessionManager->GetSessionEnumerator(&sessionEnumerator);

    std::queue<DWORD> appIds;
    _getPIDs(path, &appIds);

    while (!appIds.empty())
    {
        DWORD appId = appIds.front();
        _getAudioInterfaceForPPID(appId, sessionEnumerator, (ISimpleAudioVolume**)&audioVolume);
        if (audioVolume != NULL)
            audioVolume->SetMasterVolume(volume, NULL);
        appIds.pop();
    }
}


