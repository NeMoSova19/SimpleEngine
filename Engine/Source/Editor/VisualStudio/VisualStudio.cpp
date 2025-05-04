#import "libid:80cc9f66-e7d8-4ddd-85b6-d9e6cd0e93e2" rename("GetObject", "DTE_GetObject") rename("SearchPath", "DTE_SearchPath") rename("ReplaceText", "DTE_ReplaceText") rename("FindText", "DTE_FindText")
#include <Editor/VisualStudio/VisualStudio.hpp>
#include <combaseapi.h>
#include <atlcomcli.h>
#include <iostream>
#include <fstream>
#include <thread>

namespace _EnvDTE {
    class VS_DTE2 {
    public:
        EnvDTE::_DTEPtr data;
    };
    class VS_Solution {
    public:
        EnvDTE::_SolutionPtr data;
    };
    class VS_Project {
    public:
        EnvDTE::ProjectPtr data;
    };
    class VS_ProjectItem {
    public:
        EnvDTE::ProjectItemPtr data;
    };
    class VS_ProjectItems {
    public:
        EnvDTE::ProjectItemsPtr data;
    };
}

bool FindItemInProject(EnvDTE::ProjectItemsPtr items, fs::path fileName, EnvDTE::ProjectItemPtr& ret_item);
bool FindItemInProject(EnvDTE::ProjectItemsPtr items, fs::path fileName);

VisualStudio::_::_() {
    auto hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE | COINIT_SPEED_OVER_MEMORY);
}

VisualStudio::_::~_() {
    CoUninitialize();
}

VisualStudio::VisualProject::VisualProject(_DTE2 dte, path solutionPath, _Project project)
    : dte(dte), solutionPath(solutionPath), project(project) 
{
    dte->data->UserControl = VARIANT_TRUE;
}

void VisualStudio::VisualProject::Activate() {
    dte->data->MainWindow->Activate();

    HWND hwnd = (HWND)dte->data->MainWindow->HWnd; // Получаем HWND главного окна

    if (hwnd) {
        ShowWindow(hwnd, SW_SHOW);   // Разворачиваем, если свернуто
    }
}

void VisualStudio::VisualProject::Save() {
    project->data->Save(project->data->FileName);
    dte->data->Solution->SaveAs(dte->data->Solution->FileName);
}

void VisualStudio::VisualProject::Close() {
    Save();
    dte->data->Quit();
}

void VisualStudio::VisualProject::OpenItem(path fileName) {
    path filePath = solutionPath / fileName;
    EnvDTE::ProjectItemPtr pi;
    bool exists = fs::exists(filePath);
    bool inProj = FindItemInProject(project->data->ProjectItems, filePath.filename(), pi);
    if (!exists) return;
    if (inProj) {
        pi->Open("{00000000-0000-0000-0000-000000000000}");
    }
    else {
        dte->data->ItemOperations->OpenFile(filePath.string().c_str(), "{00000000-0000-0000-0000-000000000000}");
    }
}

void VisualStudio::VisualProject::DeleteItem(path fileName) {
    path filePath = fileName.is_absolute() ? fileName : solutionPath / fileName;
    EnvDTE::ProjectItemPtr pi;
    bool exists = fs::exists(filePath);
    bool inProj = FindItemInProject(project->data->ProjectItems, filePath.filename(), pi);
    if (inProj) {
        pi->Delete();
    }
    if (exists) {
        fs::remove(filePath);
    }
}

