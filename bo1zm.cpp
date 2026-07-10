
namespace Offsets {
	inline constexpr uintptr_t EntityList = 0x1BFBBF8;
	inline constexpr uintptr_t EntityIndex = 0x8C;
	inline constexpr uintptr_t EntityHealth = 0x184;
	inline constexpr uintptr_t EntityMaxHealth = 0x188;
	inline constexpr uintptr_t ViewMatrix = 0x00BA6970;

	inline constexpr uintptr_t EntityLocation = 0x18;
	inline constexpr uintptr_t EntityHead = 0x110;
	// 0x18 root position
}

		ViewMatrix MatrixView = Memory->read<ViewMatrix>(Offsets::ViewMatrix);
		ImDrawList* DrawList = ImGui::GetBackgroundDrawList();

		for (int i = 1; i < 50; i++) {
			uintptr_t Entity = Memory->read<uintptr_t>(Offsets::EntityList + (i * Offsets::EntityIndex));

			if (Entity == NULL)
				continue;

			int Health = Memory->read<int>(Entity + Offsets::EntityHealth);
			int MaxHealth = Memory->read<int>(Entity + Offsets::EntityMaxHealth);
			if (Health <= 0 || MaxHealth <=0)
				continue;

			Vector3 EntityLocation = Memory->read<Vector3>(Entity + Offsets::EntityLocation);
			Vector3 EntityHead = Memory->read<Vector3>(Entity + Offsets::EntityHead);
			
			Vector2 EntityLocationScreen = WorldToScreen(EntityLocation, MatrixView.m, 1920, 1080);
			Vector2 EntityHeadScreen = WorldToScreen(EntityHead, MatrixView.m, 1920, 1080);

			int Height = EntityHeadScreen.y - EntityLocationScreen.y;
			int Width = Height / 4;

			ImVec2 Min = ImVec2{ EntityLocationScreen.x - Width, EntityHeadScreen.y };
			ImVec2 Max = ImVec2{ EntityLocationScreen.x + Width, EntityLocationScreen.y };
			float HealthRatio = (float)Health/(float)MaxHealth;

			if (EntityLocationScreen.x == -1 || EntityLocationScreen.y == -1) {
				continue;
			}

			if (Health > 0 && MaxHealth != 100) {
		/*		Memory->write<int>(Entity + Offsets::EntityHealth, 1);*/
				DrawList->AddRect(Min, Max, ImColor(255, 255, 255, 255));
				DrawList->AddLine(ImVec2{ Max.x - 5, Max.y }, ImVec2{ Max.x - 5, Max.y - ((Max.y - Min.y) * HealthRatio) }, ImColor(0, 255, 0, 255), 2);
			}

		}
