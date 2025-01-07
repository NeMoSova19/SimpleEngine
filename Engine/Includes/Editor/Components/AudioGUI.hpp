#pragma once
#include <Engine/System/Component.hpp>
#include <Engine/Components/SoundSource.hpp>
#include <Engine/Components/MusicSource.hpp>


struct AudioGUI : public virtual GraphicComponent {
	void Awake() override;
	void OnGUI() override;
	void OnDestroy() override;

	Engine engine;
};