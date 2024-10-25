#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <Engine/System/Component.hpp>
#include <Engine/Events/Events.hpp>
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <Engine/Settings.hpp>

struct Camera;

struct GraphicBase {
public:
	friend struct Camera;

	virtual void OnDraw(sf::VertexArray&, RenderStates&) {}; // вызывается для отрисовки сцены							   | RenderAll
	virtual void OnDraft(sf::VertexArray&, RenderStates&) {}; // вызывается для отрисовки в редакторе без запуска программы  | RenderAll
	virtual void OnGUI(sf::VertexArray&, RenderStates&) {}; // вызывается для отрисовки интерфейса						   | RenderAll

private:
	void GraphicUpdate() {
		OnDraw(va, rs);
	}

	RenderStates rs;
	sf::VertexArray va;
};


struct Image : public virtual BasicClass, public virtual Component, public virtual ITransformEditableHandler, public virtual GraphicBase
{
	// Events
	void Awake() override;
	void OnEditable(EditData state) override;
	void OnDraft(sf::VertexArray&, RenderStates&) override;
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

	//RenderStates rs{};
	//std::shared_ptr<GameObject> go{ nullptr };
	//Transform* t{ nullptr };
private:
	RGBA col{ 255, 255, 255 };
	std::string image_path{};
	//sf::VertexArray var{sf::PrimitiveType::TriangleFan, 4};

public:
    BasicClass* New() override; 
    BasicClass* Copy() override;

    std::string GetName() override;
    size_t GetHash() override;
    void Reset(std::string_view const& name = "") override;

    std::vector<std::pair<const std::string, SVariable>> GetFields() override;
    SVariable GetField(std::string_view const& name) override;
    std::vector<std::string> const& GetFieldNames() override;
    bool HasFieldName(std::string_view const& name) override;

    Json Serialize() override;
    void Deserialize(Json const& json) override;

private:
	static inline
	struct _{
		_();
		~_();
	} __init_class__;
};

struct VISUALIZER_DLL Sprite : public virtual BasicClass, public Component, public ITransformEditableHandler, public virtual GraphicBase
{
	// Events
	void OnEditable(EditData state) override;
	void OnDraft(sf::VertexArray&, RenderStates&) override;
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
	sf::VertexArray var{ sf::PrimitiveType::TriangleFan, 4 };
	RenderStates rs{};
	
	void upd();

public:
    BasicClass* New() override; 
    BasicClass* Copy() override;

    std::string GetName() override;
    size_t GetHash() override;
    void Reset(std::string_view const& name = "") override;

    std::vector<std::pair<const std::string, SVariable>> GetFields() override;
    SVariable GetField(std::string_view const& name) override;
    std::vector<std::string> const& GetFieldNames() override;
    bool HasFieldName(std::string_view const& name) override;

    Json Serialize() override;
    void Deserialize(Json const& json) override;

private:
	static inline
	struct _{
		_();
		~_();
	} __init_class__;
};

