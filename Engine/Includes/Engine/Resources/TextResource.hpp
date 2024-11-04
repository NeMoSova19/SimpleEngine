#pragma once
#include <Engine/Resources/Resource.hpp>
#include <string>
#include <nlohmann/json.hpp>
#include <Yaml/node.hpp>
#include <INI/ini.h>

class TextResource : public Resource {
public:
    std::string data;

    bool Load(const std::filesystem::path& path) override;

    bool Save(const std::filesystem::path& path) override;

    void Release() override;

    //std::shared_ptr<Resource> Clone() const override;

};

class JsonResource : public Resource {
public:
    nlohmann::json data;

    bool Load(const std::filesystem::path& path) override;

    bool Save(const std::filesystem::path& path) override;

    void Release() override;

    //std::shared_ptr<Resource> Clone() const override;

};

class YamlResource : public Resource {
public:
    fkyaml::node data;

    bool Load(const std::filesystem::path& path) override;

    bool Save(const std::filesystem::path& path) override;

    void Release() override;

    //std::shared_ptr<Resource> Clone() const override;

};

class IniResource : public Resource {
public:
    ini::File data;

    bool Load(const std::filesystem::path& path) override;

    bool Save(const std::filesystem::path& path) override;

    void Release() override;

    //std::shared_ptr<Resource> Clone() const override;

};

