#include "f4_common.h"
#include "Setting.h"

class BSFixedString;
class GameSettingCollection;
class INISettingCollection;

class ExtraDataList
{
public:
    char GetPowerArmorState() const;
};

class TESDataHandler
{
public:
    bool IsLoading() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x100d) != 0; }
};

class UI
{
public:
    bool GetMenuOpen(const BSFixedString& arMenuName);

    uint32_t GetMenuModeCount() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x1e0); }
};

namespace InterfaceStrings
{
    const BSFixedString& QPowerArmorModMenu();
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

extern TESDataHandler* DAT_1458cf080;
extern UI* DAT_1458d0898;
extern float DAT_145b5b6d0;
extern SettingT<GameSettingCollection> sOverEncumbered;
extern SettingT<INISettingCollection> fEncumberedReminderTimer;

class Actor
{
public:
    bool IsOverEncumbered() const;

    ExtraDataList* GetExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const uint8_t*>(this) + 0x100); }
};

class PlayerCharacter : public Actor
{
public:
    void CheckOverEncumbered(bool abInventoryChange);

    float& EncumberedTimer() { return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(this) + 0xb98); }
};

// src: PC_PDB_2019 0x140ea74d0
void PlayerCharacter::CheckOverEncumbered(bool abInventoryChange)
{
    if (DAT_1458cf080->IsLoading())
        return;
    char cState = GetExtraList()->GetPowerArmorState();
    if (cState == 0 || cState == 2 || cState == 7)
    {
        if (!abInventoryChange)
        {
            if (DAT_1458d0898->GetMenuModeCount() > 0)
                return;
            EncumberedTimer() += DAT_145b5b6d0;
            if (!(EncumberedTimer() >= fEncumberedReminderTimer.uValue.f))
                return;
            EncumberedTimer() = 0.0f;
        }
        if (IsOverEncumbered())
        {
            UI* pUI = DAT_1458d0898;
            if (!pUI->GetMenuOpen(InterfaceStrings::QPowerArmorModMenu()))
                SendHUDMessage::ShowHUDMessage(sOverEncumbered.uValue.str, 0, true, true);
        }
    }
    EncumberedTimer() = 0.0f;
}
