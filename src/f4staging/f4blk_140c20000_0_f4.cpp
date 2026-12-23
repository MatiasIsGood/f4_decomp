// src/f4staging/f4blk_140c20000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x140c20a20
namespace f4m_140c20a20 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* QString() const;

private:
    const char* data;
};

class NiAVObject;
class TESObjectREFR {
public:
    NiAVObject* Get3D() const { return vtable->get3D(this); }

private:
    struct VTable {
        void* precedingMethods[0x460 / sizeof(void*)];
        NiAVObject* (*get3D)(const TESObjectREFR*);
    };
    const VTable* vtable;
    unsigned char referenceState[0x108];
};

class MagicTarget {
public:
    bool IsInvisible() const { return (ucFlags >> 1) & 1; }

private:
    unsigned char dispelState[0x10];
    unsigned char ucFlags;
};

class PlayerCharacter : public TESObjectREFR, public MagicTarget {};
extern PlayerCharacter* DAT_145aa4388;

struct UpdatePipboyGeometry {
    bool& invisible;
    bool& hasStealthScreen;
};

extern "C" int FUN_140c22270(NiAVObject* object, const UpdatePipboyGeometry& update);
extern const BSFixedString DAT_145a69588;
extern const BSFixedString DAT_145a69590;
extern const BSFixedString DAT_145a695d8;

namespace InterfaceStrings {
const BSFixedString& QPipboyMenu();
}

namespace Interface3D {
enum ScreenMode {
    kRenderOnGeometry = 1
};

class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& name);
    void Offscreen_SetDisplayMode(ScreenMode mode, const char* surface, const char* mask);
};
}

class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm* Trigger(const BSFixedString& name);
    static void Stop(const BSFixedString& name);
};

class PipboyManager {
public:
    void RefreshPipboyRenderSurface();
};

// src: PC_PDB_2019 0x140c20a20
void PipboyManager::RefreshPipboyRenderSurface() {
    bool invisible = DAT_145aa4388->IsInvisible();
    bool hasStealthScreen = false;
    const UpdatePipboyGeometry update = {invisible, hasStealthScreen};
    FUN_140c22270(DAT_145aa4388->Get3D(), update);

    const BSFixedString screen(invisible && hasStealthScreen ? DAT_145a69590 : DAT_145a69588);
    const char* surface = screen.QString();
    Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(InterfaceStrings::QPipboyMenu());
    renderer->Offscreen_SetDisplayMode(Interface3D::kRenderOnGeometry, surface, nullptr);

    if (invisible)
        ImageSpaceModifierInstanceForm::Stop(DAT_145a695d8);
    else
        ImageSpaceModifierInstanceForm::Trigger(DAT_145a695d8);
}
}   // namespace f4m_140c20a20

// @f4 0x140c20e80
namespace f4m_140c20e80 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct TLSAutoTag {
    uint32_t prev;
    inline TLSAutoTag(uint32_t tag) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    inline ~TLSAutoTag() {
        DAT_146a8c9c0 = prev;
    }
};

extern "C" {
    bool __fastcall FUN_140c23040(void* src, const bool& val);
    void __fastcall FUN_14124a980(void* cam);
    void __fastcall FUN_140c21420(void* self);
    void __fastcall FUN_140c21780(void* self);
    uint16_t __fastcall FUN_141aedee0(float sec);
    bool __fastcall FUN_141ac8a60(void* sound, uint16_t ms);
    bool __fastcall FUN_140e7a7d0(void* proc, const Actor& actor, bool cull, int type);
    bool __fastcall FUN_1409cc980(const Actor& actor);
    void __fastcall FUN_1412be2b0(const char* name);

    extern void* DAT_1458ceb28;
    extern float DAT_143784820;
    extern Actor* DAT_145aa4388;
}

class PipboyManager_140c20e80 {
public:
    void ClosedownPipboy();

    uint8_t unk0[0x1c];
    uint32_t m_1c;
    uint8_t unk1[0x1a8];
    uint8_t m_1c8[8];
    uint8_t m_1d0;
    uint8_t unk2[3];
    BSSpinLock m_1d4;
};

// src: PC_PDB_2019 0x140c20e80
void PipboyManager_140c20e80::ClosedownPipboy() {
    TLSAutoTag tag(0x42);
    uint8_t active;
    {
        BSAutoLock<BSSpinLock> guard(m_1d4);
        active = m_1d0;
    }
    if (active) {
        bool val = false;
        FUN_140c23040(m_1c8, val);
        FUN_14124a980(DAT_1458ceb28);
        FUN_140c21420(this);
        FUN_140c21780(this);
        uint16_t ms = FUN_141aedee0(DAT_143784820);
        FUN_141ac8a60(&m_1c, ms);
        Actor* player = DAT_145aa4388;
        if (player->pCurrentProcess) {
            FUN_140e7a7d0(player->pCurrentProcess, *player, false, 0);
        }
        if (FUN_1409cc980(*DAT_145aa4388)) {
            FUN_1412be2b0("UIPipBoyAccessPowerArmorDown");
        }
    }
}
}   // namespace f4m_140c20e80
