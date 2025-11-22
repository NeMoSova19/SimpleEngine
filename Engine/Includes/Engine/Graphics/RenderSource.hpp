#pragma once
#include <Engine/Core/Color.hpp>
#include <Engine/Core/Vector2.hpp>
#include <Engine/Settings.hpp>

class ENGINE_API RenderSource : public virtual SharedObject_{
public:
    RenderSource() = default;
    RenderSource(RenderSource&&) noexcept = default;

    virtual ~RenderSource() = default;

    // Запрещаем копирование
    RenderSource(const RenderSource&) = delete;
    RenderSource& operator= (const RenderSource&) = delete;

    virtual constexpr Vector2i GetSize() const = 0;

    virtual bool Bind(bool active = true) const = 0;

    unsigned int GetHandle() const;

protected:
    union
    {
        unsigned int id{ 0 };
        unsigned int texture;
    };
};

