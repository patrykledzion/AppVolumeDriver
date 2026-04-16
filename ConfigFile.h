#pragma once
#include <fstream>
#include <filesystem>
#include <vector>

typedef struct {
	std::string displayName;
	std::filesystem::path path;
	std::filesystem::path logoPath;
} ApplicationConfig;

typedef struct {
	std::vector<ApplicationConfig> appConfig;
} Config;

class ConfigFile
{
private:
	static void trim(std::string& string);
public:
	static Config ReadConfigFile(std::filesystem::path path);
};

