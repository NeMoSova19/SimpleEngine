#include <Engine/FileManager/FileManager.hpp>
#include <Engine/Events/KeyboardModule.hpp>
#include <Engine/Events/WindowModule.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <Engine/Window/Window.hpp>
#include <Engine/Debug/PerformanceProfiler.hpp>
#include <Windows.h>
#include <../resource.h>


//#include <ImGui/imgui.h>
//#include <ImGui/imgui_impl_win32.h>
//#include <ImGui/imgui_impl_opengl3.h>
#include <ImGUI/ImGUI.hpp>

//#include <GL/gl.h>
//#include <GL/eglew.h>
#include <GL/glew.h>
//#include <GL/GLU.h>
//#include <GL/glxew.h>
#include <GL/wglew.h>

//#include <Editor/Components/OverViewPortGUI.hpp>
//#include <Engine/Debug/PerformanceProfiler.hpp>
//#include <Engine/Core/ITransform.hpp>
//#include <Engine/Components/UI/Mask.hpp>


#include <Dbt.h>
#include <Hidsdi.h>
#include <SetupAPI.h>
#include <iostream>
#include <hidclass.h>
#include <Engine/Input/DualSense.hpp>


//WNDPROC originalWindowProc = nullptr;
//
//class DropTarget : public IDropTarget {
//public:
//	DropTarget(HWND hwnd) : m_hWnd(hwnd), m_refCount(1) {
//		std::cout << "Constructor\n";
//		dropArea = { 0, 0, 400, 400 }; // Определим область для перетаскивания
//	}
//
//	// IUnknown methods
//	HRESULT __stdcall QueryInterface(REFIID riid, void** ppvObject) override {
//		std::cout << "QueryInterface\n";
//		if (riid == IID_IUnknown || riid == IID_IDropTarget) {
//			*ppvObject = this;
//			AddRef();
//			return S_OK;
//		}
//		*ppvObject = nullptr;
//		return E_NOINTERFACE;
//	}
//
//	ULONG __stdcall AddRef() override {
//		std::cout << "AddRef\n";
//		return ++m_refCount;
//	}
//
//	ULONG __stdcall Release() override {
//		std::cout << "Release\n";
//		if (--m_refCount == 0) {
//			delete this;
//			return 0;
//		}
//		return m_refCount;
//	}
//
//	// IDropTarget methods
//	HRESULT __stdcall DragEnter(IDataObject* pDataObj, DWORD grfKeyState, POINTL pt, DWORD* pdwEffect) override {
//		std::cout << "DragEnter\n";
//		if (IsInDropArea(pt)) {
//			*pdwEffect = DROPEFFECT_COPY; // Разрешаем перетаскивание
//			SetCursor(LoadCursor(NULL, IDC_HAND)); // Изменяем курсор
//		}
//		else {
//			*pdwEffect = DROPEFFECT_NONE; // Отклоняем перетаскивание
//			SetCursor(LoadCursor(NULL, IDC_NO)); // Курсор "запрещено"
//		}
//		return S_OK;
//	}
//
//	HRESULT __stdcall DragOver(DWORD grfKeyState, POINTL pt, DWORD* pdwEffect) override {
//		if (IsInDropArea(pt)) {
//			*pdwEffect = DROPEFFECT_COPY;
//			SetCursor(LoadCursor(NULL, IDC_HAND));
//		}
//		else {
//			*pdwEffect = DROPEFFECT_NONE;
//			SetCursor(LoadCursor(NULL, IDC_NO));
//		}
//		return S_OK;
//	}
//
//	HRESULT __stdcall DragLeave() override {
//		std::cout << "DragLeave\n";
//		SetCursor(LoadCursor(NULL, IDC_ARROW)); // Возвращаем курсор по умолчанию
//		return S_OK;
//	}
//
//	HRESULT __stdcall Drop(IDataObject* pDataObj, DWORD grfKeyState, POINTL pt, DWORD* pdwEffect) override {
//		std::cout << "Drop\n";
//		if (IsInDropArea(pt)) {
//			STGMEDIUM medium;
//			FORMATETC format = { CF_HDROP, NULL, DVASPECT_CONTENT, -1, TYMED_HGLOBAL };
//
//			if (SUCCEEDED(pDataObj->GetData(&format, &medium))) {
//				HDROP hDrop = (HDROP)medium.hGlobal;
//				UINT fileCount = DragQueryFileA(hDrop, 0xFFFFFFFF, NULL, 0);
//
//				if (fileCount > 0) {
//					char filePath[MAX_PATH];
//					DragQueryFileA(hDrop, 0, filePath, MAX_PATH);
//					std::cout << "File dropped: " << filePath << std::endl;
//				}
//
//				DragFinish(hDrop);
//				ReleaseStgMedium(&medium);
//				*pdwEffect = DROPEFFECT_COPY;
//			}
//			else {
//				*pdwEffect = DROPEFFECT_NONE;
//			}
//		}
//		else {
//			*pdwEffect = DROPEFFECT_NONE;
//		}
//		return S_OK;
//	}
//
//private:
//	HWND m_hWnd;
//	LONG m_refCount;
//	RECT dropArea;
//
//	bool IsInDropArea(POINTL pt) {
//		POINT cursorPos = { pt.x, pt.y };
//		ScreenToClient(m_hWnd, &cursorPos);
//		return PtInRect(&dropArea, cursorPos);
//	}
//};
//
//void InitializeDragAndDrop(HWND hwnd) {
//	// Инициализируем OLE
//	OleInitialize(NULL);
//
//	// Создаем и регистрируем наш DropTarget
//	DropTarget* dropTarget = new DropTarget(hwnd);
//	RegisterDragDrop(hwnd, dropTarget);
//}




