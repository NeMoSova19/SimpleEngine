#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Window/Windower.hpp>
#include <Engine/Components/UI/Mask.hpp>
#include <SFML/OpenGL.hpp>

#include <Engine/Debug/PerformanceProfiler.hpp>
#include <Engine/Events/KeyboardModule.hpp>
#include <Engine/Events/WindowModule.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <ImGUI/ImGUI.hpp>
#include <Windows.h>
#include <Editor/Components/OverViewPortGUI.hpp>
#include <Engine/FileManager/FileManager.hpp>

WNDPROC originalWindowProc = nullptr;

class DropTarget : public IDropTarget {
public:
	DropTarget(HWND hwnd) : m_hWnd(hwnd), m_refCount(1) {
		std::cout << "Constructor\n";
		dropArea = { 0, 0, 400, 400 }; // Определим область для перетаскивания
	}

	// IUnknown methods
	HRESULT __stdcall QueryInterface(REFIID riid, void** ppvObject) override {
		std::cout << "QueryInterface\n";
		if (riid == IID_IUnknown || riid == IID_IDropTarget) {
			*ppvObject = this;
			AddRef();
			return S_OK;
		}
		*ppvObject = nullptr;
		return E_NOINTERFACE;
	}

	ULONG __stdcall AddRef() override {
		std::cout << "AddRef\n";
		return ++m_refCount;
	}

	ULONG __stdcall Release() override {
		std::cout << "Release\n";
		if (--m_refCount == 0) {
			delete this;
			return 0;
		}
		return m_refCount;
	}

	// IDropTarget methods
	HRESULT __stdcall DragEnter(IDataObject* pDataObj, DWORD grfKeyState, POINTL pt, DWORD* pdwEffect) override {
		std::cout << "DragEnter\n";
		if (IsInDropArea(pt)) {
			*pdwEffect = DROPEFFECT_COPY; // Разрешаем перетаскивание
			SetCursor(LoadCursor(NULL, IDC_HAND)); // Изменяем курсор
		}
		else {
			*pdwEffect = DROPEFFECT_NONE; // Отклоняем перетаскивание
			SetCursor(LoadCursor(NULL, IDC_NO)); // Курсор "запрещено"
		}
		return S_OK;
	}

	HRESULT __stdcall DragOver(DWORD grfKeyState, POINTL pt, DWORD* pdwEffect) override {
		if (IsInDropArea(pt)) {
			*pdwEffect = DROPEFFECT_COPY;
			SetCursor(LoadCursor(NULL, IDC_HAND));
		}
		else {
			*pdwEffect = DROPEFFECT_NONE;
			SetCursor(LoadCursor(NULL, IDC_NO));
		}
		return S_OK;
	}

	HRESULT __stdcall DragLeave() override {
		std::cout << "DragLeave\n";
		SetCursor(LoadCursor(NULL, IDC_ARROW)); // Возвращаем курсор по умолчанию
		return S_OK;
	}

	HRESULT __stdcall Drop(IDataObject* pDataObj, DWORD grfKeyState, POINTL pt, DWORD* pdwEffect) override {
		std::cout << "Drop\n";
		if (IsInDropArea(pt)) {
			STGMEDIUM medium;
			FORMATETC format = { CF_HDROP, NULL, DVASPECT_CONTENT, -1, TYMED_HGLOBAL };

			if (SUCCEEDED(pDataObj->GetData(&format, &medium))) {
				HDROP hDrop = (HDROP)medium.hGlobal;
				UINT fileCount = DragQueryFileA(hDrop, 0xFFFFFFFF, NULL, 0);

				if (fileCount > 0) {
					char filePath[MAX_PATH];
					DragQueryFileA(hDrop, 0, filePath, MAX_PATH);
					std::cout << "File dropped: " << filePath << std::endl;
				}

				DragFinish(hDrop);
				ReleaseStgMedium(&medium);
				*pdwEffect = DROPEFFECT_COPY;
			}
			else {
				*pdwEffect = DROPEFFECT_NONE;
			}
		}
		else {
			*pdwEffect = DROPEFFECT_NONE;
		}
		return S_OK;
	}

private:
	HWND m_hWnd;
	LONG m_refCount;
	RECT dropArea;

