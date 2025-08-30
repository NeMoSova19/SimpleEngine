#pragma once
#include <Engine/Core/ITransform.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Core/Component.hpp>
#include <Engine/Window/Window.hpp>
#include <Engine/Window/SubWindow.hpp>
#include <ImGUI/ImGUI.hpp>
#include <Engine/Events/IEventMouse.hpp>
#include <Engine/Events/IEventKeyboard.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <Engine/Graphics/RenderStates.hpp>
#include <stack>
#include <Engine/Window/View2D.hpp>
#include <Engine/Window/View3D.hpp>
#include <Engine/Events/Subscribe.hpp>

struct EditorCamera;

struct ObjectTransformer {

	typedef uint8_t Axes;
	enum class Axis : Axes
	{
		O = 0b0000,
		X = 0b0011,
		Y = 0b0101,
		Z = 0b1001,
	};

	void OnClickOnViewport(MouseData md);

	void OnMoveMouse(MouseData md, bool viewport_contains_pointer);

	std::weak_ptr<EditorCamera> cam;

	Axes axes_selected{ 0U };

	Vector3 grab_compensation;
	Vector3 plane_normal;
	Vector3 plane_pos;
	Vector3 obj_start_pos;


	static inline constexpr float axis_camera_scale = 0.03f;
	static inline constexpr float axis_width = 30.f;
	static inline constexpr float axis_length = 200.f;;
	static inline constexpr float axis_width_2 = axis_width / 2.f;
};

ObjectTransformer::Axes operator | (ObjectTransformer::Axis left, ObjectTransformer::Axis right);
ObjectTransformer::Axes operator | (ObjectTransformer::Axes left, ObjectTransformer::Axis right);

struct EditorCamera : public virtual GraphicComponent
{
	friend ObjectTransformer;

	void Update() override;

	void OnMouseButton(MouseData md);

	void OnMouseMove(MouseData md);

	void OnMouseWheel(MouseData md);

	//void OnMousePress(MouseData md);

	void OnKeyboardKeyPress(KeysData md);

	void OnGUI() override;

	// Инициализация камеры
	void Awake() override;

	// Удаление камеры из списка
	void OnDestroy() override;

	Vector3 TranslateUIPoint2WorldVector(Vector2 point);

	// Преобразуем мировые координаты в экранные
	Vector2 WorldToScreen(const Vector2& worldPos) const;
	Vector2 WorldToScreen3D(const Vector3& worldPos) const;

	// Преобразуем экранные координаты в мировые
	Vector2 ScreenToWorld(const Vector2& screenPos) const;
	Vector3 ScreenToWorld3D(const Vector2& screenPos) const;

	Vector2 NormalizePointOnScreen(const Vector2& screenPos) const;

	void SetHeight(float height);

	void SetScale(float _scale);

	static std::shared_ptr<EditorCamera> GetActiveCamera();
	View2D GetView();
	View3D GetView3D();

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

	void TurnOn2d();
	void TurnOn3d();

	//void SetRenderTarget(RenderTarget* rt) {
	//	renderTarget = rt;
	//}

	void SetGridVisible(bool _b = true) {
		gridVisible = _b;
	}

	std::weak_ptr<GameObject> target;

private:
	Subscribe camera_sub;
	ObjectTransformer objectTransformer;
	
	View2D view2d;
	View3D view3d;
	bool viewIs2d = true;

	float speed = 100.f;

	int16_t depth = 0.0f;
	bool gridVisible{ false };
	//RGBA bgColor{ 80 / 250.f, 120 / 250.f, 177 / 250.f };
	RGBA bgColor{ 0.f, 0.f, 0.f, 1.f };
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

	void Draw(std::shared_ptr<Vertex2DArray> const& va, RenderStates rs);
	void Draw(std::shared_ptr<Vertex3DArray> const& va, RenderStates rs);
	void DrawDraft(Draft const& draft);

	void DrawControls();

	void  SetterHeight(float h);
	float GetterHeight();

	void  SetterRotation(float r);
	float GetterRotation();

	void  SetterScale(float s);
	float GetterScale();

	//void  SetterRenderTarget(std::shared_ptr<RenderTexture> rt);
	//float GetterRenderTarget();

	CLASSREGISTER1(EditorCamera)
		ADDBASES(GraphicComponent)

		DEFINEMETHOD(SetterHeight)
		DEFINEMETHOD(GetterHeight)
		DEFINEMETHOD(SetterRotation)
		DEFINEMETHOD(GetterRotation)
		DEFINEMETHOD(SetterScale)
		DEFINEMETHOD(GetterScale)
		//DEFINEMETHOD(SetterRenderTarget)
		//DEFINEMETHOD(GetterRenderTarget)

		DEFINEVAR(renderTarget)

		DEFINESTATICVARSETTERGETTER(height, SetterHeight, GetterHeight)
		DEFINESTATICVARSETTERGETTER(rotation, SetterRotation, GetterRotation)
		DEFINESTATICVARSETTERGETTER(scale, SetterScale, GetterScale)
		//DEFINESTATICVARSETTERGETTER(targetToDraw, SetterRenderTarget, GetterRenderTarget)

		DEFINEVAR(target)
		DEFINEVAR(depth)
		DEFINEVAR(bgColor)
		DEFINEVAR(gridVisible)
		CLASSREGISTER2
};