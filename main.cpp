#include <iostream>
#include "VolumeAPI.h"
#include "ConfigFile.h"

int main()
{
	VolumeAPI* volumeAPI = VolumeAPI::createVolumeAPI();
	//std::cout << "volume: "<<volumeAPI->getAppVolume((wchar_t*)L"C:\\Users\\patry\\AppData\\Local\\Programs\\Opera GX\\opera.exe");
	//std::cout << "volume: "<<volumeAPI->getAppVolume((wchar_t*)L"C:\\Users\\patry\\AppData\\Local\\Programs\\Opera GX\\opera.exe");

	Config cfg = ConfigFile::ReadConfigFile("config.cfg");
	int x = 22;

	for (const auto& app : cfg.appConfig)
	{
		volumeAPI->setAppVolume((wchar_t*)app.path.c_str(), 0.5f);
	}
}