#pragma once
#include <Engine/System/GameObject.hpp>
#include <Engine/System/Component.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/Logger.hpp>
#include <Engine/Events/IEventOnEditable.hpp>
#include <Engine/Events/IEventKeyboard.hpp>
#include <Engine/Events/EventController.hpp>
#include <set>
#include <Engine/Window/Windower.hpp>
#include <Engine/Components/2D/Drawers.hpp>

struct Camera : virtual Component, virtual ITransformEditableHandler, Image{
	

	

	void OnDrawEditor(sf::VertexArray&);
	void OnDraw(sf::VertexArray&, RenderStates&);

	// Инициализация камеры
	void Awake() override {
		//Image::Awake();

		Logger::LogDbg("Camera Created");
		auto go = gameObject.lock();

		auto me = go->GetComponent<Camera>();
		instances.push_back(me);
		index = instances.size() - 1;

		// Инициализация sf::View с размером камеры
		
		view.setSize(sf::Vector2f(renderTarget->getSize()));
		view.setCenter(go->transform->GetGlobalPosition(Transform::Point::LU));  // Центрируем камеру на начальные координаты
		view.setViewport({0,0,1,1});  // Устанавливаем область экрана
	}

	// Удаление камеры из списка
	void OnDestroy() override {
		Logger::LogDbg("Component Camera Deleted");

		if (!instances.empty()) {
			if (index != instances.size() - 1) {
				instances[index] = instances.back();
				instances[index].lock()->index = index;
			}
			instances.pop_back();
		}
	}


	// Преобразуем мировые координаты в экранные с использованием sf::View напрямую
	Vector2 WorldToScreen(const Vector2& worldPos) const {
		// Получаем центр и размеры камеры
		sf::Vector2f center = view.getCenter();
		sf::Vector2f size = view.getSize();

		// Получаем прямоугольную область просмотра
		sf::FloatRect viewport = view.getViewport();

		// Преобразуем мировые координаты в экранные
		Vector2 screenPos;
		screenPos.x = (worldPos.x - center.x) / size.x * viewport.width + viewport.left;
		screenPos.y = (worldPos.y - center.y) / size.y * viewport.height + viewport.top;

		return screenPos;
	}

	// Преобразуем экранные координаты в мировые с использованием sf::View напрямую
	Vector2 ScreenToWorld(const Vector2& screenPos) const {
		// Получаем центр и размеры камеры
		sf::Vector2f center = view.getCenter();
		sf::Vector2f size = view.getSize();

		// Получаем прямоугольную область просмотра
		sf::FloatRect viewport = view.getViewport();

		// Преобразуем экранные координаты в мировые
		Vector2 worldPos;
		worldPos.x = (screenPos.x - viewport.left) / viewport.width * size.x + center.x;
		worldPos.y = (screenPos.y - viewport.top) / viewport.height * size.y + center.y;

		return worldPos;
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

		Draw(vba);

		renderTarget->setView(view);

		EventController::CallComponents<Image>(GameObject::GetRoot(), true,
			[this](std::shared_ptr<Image> comp)
			{
				sf::VertexArray va;
				RenderStates rs;
				comp->OnDraw(va, rs);
				Draw(va, rs);
			});
		EventController::CallComponents<Image>(GameObject::GetRoot(), true,
			[this](std::shared_ptr<Image> comp)
			{
				sf::VertexArray va;
				RenderStates rs;
				comp->OnDrawEditor(va);
				Draw(va, rs);
			});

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

	// Свойства камеры
private:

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

	// Унаследовано через ITransformEditableHandler
	void OnEditable(EditData) override;

private:
	
	void Draw(sf::VertexArray va, RenderStates rs = RenderStates())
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