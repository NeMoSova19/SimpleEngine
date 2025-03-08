#pragma once
#include <Engine/Core/Vector2.hpp>
#include <Engine/Core/Color.hpp>
#include <SFML/Graphics.hpp>
#include <functional>
#include <vector>
#include <stack>
#include <map>
#include <Engine/Settings.hpp>
#include <Engine/Window/Viewport.hpp>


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

	static void SetFrameRate(size_t fps);
	static void SetVerticalSync(bool b);

	static void SetTitle(std::wstring title);
	static std::wstring GetTitle();

	static void SetSize(Vector2 const& s);
	static void SetPosition(Vector2 const& p);
	static void SetCenter(Vector2 const& c);
	static void Centered();

	static Vector2 GetSize();
	static Vector2 GetPosition();

	static void CheckEvents();
	static void SetMouseCursor(MouseCursor mc);

	//static void PushMask(sf::FloatRect const&);
	//static void PopMask();

	static sf::RenderTarget* GetRenderTarget() {
		return &rw;
	}
	static sf::Viewport* GetViewPortPtr() {
		return &viewPort;
	}
	static sf::Viewport& GetViewPort() {
		return viewPort;
	}

private:
	static inline std::wstring title;
	static inline sf::Vector2u size;
	static inline bool isFullScreen{ false };
	static inline sf::RenderWindow rw;
	static inline sf::Viewport viewPort;
	//static inline sf::Shader shader;
	//static inline std::stack<sf::FloatRect> MaskStack;
};