	bool IsInDropArea(POINTL pt) {
		POINT cursorPos = { pt.x, pt.y };
		ScreenToClient(m_hWnd, &cursorPos);
		return PtInRect(&dropArea, cursorPos);
	}
};

void InitializeDragAndDrop(HWND hwnd) {
	// Инициализируем OLE
	OleInitialize(NULL);

	// Создаем и регистрируем наш DropTarget
	DropTarget* dropTarget = new DropTarget(hwnd);
	RegisterDragDrop(hwnd, dropTarget);
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

// Новый обработчик оконных сообщений
LRESULT CALLBACK CustomWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if (ImGui_ImplWin32_WndProcHandler(hwnd, uMsg, wParam, lParam)) return true;

	// Вызываем оригинальный обработчик сообщений для остальных событий
	return CallWindowProc(originalWindowProc, hwnd, uMsg, wParam, lParam);
}


void Windower::Create(Vector2 size, std::wstring name)
{
	sf::ContextSettings cs;
	cs.depthBits = 24;
	cs.stencilBits = 8;
	cs.majorVersion = 3;
	cs.minorVersion = 3;
	cs.antialiasingLevel = 4;
	rw.create(sf::VideoMode((uint32_t)size.x, (uint32_t)size.y), name, 7U, cs);
	rw.setFramerateLimit(60);
	rw.setActive(true);
	glEnable(GL_TEXTURE_2D);

	viewPort.create(1, 1);

	//InitializeDragAndDrop(rw.getSystemHandle()); // Инициализация OLE Drag-and-Drop
	
	originalWindowProc = (WNDPROC)SetWindowLongPtr(rw.getSystemHandle(), GWLP_WNDPROC, (LONG_PTR)CustomWindowProc);


	Windower::size = { (uint32_t)size.x, (uint32_t)size.y };
	title = name;


	// Setup Dear ImGui context
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;   // Enable Keyboard Controls
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;    // Enable Gamepad Controls
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;       // Enable Docking
	//io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
	io.ConfigDebugHighlightIdConflicts = false;

	// Добавляем пользовательский шрифт
	float fontSize = 14.0f; // Размер шрифта
	io.Fonts->AddFontFromFileTTF((ResourceManager::EnginePath / "Fonts/consola.ttf").string().c_str(), fontSize, 0, io.Fonts->GetGlyphRangesCyrillic());
	
	// После добавления шрифтов нужно пересоздать текстуры
	io.Fonts->Build();

	// Setup Dear ImGui style
	ImGui::StyleColorsDark();
	//ImGui::StyleColorsClassic();
	
	// Setup Platform/Renderer backends
	ImGui_ImplWin32_InitForOpenGL(rw.getSystemHandle());
	ImGui_ImplOpenGL3_Init();
}

