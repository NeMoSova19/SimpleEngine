#include <Engine/Graphics/SkyBox.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Core/ITransform.hpp>
#include <Editor/Components/EditorCamera.hpp>
#include <Engine/Graphics/Shader.hpp>

void SkyBox::Awake()
{
    vaa->SetPrimitiveType(PrimitiveType::Triangles);
    auto vb_pos = std::make_shared<VertexBuffer<Vector3>>(VertexFormat::Position);
    auto vb_uv = std::make_shared<VertexBuffer<Vector2>>(VertexFormat::UV);
    vaa->Add(vb_pos);
    vaa->Add(vb_uv);

    constexpr static float _0__ = 0.00f;
    constexpr static float _1_4 = 0.25f;
    constexpr static float _1_3 = 1.f / 3.f;
    constexpr static float _2_4 = 0.50f;
    constexpr static float _2_3 = 2.f / 3.f;
    constexpr static float _3_4 = 0.75f;
    constexpr static float _1__ = 1.00f;

    vb_pos->Append({ 1.0f,  1.0f,  1.0f });    
    vb_pos->Append({ 1.0f,  1.0f, -1.0f });    
    vb_pos->Append({ 1.0f, -1.0f, -1.0f });      
                                                
    vb_pos->Append({ 1.0f, -1.0f, -1.0f });      
    vb_pos->Append({ 1.0f, -1.0f,  1.0f });      
    vb_pos->Append({ 1.0f,  1.0f,  1.0f });    
                                                
    vb_pos->Append({ 1.0f,  1.0f, -1.0f });    
    vb_pos->Append({ -1.0f,  1.0f, -1.0f });   
    vb_pos->Append({ -1.0f, -1.0f, -1.0f });     
                                                
    vb_pos->Append({ -1.0f, -1.0f, -1.0f });     
    vb_pos->Append({ 1.0f, -1.0f, -1.0f });      
    vb_pos->Append({ 1.0f,  1.0f, -1.0f });    
                                                
    vb_pos->Append({ -1.0f,  1.0f, -1.0f });        
    vb_pos->Append({ -1.0f,  1.0f,  1.0f });        
    vb_pos->Append({ -1.0f, -1.0f,  1.0f });          
                                                   
    vb_pos->Append({ -1.0f, -1.0f,  1.0f });          
    vb_pos->Append({ -1.0f, -1.0f, -1.0f });          
    vb_pos->Append({ -1.0f,  1.0f, -1.0f });        
                                                
    vb_pos->Append({ -1.0f,  1.0f,  1.0f });   
    vb_pos->Append({ 1.0f,  1.0f,  1.0f });    
    vb_pos->Append({ 1.0f, -1.0f,  1.0f });      
                                                
    vb_pos->Append({ 1.0f, -1.0f,  1.0f });      
    vb_pos->Append({ -1.0f, -1.0f,  1.0f });     
    vb_pos->Append({ -1.0f,  1.0f,  1.0f });   
                                                
    vb_pos->Append({ 1.0f, -1.0f,  1.0f });      
    vb_pos->Append({ 1.0f, -1.0f, -1.0f });      
    vb_pos->Append({ -1.0f, -1.0f, -1.0f });     
                                                
    vb_pos->Append({ -1.0f, -1.0f, -1.0f });     
    vb_pos->Append({ -1.0f, -1.0f,  1.0f });     
    vb_pos->Append({ 1.0f, -1.0f,  1.0f });      
                                                
    vb_pos->Append({ -1.0f,  1.0f, -1.0f });   
    vb_pos->Append({ 1.0f,  1.0f, -1.0f });     
    vb_pos->Append({ 1.0f,  1.0f,  1.0f });     
                                                
    vb_pos->Append({ 1.0f,  1.0f,  1.0f });     
    vb_pos->Append({ -1.0f,  1.0f,  1.0f });   
    vb_pos->Append({ -1.0f,  1.0f, -1.0f });   


    vb_uv->Append({ _3_4, _1_3 }); // 0     
    vb_uv->Append({ _1__, _1_3 }); // 1   
    vb_uv->Append({ _1__, _2_3 }); // 2   
   
    vb_uv->Append({ _1__, _2_3 }); // 2   
    vb_uv->Append({ _3_4, _2_3 }); // 3   
    vb_uv->Append({ _3_4, _1_3 }); // 0   

    vb_uv->Append({ _0__, _1_3 }); // 1   
    vb_uv->Append({ _1_4, _1_3 }); // 5   
    vb_uv->Append({ _1_4, _2_3 }); // 6   
    
    vb_uv->Append({ _1_4, _2_3 }); // 6   
    vb_uv->Append({ _0__, _2_3 }); // 2   
    vb_uv->Append({ _0__, _1_3 }); // 1   
    
    vb_uv->Append({ _1_4, _1_3 }); // 5       
    vb_uv->Append({ _2_4, _1_3 }); // 4       
    vb_uv->Append({ _2_4, _2_3 }); // 7       
    
    vb_uv->Append({ _2_4, _2_3 }); // 7       
    vb_uv->Append({ _1_4, _2_3 }); // 6       
    vb_uv->Append({ _1_4, _1_3 }); // 5       
    
    vb_uv->Append({ _2_4, _1_3 }); // 4   
    vb_uv->Append({ _3_4, _1_3 }); // 0   
    vb_uv->Append({ _3_4, _2_3 }); // 3   
    
    vb_uv->Append({ _3_4, _2_3 }); // 3   
    vb_uv->Append({ _2_4, _2_3 }); // 7   
    vb_uv->Append({ _2_4, _1_3 }); // 4   
    
    vb_uv->Append({ _2_4, _1__ }); // 3   
    vb_uv->Append({ _1_4, _1__ }); // 2   
    vb_uv->Append({ _1_4, _2_3 }); // 6   
    
    vb_uv->Append({ _1_4, _2_3 }); // 6   
    vb_uv->Append({ _2_4, _2_3 }); // 7   
    vb_uv->Append({ _2_4, _1__ }); // 3   
    
    vb_uv->Append({ _1_4, _1_3 }); // 5       
    vb_uv->Append({ _1_4, _0__ }); // 1      
    vb_uv->Append({ _2_4, _0__ }); // 0      
    
    vb_uv->Append({ _2_4, _0__ }); // 0      
    vb_uv->Append({ _2_4, _1_3 }); // 4       
    vb_uv->Append({ _1_4, _1_3 }); // 5       

}

void SkyBox::OnDrawAdvanced(std::shared_ptr<VertexAdvanced>&, RenderStates&)
{
    rs.shader = shader;
    rs.texture = texture;
    //auto cam = EditorCamera::GetActiveCamera();
    //if (cam) {
    //    rs.worldPosition = cam->GetView3D().GetPosition();
    //}
    //rs.scale = Vector3(20000);
}


CLASSREGISTER1CPP(SkyBox)
PATHFORCOMPONENT("3D/")
ADDBASES(Component)
DEFINEVAR(shader)
DEFINEVAR(texture)
CLASSREGISTER2CPP;