void VisualStudio::VisualProject::CreateItem(path fileName) {
    path filePath = fileName.is_absolute() ? fileName : solutionPath / fileName;
    bool exists = fs::exists(filePath);
    bool inProj = FindItemInProject(project->data->ProjectItems, filePath.filename());

    if (exists && inProj) {
        return;
    }

    if (!exists && !inProj) {

        if (filePath.has_parent_path())
            fs::create_directories(filePath.parent_path());

        std::ofstream f(filePath);
        if (f.is_open()) {
            f.close();

            project->data->ProjectItems->AddFromFile(filePath.c_str());
            WaitForVisualStudioToBeReady(*this, "File.OpenFile");
            dte->data->ItemOperations->OpenFile(filePath.string().c_str(), "{00000000-0000-0000-0000-000000000000}");
        }
        return;
    }

    if (exists && !inProj) {
        auto item = project->data->ProjectItems->AddFromFile(filePath.c_str());
        WaitForVisualStudioToBeReady(*this, "File.OpenFile");
        dte->data->ItemOperations->OpenFile(filePath.string().c_str(), "{00000000-0000-0000-0000-000000000000}");
        return;
    }
}

void VisualStudio::VisualProject::WaitForVisualStudioToBeReady(VisualProject proj, string item) {
    const int retryCount = 20;
    int attempts = 0;
    while (attempts < retryCount) {
        try {
            if (proj.dte->data->Commands->Item(item.c_str(), -1)->IsAvailable) {
                break;
            }
        }
        catch (...) {}
        std::this_thread::sleep_for(200ms);
        attempts++;
    }
    if (attempts == retryCount) {
        throw std::exception("Visual Studio is busy and did not become ready in a reasonable amount of time.");
    }
}

bool FindItemInProject(EnvDTE::ProjectItemsPtr items, fs::path fileName, EnvDTE::ProjectItemPtr& ret_item) {
    for (long i = 0; i < items->Count; i++) {
        auto item = items->Item(i + 1);
        fs::path itemName((wchar_t*)item->Name);
        if (!itemName.compare(fileName)) {
            ret_item = item;
            return true;
        }
        if (item->ProjectItems && item->ProjectItems->Count > 0) {
            if (FindItemInProject(item->ProjectItems, fileName, ret_item)) {
                return true;
            }
        }
    }
    return false;
}

bool FindItemInProject(EnvDTE::ProjectItemsPtr items, fs::path fileName) {
    for (long i = 0; i < items->Count; i++) {
        auto item = items->Item(i + 1);
        fs::path itemName((wchar_t*)item->Name);
        if (!itemName.compare(fileName)) {
            return true;
        }
        if (item->ProjectItems && item->ProjectItems->Count > 0) {
            if (FindItemInProject(item->ProjectItems, fileName)) {
                return true;
            }
        }
    }
    return false;
}









std::optional<VisualStudio::VisualProject> VisualStudio::AnyOpenProject(path solutionPath) {
    std::optional<VisualProject> project = std::nullopt;
    if (IsProjectExist(solutionPath)) {
        project = TryGetInstance(solutionPath);
        if (project) {
            project->Activate();
            return project;
        }
        project = OpenNewProject(solutionPath);
        return project;
    }
    else {
        std::cerr << "Project not exist\n";
    }
    return project;
}

std::optional<VisualStudio::VisualProject> VisualStudio::CreateProject(path solutionPath)
{

    if (IsProjectExist(solutionPath)) {
        std::cerr << "Project already exist\n";
        return AnyOpenProject(solutionPath);
    }

    solutionPath = solutionPath.has_filename() ? solutionPath : solutionPath.parent_path();

    EnvDTE::_DTEPtr dte;
    CLSID clsid;
    HRESULT hr;

    hr = CLSIDFromProgID(L"VisualStudio.DTE.17.0", &clsid);
    if (FAILED(hr)) return std::nullopt;

    hr = dte.CreateInstance(clsid);
    if (FAILED(hr)) return std::nullopt;

    //dte->data->MainWindow->Visible = VARIANT_TRUE;

    path name = solutionPath.filename();

    dte->Solution->Create(solutionPath.string().c_str(), name.string().c_str());

    string projectTemplate = R"(external\visual-studio\2022\Community\Common7\IDE\ProjectTemplates\VC\WindowsDesktop\Empty\Empty.vstemplate)";

    string projectPath = solutionPath.string();
    if (projectPath.back() != '/' || projectPath.back() != '\\')
    {
        projectPath += '/';
    }

    dte->Solution->AddFromTemplate(projectTemplate.c_str(), projectPath.c_str(), name.string().c_str(), VARIANT_FALSE);

    dte->Solution->SaveAs((projectPath + name.string()).c_str());

    _DTE2 dte2 = std::make_shared<_EnvDTE::VS_DTE2>();
    dte2->data = dte;
    _Project pr = std::make_shared<_EnvDTE::VS_Project>();
    pr->data = dte->Solution->Projects->Item(1);
    VisualProject proj(dte2, solutionPath, pr);

    proj.Save();

    return proj;
}

