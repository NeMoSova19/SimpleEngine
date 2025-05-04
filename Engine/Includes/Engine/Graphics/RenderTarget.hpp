#pragma once
#include <Engine/Graphics/RenderSource.hpp>
#include <Engine/Window/Viewport.hpp>

class RenderTarget : public RenderSource, public Object {
public:
    RenderTarget() = default;
    RenderTarget(RenderTarget&&) noexcept = default;

    virtual ~RenderTarget() = default;

    // Запрещаем копирование
    RenderTarget(const RenderTarget&) = delete;
    RenderTarget& operator= (const RenderTarget&) = delete;

    virtual bool Bind(bool active = true) const = 0;
    virtual bool BindAsRenderTarget(bool active = true) = 0;
    
    virtual Vector2i GetSize() const = 0;

    // Очистка буферов (цвет, глубина, стэнсил)
    void Clear(RGBA const& color) const;

    void SetViewport(Viewport const& view);
    void ResetViewport();
    Viewport GetViewport() const;

    //virtual Vector2 PixelToRelative(Vector2 p) = 0;
    //virtual Vector2 RelativeToPixel(Vector2 p) = 0;

protected:
    unsigned int fbo{ 0 };      // Framebuffer Object
    Viewport viewport;

    static void InspectorViewPtr(Type& var, std::string name, size_t id);

    CLASSREGISTER1(RenderTarget)
    ADDBASE(Object)
    type->inspectorViewPtr = InspectorViewPtr;
    CLASSREGISTER2()
};