#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <SFML/Graphics.hpp>
#include <functional>
#include <vector>
#include <stack>
#include <map>
#include <Engine/Settings.hpp>


enum class MouseCursor {
	Default = 0,
	Text = 3,
	Horizontal = 5,
	Vertical = 6
};

struct VISUALIZER_DLL Windower
{
	static void Create(Vector2 size, std::wstring name);
	static void Clear(RGBA const& col = { 0,0,0 });
	static void Display();
	static void Close();
	static bool IsOpen();

	static void Maximize();
	static void Normal ();
	static void Minimize();
	static void FullScreen();

	static void SetTitle(std::wstring title);
	static std::wstring GetTitle();

	static void SetSize(Vector2 const& s);
	static void SetPosition(Vector2 const& p);
	static void SetCenter(Vector2 const& c);
	static void Centered();

	static Vector2 GetSize();
	static Vector2 GetPosition();

	static void CheckEvents();
	static Vector2 GetMousePosition();
	static Vector2 WinPosToCoords(Vector2 const& pos);
	static Vector2 WinPosToGlobal(Vector2 const& pos);
	static void SetMouseCursor(MouseCursor mc);

	static void Draw(sf::RectangleShape rect, sf::RenderStates rs = sf::RenderStates::Default);
	static void Draw(sf::Text txt, RenderStates rs = RenderStates());
	static void Draw(sf::VertexArray va, RenderStates rs = RenderStates());
	static void Draw(Vertex3* va, size_t size, sf::PrimitiveType pt, sf::RenderStates rs = sf::RenderStates::Default);

	static void AddEventCallback(sf::Event::EventType type, std::function<void(sf::Event)> function);

	static void PushMask(sf::FloatRect const&);
	static void PopMask();
private:
	static inline std::wstring title;
	static inline sf::Vector2u size;
	static inline bool isFullScreen{ false };
	static inline sf::Shader shader;
	static inline sf::RenderWindow rw;
	static inline std::stack<sf::FloatRect> MaskStack;
	static inline std::map<sf::Event::EventType, std::vector<std::function<void(sf::Event)>>> EventBinds;

	static void CallResized();
};