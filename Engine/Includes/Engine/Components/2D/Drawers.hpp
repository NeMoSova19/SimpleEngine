#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <Engine/System/Component.hpp>
#include <Engine/System/Events.hpp>
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <Engine/Settings.hpp>


struct VISUALIZER_DLL Image : public Component, public IEventOnEditable
{
	// Events
	void OnCreate() override;
	void OnEditable(IEventOnEditable::State state) override;
	void OnDraw() override;

	// Setters
	void SetImage(std::string path);
	void SetColor(RGBA color);
	void SetVertexColor(size_t n, RGBA color);
	void SetImageRect(Vector2 top_left, Vector2 size);
	void ResetImageRect();

	// Getters
	std::string GetImage();
	RGBA GetColor();
	Vector2 GetImageSize();

	RenderStates rs{};
	GameObject* go{ nullptr };
	Transform* t{ nullptr };
private:
	RGBA col{ 255, 255, 255 };
	std::string image_path{};
	sf::VertexArray var{sf::PrimitiveType::TriangleFan, 4};

public:
	virtual size_t GetHash() { return typeid(Image).hash_code(); }
private:
	static int ini();
	static inline int _{ ini() };
};

struct VISUALIZER_DLL Sprite : public Component, public IEventOnEditable
{
	// Events
	void OnEditable(IEventOnEditable::State state) override;
	void OnDraw() override;

	// Setters
	void SetColor(RGBA color);
	void SetImage(std::string path);
	void SetRowCount(size_t cnt);
	void SetColumnCount(size_t cnt);
	void SetNumber(size_t num);
	void SetRow(size_t cnt);
	void SetColumn(size_t cnt);
	void NextNumber();
	void SetAnimationTime(float sec);

	// Getters
	RGBA GetColor();
	std::string GetImage();
	size_t GetRowCount();
	size_t GetColumnCount();
	size_t GetNumber();
	size_t GetRow();
	size_t GetColumn();
	float  GetAnimationTime();



private:
	size_t column_count{ 1 }, row_count{ 1 }, number{ 0 };
	float anim_time{ 0 }, total_anim_time{ 0 };

	RGBA col{ 255, 255, 255 };
	std::string image_path{};
	sf::VertexArray var{ sf::PrimitiveType::TriangleFan, 4 };
	RenderStates rs{};
	
	void upd();

public:
	virtual size_t GetHash() { return typeid(Sprite).hash_code(); }
};

