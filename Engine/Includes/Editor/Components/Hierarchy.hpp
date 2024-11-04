#pragma once
#include <Engine/System/Component.hpp>

struct Hierarchy : public virtual GraphicComponent {

	std::weak_ptr<GameObject> selectedObject;

	void Awake() override;

	void OnGUI() override;
	
	inline std::string W2S(std::wstring const& str) const;

	void RecursiveVisit(std::shared_ptr<GameObject> go, size_t spacesCnt = 0);
};

