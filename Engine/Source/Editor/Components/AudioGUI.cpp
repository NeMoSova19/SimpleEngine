#include <Editor/Components/AudioGUI.hpp>
#include <Engine/System/GameObject.hpp>
#include <ImGUI/ImGUI.hpp>
#include <format>

void AudioGUI::Awake()
{
    engine.SetVolume(0.1f);
    auto& s = engine.AddSound("Engine\\Bin\\Audio\\bg\\Beats A.wav");
    s.SetGlobalLeftInMilliseconds(0);
}

void AudioGUI::OnDestroy()
{
}

void AudioGUI::OnGUI() {
    ImGui::Begin("Audio Player");


        // Отображение имени трека
        ImGui::Text("Track");
        float engine_pos = engine.GetCursorInSeconds();
        static float pos{ 0 };

        // Ползунок для отображения текущей позиции
        if (ImGui::SliderFloat("##Position", &engine_pos, 0.0f, 50.f, "Position: %.2f sec")) 
        {
            pos = engine_pos;
        }
        if (ImGui::IsItemDeactivatedAfterEdit())
        {
            engine.SetCursorInMilliseconds(pos * 1000);
        }

        // Кнопки управления
        if (ImGui::Button("Start##0")) {
            engine.Start();
        }
        ImGui::SameLine();
        if (ImGui::Button("Pause##0")) {
            engine.Pause();
        }
        ImGui::SameLine();
        if (ImGui::Button("Stop##0")) {
            engine.Stop();
        }

        ImGui::NewLine();

        // P1
        if (ImGui::Button("Left##0")) {
            if (engine.sounds.front().GetGlobalLeftInPcmFrames() >= 48000) {
                engine.sounds.front().SetGlobalLeftInPcmFrames(engine.sounds.front().GetGlobalLeftInPcmFrames() - 48000);
            }
            else {
                engine.sounds.front().SetGlobalLeftInPcmFrames(0);
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Right##0")) {
            engine.sounds.front().SetGlobalLeftInPcmFrames(engine.sounds.front().GetGlobalLeftInPcmFrames() + 48000);
        }
        ImGui::SameLine();
        ImGui::Text(std::format("P1 at {} sec", engine.sounds.front().GetGlobalLeftInPcmFrames()/48000.f).c_str());




        // P2
        if (ImGui::Button("Left##1")) {
            if (engine.sounds.front().GetGlobalRightInPcmFrames() >= 48000) {
                engine.sounds.front().SetGlobalRightInPcmFrames(engine.sounds.front().GetGlobalRightInPcmFrames() - 48000);
            }
            else {
                engine.sounds.front().SetGlobalRightInPcmFrames(0);
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Right##1")) {
            engine.sounds.front().SetGlobalRightInPcmFrames(engine.sounds.front().GetGlobalRightInPcmFrames() + 48000);
        }
        ImGui::SameLine();
        ImGui::Text(std::format("P2 at {} sec", engine.sounds.front().GetGlobalRightInPcmFrames() / 48000.f).c_str());

        


        // P3
        if (ImGui::Button("Left##2")) {
            if (engine.sounds.front().GetLocalLeftInPcmFrames() >= 48000) {
                engine.sounds.front().SetLocalLeftInPcmFrames(engine.sounds.front().GetLocalLeftInPcmFrames() - 48000);
            }
            else {
                engine.sounds.front().SetLocalLeftInPcmFrames(0);
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Right##2")) {
            engine.sounds.front().SetLocalLeftInPcmFrames(engine.sounds.front().GetLocalLeftInPcmFrames() + 48000);
        }
        ImGui::SameLine();
        ImGui::Text(std::format("P3 at {} sec", engine.sounds.front().GetLocalLeftInPcmFrames() / 48000.f).c_str());




        // P4
        if (ImGui::Button("Left##3")) {
            if (engine.sounds.front().GetLocalRightInPcmFrames() >= 48000) {
                engine.sounds.front().SetLocalRightInPcmFrames(engine.sounds.front().GetLocalRightInPcmFrames() - 48000);
            }
            else {
                engine.sounds.front().SetLocalRightInPcmFrames(0);
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Right##3")) {
            engine.sounds.front().SetLocalRightInPcmFrames(engine.sounds.front().GetLocalRightInPcmFrames() + 48000);
        }
        ImGui::SameLine();
        ImGui::Text(std::format("P4 at {} sec", engine.sounds.front().GetLocalRightInPcmFrames() / 48000.f).c_str());




        // P5
        if (ImGui::Button("Left##4")) {
            if (engine.sounds.front().GetCutLengthInPcmFrames() >= 48000) {
                engine.sounds.front().SetCutLengthInPcmFrames(engine.sounds.front().GetCutLengthInPcmFrames() - 48000);
            }
            else {
                engine.sounds.front().SetCutLengthInPcmFrames(0);
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Right##4")) {
            engine.sounds.front().SetCutLengthInPcmFrames(engine.sounds.front().GetCutLengthInPcmFrames() + 48000);
        }
        ImGui::SameLine();
        ImGui::Text(std::format("P5 at {} sec", engine.sounds.front().GetCutLengthInPcmFrames() / 48000.f).c_str());




        // P6
        ImGui::Text(std::format("P6 at {} sec", engine.sounds.front().GetFullLengthInPcmFrames() / 48000.f).c_str());




        // Position
        if (ImGui::Button("Left##5")) {
            if (engine.sounds.front().GetPosition() >= 48000) {
                engine.sounds.front().SetPosition(engine.sounds.front().GetPosition() - 48000);
            }
            else {
                engine.sounds.front().SetPosition(0);
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Right##5")) {
            engine.sounds.front().SetPosition(engine.sounds.front().GetPosition() + 48000);
        }
        ImGui::SameLine();
        ImGui::Text(std::format("Position at {} sec", engine.sounds.front().GetPosition() / 48000.f).c_str());





        {
            ImGui::Text("Delete sounds:");
            size_t i{ 0 };
            auto it = engine.sounds.begin();
            for (; it != engine.sounds.end(); it++) {
                i++;
                if (ImGui::Button((it->name + "##" + std::to_string(i)).c_str())) {
                    it->Destroy();
                    break;
                }
                ImGui::SameLine();
            }
            ImGui::NewLine();
        }

    ImGui::End();
}