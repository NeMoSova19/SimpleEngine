#include <Engine/Core/ITransform.hpp>

bool ITransform::PopTransformUpdate()
{
    if (!isTransformUpdated) return false;
    isTransformUpdated = false;
    return true;
}