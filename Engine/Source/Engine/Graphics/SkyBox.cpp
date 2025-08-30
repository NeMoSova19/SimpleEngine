#include <Engine/Graphics/SkyBox.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Core/ITransform.hpp>
#include <Editor/Components/EditorCamera.hpp>

void SkyBox::Awake()
{
    va3d->SetPrimitiveType(PrimitiveType::Triangles);

    constexpr static float _0__ = 0.00f;
    constexpr static float _1_4 = 0.25f;
    constexpr static float _1_3 = 1.f / 3.f;
    constexpr static float _2_4 = 0.50f;
    constexpr static float _2_3 = 2.f / 3.f;
    constexpr static float _3_4 = 0.75f;
    constexpr static float _1__ = 1.00f;

    //va3d->Append(Vertex3D({ 1.0f,  1.0f,  1.0f}, { 0.0f, 0.0f })); // 0
    //va3d->Append(Vertex3D({ 1.0f,  1.0f, -1.0f}, { 0.0f, 0.0f })); // 1
    //va3d->Append(Vertex3D({ 1.0f, -1.0f, -1.0f}, { 0.0f, 0.0f })); // 2
    //va3d->Append(Vertex3D({ 1.0f, -1.0f,  1.0f}, { 0.0f, 0.0f })); // 3
    //
    //va3d->Append(Vertex3D({-1.0f,  1.0f,  1.0f}, { 0.0f, 0.0f })); // 4
    //va3d->Append(Vertex3D({-1.0f,  1.0f, -1.0f}, { 0.0f, 0.0f })); // 5
    //va3d->Append(Vertex3D({-1.0f, -1.0f, -1.0f}, { 0.0f, 0.0f })); // 6
    //va3d->Append(Vertex3D({-1.0f, -1.0f,  1.0f}, { 0.0f, 0.0f })); // 7
    

    va3d->Append(Vertex3D({ 1.0f,  1.0f,  1.0f },   { _3_4, _1_3 })); // 0          //
    va3d->Append(Vertex3D({ 1.0f,  1.0f, -1.0f },   { _1__, _1_3 })); // 1          //
    va3d->Append(Vertex3D({ 1.0f, -1.0f, -1.0f },   { _1__, _2_3 })); // 2          //
                                                                                    // right
    va3d->Append(Vertex3D({ 1.0f, -1.0f, -1.0f },   { _1__, _2_3 })); // 2          //
    va3d->Append(Vertex3D({ 1.0f, -1.0f,  1.0f },   { _3_4, _2_3 })); // 3          //
    va3d->Append(Vertex3D({ 1.0f,  1.0f,  1.0f },   { _3_4, _1_3 })); // 0          //
                                                            
    va3d->Append(Vertex3D({ 1.0f,  1.0f, -1.0f },   { _0__, _1_3 })); // 1          //
    va3d->Append(Vertex3D({ -1.0f,  1.0f, -1.0f },  { _1_4, _1_3 })); // 5          //
    va3d->Append(Vertex3D({ -1.0f, -1.0f, -1.0f },  { _1_4, _2_3 })); // 6          //
                                                                                    // back
    va3d->Append(Vertex3D({ -1.0f, -1.0f, -1.0f },  { _1_4, _2_3 })); // 6          //
    va3d->Append(Vertex3D({ 1.0f, -1.0f, -1.0f },   { _0__, _2_3 })); // 2          //
    va3d->Append(Vertex3D({ 1.0f,  1.0f, -1.0f },   { _0__, _1_3 })); // 1          //
                                                            
    va3d->Append(Vertex3D({ -1.0f,  1.0f, -1.0f },  { _1_4, _1_3 })); // 5          //            
    va3d->Append(Vertex3D({ -1.0f,  1.0f,  1.0f },  { _2_4, _1_3 })); // 4          //            
    va3d->Append(Vertex3D({ -1.0f, -1.0f,  1.0f },  { _2_4, _2_3 })); // 7          //            
                                                                                    // left      
    va3d->Append(Vertex3D({ -1.0f, -1.0f,  1.0f },  { _2_4, _2_3 })); // 7          //            
    va3d->Append(Vertex3D({ -1.0f, -1.0f, -1.0f },  { _1_4, _2_3 })); // 6          //            
    va3d->Append(Vertex3D({ -1.0f,  1.0f, -1.0f },  { _1_4, _1_3 })); // 5          //            
                                                            
    va3d->Append(Vertex3D({ -1.0f,  1.0f,  1.0f },  { _2_4, _1_3 })); // 4          //
    va3d->Append(Vertex3D({ 1.0f,  1.0f,  1.0f },   { _3_4, _1_3 })); // 0          //
    va3d->Append(Vertex3D({ 1.0f, -1.0f,  1.0f },   { _3_4, _2_3 })); // 3          //
                                                                                    // front
    va3d->Append(Vertex3D({ 1.0f, -1.0f,  1.0f },   { _3_4, _2_3 })); // 3          //
    va3d->Append(Vertex3D({ -1.0f, -1.0f,  1.0f },  { _2_4, _2_3 })); // 7          //
    va3d->Append(Vertex3D({ -1.0f,  1.0f,  1.0f },  { _2_4, _1_3 })); // 4          //
                                                            
    va3d->Append(Vertex3D({ 1.0f, -1.0f,  1.0f },   { _2_4, _1__ })); // 3          //
    va3d->Append(Vertex3D({ 1.0f, -1.0f, -1.0f },   { _1_4, _1__ })); // 2          //
    va3d->Append(Vertex3D({ -1.0f, -1.0f, -1.0f },  { _1_4, _2_3 })); // 6          //
                                                                                    // up
    va3d->Append(Vertex3D({ -1.0f, -1.0f, -1.0f },  { _1_4, _2_3 })); // 6          //
    va3d->Append(Vertex3D({ -1.0f, -1.0f,  1.0f },  { _2_4, _2_3 })); // 7          //
    va3d->Append(Vertex3D({ 1.0f, -1.0f,  1.0f },   { _2_4, _1__ })); // 3          //
                                                            
    va3d->Append(Vertex3D({ 1.0f,  1.0f,  1.0f },   { _2_4, _0__ })); // 0          //       
    va3d->Append(Vertex3D({ 1.0f,  1.0f, -1.0f },   { _1_4, _0__ })); // 1          //       
    va3d->Append(Vertex3D({ -1.0f,  1.0f, -1.0f },  { _1_4, _1_3 })); // 5          //       
                                                                                    // down  
    va3d->Append(Vertex3D({ -1.0f,  1.0f, -1.0f },  { _1_4, _1_3 })); // 5          //       
    va3d->Append(Vertex3D({ -1.0f,  1.0f,  1.0f },  { _2_4, _1_3 })); // 4          //       
    va3d->Append(Vertex3D({ 1.0f,  1.0f,  1.0f },   { _2_4, _0__ })); // 0          //       

    //va3d->SetIndices(
    //    {
    //        0, 1, 2,
    //        2, 3, 0,
    //
    //        1, 5, 6,
    //        6, 2, 1,
    //
    //        5, 4, 7,
    //        7, 6, 5,
    //
    //        4, 0, 3,
    //        3, 7, 4,
    //
    //        3, 2, 6,
    //        6, 7, 3,
    //
    //        0, 1, 5,
    //        5, 4, 0,
    //    }
    //);

    va3d->Update();
    //va3d->UpdateIndices();
}

void SkyBox::OnDraw3D(std::shared_ptr<Vertex3DArray>& va, RenderStates& rs)
{
    rs.shader = shader;
    rs.texture = texture;
    auto cam = EditorCamera::GetActiveCamera();
    if (cam) {
        rs.worldPosition = cam->GetView3D().GetPosition();
    }
    rs.scale = Vector3(20000);
}
