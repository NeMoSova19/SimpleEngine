#include <Engine/Components/Controller/Controller.hpp>
//#include <Editor/Components/AudioGUI.hpp>

void Controller3::FixedUpdate()
{
	auto go = GetGameObject();
	float dir = dirs[0] - dirs[1];

	if (dir == 0) return;

	//go->GetComponent<AudioListener>()->AddAngle(dir * (fixedUpdateTime.GetUpdateTimeNow().count() / 1000000000.f) * speed);
}