//
//// Новый обработчик оконных сообщений
//LRESULT CALLBACK CustomWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
//{
//	if (ImGui_ImplWin32_WndProcHandler(hwnd, uMsg, wParam, lParam)) return true;
//
//	// Вызываем оригинальный обработчик сообщений для остальных событий
//	return CallWindowProc(originalWindowProc, hwnd, uMsg, wParam, lParam);
//}

HGLRC CreateModernContext(HDC hdc) {
	// Атрибуты: версия OpenGL 4.5, профиль Core
	int attribs[] = {
		WGL_CONTEXT_MAJOR_VERSION_ARB, 4,
		WGL_CONTEXT_MINOR_VERSION_ARB, 6,
		WGL_CONTEXT_PROFILE_MASK_ARB,  WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
		// Можно добавить флаг отладки:
		WGL_CONTEXT_FLAGS_ARB, WGL_CONTEXT_DEBUG_BIT_ARB,
		0 // конец списка
	};
	
	HGLRC hglrc = wglCreateContextAttribsARB(hdc, 0, attribs);
	if (!hglrc) {
		MessageBoxA(nullptr, "wglCreateContextAttribsARB failed", "Error", MB_OK);
		exit(1);
	}
	return hglrc;
}

bool IsSystemDarkThemeEnabled()
{
	DWORD value = 1;
	DWORD size = sizeof(value);
	RegGetValueA(
		HKEY_CURRENT_USER,
		"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
		"AppsUseLightTheme",
		RRF_RT_REG_DWORD, nullptr, &value, &size
	);
	return value == 0; // 0 — ТЁМНАЯ тема
}

void Window::SetPixelFormat()
{
	PIXELFORMATDESCRIPTOR pfd = {};
	pfd.nSize = sizeof(pfd);
	pfd.nVersion = 1;
	pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	pfd.iPixelType = PFD_TYPE_RGBA;
	pfd.cColorBits = 32;
	pfd.cDepthBits = 24;
	pfd.cStencilBits = 8;
	pfd.iLayerType = PFD_MAIN_PLANE;

	g_pixelFormat = ChoosePixelFormat((HDC)Window::hdc, &pfd);
	if (g_pixelFormat == 0) {
		DWORD err = GetLastError();
		Logger::LogErr("ChoosePixelFormat returned 0. GetLastError() = {}", err);
		MessageBoxA(nullptr, "Не удалось найти подходящий PixelFormat.", "Error", MB_ICONERROR);
		exit(-1);
	}

	BOOL setRes = ::SetPixelFormat((HDC)Window::hdc, g_pixelFormat, &pfd);
	if (!setRes) {
		DWORD err = GetLastError();
		Logger::LogErr("SetPixelFormat failed. GetLastError() = {}", err);
		MessageBoxA(nullptr, "SetPixelFormat failed.", "Error", MB_ICONERROR);
		exit(-1);
	}
}

