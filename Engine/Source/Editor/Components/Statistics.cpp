#include <Editor/Components/Statistics.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Window/Time.hpp>
#include <ImGUI/ImGUI.hpp>
#include <format>

#include <Statistics/Proc_Info.hpp>
#include <Statistics/CPU_Intel.hpp>
#include <Statistics/GPU_Info.hpp>
#include <Statistics/RAM_Info.hpp>
#include <Statistics/ROM_Info.hpp>


void Statistics::OnGUI() {
	static std::chrono::system_clock::time_point prev_point = std::chrono::system_clock::now();

	if(ImGui::Begin("Statistics", 0, ImGuiWindowFlags_AlwaysAutoResize)) {

		ImGui::Text(std::format("Update average {:.3} ms/frame", updateTime.GetUpdateTimeNow().count() / 1000000.f).c_str());
		ImGui::Text(std::format("Update average {} FPS", updateTime.GetFpsNow()).c_str());

		ImGui::NewLine();

		ImGui::Text(std::format("Fixed  average {:.3} ms/frame", fixedUpdateTime.GetUpdateTimeNow().count() / 1000000.f).c_str());
		ImGui::Text(std::format("Fixed  average {} FPS", fixedUpdateTime.GetFpsNow()).c_str());

		ImGui::NewLine();

		// ============================================================
		static IO_Info::IObytes 	io_read{ 0 };
		static IO_Info::IObytes 	io_write{ 0 };

		static RAM_Info::RAMbytes	ram_usageByProc{ 0 };
		static RAM_Info::RAMbytes	ram_usage{ 0 };
		static RAM_Info::RAMbytes	ram_total = RAM_Info::TotalBytes();

		static CPU_Intel::CPUname	cpu_name = CPU_Intel::Name();
		static CPU_Intel::CPUtemp	cpu_temp{ 0 };
		static CPU_Intel::CPUfreq	cpu_freq{ 0 };
		static CPU_Intel::CPUload	cpu_load{ 0 };
		static CPU_Intel::CPUenergy	cpu_energyPack{ 0 };
		static CPU_Intel::CPUenergy	cpu_energyCores{ 0 };
		static CPU_Intel::CPUcount	cpu_physicalCores = CPU_Intel::NumberOfCores();
		static CPU_Intel::CPUcount	cpu_logicalCores = CPU_Intel::NumberOfThreads();

		static const auto& gpu_info = GPU_Info::GetCurrentDevice();
		static GPU_Info::GPUname	gpu_name = gpu_info.GetName();;
		static GPU_Info::GPUname	gpu_version = gpu_info.GetDriverVersion();;
		static GPU_Info::GPUmemory	gpu_memoryTotal{ 0 };
		static IGPU::IGPUmemory		gpu_memoryUsed{ 0 };
		static IGPU::IGPUpower 		gpu_power{ 0 };
		static IGPU::IGPUpercent	gpu_load{ 0 };
		static IGPU::IGPUtemp 		gpu_temp{ 0 };

		std::chrono::system_clock::time_point current_point = std::chrono::system_clock::now();
		if (std::chrono::duration_cast<std::chrono::milliseconds>(current_point - prev_point).count() > 1000) {
			prev_point = current_point;

			io_read			  = IO_Info::BytesRead();
			io_write		  = IO_Info::BytesWritten();

			ram_usageByProc	  = RAM_Info::BytesUsageByProc();
			ram_usage		  = RAM_Info::BytesUsageAll();

			cpu_temp		  = CPU_Intel::OverallTemperature();
			cpu_freq		  = CPU_Intel::OverallFrequency();
			cpu_load		  = CPU_Intel::OverallLoad();
			cpu_energyPack	  = CPU_Intel::PackageEnergy();
			cpu_energyCores	  = CPU_Intel::IAcoresEnergy();

			gpu_memoryTotal	  = gpu_info.GetMemorySize() / 1024 / 1024;
			gpu_memoryUsed	  = gpu_info.GetCurrentMemoryUsed();
			gpu_power		  = gpu_info.GetCurrentPower();
			gpu_load		  = gpu_info.GetCurrentUsed();
			gpu_temp		  = gpu_info.GetCurrentTemperature();

		}

		// ============================ IO =============================
		ImGui::Text("-------------> IO  <-------------");
		ImGui::Text(std::format("      read: {} kB", int(io_read / 1024.f * 10) / 10.f).c_str());
		ImGui::Text(std::format("     write: {} kB", int(io_write / 1024.f * 10) / 10.f).c_str());

        // ============================ RAM ============================
		ImGui::Text("-------------> RAM <-------------");
		ImGui::Text(std::format("     usage: {} MB", int(ram_usageByProc / 1024 / 1024.f * 10) / 10.f).c_str());
		ImGui::Text(std::format("     total: {:3.3} GB | {:3.3} GB", ram_usage / 1024 / 1024 / 1024.f, ram_total / 1024 / 1024 / 1024.f).c_str());
		
        // ============================ CPU ============================
		ImGui::Text("-------------> CPU <-------------");
        ImGui::Text(cpu_name.c_str());
        ImGui::Text(std::format("      load:  {:>3} %%", std::min(cpu_load, (uint16_t)100)).c_str());
        ImGui::Text(std::format("      freq: {:>4} MHz", cpu_freq).c_str());
        ImGui::Text(std::format("      temp:  {:>3} C", cpu_temp).c_str());
        ImGui::Text(std::format("     power:  {:>3} W | {:>3} W", cpu_energyPack, cpu_energyCores).c_str());
        ImGui::Text(std::format("  core cnt:  {:>3}", cpu_physicalCores).c_str());
        ImGui::Text(std::format("   thr cnt:  {:>3}", cpu_logicalCores).c_str());

        // ============================ GPU ============================
		ImGui::Text("-------------> GPU <-------------");
        ImGui::Text(gpu_name.c_str());
        ImGui::Text(std::format("   version: {}", gpu_version).c_str());
        ImGui::Text(std::format("     usage: {} %%", gpu_load).c_str());
        ImGui::Text(std::format(" mem usage: {} MB | {} MB", gpu_memoryUsed, gpu_memoryTotal).c_str());
        ImGui::Text(std::format("      temp: {} C", gpu_temp).c_str());
        ImGui::Text(std::format("     power: {} W", gpu_power).c_str());
        
        // =============================================================
		ImGui::NewLine();
	}
	ImGui::End();
}