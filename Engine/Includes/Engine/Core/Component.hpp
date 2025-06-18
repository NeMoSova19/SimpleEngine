#pragma once
#include <Engine/Core/Draft.hpp>
#include <Engine/Graphics/Primitives.hpp>
#include <Engine/Graphics/Shader.hpp>
#include <Engine/Graphics/Texture.hpp>
#include <Engine/Serialization/Serialization.hpp>
#include <Engine/Components/Physics/CollisionInfo.hpp>
#include <Engine/Graphics/RenderStates.hpp>


struct GameObject;

struct Component : public UUIDObject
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
	DEFINEVAR(Component, isActive)
	CLASSREGISTER2(Component)
};

struct Camera;



struct GraphicComponent : public virtual Component
{
	friend struct Camera;
	friend struct EditorCamera;

	virtual void OnDraw(std::shared_ptr<Vertex2DArray>&, RenderStates&) {}; // вызывается для отрисовки сцены								| RenderAll
	virtual void OnDraft(Draft&) {};						 // вызывается для отрисовки в редакторе без запуска программы	| RenderAll
	virtual void OnGUI() {};								 // вызывается для отрисовки интерфейса ImGui					| Render

private:
	void GraphicUpdate() {
		OnDraw(va, rs);
	}
	
	RenderStates rs;
	std::shared_ptr<Vertex2DArray> va = std::make_shared<Vertex2DArray>();

	CLASSREGISTER1(GraphicComponent)
	ADDBASES(GraphicComponent, Component)
	CLASSREGISTER2(GraphicComponent)
};