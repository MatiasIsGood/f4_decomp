// src/f4staging/f4blk_140c80000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140c8c190
namespace f4m_140c8c190 {
// Builds a named entry for a form and adds it to the global entry list.

struct TESForm {
    void* vtable;      // 00
    void* unk08;
    uint32_t unk10;
    uint32_t formID;   // 14
    uint16_t unk18;
    uint8_t formType;  // 1A
};

struct Actor : TESForm {
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* unk3B8;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    void* unk3E8;
    void* unk3F0;
    void* unk3F8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    uint32_t actorFlags;  // 440
};

struct NameSource {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* name;  // 30
};

struct NameBuffer {
    const char* text;  // 00
};

// A ref-counted list entry (count at +0).
struct ListEntry {
    long refCount;
};

extern TESForm* DAT_1459d6fd0;
extern uint8_t DAT_145a6b408;
extern bool DAT_145a6b060;
extern const char DAT_143787e80[];
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern BSSpinLock DAT_145a6b3e0;
extern BSTArrayHeapAllocator DAT_145a6b3e8;
extern BSTArrayBase DAT_145a6b3f8;

NameSource* FUN_14082fb70();
NameSource* FUN_14082fb90();
void FUN_141ac8310(NameBuffer* dst, const void* src, uint32_t maxLength);
void FUN_141b109b0(void* lock);
void FUN_141b10c00(void* lock);
void FUN_140c92080(int mode, bool flag);
void FUN_141b0f450(void* heap, uint32_t* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);
ListEntry* FUN_140c97ae0(void* mem, TESForm* form, const char* name, void* arg3, void* arg4, void* arg5);
void FUN_1400244d0(BSSpinLock* lock, const char* name);

void FUN_140c8c190(TESForm* form, NameBuffer* name, void* arg3, void* arg4, void* arg5)
{
    if (form == DAT_1459d6fd0) {
        NameSource* source = FUN_14082fb70();
        FUN_141ac8310(name, source ? &source->name : 0, 1000);
        FUN_141b109b0(&DAT_145a6b408);
        if (DAT_145a6b060) {
            DAT_145a6b060 = false;
            FUN_140c92080(2, true);
        }
        FUN_141b10c00(&DAT_145a6b408);
    } else {
        Actor* actor = form->formType == 0x41 ? static_cast<Actor*>(form) : 0;
        if (actor && (bool)((actor->actorFlags >> 3) & 1)) {
            NameSource* source = FUN_14082fb90();
            FUN_141ac8310(name, source ? &source->name : 0, 1000);
        } else {
            FUN_141ac8310(name, DAT_143787e80, 1000);
        }
    }
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
    ListEntry* entry;
    if (mem) {
        entry = FUN_140c97ae0(mem, form, name->text, arg3, arg4, arg5);
        if (entry)
            _InterlockedIncrement(&entry->refCount);
    } else {
        entry = 0;
    }
    FUN_1400244d0(&DAT_145a6b3e0, 0);
    {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145a6b3e8);
    uint32_t index = DAT_145a6b3f8.AddUninitialized(functor, DAT_145a6b3e8.capacity, 8);
    if (index != 0xffffffff) {
        ListEntry** slot = static_cast<ListEntry**>(DAT_145a6b3e8.data) + index;
        if (slot) {
            *slot = entry;
            if (entry)
                _InterlockedIncrement(&entry->refCount);
        }
    }
    }
    DAT_145a6b3e0.Unlock();
    if (entry && _InterlockedDecrement(&entry->refCount) == 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, entry, false);
    }
}
}   // namespace f4m_140c8c190

// @f4 0x140c8c570
namespace f4m_140c8c570 {
void FUN_14016c190();
void FUN_1402e1b00();
void FUN_140413120();
void FUN_140c8c3b0();
void FUN_140c8c5c0();
void FUN_140c8c6b0();
void FUN_140c8df00();
void FUN_140c8e830();
void FUN_140c90990();
void FUN_140cc3450();
void FUN_140d12010();

void FUN_140c8c570()
{
    FUN_140c8c5c0();
    FUN_140c8c3b0();
    FUN_140c8c6b0();
    FUN_140cc3450();
    FUN_140c90990();
    FUN_140c8df00();
    FUN_140d12010();
    FUN_140c8e830();
    FUN_140413120();
    FUN_1402e1b00();
    FUN_14016c190();
}
}   // namespace f4m_140c8c570

// @f4 0x140c8cff0
namespace f4m_140c8cff0 {
// addr: 0x140c8cff0
// src: PC_PDB_2019 0x140c8cff0
// src: public symbol name, PC_PDB_2019 0x140c8cff0

struct __declspec(align(16)) NiPoint3_140c8cff0
{
    float x;
    float y;
    float z;
};

struct BGSSoundDescriptorForm_140c8cff0;

struct TESObjectREFR_140c8cff0
{
    uint8_t aucForm[0xd0];
    NiPoint3_140c8cff0 location;
};

extern TESObjectREFR_140c8cff0* DAT_1459d6fd0;

bool FUN_1404bf080(BGSSoundDescriptorForm_140c8cff0 const& arSound, TESObjectREFR_140c8cff0 const& arRef);
bool FUN_1403f4d70(TESObjectREFR_140c8cff0 const& arRef);
void* FUN_141ac9a70();
NiPoint3_140c8cff0* FUN_141acceb0(void* apAudioManager);
float FUN_1404bf060(BGSSoundDescriptorForm_140c8cff0 const* apSound);

bool FUN_140c8cff0(BGSSoundDescriptorForm_140c8cff0 const& arSound, TESObjectREFR_140c8cff0 const& arRef,
                   NiPoint3_140c8cff0 const* apOverrideLoc)
{
    if (&arRef == DAT_1459d6fd0 || FUN_1404bf080(arSound, arRef))
        return true;

    if (FUN_1403f4d70(arRef))
    {
        const NiPoint3_140c8cff0& rSourceLoc = apOverrideLoc ? *apOverrideLoc : arRef.location;
        NiPoint3_140c8cff0 soundLoc;
        soundLoc.x = rSourceLoc.x;
        soundLoc.y = rSourceLoc.y;
        soundLoc.z = rSourceLoc.z;
        NiPoint3_140c8cff0 const& rListen = *FUN_141acceb0(FUN_141ac9a70());
        NiPoint3_140c8cff0 listenLoc;
        listenLoc.x = rListen.x;
        listenLoc.y = rListen.y;
        listenLoc.z = rListen.z;
        float fDistance = FUN_1404bf060(&arSound);

        __m128 vOffset = _mm_sub_ps(_mm_load_ps(&soundLoc.x), _mm_load_ps(&listenLoc.x));
        __m128 vAbsOffset = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), vOffset), vOffset);

        return (_mm_movemask_ps(_mm_cmple_ps(vAbsOffset, _mm_set1_ps(fDistance))) & 7) == 7 ? true : false;
    }

    return false;
}
}   // namespace f4m_140c8cff0
