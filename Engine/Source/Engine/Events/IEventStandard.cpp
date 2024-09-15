#include <Engine/Events/IEventStandard.hpp>
#include <Engine/System/Component.hpp>

void IEventStandard::CallUpdate()
{
	CallGameObjects<IEventStandard>(
		GameObject::GetRoot(),
		true,
		[&](GameObject* e)
		{
			for (auto& [hash, component] : e->GetComponentsRef()) {
				if (component->GetActive())
					dynamic_cast<IEventStandard*>(component.get())->Update();
			}
		},
		[&](GameObject* e)
		{
			for (auto& [hash, component] : e->GetComponentsRef()) {
				if (component->GetActive())
					dynamic_cast<IEventStandard*>(component.get())->RUpdate();
			}
		}
	);
}