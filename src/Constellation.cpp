#include "Utils/FileUtils.hpp"
#include "Constellation.hpp"
#include "static-defines.hpp"

#include <fstream>
#include <sstream>
#include <fmt/core.h>

#include "logging.hpp"

namespace CustomPillows {
    Constellation::Constellation() {}

    Constellation::Constellation(std::string_view name, std::vector<PillowParams>& list)
    {
        this->name = name;
        this->pillowParams = list;
    }

    Constellation::Constellation(const rapidjson::Document& val)
    {
        // get name from file
        name = val["constellationName"].GetString();

        // get all the pillow params from the file
        const rapidjson::Value& params = val["piles"];
        pillowParams.reserve(params.Size());

        for (auto& param : params.GetArray())
        {
            int type = param["type"].GetInt();
            const rapidjson::Value& pos = param["pos"];
            const rapidjson::Value& rot = param["rot"];
            //                                            small Y offset as to make it not inside the floor VVVVVVV
            UnityEngine::Vector3 position = UnityEngine::Vector3(static_cast<float>(pos["x"].GetDouble()), static_cast<float>(pos["y"].GetDouble()) + 0.1f, static_cast<float>(pos["z"].GetDouble()));
            UnityEngine::Vector3 rotation = UnityEngine::Vector3(static_cast<float>(rot["x"].GetDouble()), static_cast<float>(rot["y"].GetDouble()), static_cast<float>(rot["z"].GetDouble()));

            // add to this constellations list of piles
            pillowParams.emplace_back(type, position, rotation);
        }
    }

    static bool IsVec3(const rapidjson::Value& v) {
        return v.IsObject()
            && v.HasMember("x") && v["x"].IsNumber()
            && v.HasMember("y") && v["y"].IsNumber()
            && v.HasMember("z") && v["z"].IsNumber();
    }

    static bool IsValidConstellation(const rapidjson::Document& doc) {
        if (!doc.IsObject()) return false;
        if (!doc.HasMember("constellationName") || !doc["constellationName"].IsString()) return false;
        if (!doc.HasMember("piles") || !doc["piles"].IsArray()) return false;
        for (auto& param : doc["piles"].GetArray()) {
            if (!param.IsObject()) return false;
            if (!param.HasMember("type") || !param["type"].IsInt()) return false;
            if (!param.HasMember("pos") || !IsVec3(param["pos"])) return false;
            if (!param.HasMember("rot") || !IsVec3(param["rot"])) return false;
        }
        return true;
    }

    std::optional<Constellation> Constellation::ConstellationFromFilePath(std::string_view filePath) {
        // load the file
        INFO("Loading constellation from file {}", filePath);
        std::ifstream file(std::string(filePath), std::ios::in | std::ios::binary);
        if (!file) {
            ERROR("Could not open {}", filePath);
            return std::nullopt;
        }
        std::stringstream buffer;
        buffer << file.rdbuf();
        auto contents = buffer.str();

        rapidjson::Document doc;
        doc.Parse(contents.c_str());
        if (doc.HasParseError() || !IsValidConstellation(doc)) {
            ERROR("{} is not a valid constellation, skipping it", filePath);
            return std::nullopt;
        }

        // create the constellation
        return Constellation(doc);
    }

    std::vector<Constellation> Constellation::ConstellationsFromFolderPath(std::string_view folderPath) {
        // get all the files in the folder
        std::vector<std::string> fileNames;
        FileUtils::GetFilesInFolderPath("json", folderPath, fileNames);
        
        // create a vector of constellations
        std::vector<Constellation> constellations;
        constellations.reserve(fileNames.size());
        
        // load all the constellations
        for (auto& file : fileNames) {
            auto constellation = ConstellationFromFilePath(fmt::format("{}{}", folderPath, file));
            if (constellation) constellations.emplace_back(std::move(*constellation));
        }
        
        return constellations;
    }
}