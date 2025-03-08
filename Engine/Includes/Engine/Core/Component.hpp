#pragma once
#include <Engine/Core/Draft.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <Engine/Serialization/Serialization.hpp>
#include <Engine/Components/Physics/CollisionInfo.hpp>


struct GameObject;

struct Component : public virtual Object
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
	virtual void FixedUpdate()	{};                     // вызывается 50 раз в секунду								   | ok
	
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
	ADDBASE(Object)
	DEFINEVAR(Component, isActive)
	CLASSREGISTER2()
};

struct Camera;

struct RenderStates {
	sf::Shader* shader{nullptr};
	sf::Texture* texture{nullptr};
};


struct GraphicComponent : public virtual Component
{
	friend struct Camera;

	virtual void OnDraw(sf::VertexArray&, RenderStates&) {}; // вызывается для отрисовки сцены								| RenderAll
	virtual void OnDraft(Draft&) {};						 // вызывается для отрисовки в редакторе без запуска программы	| RenderAll
	virtual void OnGUI() {};								 // вызывается для отрисовки интерфейса ImGui					| Render

private:
	void GraphicUpdate() {
		OnDraw(va, rs);
	}

	RenderStates rs;
	sf::VertexArray va;

	CLASSREGISTER1(GraphicComponent)
	ADDBASE(Component)
	CLASSREGISTER2()
};