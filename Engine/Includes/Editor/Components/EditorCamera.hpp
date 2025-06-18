#pragma once
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Core/Component.hpp>
#include <Engine/Window/Window.hpp>
#include <Engine/Window/SubWindow.hpp>
#include <ImGUI/ImGUI.hpp>
#include <Engine/Events/IEventMouse.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <Engine/Graphics/RenderStates.hpp>
#include <stack>
#include <Engine/Window/View.hpp>
#include <Engine/Events/Subscribe.hpp>


struct EditorCamera : public virtual GraphicComponent
{
	void Update() override;

	void OnMouseButton(MouseData md);

	void OnMouseMove(MouseData md);

	void OnMouseWheel(MouseData md);

	void OnGUI() override;

	// Инициализация камеры
	void Awake() override;

	// Удаление камеры из списка
	void OnDestroy() override;

	// Преобразуем мировые координаты в экранные с использованием sf::View напрямую
	Vector2 WorldToScreen(const Vector2& worldPos) const;

	// Преобразуем экранные координаты в мировые с использованием sf::View напрямую
	Vector2 ScreenToWorld(const Vector2& screenPos) const;

	Vector2 NormalizePointOnScreen(const Vector2& screenPos) const;

	void SetHeight(float height);

	void SetScale(float _scale);

	static std::shared_ptr<EditorCamera> GetActiveCamera();
	View2D GetView();

	static void GoToObject(std::shared_ptr<GameObject> obj);

	void SetBgColor(RGBA col) {
		bgColor = col;
	}

	//Vector2 GetTopLeft() const;
	//Vector2 GetBottomRight() const;

	//float GetTop() const;
	//float GetBottom() const;
	//float GetLeft() const;
	//float GetRight() const;

	// Рендер сцены через текущую камеру
	void Render();

	static void RenderAll();

	static std::shared_ptr<EditorCamera> GetActiveCameraContainingPoint(Vector2 point);

	static std::shared_ptr<EditorCamera> GetCameraOnRenderTarget(std::shared_ptr<RenderTarget> target);
	static std::list<std::shared_ptr<EditorCamera>> GetCamerasOnRenderTarget(std::shared_ptr<RenderTarget> target);

	void SetDepth(int16_t d) {
		depth = d;
	}

	//void SetRenderTarget(RenderTarget* rt) {
	//	renderTarget = rt;
	//}

	void SetGridVisible(bool _b = true) {
		gridVisible = _b;
	}

	std::weak_ptr<GameObject> target;

private:
	Subscribe camera_sub;
	View2D view;
	int16_t depth = 0.0f;
	bool gridVisible{ false };
	RGBA bgColor{ 80 / 250.f, 120 / 250.f, 177 / 250.f };
	bool cameraGrabbed{ false };
	std::shared_ptr<RenderTexture> renderTarget{ RenderTexture::Create() };
	
	Vector2 imagePos;
	Vector2 imageSize;

	bool is_active_window{ false };

	Vector2 oldPos{ 0 };
	Vector2i oldSize{ 0 };

	std::list<EditorCamera*>::iterator index;
	static inline std::list<EditorCamera*> instances;

	static inline float height{ 0 };	// not used in code but used in reflection
	static inline float rotation{ 0 };	// not used in code but used in reflection
	static inline float scale{ 0 };		// not used in code but used in reflection
	//static inline std::shared_ptr<RenderTexture> targetToDraw{ nullptr };

	void Draw(std::shared_ptr<Vertex2DArray> const& va, RenderStates rs);
	void DrawDraft(Draft const& draft) ;

	static inline std::stack<Rect> MaskStack;

	void  SetterHeight(float h);
	float GetterHeight();

	void  SetterRotation(float r);
	float GetterRotation();

	void  SetterScale(float s);
	float GetterScale();

	//void  SetterRenderTarget(std::shared_ptr<RenderTexture> rt);
	//float GetterRenderTarget();

	CLASSREGISTER1(EditorCamera)
		ADDBASES(EditorCamera, GraphicComponent)
		//type->methods2["SetScale"] = [](Object* ptr) 
		//{
		//	return ::Function::GetFunction(&Camera::SetScale, dynamic_cast<Camera*>(ptr));
		//};

		DEFINEMETHOD(EditorCamera, SetterHeight)
		DEFINEMETHOD(EditorCamera, GetterHeight)

		DEFINEMETHOD(EditorCamera, SetterRotation)
		DEFINEMETHOD(EditorCamera, GetterRotation)

		DEFINEMETHOD(EditorCamera, SetterScale)
		DEFINEMETHOD(EditorCamera, GetterScale)

		//DEFINEMETHOD(Camera, SetterRenderTarget)
		//DEFINEMETHOD(Camera, GetterRenderTarget)

		DEFINEVAR(EditorCamera, renderTarget)

		DEFINESTATICVARSETTERGETTER(EditorCamera, height, SetterHeight, GetterHeight)
		DEFINESTATICVARSETTERGETTER(EditorCamera, rotation, SetterRotation, GetterRotation)
		DEFINESTATICVARSETTERGETTER(EditorCamera, scale, SetterScale, GetterScale)
		//DEFINESTATICVARSETTERGETTER(Camera, targetToDraw, SetterRenderTarget, GetterRenderTarget)

		DEFINEVAR(EditorCamera, target)
		DEFINEVAR(EditorCamera, depth)
		DEFINEVAR(EditorCamera, bgColor)
		DEFINEVAR(EditorCamera, gridVisible)
		CLASSREGISTER2(EditorCamera)
};