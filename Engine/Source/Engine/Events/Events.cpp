#include <Engine/Events/Events.hpp>
#include <Engine/System/Component.hpp>
#include <Engine/System/GameObject.hpp>
#include <Engine/Components/2D/Transform.hpp>


bool IEvent::ComponentIsActive(std::shared_ptr<Component> component)
{
	return component->IsActive;
}

std::shared_ptr<IEvent> IEvent::ToIEvent(const std::shared_ptr<Component> component)
{
	return std::dynamic_pointer_cast<IEvent>(component);
}
