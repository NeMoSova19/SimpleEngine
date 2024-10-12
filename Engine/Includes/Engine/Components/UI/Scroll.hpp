#pragma once
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Events/IEventOnEditable.hpp>
#include <Engine/Events/IEventMouse.hpp>
#include <Engine/System/Component.hpp>

class Scroll :  public virtual BasicClass, public Component, 
	public IEventOnEditable,
	public IMouseWheelObjectHandler
{
	void OnMouseWheelObject(MouseData data) override {
		if (GetGameObject()->transform->GetHeight() > GetGameObject()->GetParentLock()->transform->GetHeight()) {
			GetGameObject()->transform->MoveY(data.wheel.y * 10);
		}
	}
	void OnEditable(IEventOnEditable::State) override {
		if (GetGameObject()->HasParent()) {
			if (GetGameObject()->transform->GetHeight() > GetGameObject()->GetParentLock()->transform->GetHeight()) {
				if (GetGameObject()->transform->GetLocalY(Transform::Point::LD, Transform::Point::LD) < 0) {
					GetGameObject()->transform->SetLocalY(0, Transform::Point::LD, Transform::Point::LD);
				}
				else if (GetGameObject()->transform->GetLocalY(Transform::Point::LU, Transform::Point::LU) > 0) {
					GetGameObject()->transform->SetLocalY(0, Transform::Point::LU, Transform::Point::LU);

				}
			}
		}
	}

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

