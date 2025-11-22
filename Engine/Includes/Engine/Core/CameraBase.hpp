#pragma once
#include <Engine/Core/Component.hpp>

class RenderTexture;

struct ENGINE_API CameraBase: public virtual GraphicComponent
{
	CameraBase();

	void Awake() override;

	void OnGUI() override;

	void Update() override;

	void OnDestroy() override;

	// === Render ===
	virtual void Render() = 0;
	static void RenderAll();

	// === SET ===
	void SetDepth(int16_t d);
	void SetBgColor(RGBA col);
	void SetGridVisible(bool _b = true);
	void SetRenderTarget(std::shared_ptr<RenderTexture> rt);
	//void SetScale(float _scale);
	//void SetHeight(float height);

	// === GET ===
	//View2D GetView();
	//View3D GetView3D();
	static std::shared_ptr<CameraBase> GetActiveCamera();
	static std::vector<std::shared_ptr<CameraBase>> GetActiveCameras();
	//static std::shared_ptr<EditorCamera> GetActiveCameraContainingPoint(Vector2 point);
	//static std::shared_ptr<EditorCamera> GetCameraOnRenderTarget(std::shared_ptr<RenderTarget> target);
	//static std::list<std::shared_ptr<EditorCamera>> GetCamerasOnRenderTarget(std::shared_ptr<RenderTarget> target);

	virtual Vector2 WorldToScreen(const Vector2& worldPos) const = 0;
	virtual Vector2 WorldToScreen3D(const Vector3& worldPos) const = 0;

	virtual Vector2 ScreenToWorld(const Vector2& screenPos) const = 0;
	virtual Vector3 ScreenToWorld3D(const Vector2& screenPos) const = 0;

protected:
	//View2D view2d;
	//View3D view3d;
	//bool viewIs2d = true;

	int16_t depth = 0.0f; // слой камеры
	bool gridVisible{ false }; // видимость сетки
	RGBA bgColor{ 0.f, 0.f, 0.f, 1.f }; // цвет фона камеры
	std::shared_ptr<RenderTexture> renderTarget; // текстура на которую идет рендер
	//bool cameraGrabbed{ false };

	bool isOrbitCamera{ false };

	//Vector2 oldPos{ 0 };
	//Vector2i oldSize{ 0 };

	//static inline int editorCamera_i{ 0 }; // выбор типа редактирования
	//static inline float flightSpeed{ 10.f };

	std::list<CameraBase*>::iterator index;
	static inline std::list<CameraBase*> instances;
};

