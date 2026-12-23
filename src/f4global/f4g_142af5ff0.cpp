#include "f4_common.h"
#include "Setting.h"

// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

// SettingT<INIPrefSettingCollection>::InitCollection (src: f4decomp symbol map)
void FUN_14010a0a0();
// SettingT<INIPrefSettingCollection>::pCollection (src: f4decomp symbol map)
extern INIPrefSettingCollection* DAT_145b5be58;
extern SettingT<INIPrefSettingCollection> DAT_14384f868;
void FUN_142bfef10();
int FUN_142936bcc(void (*destructor)());

class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~MemoryContextScope()
    {
        DAT_146a8c9c0 = saved;
    }

private:
    uint32_t saved;
};

void FUN_142af5ff0()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            MemoryContextScope scope(99);
            FUN_14010a0a0();
            DAT_145b5be58->Add(&DAT_14384f868);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_14384f868).SettingInit::SettingInit();
    FUN_142936bcc(FUN_142bfef10);
}
