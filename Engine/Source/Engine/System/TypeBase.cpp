#include <Engine/System/TypeBase.hpp>

VISUALIZER_DLL size_t TypeBase::GetHash()
{
	return 0;
}

std::string TypeBase::GetClassName()
{
	return GetClassDataf(GetHash()).name;
}

ClassData& TypeBase::GetClassData()
{
	return GetClassDataf(GetHash());
}

std::vector<VarData>& TypeBase::GetMembers()
{
	return GetClassDataf(GetHash()).sequence;
}

void TypeBase::DeSerialize(NJson const& js) {
	for (auto u : GetClassDataf(this->GetHash()).sequence) {
		try {
			if (js.contains(u.name)) {
				u.set_json(this, js[u.name]);
			}
			else std::cout << "Not found property " << u.name << " in DeSerialize\n";

		}
		catch (std::exception e) {
			std::cout << "Error in DeSerialize: " << e.what() << " in class " << GetClassDataf(this->GetHash()).name << '\n';
		}
	}
}
NJson TypeBase::Serialize() {
	NJson js;
	for (auto u : GetClassDataf(this->GetHash()).sequence) {
		try {
			js[u.name] = u.get_json(this);
		}
		catch (...) {
			js[u.name] = "coming soon";
			std::cout << "Not saved " << u.name << ' ' << (int)u.type << '\n';
		}
	}
	return js;
}