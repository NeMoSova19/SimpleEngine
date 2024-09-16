#include <Engine/Events/IEventStandard.hpp>
#include <Engine/System/Component.hpp>

void IEventStandard::CallUpdate()
{
	CallGameObjects<IEventStandard>(
		GameObject::GetRoot(),
		true,
		[&](std::shared_ptr<GameObject> e)
		{
			for (auto& [hash, component] : e->GetComponentsRef()) {
				if (component->GetActive())
					dynamic_cast<IEventStandard*>(component.get())->Update();
			}
		},
		[&](std::shared_ptr<GameObject> e)
		{
			for (auto& [hash, component] : e->GetComponentsRef()) {
				if (component->GetActive())
					dynamic_cast<IEventStandard*>(component.get())->RUpdate();
			}
		}
	);
}