void Window::CreateImGuiContext() 
{
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();

	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

	Logger::LogDbg("Dear ImGui version: {}", IMGUI_VERSION);
	ImGui::StyleColorsDark();

	// ImGui_ImplWin32_Init ожидает HWND (void* совместимый)
	if (!ImGui_ImplWin32_Init((void*)hwnd)) {
		Logger::LogErr("ImGui_ImplWin32_Init failed");
		throw std::runtime_error("ImGui_ImplWin32_Init failed");
	}

	// ВАЖНО: контекст должен быть current в ЭТОМ потоке прямо сейчас.
	if (!wglGetCurrentContext()) {
		Logger::LogErr("OpenGL context is NOT current at ImGui init time!");
		throw std::runtime_error("OpenGL context is not current");
	}

	// Явно передаём версию GLSL — это безопасно и часто нужно:
	const char* glsl_version = "#version 430 core";
	if (!ImGui_ImplOpenGL3_Init()) {
		Logger::LogErr("ImGui_ImplOpenGL3_Init failed");
		throw std::runtime_error("ImGui_ImplOpenGL3_Init failed");
	}

	// Добавляем пользовательский шрифт
	io.Fonts->Clear();
	ImFontConfig cfg;
	float fontSize = 12.0f; // Размер шрифта
	io.Fonts->AddFontFromFileTTF((ResourceManager::EnginePath / "Fonts/consola.ttf").string().c_str(), fontSize, &cfg, io.Fonts->GetGlyphRangesCyrillic());
}

void Window::CreateHWND() 
{
	bool dark = IsSystemDarkThemeEnabled();
	HBRUSH g_hBackgroundBrush = CreateSolidBrush(dark ? RGB(0, 0, 0) : RGB(255, 255, 255)); // или другой фон

	WNDCLASSEX wc =
	{
	sizeof(WNDCLASSEX),
	CS_OWNDC, //CS_CLASSDC
	(WNDPROC)StaticWndProc,
	0, 0,
	GetModuleHandle(NULL), NULL, NULL, NULL, NULL,
	title.c_str(),
	NULL
	};
	wc.hInstance = GetModuleHandle(nullptr);
	wc.hIcon = LoadIcon(wc.hInstance, MAKEINTRESOURCE(IDI_ICON1));      // Большая иконка
	wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wc.hbrBackground = g_hBackgroundBrush;

	RegisterClassEx(&wc);

	// Получаем рабочую область монитора
	MONITORINFOEXW monitorInfo = {};
	monitorInfo.cbSize = sizeof(monitorInfo);
	GetMonitorInfoW((HMONITOR)monitor.handle, &monitorInfo);
	RECT rc = monitorInfo.rcWork;

	// Желаемый размер клиентской области
	RECT rect = { 0, 0, size.x, size.y };

	// Учитываем стили окна (рамки, заголовок и т.д.)
	AdjustWindowRect(&rect, styles, FALSE);

	// Рассчитываем реальные размеры окна
	int windowWidth = rect.right - rect.left;
	int windowHeight = rect.bottom - rect.top;

	// Центрируем окно по центру монитора
	int windowPosX = rc.left + (rc.right - rc.left - windowWidth) / 2;
	int windowPosY = rc.top + (rc.bottom - rc.top - windowHeight) / 2;

	pos = { windowPosX, windowPosY };

	// Создание окна
	hwnd = (intptr_t)CreateWindow(
		wc.lpszClassName,
		title.c_str(),
		styles,
		windowPosX, windowPosY,
		windowWidth, windowHeight,
		nullptr, nullptr,
		wc.hInstance,
		reinterpret_cast<LPVOID>(this)
	);

	if (!hwnd) {
		Logger::LogErrST("Window create error");
		throw std::exception("Window create error");
	}
}

void Window::CreateHDC()
{
	hdc = (intptr_t)GetDC((HWND)hwnd);
}

void Window::CreateHGLRC()
{
	// legacy context — нужен чтобы получить расширения и инициализировать GLEW
	hglrc = (intptr_t)wglCreateContext((HDC)Window::hdc);
	if (!hglrc) {
		DWORD err = GetLastError();
		Logger::LogErr("wglCreateContext failed: {}", err);
		throw std::runtime_error("wglCreateContext failed");
	}

	if (!wglMakeCurrent((HDC)Window::hdc, (HGLRC)hglrc)) {
		DWORD err = GetLastError();
		Logger::LogErr("wglMakeCurrent failed: {}", err);
		throw std::runtime_error("wglMakeCurrent failed");
	}

	// Перед glewInit включаем experimental (часто требуется для core/modern)
	glewExperimental = GL_TRUE;
	GLenum glewRes = glewInit();
	if (glewRes != GLEW_OK) {
		Logger::LogErr("glewInit failed: {}", (const char*)glewGetErrorString(glewRes));
		throw std::runtime_error("glewInit failed");
	}

	const GLubyte* ver = glGetString(GL_VERSION);
	if (!ver) {
		Logger::LogErr("glGetString(GL_VERSION) returned NULL after glewInit!");
		throw std::runtime_error("OpenGL context not current or not initialized");
	}
	Logger::LogDbg("OpenGL version: {}", (const char*)ver);

//#if DEBUG
//	HGLRC hglrc_new = CreateModernContext((HDC)hdc);
//	
//	wglMakeCurrent(nullptr, nullptr);
//	wglDeleteContext((HGLRC)hglrc);
//	wglMakeCurrent((HDC)hdc, hglrc_new);
//#endif
}

