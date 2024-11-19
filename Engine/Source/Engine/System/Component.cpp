#include <Engine/System/Component.hpp>

std::shared_ptr<GameObject> Component::GetGameObject() const
{
    if (gameObject.expired()) return nullptr;
    std::shared_ptr<GameObject> lock = gameObject.lock();
    return lock;
}
