#pragma once
//#import "libid:80cc9f66-e7d8-4ddd-85b6-d9e6cd0e93e2" rename("GetObject", "DTE_GetObject") rename("SearchPath", "DTE_SearchPath") rename("ReplaceText", "DTE_ReplaceText") rename("FindText", "DTE_FindText")


#include <optional>
#include <filesystem>
#include <chrono>

using namespace std::chrono_literals;
namespace fs = std::filesystem;

namespace _EnvDTE {
    class VS_DTE2;
    class VS_Solution;
    class VS_Project;
    class VS_ProjectItem;
    class VS_ProjectItems;
}

class VisualStudio {
    using string = std::string;
    using path = std::filesystem::path;
    using _DTE2          = std::shared_ptr<_EnvDTE::VS_DTE2>;
    using _Solution      = std::shared_ptr<_EnvDTE::VS_Solution>;
    using _Project       = std::shared_ptr<_EnvDTE::VS_Project>;
    using _ProjectItem   = std::shared_ptr<_EnvDTE::VS_ProjectItem>;
    using _ProjectItems  = std::shared_ptr<_EnvDTE::VS_ProjectItems>;

public:
    class VisualProject {
        _DTE2 dte;
        path solutionPath;
        _Project project;

    public:
        VisualProject(_DTE2 dte, path solutionPath, _Project project);

        void Activate();
        void Save();
        void Close();
        void OpenItem(path fileName);
        void DeleteItem(string fileName);
        void CreateItem(path fileName);
        static void WaitForVisualStudioToBeReady(VisualProject proj, string item = "File.SaveAll");
    };

    static std::optional<VisualProject> AnyOpenProject(path solutionPath);
    static std::optional<VisualProject> CreateProject(path solutionPath);
    static std::optional<VisualProject> TryGetInstance(path solutionPath);
    static bool IsProjectExist(path solutionPath);

private:
    static std::optional<VisualProject> OpenNewProject(path solutionPath);

    static inline struct _ {
        _();
        ~_();
    } __init__;
};

