//#pragma once
//#include <Engine/Core/ITransform.hpp>
//#include <Engine/Core/GameObject.hpp>
//#include <Engine/Core/Component.hpp>
//#include <Engine/Window/Window.hpp>
//#include <Engine/Window/SubWindow.hpp>
//#include <ImGUI/ImGUI.hpp>
//
////#ifdef SIMPLE_EDITOR
////#include <Engine/Events/IEventMouse.hpp>
////#endif
//
//#include <glm/gtc/type_ptr.hpp>
//#include <Engine/Graphics/RenderStates.hpp>
//#include <stack>
//#include <Engine/Window/View2D.hpp>
//#include <Engine/Events/Subscribe.hpp>
//
//#include <Engine/Core/CameraBase.hpp>
//
//struct ENGINE_API Camera : public CameraBase
//{
//	void Update() override;
//
////#ifdef SIMPLE_EDITOR
////private:
////	//Subscribe camera_sub;
////
////public:
////	void OnMouseMove(MouseData md);
////
////	void OnMouseWheel(MouseData md);
////
//	void OnDraft(Draft&) override;
////#endif
//
//	//void OnEditable(EditData ed) override;
//
//	// Инициализация камеры
//	void Awake() override;
//
//	// Удаление камеры из списка
//	void OnDestroy() override;
//
//	// Преобразуем мировые координаты в экранные с использованием sf::View напрямую
//	Vector2 WorldToScreen(const Vector2& worldPos) const;
//
//	// Преобразуем экранные координаты в мировые с использованием sf::View напрямую
//	Vector2 ScreenToWorld(const Vector2& screenPos) const;
//	
//	Vector2 NormalizePointOnScreen(const Vector2& screenPos) const;
//
//	void SetHeight(float height);
//
//	void SetScale(float _scale);
//
//	static std::shared_ptr<Camera> GetActiveCamera();
//	View2D GetView();
//
//	void SetBgColor(RGBA col) {
//		bgColor = col;
//	}
//
//	//Vector2 GetTopLeft() const;
//	//Vector2 GetBottomRight() const;
//
//	//float GetTop() const;
//	//float GetBottom() const;
//	//float GetLeft() const;
//	//float GetRight() const;
//
//	// Рендер сцены через текущую камеру
//	void Render();
//
//	static void RenderAll();
//
//	static std::shared_ptr<Camera> GetActiveCameraContainingPoint(Vector2 point);
//
//	static std::shared_ptr<Camera> GetCameraOnRenderTarget(std::shared_ptr<RenderTarget> target);
//	static std::list<std::shared_ptr<Camera>> GetCamerasOnRenderTarget(std::shared_ptr<RenderTarget> target);
//
//	void SetDepth(int16_t d) {
//		depth = d;
//	}
//
//	//void SetRenderTarget(RenderTarget* rt) {
//	//	renderTarget = rt;
//	//}
//
//	void SetGridVisible(bool _b = true) {
//		gridVisible = _b;
//	}
//
//	std::weak_ptr<GameObject> target;
//
//private:
//	View2D view;
//	int16_t depth = 0.0f;
//	bool gridVisible{ false };
//	RGBA bgColor{ 0.27451f, 0.39216f, 0.64f, 1.0f };
//	bool cameraGrabbed{ false };
//	//std::shared_ptr<RenderTarget> renderTarget{ Window::allOpenedWindows.back()->GetSharedPtr<RenderTarget>() };
//	std::shared_ptr<RenderTarget> renderTarget{ FileObject::LoadFileObject<RenderTexture>("Assets/RenderTextures/ViewPort.rtex")};
//
//	Vector2 oldPos{ 0 };
//	Vector2i oldSize{ 0 };
//
//	std::list<Camera*>::iterator index;
//	static inline std::list<Camera*> instances;
//
//	static inline float height{ 0 };	// not used in code but used in reflection
//	static inline float rotation{ 0 };	// not used in code but used in reflection
//	static inline float scale{ 0 };		// not used in code but used in reflection
//	//static inline std::shared_ptr<RenderTexture> targetToDraw{ nullptr };
//
//	//void Draw(std::shared_ptr<Vertex2DArray> const& va, RenderStates rs);
//
//	void DrawDraft(Draft const& draft);
//
//	static inline std::stack<Rect> MaskStack;
//
//	void  SetterHeight(float h);
//	float GetterHeight();
//
//	void  SetterRotation(float r);
//	float GetterRotation();
//
//	void  SetterScale(float s);
//	float GetterScale();
//
//	//void  SetterRenderTarget(std::shared_ptr<RenderTexture> rt);
//	//float GetterRenderTarget();
//
//	CLASSREGISTER1(Camera)
//		PATHFORCOMPONENT("Camera/")
//		ADDBASES(GraphicComponent)
//		//type->methods2["SetScale"] = [](Object* ptr) 
//		//{
//		//	return ::Function::GetFunction(&Camera::SetScale, dynamic_cast<Camera*>(ptr));
//		//};
//
//		DEFINEMETHOD(SetterHeight)
//		DEFINEMETHOD(GetterHeight)
//
//		DEFINEMETHOD(SetterRotation)
//		DEFINEMETHOD(GetterRotation)
//
//		DEFINEMETHOD(SetterScale)
//		DEFINEMETHOD(GetterScale)
//
//		//DEFINEMETHOD(Camera, SetterRenderTarget)
//		//DEFINEMETHOD(Camera, GetterRenderTarget)
//
//		DEFINEVAR( renderTarget)
//
//		DEFINESTATICVARSETTERGETTER(height, SetterHeight, GetterHeight)
//		DEFINESTATICVARSETTERGETTER(rotation, SetterRotation, GetterRotation)
//		DEFINESTATICVARSETTERGETTER(scale, SetterScale, GetterScale)
//		//DEFINESTATICVARSETTERGETTER(Camera, targetToDraw, SetterRenderTarget, GetterRenderTarget)
//
//		DEFINEVAR(target)
//		DEFINEVAR(depth)
//		DEFINEVAR(bgColor)
//		DEFINEVAR(gridVisible)
//		CLASSREGISTER2
//};