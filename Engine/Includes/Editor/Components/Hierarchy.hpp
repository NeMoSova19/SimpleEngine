#pragma once
#include <Engine/System/Component.hpp>

struct Hierarchy : public virtual GraphicComponent {

	static inline std::weak_ptr<GameObject> selectedObject;


	void Awake() override;

	void OnGUI() override;
	
	bool RecursiveVisit(/*Scene const& scene, */std::shared_ptr<GameObject> go);

	void VisitScenes();

	EMPTYCLASSREGISTER(Hierarchy)
};