/*
#pragma once
#import "libid:80cc9f66-e7d8-4ddd-85b6-d9e6cd0e93e2" rename("GetObject", "DTE_GetObject") rename("SearchPath", "DTE_SearchPath") rename("ReplaceText", "DTE_ReplaceText") rename("FindText", "DTE_FindText")

#include <combaseapi.h>
#include <atlcomcli.h>
#include <filesystem>
#include <iostream>
#include <fstream>
#include <chrono>
#include <thread>

using namespace std::chrono_literals;
namespace fs = std::filesystem;

class VisualStudio
{
    using string = std::string;
    using DTE2 = EnvDTE::_DTEPtr;
    using Solution = EnvDTE::Solution;
    using path = std::filesystem::path;
    using Project = EnvDTE::ProjectPtr;
    using ProjectItem = EnvDTE::ProjectItemPtr;
    using ProjectItems = EnvDTE::ProjectItemsPtr;

public:
    class VisualProject
    {
    public:
        DTE2 dte;
        path solutionPath;
        Project project;

        VisualProject(DTE2 dte, path solutionPath, Project project)
            : dte(dte), solutionPath(solutionPath), project(project)
        {
            dte->UserControl = VARIANT_TRUE;
        }

        void Activate()
        {
            dte->MainWindow->Activate();
        }

        void Save()
        {
            project->Save(project->FileName);
            dte->Solution->SaveAs(dte->Solution->FileName);
        }

        void Close()
        {
            Save();
            dte->Quit();
        }

        void OpenItem(path fileName)
        {
            // Путь к файлу
            path filePath = solutionPath / fileName;
            ProjectItem pi;

            bool exists = fs::exists(filePath);
            bool inProj = FindItemInProject(project->ProjectItems, filePath.filename(), pi);

            if (!exists) return;

            if (inProj) {
                pi->Open("{00000000-0000-0000-0000-000000000000}");
            }
            else {
                dte->ItemOperations->OpenFile(filePath.string().c_str(), "{00000000-0000-0000-0000-000000000000}");
            }
        }

        void DeleteItem(string fileName)
        {
            // Путь к файлу
            path filePath = solutionPath / fileName;
            ProjectItem pi;

            bool exists = fs::exists(filePath);
            bool inProj = FindItemInProject(project->ProjectItems, filePath.filename(), pi);

            if (inProj) {
                pi->Delete();
            }

            if (exists) {
                fs::remove(filePath);
            }
        }

        void CreateItem(path fileName)
        {
            // Путь к файлу
            path filePath = solutionPath / fileName;

            bool exists = fs::exists(filePath);
            bool inProj = FindItemInProject(project->ProjectItems, filePath.filename());

            if (exists && inProj) {
                return;
            }

            if (!exists && !inProj) {
                path fullPath = solutionPath / fileName;
                if (fullPath.has_parent_path())
                    fs::create_directories(fullPath.parent_path());
                std::ofstream f(fullPath);
                if (f.is_open())
                {
                    auto item = project->ProjectItems->AddFromFile(fullPath.c_str());
                    item->Open("{00000000-0000-0000-0000-000000000000}");
                    f.close();
                }
                return;
            }

            if (exists && !inProj) {
                auto item = project->ProjectItems->AddFromFile(fileName.c_str());
                item->Open("{00000000-0000-0000-0000-000000000000}");
                return;
            }

        }

        static void WaitForVisualStudioToBeReady(VisualProject proj, string item = "File.SaveAll")
        {
            const int retryCount = 20; // Количество попыток
            int attempts = 0;

            while (attempts < retryCount)
            {
                try
                {
                    if (proj.dte->Commands->Item(item.c_str(), -1)->IsAvailable)
                    {
                        break; // Если команда доступна, Visual Studio готова к дальнейшим действиям
                    }
                }
                catch (...)
                {
                }

                std::this_thread::sleep_for(200ms);
                attempts++;
            }

            if (attempts == retryCount)
            {
                throw std::exception("Visual Studio is busy and did not become ready in a reasonable amount of time.");
            }

        }

    private:

        static bool FindItemInProject(ProjectItems items, path fileName, ProjectItem& ret_item)
        {
            for (long i = 0; i < items->Count; i++)
            {
                ProjectItem item = items->Item(i + 1);

                path itemName((wchar_t*)item->Name);

                // Проверяем, является ли текущий элемент файлом
                if (!itemName.compare(fileName))
                {
                    ret_item = item;
                    return true;
                }

                // Если элемент содержит вложенные элементы, рекурсивно обходим их
                if (item->ProjectItems && item->ProjectItems->Count > 0)
                {
                    if (FindItemInProject(item->ProjectItems, fileName, ret_item))
                    {
                        return true;
                    }
                }
            }

            return false; // Файл не найден
        }

        static bool FindItemInProject(ProjectItems items, path fileName)
        {
            for (long i = 0; i < items->Count; i++)
            {
                ProjectItem item = items->Item(i + 1);

                path itemName((wchar_t*)item->Name);

                // Проверяем, является ли текущий элемент файлом
                if (!itemName.compare(fileName))
                {
                    return true;
                }

                // Если элемент содержит вложенные элементы, рекурсивно обходим их
                if (item->ProjectItems && item->ProjectItems->Count > 0)
                {
                    if (FindItemInProject(item->ProjectItems, fileName))
                    {
                        return true;
                    }
                }
            }

            return false; // Файл не найден
        }
    };

    static std::optional<VisualProject> AnyOpenProject(path solutionPath)
    {
        std::optional<VisualProject> project = std::nullopt;
        if (IsProjectExist(solutionPath))
        {
            project = TryGetInstance(solutionPath);
            if (project)
            {
                project->Activate();
                return project;
            }
            project = OpenNewProject(solutionPath);
            return project;
        }
        else
        {
            std::cerr << "Project not exist\n";
        }
        return project;
    }

    static std::optional<VisualProject> CreateProject(path solutionPath) {

        if (IsProjectExist(solutionPath)) {
            std::cerr << "Project already exist\n";
            return AnyOpenProject(solutionPath);
        }

        solutionPath = solutionPath.has_filename() ? solutionPath : solutionPath.parent_path();

        DTE2 dte;
        CLSID clsid;
        HRESULT hr;

        hr = CLSIDFromProgID(L"VisualStudio.DTE.17.0", &clsid);
        if (FAILED(hr)) return std::nullopt;

        hr = dte.CreateInstance(clsid);
        if (FAILED(hr)) return std::nullopt;

        dte->MainWindow->Visible = VARIANT_TRUE;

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

        VisualProject proj(dte, solutionPath, dte->Solution->Projects->Item(1));

        proj.Save();

        return proj;
    }

    static std::optional<VisualProject> TryGetInstance(path solutionPath) {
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
                if (SUCCEEDED(pRot->GetObjectA(pMoniker, &temp)))
                {
                    DTE2 dte;

                    if (SUCCEEDED(temp->QueryInterface(__uuidof(EnvDTE::_DTE), (void**)&dte)))
                    {
                        if (!targetProjectName.compare((wchar_t*)dte->Solution->FullName)) {
                            dte->MainWindow->Activate();
                            return VisualProject(dte, solutionPath, dte->Solution->Projects->Item(1));
                        }
                    }
                }

            }

            ctx->Release();

            pMoniker.Release();
        }

        return std::nullopt;
    }

    static bool IsProjectExist(path solutionPath)
    {
        return fs::exists(solutionPath);
    }

private:

    static std::optional<VisualProject> OpenNewProject(path solutionPath)
    {
        solutionPath = solutionPath.has_filename() ? solutionPath : solutionPath.parent_path();

        if (!IsProjectExist(solutionPath))
        {
            std::cerr << "Project not exist\n";
            return std::nullopt;
        }

        DTE2 dte;
        HRESULT hr;
        CLSID clsid;

        hr = CLSIDFromProgID(L"VisualStudio.DTE.17.0", &clsid);
        if (FAILED(hr)) return std::nullopt;

        hr = dte.CreateInstance(clsid);
        if (FAILED(hr)) return std::nullopt;

        dte->MainWindow->Visible = VARIANT_TRUE;

        path sln = solutionPath / solutionPath.filename().replace_extension(".sln");

        dte->Solution->Open(sln.string().c_str());

        return VisualProject(dte, solutionPath, dte->Solution->Projects->Item(1));

    }

    static inline struct _ {
        _() {
            auto hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE | COINIT_SPEED_OVER_MEMORY);
        }
        ~_() {
            CoUninitialize();
        }
    } __init__;
};
*/