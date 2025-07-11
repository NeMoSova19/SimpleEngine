// delegate.hpp
#pragma once
//#include <Engine/Serialization/Defines.hpp>
//#include <Engine/Serialization/Type.hpp>
#include <Engine/Events/ISubscribe.hpp>
#include <Engine/Events/Subscribe.hpp>
//#include <ImGUI/ImGUI.hpp>
#include <functional>
#include <memory>
#include <list>
//#include <Engine/Core/GameObject.hpp>

template<typename>
class Delegate;

template<typename Ret, typename... Args>
class Delegate<Ret(Args...)> {
public:
    struct Data {
        //std::string name;
        //void* classPtr{ nullptr };
        //std::shared_ptr<Function> func;
        std::function<Ret(Args...)> func;
        std::weak_ptr<SubscribeImpl<Ret(Args...)>> subImpl;
    };

    Delegate() = default;

    Delegate(Delegate const&) = delete;
    Delegate(Delegate &&) = delete;

    Delegate& operator =(Delegate const&) = delete;
    Delegate& operator =(Delegate&&) = delete;

    ~Delegate() {
        for (auto& data : functions) {
            if (data.subImpl.expired()) continue;
                data.subImpl.lock()->SetDeprecated();
        }
    }

    void operator()(Args... args) const {
        for (auto it = functions.rbegin(); it != functions.rend(); it++) {
            it->func( std::forward<Args>(args)... );
            //it->func->Apply(it->classPtr, { Type::GetTypeTemp(std::forward<Args>(args))... });
        }
    }

    std::shared_ptr<ISubscribe> Add(Ret(*func)(Args...)) {
        functions.emplace_front(Data{ func, {} });
        //functions.emplace_front(Data{ "None", nullptr, Function::GetFunction(func), {}});

        auto it = functions.begin();
        auto sub = std::make_shared<SubscribeImpl<Ret(Args...)>>([this, it] {
            functions.erase(it);
            });

        it->subImpl = sub;
        return sub;
    }

    template<class T>
    std::shared_ptr<ISubscribe> Add(T* obj, Ret(T::* method)(Args...)) {
        auto wrapper = [obj, method](Args... args) -> Ret {
            return (obj->*method)(std::forward<Args>(args)...);
            };
        
        functions.emplace_front(Data{ std::move(wrapper), {} });
        //functions.emplace_front(Data{ "None", nullptr, Function::GetFunction(method, obj), {} });

        auto it = functions.begin();
        auto sub = std::make_shared<SubscribeImpl<Ret(Args...)>>([this, it] {
            functions.erase(it);
            });

        it->subImpl = sub;
        return sub;
    }

    //std::shared_ptr<ISubscribe> Add(std::shared_ptr<Function> methodWithoutClass, void* classPtr, std::string funcName = "") {
    //    functions.emplace_front(Data{ funcName.empty()?"None":funcName, classPtr, methodWithoutClass, {} });
    //
    //    auto it = functions.begin();
    //    auto sub = std::make_shared<SubscribeImpl<Ret(Args...)>>([this, it] {
    //        functions.erase(it);
    //        });
    //
    //    it->subImpl = sub;
    //    return sub;
    //}

    inline size_t Size() const noexcept { return functions.size(); }
    inline bool Empty() const noexcept { return functions.empty(); }

private:
    std::list<Data> functions;


    //static Json ToJson(void* ptr);
    //static void FromJson(void* ptr, Json const& data);
    //static void InspectorView(Type& val, std::string name, size_t id);

    //CLASSREGISTER1(Delegate)
    //    Typer& typer = Typer::Get<Delegate>();
    //typer._to_json_self = ToJson;
    //typer._from_json_self = FromJson;
    //type->inspectorView = InspectorView;
    //CLASSREGISTER2(Delegate)
};

//template<typename Ret, typename ...Args>
//inline Json Delegate<Ret(Args...)>::ToJson(void* ptr)
//{
//    return Json("Delegate:" + std::to_string((size_t)ptr));
//}
//
//template<typename Ret, typename ...Args>
//inline void Delegate<Ret(Args...)>::FromJson(void* ptr, Json const& data)
//{
//}
//
//extern bool IterateByAll(std::function<bool(std::shared_ptr<Function>)> inspect, void*& retClassPtr, std::shared_ptr<Function>& retFunc, std::string& retName);
//
//template<typename Ret, typename ...Args>
//inline void Delegate<Ret(Args...)>::InspectorView(Type& val, std::string name, size_t id)
//{
//    Delegate<Ret(Args...)>& value = val.Get<Delegate<Ret(Args...)>>();
//
//    ImGui::TableSetColumnIndex(1);
//    if (ImGui::Button(std::format("Add##{}", (size_t)(&value)).c_str())) {
//        ImGui::OpenPopup(std::format("Add to Delegate [{}]##{}", Typer::Get<Delegate>().type_name, (size_t)(&value)).c_str());
//    }
//
//    ImGui::Indent();
//
//    for (auto it = value.functions.begin(); it != value.functions.end(); it++) {
//        Data& f = *it;
//        ImGui::TableNextRow(); 
//        //ImGui::TableSetColumnIndex(0);
//        ImGui::TableSetColumnIndex(1);
//        ImGui::TextUnformatted(f.name.c_str());
//        //ImGui::TextUnformatted("val");
//        ImGui::SameLine();
//        if (ImGui::Button(std::format("DEL##{}{}", (size_t)f.classPtr, (size_t)f.func.get()).c_str())) {
//            value.functions.erase(it);
//            break;
//        }
//    }
//
//    ImGui::Unindent();
//
//    if (ImGui::BeginPopupModal(std::format("Add to Delegate [{}]##{}", Typer::Get<Delegate>().type_name, (size_t)(&value)).c_str(), NULL, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings))
//    {
//        ImGui::SetNextWindowSizeConstraints(ImVec2(400, 200), ImVec2(800, 900));
//        ImGui::BeginChild("Functions list", ImVec2(400, 300), ImGuiChildFlags_AlwaysAutoResize | ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY);
//
//        std::string retType = Typer::Get<Ret>().type_name;
//        std::vector<Typer> argsType = { Typer::Get<Args>()... };
//
//        void* classPtr;
//        std::string funcName;
//        std::shared_ptr<Function> func;
//
//        if (IterateByAll([&](std::shared_ptr<Function> func)
//            {
//                if (func->GetReturnType().type_name == retType) {
//                    auto& args = func->GetTypeInfoArgs();
//                    if (argsType.size() == args.size()) {
//                        size_t i{ 0 };
//                        for (auto& arg : args) {
//                            if (argsType[i].type_name != arg.type_name) return false;
//                        }
//                        return true;
//                    }
//                }
//                return false;
//            }, classPtr, func, funcName))
//        {
//            value.Add(func, classPtr, funcName);
//        }
//
//
//        ImGui::EndChild();
//
//        if (ImGui::Button("Close")) {
//            ImGui::CloseCurrentPopup();
//        }
//
//        ImGui::EndPopup();
//    }
//
//}
//