std::optional<VisualStudio::VisualProject> VisualStudio::TryGetInstance(path solutionPath)
{
    path targetProjectName = solutionPath.has_filename() ? solutionPath : solutionPath.parent_path();
    targetProjectName = (targetProjectName / targetProjectName.filename().replace_extension(".sln"));

    CComPtr<IRunningObjectTable> pRot;
    HRESULT hr = GetRunningObjectTable(0, &pRot);
    if (FAILED(hr)) return std::nullopt;

    CComPtr<IEnumMoniker> pEnumMoniker;
    hr = pRot->EnumRunning(&pEnumMoniker);
    if (FAILED(hr)) return std::nullopt;

    pEnumMoniker->Reset();

    static std::wstring DteName = L"!VisualStudio.DTE.";

    CComPtr<IMoniker> pMoniker;
    while (pEnumMoniker->Next(1, &pMoniker, nullptr) == S_OK) {


        IBindCtx* ctx;
        CreateBindCtx(0, &ctx);
        wchar_t* str;

        pMoniker->GetDisplayName(ctx, nullptr, &str);

        std::wstring wstr(str);

        if (wstr.starts_with(DteName)) {

            CComPtr<IUnknown> temp;
            if (SUCCEEDED(pRot->GetObject(pMoniker, &temp)))
            {
                EnvDTE::_DTEPtr dte;

                if (SUCCEEDED(temp->QueryInterface(__uuidof(EnvDTE::_DTE), (void**)&dte)))
                {
                    if (!targetProjectName.compare((wchar_t*)dte->Solution->FullName)) {
                        dte->MainWindow->Activate();
                        _DTE2 dte2 = std::make_shared<_EnvDTE::VS_DTE2>();
                        dte2->data = dte;
                        _Project proj = std::make_shared<_EnvDTE::VS_Project>();
                        proj->data = dte->Solution->Projects->Item(1);
                        return VisualProject(dte2, solutionPath, proj);
                    }
                }
            }

        }

        ctx->Release();

        pMoniker.Release();
    }

    return std::nullopt;
}

bool VisualStudio::IsProjectExist(path solutionPath) {
    return fs::exists(solutionPath / solutionPath.filename().replace_extension(".sln"));
}

std::optional<VisualStudio::VisualProject> VisualStudio::OpenNewProject(path solutionPath) {
    solutionPath = solutionPath.has_filename() ? solutionPath : solutionPath.parent_path();
    path sln = solutionPath / solutionPath.filename().replace_extension(".sln");
    
    if (!fs::exists(sln)) {
        std::cerr << "Project not exist\n";
        return std::nullopt;
    }

    EnvDTE::_DTEPtr dte;
    HRESULT hr;
    CLSID clsid;
    hr = CLSIDFromProgID(L"VisualStudio.DTE.17.0", &clsid);
    if (FAILED(hr)) return std::nullopt;
    hr = dte.CreateInstance(clsid);
    if (FAILED(hr)) return std::nullopt;
    dte->MainWindow->Visible = VARIANT_TRUE;
    dte->Solution->Open(sln.string().c_str());

    _DTE2 dte2 = std::make_shared<_EnvDTE::VS_DTE2>();
    dte2->data = dte;
    _Project pr = std::make_shared<_EnvDTE::VS_Project>();
    pr->data = dte->Solution->Projects->Item(1);
    return VisualProject(dte2, solutionPath, pr);
}
