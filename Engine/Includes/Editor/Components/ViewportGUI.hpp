#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Serialization/Object.hpp>
#include <Engine/Graphics/RenderTexture.hpp>
#include <Editor/Settings.hpp>

struct EDITOR_API ViewportGUI : public virtual GraphicComponent {
	void Awake() override;
	void OnGUI() override;
	void OnDestroy() override;

	bool ContainsPoint(Vector2 point) const;
	Vector2 GetPosition() const;
	Vector2 GetSize() const;

	std::shared_ptr<RenderTarget> renderTarget{ FileObject::LoadFileObject<RenderTexture>("Assets/RenderTextures/ViewPort.rtex") };

	static inline std::list<ViewportGUI*> allOpenedViewports;
	std::list<ViewportGUI*>::iterator it;

private:
	Vector2 imagePos;
	size_t ind;
	
	CLASSREGISTER1(ViewportGUI)
	DEFINEVAR(renderTarget)
	CLASSREGISTER2
};
