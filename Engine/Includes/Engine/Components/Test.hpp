#pragma once
#include <Engine/System/Component.hpp>
#include <Engine/Window/Windower.hpp>
#include <Engine/System/Events.hpp>
#include <vector>
#include <Engine/Settings.hpp>

struct RGBASelecter : Component, IEventMouse {
	void OnCreate() override;
	void OnMousePressObject(MouseButton) override;
	void OnMouseGrabObject(GrabData) override;
	void SetOnSelect(std::function<void(RGBASelecter*, RGBA)> f);

	std::vector<std::function<void(RGBASelecter*, RGBA)>> FOnSelect;
};

struct HorizontalGrab : Component, IEventMouse {
	void OnMouseGrabObject(GrabData gd) override {
		//gd.delta_frame.x /= 20;
		//if (gd.delta_frame.x < 0) {
		//	gd.delta_frame.x *= -gd.delta_frame.x;
		//}
		//else {
		//	gd.delta_frame.x *= gd.delta_frame.x;
		//}

		for (auto u : FOnMove) {
			u(this, gd.delta_frame.x);
		}

		Vector2 x = SuperMouse::WindowPos();
		if (x.x <= 0) {
			SuperMouse::SetPos(Vector2(Windower::GetSize().x-10, x.y) + Windower::GetPosition());
		}
		else if (x.x + 1 >= Windower::GetSize().x) {
			SuperMouse::SetPos(Vector2(10, x.y) + Windower::GetPosition());
		}
		isGrabbed = true;
	}

	void OnMouseEnterObject() override;
	void OnMouseLeaveObject() override;
	void OnMouseRelease(MouseButton) override;

	void SetOnMove(std::function<void(HorizontalGrab*, float)> f) {
		FOnMove.push_back(f);
	}

	std::vector<std::function<void(HorizontalGrab*, float)>> FOnMove;
	static inline bool isGrabbed{ false };
};

struct Test : Component, IEventOnEditable {
	void Update() override;

	float size{ 50 };
};


struct TopBar : Component, IEventOnEditable
{
	GameObject* child_toggle{nullptr}, * child_text{ nullptr }, * del_btn{ nullptr };
	
	void OnCreate() override;

	void SetText(std::wstring text);

	void OnEditable(IEventOnEditable::State) override;

};

struct __StdVector : Component {
	void OnCreate() override;
	template<class T>
	void ReCreate(std::vector<T> vec) {

	}
};

struct VISUALIZER_DLL RightBarConstructor : Component
{
	bool isUpdated{ false };
	GameObject* scrollList{ nullptr }, *selected{ nullptr };
	std::map<size_t, std::vector<std::function<void()>>> update_functions;

	void Clear();

	void Create(GameObject* go);
	
	GameObject* CreateComponentPage(Component* comp);

	void CreateVariablePage(Component* comp, GameObject* page, VarData const& var, TypeBase* tb, float tab = 10);

	void OnCreate() override;

	void FixedUpdate10FPS() override;
	void Reload();
};

struct VISUALIZER_DLL RightBarConstructor2 : Component
{
	void Create(GameObject* go);
	void Clear();

private:
	GameObject
		* Page{ nullptr },
			* Top{ nullptr },
				* Top_Active{nullptr},
				* Top_GOName{nullptr},
				* Top_Settings{nullptr},
			* ComponentList{ nullptr },
			* Bottom{ nullptr },
		* VerticalScroll{ nullptr },
		* selected{ nullptr };

	std::map<size_t, GameObject*> List;
	std::map<size_t, std::vector<std::function<void()>>> update_functions;

	void UpdateGameObjectBar();

	void AddComponent(Component* comp);
	void DelComponent(size_t hash);

	GameObject* CreateComponentBar(Component* comp, GameObject* go);
	GameObject* CreateComponentBlock(Component* comp);

	GameObject* CreateSimpleVariableBlock();
	void CreateVariablePage(Component* comp, GameObject* page, VarData const& var, float tab = 10);


	void OnCreate() override;
	void FixedUpdate10FPS() override;
};

struct VISUALIZER_DLL LeftBarConstructor : Component {

	GameObject* scrollList{ nullptr };
	static inline GameObject* selected{ nullptr };

	void OnCreate() override;

	void FixedUpdate1FPS() override;

	void RecursiveCreate(GameObject* go, float margin, bool tree_active);
};


struct Saver {
	static void SelectFile(std::wstring _file);
	static void Save();
	static void Load(); 
private:
	static inline std::wstring file;
};