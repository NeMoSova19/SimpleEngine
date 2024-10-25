#pragma once
#include <Engine/System/GameObject.hpp>
#include <Engine/System/PerformanceProfiler.hpp>
#include <Engine/System/Component.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/Logger.hpp>
#include <Engine/Events/IEventOnEditable.hpp>
#include <Engine/Events/IEventKeyboard.hpp>
#include <Engine/Events/EventController.hpp>
#include <set>
#include <Engine/Window/Windower.hpp>
#include <Engine/Components/2D/Drawers.hpp>

struct Camera : virtual Component, virtual ITransformEditableHandler, public virtual GraphicBase
{
	// Инициализация камеры
	void Awake() override;

	// Удаление камеры из списка
	void OnDestroy() override;

	// Унаследовано через ITransformEditableHandler
	void OnEditable(EditData) override;
	
	// отрисовка 1
	void OnDraw(sf::VertexArray&, RenderStates&) override;
	
	// отрисовка 2
	void OnDraft(sf::VertexArray&, RenderStates&) override;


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
		view.setViewport(sf::FloatRect(x, y, w, h));  // Устанавливаем область экрана для вида
	}

	void SetSize(uint32_t width, uint32_t height) {
		view.setSize(width, height);
		this->width = width;
		this->height = height;
	}

	void SetCameraActive(bool b) {
		isActiveCamera = b;
	}

	void SetBgColor(RGBA col) {
		bgColor = col;
	}

	// Рендер сцены через текущую камеру
	void Render() {
		PerformanceProfiler prof("Camera::Render");
		if (!isActiveCamera) return;
		sf::FloatRect rect = (sf::FloatRect)renderTarget->getViewport(view);

		sf::VertexArray vba(sf::PrimitiveType::TriangleFan, 4);

		vba[0].position = { rect.left, rect.top };
		vba[1].position = { rect.left + rect.width,rect.top };
		vba[2].position = { rect.left + rect.width,rect.top + rect.height };
		vba[3].position = { rect.left, rect.top + rect.height };

		vba[0].color = bgColor;
		vba[1].color = bgColor;
		vba[2].color = bgColor;
		vba[3].color = bgColor;

		Draw(vba, RenderStates());

		renderTarget->setView(view);

		EventController::CallComponents<GraphicBase>(GameObject::GetRoot(), true,
			[this](std::shared_ptr<GraphicBase> gb)
			{
				gb->GraphicUpdate();
				Draw(gb->va, gb->rs);
			});
		EventController::CallComponents<GraphicBase>(GameObject::GetRoot(), true,
			[this](std::shared_ptr<GraphicBase> comp)
			{
				sf::VertexArray va;
				RenderStates rs;
				comp->OnDraft(va, rs);
				Draw(va, rs);
			});
		//EventController::CallComponents<GraphicBase>(GameObject::GetRoot(), true,
		//	[this](std::shared_ptr<GraphicBase> comp)
		//	{
		//		sf::VertexArray va;
		//		RenderStates rs;
		//		comp->OnGUI(va, rs);
		//		Draw(va, rs);
		//	});

		renderTarget->setView(renderTarget->getDefaultView());
	}

	static void RenderAll() {
		std::multimap<int8_t, std::shared_ptr<Camera>> sortedCameras;

		for (auto& u : instances) {
			if (u.expired()) continue;

			auto lock = u.lock();

			if (dynamic_cast<sf::RenderWindow*>(lock.get())) {
				lock->Render();
				continue;
			}

			sortedCameras.insert({ lock->depth, lock });
		}

		for (auto& [key, value] : sortedCameras) {
			value->Render();
		}

	}

	static std::shared_ptr<Camera> GetActiveCameraContainingPoint(Vector2 point);

private: // Свойства камеры

	// Свойство активности камеры: будет ли она использоваться для рендеринга
	bool isActiveCamera = true;

	// Размеры камеры (ширина и высота области видимости)
	uint32_t width = 800, height = 800;

	// Увеличение/уменьшение масштаба
	float zoom = 1.0f;

	// Камера с меньшей глубиной рендерятся первой depth = [-127..127]
	int8_t depth = 0.0f;

	// Основной объект SFML для камеры
	sf::View view;

	//
	sf::RenderTarget* renderTarget = Windower::GetRenderTarget();

	// Статический вектор для хранения всех камер
	static inline std::vector<std::weak_ptr<Camera>> instances;

	// Индекс камеры в списке для быстрого удаления
	size_t index;

	//
	RGBA bgColor{ 80, 120, 177 };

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

	static inline sf::Shader shader;
	static inline std::stack<sf::FloatRect> MaskStack;
};