#pragma once
#include <Engine/Graphics/RenderTexture.hpp>
#include <Engine/Graphics/Primitives.hpp>
#include <Engine/Window/View.hpp>
#include <Engine/Core/Vector2.hpp>
#include <Engine/Events/Subscribe.hpp>
#include <Engine/Events/IEventMouse.hpp>
#include <Engine/Core/Component.hpp>

struct Camera;

class SubWindow : public GraphicComponent
{
public:
	void Awake() override;
	void OnDraw(std::shared_ptr<Vertex2DArray>&, RenderStates&);
	void OnDraft(Draft&);
	void OnDestroy() override;

	std::shared_ptr<RenderTexture> renderTexture;
	//SubWindow();

	//bool Draw(std::shared_ptr<Window> target = nullptr) const;

	//virtual void Resize(Vector2i newSize) override;

	//void SetPosition(Vector2i const& p);
	//Vector2i GetPosition() const;

	//static inline std::list<SubWindow*> allOpenedSubWindows;

	//bool ContainsPoint(Vector2 point) const;
	//std::shared_ptr<Camera> GetCamera();

//private:
//	std::list<SubWindow*>::iterator it;
//	Vector2i pos;
//	Vertex2DArray va{ 4, PrimitiveType::TriangleFan };
//	mutable View2D view;
//
//	Subscribe subWindow_sub;
//	void OnMousePress(MouseData);
//
	CLASSREGISTER1(SubWindow)
	DEFINEVAR(SubWindow, renderTexture)
	CLASSREGISTER2(SubWindow)
};

//class SubWindow : public RenderTexture, public GraphicComponent
//{
//public:
//
//	void Awake() override;
//	void OnDraw(std::shared_ptr<Vertex2DArray>&, RenderStates&);
//	void OnDraft(Draft&);						
//	void OnDestroy() override;
//	
//	SubWindow();
//
//
//	bool Draw(std::shared_ptr<Window> target = nullptr) const;
//
//	virtual void Resize(Vector2i newSize) override;
//
//	void SetPosition(Vector2i const& p);
//	Vector2i GetPosition() const;
//
//	static inline std::list<SubWindow*> allOpenedSubWindows;
//
//	bool ContainsPoint(Vector2 point) const;
//	std::shared_ptr<Camera> GetCamera();
//
//private:
//	std::list<SubWindow*>::iterator it;
//	Vector2i pos;
//	Vertex2DArray va{4, PrimitiveType::TriangleFan };
//	mutable View2D view;
//
//	Subscribe subWindow_sub; 
//	void OnMousePress(MouseData);
//
//	CLASSREGISTER1(SubWindow)
//
//	DEFINEMETHOD(SubWindow, SetPosition)
//	DEFINEMETHOD(SubWindow, GetPosition)
//
//	DEFINEMETHOD(SubWindow, Resize)
//	DEFINEMETHOD(RenderTexture, GetSize)
//
//	DEFINEVARSETTERGETTER(SubWindow, pos, SetPosition, GetPosition)
//	DEFINEVARSETTERGETTER(SubWindow, size, Resize, GetSize)
//
//	//DEFINEVAR(Transform, anchor)
//	//DEFINEVAR(Transform, pivot)
//	//DEFINEVAR(Transform, rotation)
//	CLASSREGISTER2(SubWindow)
//};

