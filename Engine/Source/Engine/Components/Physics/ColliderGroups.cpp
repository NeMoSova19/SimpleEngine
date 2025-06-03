#include <Engine/Components/Physics/ColliderGroups.hpp>
#include <ImGUI/ImGUI.hpp>


bool ColliderGroup::IsWhiteList() const
{
    return isWhiteList;
}

void ColliderGroup::IsWhiteList(bool flag)
{
    isWhiteList = flag;
}

const std::string& ColliderGroup::GetName() const
{
    return name;
}

const std::unordered_set<std::string>& ColliderGroup::GetList() const
{
    return list;
}

const std::unordered_map<std::string, std::shared_ptr<ColliderGroup>>& ColliderGroup::GetGroupsList() const
{
    return groupsList;
}

std::shared_ptr<ColliderGroup> ColliderGroup::GetDefault() {
    if (groupsList.contains("Default")) return groupsList["Default"];
    return groupsList["Default"] = std::shared_ptr<ColliderGroup>(new ColliderGroup("Default"));
}

bool ColliderGroup::CreateNewGroup(std::string name) {
    if (name.empty()) return false;
    if (groupsList.contains(name)) return false;
	groupsList[name] = std::shared_ptr<ColliderGroup>(new ColliderGroup(name));
    return true;
}

bool ColliderGroup::Insert(std::string groupName)
{
    if (groupsList.contains(groupName)) {
        auto groupThis = groupsList[name];
        auto group = groupsList[groupName];

        if (groupThis->list.contains(groupName)) return false;
        
        if (group->isWhiteList == groupThis->isWhiteList)
        {
            groupThis->list.insert(groupName);
            group->list.insert(name);
        }
        else
        {
            groupThis->list.insert(groupName);
            group->list.erase(name);
        }

        return true;
    }
    
    return false;
}

bool ColliderGroup::Erase(std::string groupName)
{
    if (groupsList.contains(groupName)) {
        auto groupThis = groupsList[name];
        auto group = groupsList[groupName];

        if (!groupThis->list.contains(groupName)) return false;

        if (group->isWhiteList == groupThis->isWhiteList)
        {
            groupThis->list.erase(groupName);
            group->list.erase(name);
        }
        else
        {
            groupThis->list.erase(groupName);
            group->list.insert(name);
        }

        return true;
    }

    return false;
}

//bool ColliderGroup::DeleteGroup()
//{
//    if (groupsList[name] == GetDefault()) return false;
//
//    return true;
//}


ColliderGroup::ColliderGroup(std::string name) : name(name) {};

void ColliderGroup::inspectorViewPtr(Type& var, std::string name, size_t id)
{
    std::shared_ptr<SharedObject_> obj = var.CastToSharedObject();
    std::shared_ptr<ColliderGroup> groupObj = std::dynamic_pointer_cast<ColliderGroup>(obj);
    size_t ptr_id = var.GetAddress();

    if (groupObj)
    {
        if (ImGui::Button(std::format("{}##{}", groupObj->name, ptr_id).c_str())) {
            ImGui::OpenPopup(std::format("Select group [{}]##{}", var.type->pointer_type_name, ptr_id).c_str());
        }

        ImGui::Indent();
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        ImGui::TextUnformatted("isWhiteList");
        ImGui::TableSetColumnIndex(1);

        if (ImGui::Checkbox(std::format("##isWhiteList{}", id).c_str(), &groupObj->isWhiteList)) 
        {
            for (auto& [name, group] : groupsList) 
            {
                if (group == groupObj) continue;
                bool flag = !groupObj->list.contains(name);
                if (flag) {
                    groupObj->list.insert(name);
                }
                else {
                    groupObj->list.erase(name);
                }
            }
        }

        for (auto& [name, group] : groupsList) {
            if (group == groupObj) continue;
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted(name.c_str());
            ImGui::TableSetColumnIndex(1);
            bool flag = groupObj->list.contains(name);
            if (ImGui::Checkbox(std::format("##{}{}", name, id).c_str(), &flag)) {
                if (group->isWhiteList == groupObj->isWhiteList) 
                {
                    if (flag) {
                        groupObj->list.insert(name);
                        group->list.insert(groupObj->name);
                    }
                    else {
                        groupObj->list.erase(name);
                        group->list.erase(groupObj->name);
                    }
                }
                else 
                {
                    if (flag) {
                        groupObj->list.insert(name);
                        group->list.erase(groupObj->name);
                    }
                    else {
                        groupObj->list.erase(name);
                        group->list.insert(groupObj->name);
                    }
                }
            }
        }

        ImGui::Unindent();
    }
    else
    {
        if (ImGui::Button(std::format("None [{}]##{}", var.type->pointer_type_name, ptr_id).c_str())) {
            ImGui::OpenPopup(std::format("Select group [{}]##{}", var.type->pointer_type_name, ptr_id).c_str());
        }
    }

    if (ImGui::BeginPopupModal(std::format("Select group [{}]##{}", var.type->pointer_type_name, ptr_id).c_str(), NULL, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {

        ImGui::BeginChild(std::format("GroupList", ptr_id).c_str(), ImVec2(400, 300), true);

        for (auto& [name, inst] : groupsList) {
            if (ImGui::Button(std::format("{}##{}", name, ptr_id).c_str())) {
                var.ResetShared(inst->GetSharedPtr());
                ImGui::CloseCurrentPopup();
            }

        }

        ImGui::EndChild();

        static std::string input;

        ImGui::InputText("Group list name##gcftyuhjknb", &input, ImGuiInputTextFlags_CharsNoBlank);
        ImGui::SameLine();
        if (ImGui::Button("Create")) {
            if (ColliderGroup::CreateNewGroup(input)) {
                input = "";
            }
        }

        if (ImGui::Button("Close")) {
            ImGui::CloseCurrentPopup();
            input = "";
        }

        ImGui::EndPopup();
    }
        



}
    
void ColliderGroup::OnLoadData(Json data)
{
    for (auto& [key, value] : data.items()) {
        ColliderGroup::CreateNewGroup(key);
    }

    for (auto& [key, value] : data.items()) {
        groupsList[key]->isWhiteList = data[key]["isWhiteList"];
        groupsList[key]->list = data[key]["list"];
    }
}

Json ColliderGroup::OnSaveData()
{
    Json data;
    for (auto& [key, value] : groupsList) {
        data[key]["isWhiteList"] = value->isWhiteList;
        data[key]["list"] = value->list;
    }
    return data;
}