#pragma once
#define APP_ID int
#include <windows.h>
#include <audioclient.h>
#include <mmdeviceapi.h>
#include <audiopolicy.h>
#include <queue>

typedef struct processes_queue_t {
	DWORD pid;
	struct processes_queue_t* next;
} processes_queue_t;

class VolumeAPI
{
private:
	VolumeAPI();
	static VolumeAPI* s_instance;
	void _getDefaultAudioDevice(IMMDevice** out);
	void _getAudioSessionManager(IMMDevice* device, IAudioSessionManager2** out);
	void _getAudioInterfaceForPPID(DWORD PPID, IAudioSessionEnumerator* sessionEnumerator, ISimpleAudioVolume** audioVolume);
	void _getPIDs(wchar_t* path, std::queue<DWORD>* PPIDs);
public:
	static VolumeAPI* createVolumeAPI();
	float getAppVolume(wchar_t* path);
	void setAppVolume(wchar_t* path, float volume);
};

