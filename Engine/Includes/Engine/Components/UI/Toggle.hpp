#pragma once
#include <Engine/Components/UI/Button.hpp>
#include <set>

struct ToggleGroup;

struct Toggle :  public virtual BasicClass, public Button
{
public:
	void Start() override;
	void SetCallbackOnValueChanged(std::function<void(Toggle*)> f);
	void SetSelectedColor(RGBA c);
	void SetDisabledColor(RGBA c);
	void SetSelect(bool b);
	void SetGroup(ToggleGroup* tg);

	// Getters
	RGBA GetSelectedColor() const;
	RGBA GetDisabledColor() const;
	bool  GetSelect() const;

	void ResetGroup();

private:
	std::vector<std::function<void(Toggle*)>> FOnValueChanged;
	ToggleGroup* toggleGroup{ nullptr };

protected:
	RGBA SelectedColor{ 125,255,125 };
	RGBA DisabledColor{ 255,125,125 };

	void OnMousePressObject(MouseData) override;
	void OnMouseReleaseObject(MouseData) override;
	void OnMouseEnterObject(MouseData) override;
	void OnMouseLeaveObject(MouseData) override;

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


struct ToggleGroup :  public virtual BasicClass, public Component {
	friend struct Toggle;
public:
	void SetAllowSwithOff(bool b);
	bool GetAllowSwithOff();

private:
	std::set<Toggle*> toggles;
	bool allowSwithOff{ false };

	void TurnOn(Toggle* t);
	void Add(Toggle* t);
	void Del(Toggle* t);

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
