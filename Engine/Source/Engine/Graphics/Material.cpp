#include <Engine/Graphics/Material.hpp>

void Material::Bind()
{
}

std::shared_ptr<Shader> Material::Create()
{
    return std::shared_ptr<Shader>();
}

void Material::LoadFromFile()
{
}

void Material::SaveToFile(std::ofstream&)
{
}
