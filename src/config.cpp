#include "config.hpp"
#include "static-defines.hpp"

#include "beatsaber-hook/shared/rapidjson/include/rapidjson/document.h"
#include "beatsaber-hook/shared/rapidjson/include/rapidjson/prettywriter.h"
#include "beatsaber-hook/shared/rapidjson/include/rapidjson/stringbuffer.h"

#include <filesystem>
#include <fstream>
#include <sstream>

#include "logging.hpp"

Config config;

void SaveConfig()
{
    INFO("Saving Configuration...");
    rapidjson::Document doc;
    doc.SetObject();
    rapidjson::Document::AllocatorType& allocator = doc.GetAllocator();

    doc.AddMember("enabled", config.enabled, allocator);
    doc.AddMember("keepInLevel", config.keepInLevel, allocator);
    doc.AddMember("keepInMulti", config.keepInMulti, allocator);
    doc.AddMember(
        "lastActiveConstellation",
        rapidjson::Value(config.lastActiveConstellation.c_str(), config.lastActiveConstellation.size(), allocator),
        allocator
    );

    rapidjson::Value textures(rapidjson::kArrayType);
    for (auto& tex : config.lastActiveTextures)
    {
        textures.PushBack(rapidjson::Value(tex.c_str(), tex.size(), allocator), allocator);
    }
    doc.AddMember("lastActiveTextures", textures, allocator);

    rapidjson::StringBuffer buffer;
    rapidjson::PrettyWriter<rapidjson::StringBuffer> writer(buffer);
    doc.Accept(writer);

    std::error_code ec;
    std::filesystem::create_directories(CONFIGDIR, ec);

    std::ofstream out(CONFIGPATH, std::ios::out | std::ios::trunc);
    if (!out)
    {
        ERROR("Could not open {} for writing", CONFIGPATH);
        return;
    }
    out << buffer.GetString();
    INFO("Saved Configuration!");
}

bool LoadConfig()
{
    INFO("Loading Configuration...");

    std::ifstream in(CONFIGPATH, std::ios::in | std::ios::binary);
    if (!in)
    {
        INFO("No configuration file found yet");
        return false;
    }

    std::stringstream contents;
    contents << in.rdbuf();

    rapidjson::Document doc;
    doc.Parse(contents.str().c_str());
    if (doc.HasParseError() || !doc.IsObject())
    {
        ERROR("Configuration file could not be parsed");
        return false;
    }

    bool foundEverything = true;

    auto getBool = [&](const char* name, bool& out)
    {
        auto itr = doc.FindMember(name);
        if (itr != doc.MemberEnd() && itr->value.IsBool())
            out = itr->value.GetBool();
        else
            foundEverything = false;
    };

    getBool("enabled", config.enabled);
    getBool("keepInLevel", config.keepInLevel);
    getBool("keepInMulti", config.keepInMulti);

    auto constellation = doc.FindMember("lastActiveConstellation");
    if (constellation != doc.MemberEnd() && constellation->value.IsString())
        config.lastActiveConstellation = constellation->value.GetString();
    else
        foundEverything = false;

    auto textures = doc.FindMember("lastActiveTextures");
    if (textures != doc.MemberEnd() && textures->value.IsArray())
    {
        config.lastActiveTextures.clear();
        for (auto& val : textures->value.GetArray())
        {
            if (!val.IsString()) continue;
            std::string name = val.GetString();
            auto dot = name.find_last_of('.');
            if (dot != std::string::npos) {
                auto ext = name.substr(dot + 1);
                for (auto& c : ext) c = tolower(c);
                if (ext == "png" || ext == "jpg" || ext == "jpeg") name = name.substr(0, dot);
            }
            config.lastActiveTextures.emplace_back(name);
        }
    }
    else
    {
        foundEverything = false;
    }

    if (foundEverything) INFO("Loaded Configuration!");
    return foundEverything;
}
