#pragma once
#include <Engine/Components/UI/Button.hpp>
#include <set>

struct ToggleGroup;

struct Toggle : public virtual Object, public Button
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

	EMPTYCLASSREGISTER(Toggle)
};


struct ToggleGroup :  public virtual Object, public Component {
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

	EMPTYCLASSREGISTER(ToggleGroup)
};
