#pragma once
#include <Engine/Graphics/RenderTarget.hpp>
#include <Engine/Window/VideoMode.hpp>
#include <Engine/Core/Vector2.hpp>
#include <Engine/Settings.hpp>
//#include <vector>
//#include <set>

//struct Camera;

enum WindowStyle {
    _OVERLAPPED = 0x00000000L,
    _POPUP = 0x80000000L,
    _CHILD = 0x40000000L,
    _MINIMIZE = 0x20000000L,
    _VISIBLE = 0x10000000L,
    _DISABLED = 0x08000000L,
    _CLIPSIBLINGS = 0x04000000L,
    _CLIPCHILDREN = 0x02000000L,
    _MAXIMIZE = 0x01000000L,
    _CAPTION = 0x00C00000L,
    _BORDER = 0x00800000L,
    _DLGFRAME = 0x00400000L,
    _VSCROLL = 0x00200000L,
    _HSCROLL = 0x00100000L,
    _SYSMENU = 0x00080000L,
    _THICKFRAME = 0x00040000L,
    _GROUP = 0x00020000L,
    _TABSTOP = 0x00010000L,

    _MINIMIZEBOX = 0x00020000L,
    _MAXIMIZEBOX = 0x00010000L,

    _OVERLAPPEDWINDOW = (_OVERLAPPED | \
        _CAPTION | \
        _SYSMENU | \
        _THICKFRAME | \
        _MINIMIZEBOX | \
        _MAXIMIZEBOX),

    _TILED = _OVERLAPPED,
    _ICONIC = _MINIMIZE,
    _SIZEBOX = _THICKFRAME,
    _TILEDWINDOW = _OVERLAPPEDWINDOW,

    _POPUPWINDOW = (_POPUP | _BORDER | _SYSMENU),

    _CHILDWINDOW = _CHILD
};

using WindowStyleInt = unsigned int;

struct ENGINE_API Window : RenderTarget
{
    static std::shared_ptr<Window> Create(Vector2i size, std::wstring name, WindowStyleInt styles, MonitorMode const& monitor = MonitorMode::GetPrimary());
    ~Window();

	bool Bind(bool active = true) const override;
	bool BindAsRenderTarget(bool active = true) override;

	void Display();
	void Close();
	bool IsOpen();

	void SetTitle(std::wstring title);
	std::wstring GetTitle();

	void SetSize(Vector2i const& s);
	void SetPosition(Vector2i const& p);
	void SetCenter(Vector2i const& c);
	void Centered();

    Vector2i GetSize() const override;
    Vector2i GetPosition() const;

    //Vector2 PixelToRelative(Vector2 p) override;
    //Vector2 RelativeToPixel(Vector2 p) override;

	void CheckEvents();

    void Maximize();
    void Normal();
    void Minimize();
    void FullScreen();

    void MakeCurrent() const;

    bool ContainsPoint(Vector2 screenPoint) const;
    //std::shared_ptr<Camera> GetCamera();

    static inline std::list<Window*> allOpenedWindows;

private:
	Window(Vector2i size, std::wstring name, WindowStyleInt styles, MonitorMode const& monitor);

    void SetPixelFormat();

    void CreateImGuiContext();

    void CreateHWND();

    void CreateHDC();

    void CreateHGLRC();

    void RegisterNotifications();

	std::wstring title;
	Vector2i size, pos;
    WindowStyleInt styles;
    MonitorMode const& monitor;

    bool is_running{true};
	bool isFullScreen{ false };

    intptr_t hwnd{ 0 }, hdc{ 0 }, hglrc{ 0 };
    long savedStyle{ 0 };
    static inline int g_pixelFormat{ 0 };
    void* hDevNotify;
    std::list<Window*>::iterator it;

    // —татический метод, который будет передан в WNDCLASS
    intptr_t __stdcall WndProc(intptr_t hWnd, unsigned int message, intptr_t wParam, intptr_t lParam);
    static intptr_t __stdcall StaticWndProc(intptr_t hWnd, unsigned int message, intptr_t wParam, intptr_t lParam);

    static void DimmyWindowTest();

    //static inline struct _ {
    //    _();
    //} __init_class__;
};