void Window::RegisterNotifications()
{
	// Уведомления HID устройств
	DEV_BROADCAST_DEVICEINTERFACE notificationFilter = {};
	notificationFilter.dbcc_size = sizeof(DEV_BROADCAST_DEVICEINTERFACE);
	notificationFilter.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
	notificationFilter.dbcc_classguid = GUID_DEVINTERFACE_HID;

	hDevNotify = (void*)RegisterDeviceNotification((HANDLE)hwnd, &notificationFilter, DEVICE_NOTIFY_WINDOW_HANDLE);
}

Window::Window(Vector2i size, std::wstring name, WindowStyleInt styles, MonitorMode const& monitor) :
	size(size), title(name), styles(styles), monitor(monitor)
{
	PerformanceProfiler pp("Stage 1 - init window");
	
	SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2); // отключение DPI scale

	DimmyWindowTest();

	CreateHWND();

	CreateHDC();

	SetPixelFormat();

	CreateHGLRC();

	CreateImGuiContext();

	allOpenedWindows.push_front(this);
	it = allOpenedWindows.begin();
	
	RegisterNotifications();
}

Window::~Window()
{
	allOpenedWindows.erase(it);

	UnregisterDeviceNotification((HDEVNOTIFY)hDevNotify);

	wglMakeCurrent(NULL, NULL);
	
	if (hglrc)
	{
		wglDeleteContext((HGLRC)hglrc);
	}

	// Освобождение контекста устройства
	if (hdc)
	{
		ReleaseDC((HWND)hwnd, (HDC)hdc);
	}

	// Уничтожение окна
	if (hwnd)
	{
		DestroyWindow((HWND)hwnd);
	}

}

std::shared_ptr<Window> Window::Create(Vector2i size, std::wstring name, WindowStyleInt styles, MonitorMode const& monitor)
{
	return std::shared_ptr<Window>(new Window(size, name, styles, monitor));
}

void Window::Display()
{
	//ImGui::Render();
	//ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

	// Update and Render additional Platform Windows
	//ImGuiIO& io = ImGui::GetIO();
	//if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
	//{
	//	ImGui::UpdatePlatformWindows();
	//	ImGui::RenderPlatformWindowsDefault();
	//}

	::SwapBuffers((HDC)hdc);
}

void Window::Close()
{
	//RevokeDragDrop(rw.getSystemHandle()); // Отмена регистрации Drag-and-Drop
	//OleUninitialize(); // Деинициализация OLE

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();

	PostQuitMessage(0);
}

bool Window::IsOpen()
{
	return is_running;
}

void Window::Maximize()
{
	if (!isFullScreen) {
		::ShowWindow((HWND)hwnd, SW_MAXIMIZE);
	}
}

void Window::Normal()
{
	if (isFullScreen) {
		// Восстанавливаем стандартный стиль окна с рамками и заголовком.
		// Здесь можно установить WS_OVERLAPPEDWINDOW, но учтите,
		// что стиль окна может отличаться в зависимости от ваших требований.
		SetWindowLong((HWND)hwnd, GWL_STYLE, savedStyle);

		// При выходе из полноэкранного режима часто требуется восстановить прежние размеры и позицию окна.
		// Допустим, мы хотим вернуть окно размером 800x600 и расположить его в позиции (100, 100).
		SetWindowPos((HWND)hwnd, nullptr, pos.x, pos.y, size.x, size.y, SWP_NOZORDER | SWP_FRAMECHANGED);
	}
	else {
		::ShowWindow((HWND)hwnd, SW_NORMAL);
	}
}

void Window::Minimize()
{
	::ShowWindow((HWND)hwnd, SW_MINIMIZE);
}


