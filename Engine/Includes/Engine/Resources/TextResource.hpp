#pragma once
#include <Engine/Resources/Resource.hpp>
#include <string>
#include <nlohmann/json.hpp>
#include <Yaml/node.hpp>
#include <INI/ini.h>

class TextResource : public Resource {
public:
    std::string data;

    void Load(const std::filesystem::path& path) override;

    void Save(const std::filesystem::path& path) override;

    void Release() override;

    //std::shared_ptr<Resource> Clone() const override;

};

class JsonResource : public Resource {
public:
    nlohmann::json data;

    void Load(const std::filesystem::path& path) override;

    void Save(const std::filesystem::path& path) override;

    void Release() override;

    //std::shared_ptr<Resource> Clone() const override;

};

class YamlResource : public Resource {
public:
    fkyaml::node data;

    void Load(const std::filesystem::path& path) override;

    void Save(const std::filesystem::path& path) override;

    void Release() override;

    //std::shared_ptr<Resource> Clone() const override;

};

class IniResource : public Resource {
public:
    ini::File data;

    void Load(const std::filesystem::path& path) override;

    void Save(const std::filesystem::path& path) override;

    void Release() override;

    //std::shared_ptr<Resource> Clone() const override;

};

