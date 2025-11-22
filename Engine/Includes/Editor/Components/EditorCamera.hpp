#pragma once
#include <Engine/Serialization/Defines.hpp>
#include <Engine/Events/IEventKeyboard.hpp>
#include <Engine/Events/IEventMouse.hpp>
#include <Engine/Core/Component.hpp>
#include <Engine/Input/DualSense.hpp>
#include <Engine/Window/View2D.hpp>
#include <Engine/Window/View3D.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <ImGUI/ImGUI.hpp>

#include <Engine/Core/CameraBase.hpp>
#include <Editor/Settings.hpp>

struct EditorCamera;
struct RenderStates;
struct GameObject;
struct Shader;

class RenderTexture;
class RenderTarget;

//struct DepthBuffer {
//	GLuint depthTex{ 0 };
//	GLuint fbo{ 0 };
//	GLsizei width{ 0 }, height{ 0 };
//	std::shared_ptr<Shader> shader{ Shader::LoadFileObject<Shader>(L"external\\local-path") };
//
//	DepthBuffer(GLsizei width, GLsizei height);
//
//	void Resize(GLsizei width, GLsizei height);
//
//	void Update(GLuint tex);
//
//	void Draw(std::shared_ptr<RenderTexture> renderTarget);
//};

struct EDITOR_API ObjectTransformer {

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
	float obj_start_rotation;


	static inline constexpr float axis_camera_scale = 0.03f;
	static inline constexpr float axis_width = 30.f;
	static inline constexpr float axis_length = 200.f;;
	static inline constexpr float axis_width_2 = axis_width / 2.f;
};

ObjectTransformer::Axes operator | (ObjectTransformer::Axis left, ObjectTransformer::Axis right);
ObjectTransformer::Axes operator | (ObjectTransformer::Axes left, ObjectTransformer::Axis right);

struct EDITOR_API EditorCamera : public CameraBase
{
	friend ObjectTransformer;

	EditorCamera();

	void Awake() override;

	void OnGUI() override;
	
	void Update() override;

	void OnDestroy() override;
	
	void OnMouseMove(MouseData md);
	void OnMouseWheel(MouseData md);
	void OnMouseButton(MouseData md);

	void OnKeyboardKeyClick(KeyData md);
	void OnKeyboardKeyPress(KeysData md);
	
	void OnControllerStick(DualSenseManager::StickData sd);
	void OnControllerTrigger(DualSenseManager::TriggerData td);


	// === Mouse <=> World ===
	Vector3 TranslateUIPoint2WorldVector(Vector2 point);

	Vector2 WorldToScreen(const Vector2& worldPos) const;
	Vector2 WorldToScreen3D(const Vector3& worldPos) const;

	Vector2 ScreenToWorld(const Vector2& screenPos) const;
	Vector3 ScreenToWorld3D(const Vector2& screenPos) const;

	Vector2 NormalizePointOnScreen(const Vector2& screenPos) const;

	// === Movement ===
	void GoToObject(std::shared_ptr<GameObject> obj);


	// === Render ===
	void Render();
	//static void RenderAll();


	// === SET ===
	//void SetDepth(int16_t d);
	//void SetBgColor(RGBA col);
	void SetScale(float _scale);
	void SetHeight(float height);
	//void SetGridVisible(bool _b = true);

	void TurnOnOrthographic();
	void TurnOnPerspective();

	void TurnOn2d();
	void TurnOn3d();
	

	// === GET ===
	View GetView() const;
	//static std::shared_ptr<EditorCamera> GetActiveCamera();
	static std::shared_ptr<EditorCamera> GetActiveCameraContainingPoint(Vector2 point);
	static std::shared_ptr<EditorCamera> GetCameraOnRenderTarget(std::shared_ptr<RenderTarget> target);
	static std::list<std::shared_ptr<EditorCamera>> GetCamerasOnRenderTarget(std::shared_ptr<RenderTarget> target);

	// === Target ===
	std::weak_ptr<GameObject> target;

private:
	Subscribe camera_sub;
	ObjectTransformer objectTransformer;
	View view;
	//View2D view2d;
	//View3D view3d;
	//bool viewIs2d = true;
	//DepthBuffer db{1, 1};

	//int16_t depth = 0.0f;
	//bool gridVisible{ false };
	//RGBA bgColor{ 0.f, 0.f, 0.f, 1.f };
	bool cameraGrabbed{ false };
	//std::shared_ptr<RenderTexture> renderTarget;
	
	Vector2 imagePos;
	Vector2 imageSize;

	bool is_active_window{ false };
	//bool isOrbitCamera{ false };

	Vector2 oldPos{ 0 };
	Vector2i oldSize{ 0 };

	static inline int editorCamera_i{ 0 }; // выбор типа редактирования
	static inline float flightSpeed{ 10.f };

	//std::list<EditorCamera*>::iterator index;
	//static inline std::list<EditorCamera*> instances;

	static inline float height{ 0 };	// not used in code but used in reflection
	static inline float rotation{ 0 };	// not used in code but used in reflection
	static inline float scale{ 0 };		// not used in code but used in reflection

	//void Draw(std::shared_ptr<Vertex2DArray> const& va, RenderStates rs);
	//void Draw(std::shared_ptr<Vertex3DArray> const& va, RenderStates rs);
	void Draw(std::shared_ptr<VertexAdvanced> const& va, RenderStates rs);
	//void DrawOutline(std::shared_ptr<Vertex3DArray> const& va, RenderStates rs);
	void DrawDraft(Draft const& draft);
	void DrawDraft();

	void DrawControls();

	void  SetterHeight(float h);
	float GetterHeight();

	void  SetterRotation(float r);
	float GetterRotation();

	void  SetterScale(float s);
	float GetterScale();

	//void  SetterRenderTarget(std::shared_ptr<RenderTexture> rt);
	//float GetterRenderTarget();

	CLASSREGISTER1HPP(EditorCamera)
	CLASSREGISTER2HPP

	//CLASSREGISTER1(EditorCamera)
	//	ADDBASES(GraphicComponent)
	//
	//	DEFINEMETHOD(SetterHeight)
	//	DEFINEMETHOD(GetterHeight)
	//	DEFINEMETHOD(SetterRotation)
	//	DEFINEMETHOD(GetterRotation)
	//	DEFINEMETHOD(SetterScale)
	//	DEFINEMETHOD(GetterScale)
	//	//DEFINEMETHOD(SetterRenderTarget)
	//	//DEFINEMETHOD(GetterRenderTarget)
	//
	//	DEFINEVAR(renderTarget)
	//
	//	DEFINESTATICVARSETTERGETTER(height, SetterHeight, GetterHeight)
	//	DEFINESTATICVARSETTERGETTER(rotation, SetterRotation, GetterRotation)
	//	DEFINESTATICVARSETTERGETTER(scale, SetterScale, GetterScale)
	//	//DEFINESTATICVARSETTERGETTER(targetToDraw, SetterRenderTarget, GetterRenderTarget)
	//
	//	DEFINEVAR(target)
	//	DEFINEVAR(depth)
	//	DEFINEVAR(bgColor)
	//	DEFINEVAR(gridVisible)
	//	CLASSREGISTER2
};