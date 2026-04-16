#include <iostream>
#include "ConfigFile.h"

/*
[
    displayname:isaac
    path C:\\Program Files\\The Binding Of Isaac Afterbirth+\\isaacng.exe
    logopath C:\\Program Files\\The Binding Of Isaac Afterbirth+\\logo.png
]
[
    opera gx
    path C:\\Program Files\\Opera GX\\operagx.exe
    logopath C:\\Program Files\\Opera GX\\logo.png
]
*/


void ConfigFile::trim(std::string& string)
{
    string.erase(0, string.find_first_not_of(" \r\n"));
    string.erase(string.find_last_not_of(" \r\n") + 1);
}

Config ConfigFile::ReadConfigFile(std::filesystem::path path)
{
    std::ifstream f(path, std::ios::binary);
    Config config;
    ApplicationConfig* currAppConfig = nullptr;

    bool isOpenBracket = false;
    char c;
    while (f.get(c) && !f.eof())
    {
        if (c == '[')
        {
            if (!isOpenBracket)
            {
                isOpenBracket = true;
                config.appConfig.push_back(ApplicationConfig());
                currAppConfig = &config.appConfig.back();
            }
            else {
                std::cerr << "Error: config file";
                return Config();
            }
        }

        else if (c == ']')
        {
            if (isOpenBracket)
            {
                isOpenBracket = false;
                currAppConfig = NULL;
            }
            else {
                std::cerr << "Error: config file";
                return Config();
            }
        }

        else
        {
            std::string buffer;
            buffer += c;
            while (!f.eof() && !isspace(c) && f.get(c))
            {
                buffer += c;
            }

            trim(buffer);

            if (buffer == "path")
            {
                if (currAppConfig == NULL)
                {
                    std::cerr << "Unexpected error";
                    return Config();
                }
                buffer = "";
                while (!f.eof() && c!='\n' && f.get(c))
                {
                    buffer += c;
                }
                trim(buffer);
                currAppConfig->path = buffer;
            }
            else if (buffer == "logopath")
            {
                buffer = "";
                while (!f.eof() && c != '\n' && f.get(c))
                {
                    buffer += c;
                }

                if (currAppConfig == NULL)
                {
                    std::cerr << "Unexpected error";
                    return Config();
                }

                trim(buffer);
                currAppConfig->logoPath = buffer;
            }

            else if (buffer == "displayname")
            {
                buffer = "";
                while (!f.eof() && c != '\n' && f.get(c))
                {
                    buffer += c;
                }

                if (currAppConfig == NULL)
                {
                    std::cerr << "Unexpected error";
                    return Config();
                }

                trim(buffer);
                currAppConfig->displayName = buffer;
            }
        }
    }

    return config;
}