void Window::FullScreen()
{
	// Сохраняем текущий стиль окна, если нужно его потом восстановить.
	// Здесь предполагается, что вы сохраняете предыдущее состояние где-то отдельно.
	LONG style = GetWindowLong((HWND)hwnd, GWL_STYLE);
	savedStyle = style;
	style &= ~(WS_OVERLAPPEDWINDOW); // Убираем стандартные оконные рамки и заголовок
	SetWindowLong((HWND)hwnd, GWL_STYLE, style);

	// Получаем размеры экрана
	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);

	// Переводим окно в полноэкранный режим
	SetWindowPos((HWND)hwnd, nullptr, 0, 0, screenWidth, screenHeight,
		SWP_NOZORDER | SWP_FRAMECHANGED);
}

void Window::MakeCurrent() const
{
	wglMakeCurrent((HDC)Window::hdc, (HGLRC)hglrc);
	ImGui_ImplOpenGL3_Init();
}

void Window::SetSize(Vector2i const& s)
{
	size = s;
	SetWindowPos((HWND)hwnd, nullptr, 0, 0, s.x, s.y, SWP_NOZORDER | SWP_NOMOVE);
}

void Window::SetPosition(Vector2i const& p)
{
	pos = p;
	SetWindowPos((HWND)hwnd, nullptr, p.x, p.y, 0, 0, SWP_NOZORDER | SWP_NOSIZE);
}

void Window::SetCenter(Vector2i const& c)
{
	//SetPosition(c - GetSize() / 2);
}

void Window::Centered()
{
	//auto desctop = sf::VideoMode::getDesktopMode();
	//SetCenter({ desctop.width / 2.f, desctop.height / 2.f });
}

void Window::SetTitle(std::wstring _title)
{
	title = _title;
	SetWindowTextW((HWND)hwnd, title.c_str());
}

std::wstring Window::GetTitle()
{
	return title;
}

Vector2i Window::GetSize() const
{
	return size;
}

Vector2i Window::GetPosition() const
{
	return pos;
}

void Window::CheckEvents()
{
	MSG msg;
	while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	MouseModule::UpdateLogic();
	KeyboardModule::UpdateLogic();
	DualSenseManager::UpdateLogic();
}


bool Window::Bind(bool active) const
{
	glBindTexture(GL_TEXTURE_2D, 0);
	return true;
}

bool Window::BindAsRenderTarget(bool active)
{
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	//glViewport(size.x * viewport.GetLeft(), size.y * viewport.GetTop(), size.x * viewport.GetWidth(), size.y * viewport.GetHeight());
	glViewport(0, 0, size.x, size.y);
	return true;
}

bool Window::ContainsPoint(Vector2 screenPoint) const
{
	return screenPoint.AllMoreEqThan(0) && screenPoint.AllLessEqThan(size);
}

//std::shared_ptr<Camera> Window::GetCamera()
//{
//	return Camera::GetCameraOnRenderTarget(GetSharedPtr<RenderTarget>());
//}


extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

#define LOINT(l) ((short)(WORD)(((DWORD_PTR)(l)) & 0xffff))
#define HIINT(l) ((short)(WORD)((((DWORD_PTR)(l)) >> 16) & 0xffff))

