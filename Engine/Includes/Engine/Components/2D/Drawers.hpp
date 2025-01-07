#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <Engine/System/Component.hpp>
#include <Engine/Events/IEventOnEditable.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <Engine/Settings.hpp>

struct Image : public virtual Object, public virtual GraphicComponent, public virtual ITransformEditableHandler
{
	// Events
	void Awake() override;
	void OnEditable(EditData state) override;
	void OnDraw(sf::VertexArray&, RenderStates&) override;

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

private:
	RGBA col{ 255, 255, 255 };
	std::string image_path{};

	EMPTYCLASSREGISTER(Image)
};

struct Sprite : public virtual Object, public virtual GraphicComponent, public ITransformEditableHandler
{
	// Events
	void OnEditable(EditData state) override;
	void OnDraw(sf::VertexArray&, RenderStates&) override;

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
	
	void upd();

	EMPTYCLASSREGISTER(Sprite)
};

