#pragma once
#include <Engine/Serialization/Serialization.hpp>
#include <Engine/Components/Physics/CollisionInfo.hpp>
#include <Engine/Graphics/RenderStates.hpp>
#include <Engine/Core/Draft.hpp>

//#include <Engine/Graphics/Vertex2D.hpp>
//#include <Engine/Graphics/Vertex3D.hpp>
//#include <Engine/Graphics/Shader.hpp>
//#include <Engine/Graphics/Texture.hpp>


struct GameObject;
struct VertexAdvanced;

struct ENGINE_API Component : public UUIDObject
{
	friend struct GameObject;

	Component() = default;
	Component(const Component&) = delete;
	Component& operator=(const Component&) = delete;

	std::weak_ptr<GameObject> gameObject;

	virtual ~Component() {}
	
	std::shared_ptr<GameObject> GetGameObject() const;
	bool GetActive() const { return isActive; }
	void SetActive(bool b) { isActive = b; }
																								   
	virtual void Awake()		{};                     // вызывается при добавлении скрипта к объекту				   | ok
	virtual void Start()		{};                     // вызывается при Старте программы							   | ok
	virtual void Update()		{};                     // вызывается каждый игровой цик							   | ok
	virtual void LateUpdate()	{};                     // вызывается после основного Update						   | ok
	virtual void FixedUpdate()	{};                     // вызывается 60 раз в секунду								   | ok
	
	virtual void OnTriggerEnter(CollisionInfoForTrigger const&) {}  // 
	virtual void OnTriggerStay(CollisionInfoForTrigger const&) {}   // вызывается при пересечении с коллайдером					  
	virtual void OnTriggerExit(CollisionInfoForTrigger const&) {}   // 

	virtual void OnCollisionEnter(CollisionInfoForCollider const&) {}  // 
	virtual void OnCollisionStay(CollisionInfoForCollider const&) {}   // вызывается при пересечении с коллайдером					  
	virtual void OnCollisionExit(CollisionInfoForCollider const&) {}   // 
	
	virtual void OnDestroy()	{};                     // вызывается при удалении скрипта							   | ok

private:
	bool isActive{ true };

	CLASSREGISTER1(Component)
	DEFINEVAR(isActive)
	CLASSREGISTER2
};

//struct Camera;
struct EditorCamera;



struct ENGINE_API GraphicComponent : public virtual Component
{
	//friend struct Camera;
	friend struct EditorCamera;

	//virtual void OnDraw(std::shared_ptr<Vertex2DArray>&, RenderStates&) {}; // вызывается для отрисовки сцены				
	//virtual void OnDraw3D(std::shared_ptr<Vertex3DArray>&, RenderStates&) {}; // вызывается для отрисовки сцены				
	virtual void OnDrawAdvanced(std::shared_ptr<VertexAdvanced>&, RenderStates&) {}; // вызывается для отрисовки сцены				
	virtual void OnDraft(Draft&) {};						 // вызывается для отрисовки в редакторе без запуска программы	
	virtual void OnGUI() {};								 // вызывается для отрисовки интерфейса ImGui					

protected:
	RenderStates rs;
	//std::shared_ptr<Vertex2DArray> va = std::make_shared<Vertex2DArray>();
	//std::shared_ptr<Vertex3DArray> va3d = std::make_shared<Vertex3DArray>();
	std::shared_ptr<VertexAdvanced> vaa = std::make_shared<VertexAdvanced>();
	
private:
	//void GraphicUpdate() {
		//OnDraw(va, rs);
	//}
	//void Graphic3dUpdate() {
		//OnDraw3D(va3d, rs);
	//}
	void GraphicAdvancedUpdate() {
		OnDrawAdvanced(vaa, rs);
	}
	

	CLASSREGISTER1(GraphicComponent)
	ADDBASES(Component)
	CLASSREGISTER2
};