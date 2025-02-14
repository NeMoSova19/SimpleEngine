#pragma once
#include <Engine/System/PerformanceProfiler.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Events/IEventOnEditable.hpp>
#include <Engine/Events/IEventWindow.hpp>
#include <Engine/Events/IEventMouse.hpp>
#include <Engine/System/GameObject.hpp>
#include <Engine/System/Component.hpp>
#include <Engine/Window/Windower.hpp>
#include <ImGUI/ImGUI.hpp>
#include <set>

struct Camera : public virtual GraphicComponent,
	virtual ITransformEditableHandler,
	virtual IWindowResizedHandler,
	virtual IMouseWheelHandler,
	virtual IMouseMoveHandler
{
	void Update() override;

	void FixedUpdate() override;

	void OnMouseMove(MouseData md) override;

	void OnMouseWheel(MouseData md) override;

	// Инициализация камеры
	void Awake() override;

	// Удаление камеры из списка
	void OnDestroy() override;

	// Унаследовано через ITransformEditableHandler
	void OnEditable(EditData) override;

	// отрисовка
	void OnDraft(Draft&) override;

	// Унаследовано через IWindowResizedHandler
	void OnWindowResized(Vector2 prevSize, Vector2 newSize) override;

	// Преобразуем мировые координаты в экранные с использованием sf::View напрямую
	Vector2 WorldToScreen(const Vector2& worldPos) const {
		renderTarget->setView(view);
		auto res = renderTarget->mapCoordsToPixel(worldPos);
		renderTarget->setView(renderTarget->getDefaultView());
		return res;
	}

	// Преобразуем экранные координаты в мировые с использованием sf::View напрямую
	Vector2 ScreenToWorld(const Vector2& screenPos) const {
		renderTarget->setView(view);
		auto res = renderTarget->mapPixelToCoords(screenPos);
		renderTarget->setView(renderTarget->getDefaultView());
		return res;
	}

	// Установка области экрана для камеры
	void SetViewport(float x, float y, float w, float h) {
		view_x = x; 
		view_y = y; 
		view_w = w; 
		view_h = h;
		//view.setViewport({ view_x, view_y, view_w, view_h });
	}

	void SetHeight(float _height) {
		this->height = _height;

		//view.setSize(size.x * scale, size.y * scale);
		//view.setViewport({ view_x, view_y, view_w, view_h });
	}

	void SetScale(float _scale) {
		if (_scale < 0.01f) _scale = 0.01f;
		this->scale = _scale;
		
		//view.setSize(size.x * scale, size.y * scale);
		//view.setViewport({ view_x, view_y, view_w, view_h });
	}

	//void SetCameraActive(bool b) {
	//	isActiveCamera = b;
	//}

	void SetBgColor(RGBA col) {
		bgColor = col;
	}

	Vector2 GetTopLeft() const;
	Vector2 GetBottomRight() const;

	float GetTop() const;
	float GetBottom() const;
	float GetLeft() const;
	float GetRight() const;

	// Рендер сцены через текущую камеру
	void Render();

	static void RenderAll();

	static std::shared_ptr<Camera> GetActiveCameraContainingPoint(Vector2 point);

	void SetRenderTarget(sf::RenderTarget* rt) {
		renderTarget = rt;
	}

	void SetGridVisible(bool _b = true) {
		gridVisible = _b;
	}

	std::shared_ptr<GameObject> target{ nullptr };
private: // Свойства камеры


	// Свойство активности камеры: будет ли она использоваться для рендеринга
	//bool isActiveCamera = true;

	//
	float height{ 1000 };
	float rotation{ 0 };

	// Размеры камеры (ширина и высота области видимости)
	// Vector2 size{ 800,800 };
	
	//
	bool gridVisible{ false };

	//
	float
		view_x{ 0.f },
		view_y{ 0.f },
		view_w{ 1.f },
		view_h{ 1.f };

	// Увеличение/уменьшение масштаба
	float scale = 1.0f;

	// Камера с меньшей глубиной рендерятся первой depth = [-127..127]
	int16_t depth = 0.0f;

	// Основной объект SFML для камеры
	sf::View view;

	//
	sf::RenderTarget* renderTarget = Windower::GetViewPortPtr();

	// Статический вектор для хранения всех камер
	static inline std::vector<std::weak_ptr<Camera>> instances;

	// Индекс камеры в списке для быстрого удаления
	size_t index;

	//
	RGBA bgColor{ 80, 120, 177 };

	bool isShaderLoaded{ false };

private:
	
	void Draw(sf::VertexArray const& va, RenderStates rs)
	{
		if (!rs.shader) {
			rs.shader = &shader;
		}

		rs.shader->setUniform("hasTexture", (bool)rs.texture);

		if (MaskStack.empty()) {
			rs.shader->setUniform("useMask", false);
		}
		else {
			rs.shader->setUniform("useMask", true);
			sf::FloatRect ir(MaskStack.top());
			sf::Vector2i p = ScreenToWorld({ ir.left, ir.top });
			sf::Glsl::Vec4 vec4(p.x, renderTarget->getSize().y - p.y, ir.width, ir.height);
			rs.shader->setUniform("mask", vec4);
		}

		sf::RenderStates _rs;
		_rs.texture = rs.texture;
		_rs.shader = rs.shader;
		renderTarget->draw(va, _rs);
	}

	void DrawDraft(Draft const& draft)
	{
		sf::RenderStates _rs;
		_rs.shader = sf::RenderStates::Default.shader;

		for (auto& frame : draft.Iterate()) {
			if (frame.texture) {
				_rs.texture = frame.texture;
			}
			else {
				_rs.texture = sf::RenderStates::Default.texture;
			}

			renderTarget->draw(frame.va, _rs);
		}
	}

	static inline sf::Shader shader;
	static inline std::stack<sf::FloatRect> MaskStack;

	CLASSREGISTER1(Camera)
		ADDBASE(GraphicComponent)
		type->methods2["SetScale"] = [](Object* ptr) 
		{
			return ::Function::GetFunction(&Camera::SetScale, dynamic_cast<Camera*>(ptr));
		};


		DEFINEVAR(Camera, target)
		DEFINEVAR(Camera, height)
		DEFINEVAR(Camera, rotation)

		DEFINEVAR(Camera, scale)
		DEFINEVAR(Camera, view_x)
		DEFINEVAR(Camera, view_y)
		DEFINEVAR(Camera, view_w)
		DEFINEVAR(Camera, view_h)
		DEFINEVAR(Camera, depth)
		DEFINEVAR(Camera, bgColor)
		DEFINEVAR(Camera, gridVisible)
		CLASSREGISTER2()  
};