intptr_t CALLBACK Window::WndProc(intptr_t hWnd_, unsigned int message, intptr_t wParam, intptr_t lParam) {

	static bool m_IsMouseLeave{ true };
	HWND hWnd = (HWND)hWnd_;

	if (ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam))
		return true;

	switch (message) {

	case WM_DEVICECHANGE:
	{
		if (wParam == DBT_DEVICEARRIVAL) {
			PDEV_BROADCAST_HDR hdr = (PDEV_BROADCAST_HDR)lParam;
			if (hdr->dbch_devicetype == DBT_DEVTYP_DEVICEINTERFACE) {
				PDEV_BROADCAST_DEVICEINTERFACE deviceInterface = (PDEV_BROADCAST_DEVICEINTERFACE)hdr;
				Logger::LogDbg("Устройство подключено: {}", _to_ANSI(deviceInterface->dbcc_name));

				DS5::DeviceEnumInfo dei;
				if (DualSenseManager::IsDualSenseAndFill(deviceInterface->dbcc_name, &dei)) {
					DualSenseManager::AddNewManually(dei);
				}
			}
		}
		else if (wParam == DBT_DEVICEREMOVECOMPLETE) {
			PDEV_BROADCAST_HDR hdr = (PDEV_BROADCAST_HDR)lParam;
			if (hdr->dbch_devicetype == DBT_DEVTYP_DEVICEINTERFACE) {
				PDEV_BROADCAST_DEVICEINTERFACE deviceInterface = (PDEV_BROADCAST_DEVICEINTERFACE)hdr;
				Logger::LogDbg("Устройство отключено: {}", _to_ANSI(deviceInterface->dbcc_name));

				DualSenseManager::DeleteManually(deviceInterface->dbcc_name);
			}
		}

	}

		/* Создание / разрушение окна */

		// Событие создания окна
	case WM_CREATE:
	{
		Event e(Event::Type::WindowCreate, 0);
	}
	break;

	// Событие уничтожения окна
	case WM_DESTROY:
	{
		WindowModule::CallClosed(Event(Event::Type::None));
		is_running = false;
		//if (renderThread.joinable()) renderThread.join();
		PostQuitMessage(0);
	}
	break;

	/* Изменение размера окна */

	case WM_SIZE: {
		Event e(Event::Type::WindowResize);

		Vector2 prevSize = size;
		size.x = e.size.width  = LOWORD(lParam);
		size.y = e.size.height = HIWORD(lParam);

		WindowModule::CallResized({ prevSize.x, prevSize.y }, { (float)e.size.width, (float)e.size.height });

		Event::PushToQueue(std::move(e));
	} break;

	case WM_MOVE: {

		pos.x = LOWORD(lParam);
		pos.y = HIWORD(lParam);

	} break;

				/* События окна */

				// Событие активации/деактивации окна
	case WM_ACTIVATE:
	{
		Event e(Event::Type::WindowActivate);

		e.windowActivate.ActivationState = LOWORD(wParam);
		e.windowActivate.Minimized = HIWORD(wParam);

		Event::PushToQueue(std::move(e));
	}
	break;

	// Событие установки фокуса
	case WM_SETFOCUS:
	{
		Event e(Event::Type::WindowSetFocus, 0);
		WindowModule::CallGainedFocus(e);
	}
	break;

	// Событие потери фокуса
	case WM_KILLFOCUS:
	{
		Event e(Event::Type::WindowLostFocus, 0);
		WindowModule::CallLostFocus(e);
	}
	break;

	// Событие закрытия окна (например, нажатие кнопки "Закрыть")
	//case WM_CLOSE:
	//{
	//    DestroyWindow(hWnd);    // Инициируем уничтожение окна
	//}
	//break;

	/* События мыши */

	// Позиция мыши
	case WM_MOUSEMOVE: {
		if (m_IsMouseLeave) {
			m_IsMouseLeave = false;
			MouseModule::CallMouseEntered(hWnd_);
			Event e(Event::Type::MouseEnter, 0);
		}

		MouseModule::SetNewPosition({ (float)LOINT(lParam), (float)HIINT(lParam) });

		//Event e(Event::Type::MouseMove);
		//
		//e.mouseMove.x = LOINT(lParam);
		//e.mouseMove.y = HIINT(lParam);
		//
		////Logger::LogErr("MouseMove");
		//
		//MouseModule::CallMouseMoved(e.mouseMove);
		//Event::PushToQueue(std::move(e));
	} break;

	case WM_NCMOUSELEAVE:
	{
		m_IsMouseLeave = true;
		MouseModule::CallMouseLeft();
		Event e(Event::Type::MouseLeave, 0);
	}
	break;

	// Левая кнопка 
	case WM_LBUTTONDOWN: {
		Event e(Event::Type::MousePress);
		e.mouseButton.button = Mouse::Button::Left;
		e.mouseButton.x = LOINT(lParam);
		e.mouseButton.y = HIINT(lParam);
		MouseModule::CallMouseButtonPressed(e.mouseButton);
		Event::PushToQueue(std::move(e));
	} break;
	case WM_LBUTTONUP: {
		Event e(Event::Type::MouseRelease);
		e.mouseButton.button = Mouse::Button::Left;
		e.mouseButton.x = LOINT(lParam);
		e.mouseButton.y = HIINT(lParam);
		MouseModule::CallMouseButtonReleased(e.mouseButton);
		Event::PushToQueue(std::move(e));
	} break;

					 // Правая кнопка
	case WM_RBUTTONDOWN: {
		Event e(Event::Type::MousePress);
		e.mouseButton.button = Mouse::Button::Right;
		e.mouseButton.x = LOINT(lParam);
		e.mouseButton.y = HIINT(lParam);
		MouseModule::CallMouseButtonPressed(e.mouseButton);
		Event::PushToQueue(std::move(e));
	} break;
	case WM_RBUTTONUP: {
		Event e(Event::Type::MouseRelease);
		e.mouseButton.button = Mouse::Button::Right;
		e.mouseButton.x = LOINT(lParam);
		e.mouseButton.y = HIINT(lParam);
		MouseModule::CallMouseButtonReleased(e.mouseButton);
		Event::PushToQueue(std::move(e));
	} break;

					 // Средняя кнопка
	case WM_MBUTTONDOWN: {
		Event e(Event::Type::MousePress);
		e.mouseButton.button = Mouse::Button::Middle;
		e.mouseButton.x = LOINT(lParam);
		e.mouseButton.y = HIINT(lParam);
		MouseModule::CallMouseButtonPressed(e.mouseButton);
		Event::PushToQueue(std::move(e));
	} break;
	case WM_MBUTTONUP: {
		Event e(Event::Type::MouseRelease);
		e.mouseButton.button = Mouse::Button::Middle;
		e.mouseButton.x = LOINT(lParam);
		e.mouseButton.y = HIINT(lParam);
		MouseModule::CallMouseButtonReleased(e.mouseButton);
		Event::PushToQueue(std::move(e));
	} break;

					 // Дополнительные кнопки (XBUTTON1/XBUTTON2)
	case WM_XBUTTONDOWN: {
		// Проверить, какая кнопка нажата (HIWORD(wParam))
		if (GET_XBUTTON_WPARAM(wParam) == XBUTTON1) {
			Event e(Event::Type::MousePress);
			e.mouseButton.button = Mouse::Button::Side1;
			e.mouseButton.x = LOINT(lParam);
			e.mouseButton.y = HIINT(lParam);
			MouseModule::CallMouseButtonPressed(e.mouseButton);
			Event::PushToQueue(std::move(e));
		}
		else if (GET_XBUTTON_WPARAM(wParam) == XBUTTON2) {
			Event e(Event::Type::MouseRelease);
			e.mouseButton.button = Mouse::Button::Side1;
			e.mouseButton.x = LOINT(lParam);
			e.mouseButton.y = HIINT(lParam);
			MouseModule::CallMouseButtonPressed(e.mouseButton);
			Event::PushToQueue(std::move(e));
		}
	} break;

	case WM_XBUTTONUP: {
		if (GET_XBUTTON_WPARAM(wParam) == XBUTTON1) {
			Event e(Event::Type::MousePress);
			e.mouseButton.button = Mouse::Button::Side2;
			e.mouseButton.x = LOINT(lParam);
			e.mouseButton.y = HIINT(lParam);
			MouseModule::CallMouseButtonReleased(e.mouseButton);
			Event::PushToQueue(std::move(e));
		}
		else if (GET_XBUTTON_WPARAM(wParam) == XBUTTON2) {
			Event e(Event::Type::MouseRelease);
			e.mouseButton.button = Mouse::Button::Side2;
			e.mouseButton.x = LOINT(lParam);
			e.mouseButton.y = HIINT(lParam);
			MouseModule::CallMouseButtonReleased(e.mouseButton);
			Event::PushToQueue(std::move(e));
		}
	} break;

					 // Колесико мыши
	case WM_MOUSEWHEEL: {
		Event e(Event::Type::MouseWheel);
		e.mouseWheel.delta.y = GET_WHEEL_DELTA_WPARAM(wParam);
		e.mouseWheel.x = LOINT(lParam);
		e.mouseWheel.y = HIINT(lParam);
		MouseModule::CallMouseWheelScrolled(e.mouseWheel);
		Event::PushToQueue(std::move(e));
	} break;

	case WM_MOUSEHWHEEL: {
		Event e(Event::Type::MouseWheel);
		e.mouseWheel.delta.x = GET_WHEEL_DELTA_WPARAM(wParam);
		e.mouseWheel.x = LOINT(lParam);
		e.mouseWheel.y = HIINT(lParam);
		MouseModule::CallMouseWheelScrolled(e.mouseWheel);
		Event::PushToQueue(std::move(e));
	} break;

					   /* События клавиатуры */

	case WM_SYSKEYDOWN:
	case WM_KEYDOWN: {
		Event e(Event::Type::KeyboardPress);
		e.key.code = static_cast<Keyboard::Key>(wParam);
		KeyboardModule::CallKeyPressed(e.key);
		Event::PushToQueue(std::move(e));
	} break;

	case WM_SYSKEYUP:
	case WM_KEYUP: {
		Event e(Event::Type::KeyboardRelease);
		e.key.code = static_cast<Keyboard::Key>(wParam);
		KeyboardModule::CallKeyReleased(e.key);
		Event::PushToQueue(std::move(e));
	} break;

	case WM_CHAR: {
		if (wParam != VK_ESCAPE && wParam != VK_BACK) {
			Event e(Event::Type::KeyboardChar);
			e.character.character = static_cast<wchar_t>(wParam);
			KeyboardModule::CallTextEntered(e.character);
			Event::PushToQueue(std::move(e));
		}
	} break;

	default:
		break;
	}
	//ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam);
	return DefWindowProc(hWnd, message, wParam, lParam);
}

