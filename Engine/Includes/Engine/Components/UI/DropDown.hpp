#pragma once
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Events/IEventMouse.hpp>
#include <Engine/System/Component.hpp>
#include <functional>
#include <Engine/Settings.hpp>

class VISUALIZER_DLL DropDown :  public virtual BasicClass, public Component, 
	public IMousePressOutObjectHandler
{
public:
	void Awake() override;
	void Create(std::map<size_t, std::string>);
	void Create(std::map<size_t, std::wstring>);
	void Create(std::vector<std::string>);
	void Create(std::vector<std::wstring>);
	void ExpandList();
	void CollapseList();
	void Select(size_t);
	size_t GetSelected();
	void Insert(size_t, std::wstring);
	void Clear(size_t);
	void Clear();

	void SetCallbackOnSelect(std::function<void(DropDown*, size_t)>);

private:
	std::shared_ptr<GameObject> __Create(size_t, std::wstring);
	void OnMousePressOutObject(MouseData) override;

	std::shared_ptr<GameObject> main{ nullptr };
	std::shared_ptr<GameObject> list{ nullptr };
	size_t selected{ (size_t) - 1};
	float h{ 30 };
	bool isOpen{ false };
	std::map<size_t, std::shared_ptr<GameObject>> lists;

	std::vector<std::function<void(DropDown*, size_t)>> FOnSelect;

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