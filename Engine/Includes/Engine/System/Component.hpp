#pragma once
#include <Engine/Serialization/Object.hpp>
#include <Engine/Serialization/Type.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <Engine/System/StandartTypes.hpp>
#include <Engine/System/Draft.hpp>
#include <Engine/Components/Physics/CollisionInfo.hpp>


struct GameObject;

struct Component : public virtual Object
{
	Component(const Component&) = delete;
	Component& operator=(const Component&) = delete;
	Component() = default;

	bool IsActive{ true };
	std::weak_ptr<GameObject> gameObject;
	friend struct GameObject;

	virtual ~Component() {}; 
	std::shared_ptr<GameObject> GetGameObject() const;
	bool GetActive() { return IsActive; }
	void SetActive(bool b) { IsActive = b; }
																								   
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

	EMPTYCLASSREGISTER(Component)
};

struct Camera;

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

	EMPTYCLASSREGISTER(GraphicComponent)
};