void Windower::Clear(RGBA const& col)
{
	rw.clear(col);
	viewPort.clear(col);
	//glClearColor(col.r/255.f, col.g/255.f, col.b/255.f, col.a/255.f);
	//glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Windower::Display()
{
	if (!rw.isOpen()) return;
	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

	// Update and Render additional Platform Windows
	ImGuiIO& io = ImGui::GetIO(); (void)io;
	if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
	{
		ImGui::UpdatePlatformWindows();
		ImGui::RenderPlatformWindowsDefault();

	}

	// Present
	rw.display();
}

void Windower::Close()
{
	//RevokeDragDrop(rw.getSystemHandle()); // Отмена регистрации Drag-and-Drop
	//OleUninitialize(); // Деинициализация OLE
	//PostQuitMessage(0);

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();

	rw.close();
}

bool Windower::IsOpen()
{
	return rw.isOpen();
}

void Windower::Maximize()
{
	if (!isFullScreen) {
		::ShowWindow(rw.getSystemHandle(), SW_MAXIMIZE);
	}
}

void Windower::Normal()
{
	if (isFullScreen) {
		rw.create(sf::VideoMode(size.x, size.y), title, sf::Style::Default);
		isFullScreen = false;
		//CallResized();
	}
	else {
		::ShowWindow(rw.getSystemHandle(), SW_NORMAL);
	}
}

void Windower::Minimize()
{
	::ShowWindow(rw.getSystemHandle(), SW_MINIMIZE);
}


void Windower::FullScreen()
{
	if (!isFullScreen) {
		size = rw.getSize();
		auto vm = sf::VideoMode::getDesktopMode();
		SetSize({ (float)vm.width, (float)vm.height });
		rw.create(vm, title, sf::Style::Fullscreen);
		isFullScreen = true;
	}
}

void Windower::SetFrameRate(size_t fps)
{
	rw.setFramerateLimit((uint32_t)fps);
}

void Windower::SetVerticalSync(bool b)
{
	rw.setVerticalSyncEnabled(b);
}

void Windower::SetSize(Vector2 const& s)
{
	rw.setSize(s);
	WindowModule::CallResized({ (float)size.x, (float)size.y }, { s.x, s.y });
	size = { (uint32_t)s.x, (uint32_t)s.y };
}

void Windower::SetPosition(Vector2 const& p)
{
	rw.setPosition(p);
}

void Windower::SetCenter(Vector2 const& c)
{
	SetPosition(c - GetSize() / 2);
}

void Windower::Centered()
{
	auto desctop = sf::VideoMode::getDesktopMode();
	SetCenter({ desctop.width / 2.f, desctop.height / 2.f });
}

void Windower::SetTitle(std::wstring _title)
{
	rw.setTitle(title);
	title = _title;
}

std::wstring Windower::GetTitle()
{
	return title;
}

Vector2 Windower::GetSize()
{
	return rw.getSize();
}

Vector2 Windower::GetPosition()
{
	return rw.getPosition();
}

void Windower::CheckEvents()
{
	sf::Event e;
	while (rw.pollEvent(e)) {
		switch (e.type)
		{
		case sf::Event::EventType::Closed:  
			WindowModule::CallClosed(e);
			break;
        case sf::Event::EventType::Resized:               
			WindowModule::CallResized({ (float)size.x, (float)size.y }, { (float)e.size.width, (float)e.size.height });
			size = { (uint32_t)e.size.width, (uint32_t)e.size.height };
			break;

        case sf::Event::EventType::LostFocus:             
			WindowModule::CallLostFocus(e);
			break;
        case sf::Event::EventType::GainedFocus:  
			WindowModule::CallGainedFocus(e);
			break;
        

		case sf::Event::EventType::TextEntered:           
			KeyboardModule::CallTextEntered(e.text);
			break;
        case sf::Event::EventType::KeyPressed:   
			KeyboardModule::CallKeyPressed(e.key);
			break;
        case sf::Event::EventType::KeyReleased:        
			KeyboardModule::CallKeyReleased(e.key);
			break;


        case sf::Event::EventType::MouseWheelScrolled:    
			MouseModule::CallMouseWheelScrolled(e.mouseWheelScroll);
			break;
        case sf::Event::EventType::MouseButtonPressed:    
			MouseModule::CallMouseButtonPressed(e.mouseButton);
			break;
        case sf::Event::EventType::MouseButtonReleased:   
			MouseModule::CallMouseButtonReleased(e.mouseButton);
			break;
        case sf::Event::EventType::MouseMoved:            
			MouseModule::CallMouseMoved(e.mouseMove);
			break;
        case sf::Event::EventType::MouseEntered:          
			MouseModule::CallMouseEntered();
			break;
        case sf::Event::EventType::MouseLeft:
			MouseModule::CallMouseLeft();
			break;
		}
	}
	MouseModule::UpdateLogic();
	KeyboardModule::UpdateLogic();
	/*
	if (e.key.code == sf::Keyboard::F11) {
				if (isFullScreen) {
					Normal();
				}
				else {
					FullScreen();
				}
			}
			if (e.key.code == sf::Keyboard::F10) {
				Maximize();
			}
			if (e.key.code == sf::Keyboard::F9) {
				Minimize();
			}
			if (e.key.code == sf::Keyboard::F8) {
				Normal();
			}
	*/
}

void Windower::SetMouseCursor(MouseCursor mc)
{
	sf::Cursor cur;
	cur.loadFromSystem(sf::Cursor::Type(mc));
	rw.setMouseCursor(cur);
}