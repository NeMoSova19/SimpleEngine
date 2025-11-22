#include <Engine/Core/CameraBase.hpp>
#include <Engine/Graphics/RenderTarget.hpp>
#include <Engine/Graphics/RenderTexture.hpp>
#include <Engine/Core/GameObject.hpp>

CameraBase::CameraBase() :
    renderTarget(RenderTexture::Create())
{
}

void CameraBase::Awake()
{
    instances.emplace_front(this);
    index = instances.begin();
}

void CameraBase::OnGUI()
{
}

void CameraBase::Update()
{
}

void CameraBase::OnDestroy()
{
    instances.erase(index);
}

//void CameraBase::Render()
//{
//}

void CameraBase::RenderAll()
{
    for (auto cam : instances) {
        if (!cam->GetActive() || !cam->GetGameObject()->GetActive()) continue;
        cam->Render();
    }
}

void CameraBase::SetDepth(int16_t d)
{
    depth = d;
}

void CameraBase::SetBgColor(RGBA col)
{
    bgColor = col;
}

//void CameraBase::SetScale(float _scale)
//{
//}
//
//void CameraBase::SetHeight(float height)
//{
//}

void CameraBase::SetGridVisible(bool _b)
{
    gridVisible = _b;
}

std::shared_ptr<CameraBase> CameraBase::GetActiveCamera()
{
    return instances.empty() ? nullptr : instances.front()->GetSharedPtr<CameraBase>();
}

std::vector<std::shared_ptr<CameraBase>> CameraBase::GetActiveCameras()
{
    std::vector<std::shared_ptr<CameraBase>> res;
    res.reserve(instances.size());
    for (auto cam : instances) {
        auto cam_base = cam->GetSharedPtr<CameraBase>();
        if (cam_base->GetActive() && cam_base->GetGameObject()->GetActive()) {
            res.emplace_back(cam_base);
        }
    }
    return res;
}
