#pragma once
#include <Engine/MST/MST.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <Engine/System/StandartTypes.hpp>
struct GameObject;


struct Component
{
	//Component(const Component&) = delete;
	//Component& operator=(const Component&) = delete;
	//Component() = default;

	bool IsActive{ true };
	std::weak_ptr<GameObject> gameObject;
	friend struct GameObject;

	virtual ~Component() {}; 
	std::shared_ptr<GameObject> GetGameObject();
	bool GetActive() { return IsActive; }
	void SetActive(bool b) { IsActive = b; }

																								   
	virtual void Awake()		{}; // вызывается при добавлении скрипта к объекту				   | ok
	virtual void Start()		{}; // вызывается при Старте программы							   | ok
	virtual void Update()		{}; // вызывается каждый игровой цик							   | ok
	virtual void LateUpdate()	{}; // вызывается после основного Update						   | ok
	virtual void FixedUpdate()	{}; // вызывается 30 раз в секунду								   |
	virtual void OnTrigger()	{};	// вызывается при пересечении с коллайдером					   |
	virtual void OnCollision()	{}; // вызывается при пересечении с коллайдером					   |
	virtual void OnDraw(sf::VertexArray&, RenderStates&)		{}; // вызывается для отрисовки сцены							   | RenderAll
	virtual void OnDraft(sf::VertexArray&, RenderStates&)		{}; // вызывается для отрисовки в редакторе без запуска программы  | RenderAll
	virtual void OnGUI(sf::VertexArray&, RenderStates&)		{}; // вызывается для отрисовки интерфейса						   | RenderAll
	virtual void OnDestroy()	{}; // вызывается при удалении скрипта							   | ok

	
	//virtual void RUpdate() {};
};

