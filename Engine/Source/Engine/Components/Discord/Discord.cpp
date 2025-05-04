#include <Engine/Components/Discord/Discord.hpp>
#include <Windows.h>
#include <tlhelp32.h>

bool IsDiscordRunning() {
    // Создаем снимок всех процессов в системе
    HANDLE hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hProcessSnap == INVALID_HANDLE_VALUE) {
        std::cerr << "Failed to create process snapshot\n";
        return false;
    }

    PROCESSENTRY32 pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32);

    // Получаем информацию о первом процессе
    if (!Process32First(hProcessSnap, &pe32)) {
        std::cerr << "Failed to retrieve the first process\n";
        CloseHandle(hProcessSnap);
        return false;
    }

    // Проходим по всем процессам и ищем Discord
    do {
        //_stricmp
        if (_wcsicmp(pe32.szExeFile, L"Discord.exe") == 0) {
            CloseHandle(hProcessSnap);
            return true;
        }
    } while (Process32Next(hProcessSnap, &pe32));
    
    // Закрываем дескриптор снимка
    CloseHandle(hProcessSnap);
    return false;
}

void Discord::Start() {
    if (!IsDiscordRunning()) return;

    discord::Core* core{};
    
    auto result = discord::Core::Create(1320883728679043153, DiscordCreateFlags_Default, &core);
    state.core.reset(core);
    if (!state.core) {
        std::cout << "Failed to instantiate discord core! (err " << static_cast<int>(result) << ")\n";
        std::exit(-1);
    }

    isInitialized = true;

    core->UserManager().OnCurrentUserUpdate.Connect([&]() {
        state.core->UserManager().GetCurrentUser(&state.currentUser);

        std::cout << "Current user updated: " << state.currentUser.GetUsername() << "#"
            << state.currentUser.GetDiscriminator() << "\n";

        });


    discord::Activity activity{};

    activity.SetType(discord::ActivityType::Playing);
    activity.SetState("Playing");
    //activity.GetTimestamps().SetStart(1507665886);
    //activity.GetTimestamps().SetEnd(1507665886);
    activity.GetAssets().SetLargeImage("embedded_cover");
    activity.GetAssets().SetLargeText("It's me");
    activity.GetParty().SetId("ae488379-351d-4a4f-ad32-2b9b01c91657");
    activity.GetParty().SetPrivacy(discord::ActivityPartyPrivacy::Public);
    activity.GetSecrets().SetJoin("MTI4NzM0OjFpMmhuZToxMjMxMjM= ");

    state.core->ActivityManager().UpdateActivity(activity,
        [](discord::Result result)
        {
            std::cout << ((result == discord::Result::Ok) ? "Succeeded" : "Failed") << " updating activity!\n";
        });
}

void Discord::FixedUpdate() {
    if(isInitialized)
        state.core->RunCallbacks();
}

void Discord::OnDestroy()
{
}