intptr_t __stdcall Window::StaticWndProc(intptr_t hWnd, unsigned int message, intptr_t wParam, intptr_t lParam)
{
		Window* pThis = nullptr;

		// Извлекаем указатель на класс из данных окна
		if (message == WM_NCCREATE) {
			CREATESTRUCT* pCreate = reinterpret_cast<CREATESTRUCT*>(lParam);
			pThis = static_cast<Window*>(pCreate->lpCreateParams);
			SetWindowLongPtr((HWND)hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));
		}
		else {
			pThis = reinterpret_cast<Window*>(GetWindowLongPtr((HWND)hWnd, GWLP_USERDATA));
		}

		// Вызываем нестатический метод, если указатель корректен
		return pThis ? pThis->WndProc(hWnd, message, wParam, lParam) : DefWindowProc((HWND)hWnd, message, wParam, lParam);
}

void Window::DimmyWindowTest()
{
	// ----------------------------------------------------------------------------
	// 1. Регистрируем класс временного окна
	// ----------------------------------------------------------------------------
	WNDCLASSA wc = {};
	wc.style = CS_OWNDC;
	wc.lpfnWndProc = DefWindowProcA;
	wc.hInstance = GetModuleHandle(nullptr);
	wc.lpszClassName = "Dummy_WGL";
	RegisterClassA(&wc);

	// ----------------------------------------------------------------------------
	// 2. Создаем скрытое окно
	// ----------------------------------------------------------------------------
	HWND hwndDummy = CreateWindowA(
		wc.lpszClassName, "Dummy OpenGL Window",
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT,
		1, 1,
		nullptr, nullptr,
		wc.hInstance, nullptr
	);

	HDC hdcDummy = GetDC(hwndDummy);

	// ----------------------------------------------------------------------------
	// 3. Формат пикселя — локальный, НЕ передается в основное окно!
	// ----------------------------------------------------------------------------
	PIXELFORMATDESCRIPTOR pfd = {
		sizeof(PIXELFORMATDESCRIPTOR),
		1,
		PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER,
		PFD_TYPE_RGBA,
		32,
		0,0,0,0,0,0,
		0,
		0,
		0,
		0,0,0,0,
		24,
		8,
		0,
		PFD_MAIN_PLANE,
		0,
		0,0,0
	};

	// ----------------------------------------------------------------------------
	// 4. Устанавливаем pixel format ТОЛЬКО для dummy окна
	// ----------------------------------------------------------------------------
	int dummyPF = ChoosePixelFormat(hdcDummy, &pfd);
	if (dummyPF == 0) {
		MessageBoxA(nullptr, "ChoosePixelFormat failed (dummy).", "Error", MB_OK);
		exit(-1);
	}

	if (!::SetPixelFormat(hdcDummy, dummyPF, &pfd)) {
		MessageBoxA(nullptr, "SetPixelFormat failed (dummy).", "Error", MB_OK);
		exit(-1);
	}

	// ----------------------------------------------------------------------------
	// 5. Создаем временный OpenGL контекст
	// ----------------------------------------------------------------------------
	HGLRC rcDummy = wglCreateContext(hdcDummy);
	if (!rcDummy) {
		MessageBoxA(nullptr, "wglCreateContext failed (dummy).", "Error", MB_OK);
		exit(-1);
	}

	wglMakeCurrent(hdcDummy, rcDummy);

	// ----------------------------------------------------------------------------
	// 6. Загружаем wgl расширения (главная цель dummy окна)
	// ----------------------------------------------------------------------------
	// пример: wglCreateContextAttribsARB = (PFNWGLCREATECONTEXTATTRIBSARBPROC)
	//         wglGetProcAddress("wglCreateContextAttribsARB");
	// и т.п.

	// ----------------------------------------------------------------------------
	// 7. Чистим за собой
	// ----------------------------------------------------------------------------
	wglMakeCurrent(nullptr, nullptr);
	wglDeleteContext(rcDummy);

	ReleaseDC(hwndDummy, hdcDummy);
	DestroyWindow(hwndDummy);
	UnregisterClassA(wc.lpszClassName, wc.hInstance);

}