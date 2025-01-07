#include <Engine/Components/Discord.hpp>


void Discord::Start() {

    discord::Core* core{};
    auto result = discord::Core::Create(1320883728679043153, DiscordCreateFlags_Default, &core);
    state.core.reset(core);
    if (!state.core) {
        std::cout << "Failed to instantiate discord core! (err " << static_cast<int>(result) << ")\n";
        std::exit(-1);
    }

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
    state.core->RunCallbacks();
}

void Discord::OnDestroy()
{
}
