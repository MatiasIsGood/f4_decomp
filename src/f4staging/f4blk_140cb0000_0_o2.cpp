// src/f4staging/f4blk_140cb0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x140cb0060
namespace f4m_140cb0060 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long unk2c0;
    long long unk2c8;
    long long unk2d0;
    long long unk2d8;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long unk308;
    long long unk310;
    long long unk318;
    long long unk320;
    long long unk328;
    long long unk330;
    long long unk338;
    long long unk340;
    long long unk348;
    long long unk350;
    long long unk358;
    long long unk360;
    long long unk368;
    long long unk370;
    long long unk378;
    unsigned int unk380;
};

unsigned int FUN_140cb0060(C* self)
{
    return self->unk380;
}
}   // namespace f4m_140cb0060

// @f4 0x140cb0070
namespace f4m_140cb0070 {
struct TargetStruct
{
    uint8_t unk00[0x358];
    uint64_t* data;
    uint8_t unk358[8];
    uint32_t size;
};

extern "C" {
    extern const char* FUN_1401b2e10(const void* str);
}

extern "C" const char* FUN_140cb0070(TargetStruct* self, uint32_t index)
{
    if (index < self->size)
    {
        void* item = (void*)self->data[index];
        return FUN_1401b2e10(item);
    }

    return nullptr;
}
}   // namespace f4m_140cb0070

// @f4 0x140cb00a0
namespace f4m_140cb00a0 {
struct TargetStruct
{
    uint8_t unk00[0x368];
    uint32_t size;
    uint8_t unk36c[4];
    uint64_t* data;
};

struct DataItem
{
    uint8_t unk00[0x10];
    uint32_t value;
};

extern "C" uint32_t FUN_140cb00a0(TargetStruct* self, uint32_t index)
{
    if (index < self->size)
    {
        DataItem* item = (DataItem*)self->data[index];
        return item->value;
    }

    return 0;
}
}   // namespace f4m_140cb00a0

// @f4 0x140cb00d0
namespace f4m_140cb00d0 {
struct NPC_140cb00d0;
struct Object_140cb00d0;
struct Race_140cb00d0;
struct TintEntries_140cb00d0;

struct TintEntry_140cb00d0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint16_t unk10; 
    uint8_t intensity; 
};

struct RaceTintEntry_140cb00d0
{
    virtual float unk00();
    virtual float unk08();
};

struct TemplateEntry_140cb00d0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint32_t unk18; 
    uint16_t id; 
    uint8_t flags; 
};

struct FaceExtraGroup_140cb00d0
{
    TemplateEntry_140cb00d0** entries; 
    uint64_t unk08; 
    uint32_t count; 
    uint32_t unk14; 
};

struct FaceExtraEntries_140cb00d0
{
    FaceExtraGroup_140cb00d0** entries; 
    uint64_t unk08; 
    uint32_t count; 
    uint32_t unk14; 
};

struct Object_140cb00d0
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038; 
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078; 
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8; 
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8; 
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138; 
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178; 
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8; 
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8; 
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238; 
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278; 
    uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8; 
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8; 
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338; 
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378; 
    uint64_t unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8; 
    uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8; 
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438; 
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478; 
    uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8; 
    uint64_t unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8; 
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538; 
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578; 
    uint64_t unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8; 
    uint64_t unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8; 
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638; 
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678; 
    uint64_t unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8; 
    uint64_t unk6c0, unk6c8, unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8; 
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738; 
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778; 
    uint64_t unk780, unk788, unk790, unk798, unk7a0, unk7a8, unk7b0, unk7b8; 
    uint64_t unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8, unk7f0, unk7f8; 
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838; 
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878; 
    uint64_t unk880, unk888, unk890, unk898, unk8a0, unk8a8, unk8b0, unk8b8; 
    uint64_t unk8c0, unk8c8, unk8d0, unk8d8, unk8e0, unk8e8, unk8f0, unk8f8; 
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938; 
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978; 
    uint64_t unk980, unk988, unk990, unk998, unk9a0, unk9a8, unk9b0, unk9b8; 
    uint64_t unk9c0, unk9c8, unk9d0, unk9d8, unk9e0, unk9e8, unk9f0, unk9f8; 
    uint64_t unka00, unka08, unka10, unka18, unka20, unka28, unka30, unka38; 
    uint64_t unka40, unka48, unka50, unka58, unka60, unka68, unka70, unka78; 
    uint64_t unka80, unka88, unka90, unka98, unkaa0, unkaa8, unkab0, unkab8; 
    uint64_t unkac0, unkac8, unkad0, unkad8, unkae0, unkae8, unkaf0, unkaf8; 
    uint64_t unkb00, unkb08, unkb10, unkb18, unkb20, unkb28, unkb30, unkb38; 
    uint64_t unkb40, unkb48, unkb50, unkb58, unkb60, unkb68, unkb70, unkb78; 
    uint64_t unkb80, unkb88, unkb90, unkb98, unkba0, unkba8, unkbb0, unkbb8; 
    uint64_t unkbc0, unkbc8, unkbd0, unkbd8, unkbe0, unkbe8, unkbf0, unkbf8; 
    uint64_t unkc00, unkc08, unkc10, unkc18, unkc20, unkc28, unkc30, unkc38; 
    uint64_t unkc40, unkc48, unkc50, unkc58, unkc60, unkc68, unkc70, unkc78; 
    uint64_t unkc80, unkc88, unkc90, unkc98, unkca0, unkca8, unkcb0, unkcb8; 
    uint64_t unkcc0, unkcc8, unkcd0, unkcd8, unkce0, unkce8, unkcf0, unkcf8; 
    TintEntries_140cb00d0* unkD00; 
};

struct NPC_140cb00d0
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038; 
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078; 
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8; 
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8; 
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138; 
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178; 
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0; 
    Race_140cb00d0* unk1B8; 
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8; 
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238; 
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278; 
    uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8; 
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8; 
    TintEntries_140cb00d0* unk300; 
};

struct ChargenState_140cb00d0
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038; 
    uint64_t unk040, unk048, unk050, unk058; 
    NPC_140cb00d0* unk060;
    uint64_t unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0; 
    uint64_t unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0; 
    uint64_t unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120; 
    uint64_t unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160; 
    uint64_t unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0; 
    uint64_t unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0; 
    uint64_t unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220; 
    uint64_t unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260; 
    uint64_t unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0; 
    uint64_t unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0; 
    uint64_t unk2e8, unk2f0, unk2f8, unk300, unk308, unk310, unk318, unk320; 
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360; 
    uint64_t unk368; 
    FaceExtraEntries_140cb00d0 unk370;
    uint32_t unk388;
};

extern Object_140cb00d0* DAT_145aa4388;
extern float DAT_142c4b1f0;
extern float DAT_142c4b198;

NPC_140cb00d0* FUN_140da4320(Object_140cb00d0* actor);
TintEntry_140cb00d0* FUN_1402a4780(TintEntries_140cb00d0* entries, uint16_t id);
RaceTintEntry_140cb00d0* FUN_140604140(Race_140cb00d0* race, uint16_t id);

// src: PC_PDB_2019 0x140cb00d0
float FUN_140cb00d0(ChargenState_140cb00d0* state, uint32_t groupIndex, uint32_t entryIndex, bool includeTemp)
{
    float intensity = 0.0f;

    if (groupIndex < state->unk370.count &&
        (includeTemp || entryIndex != state->unk388))
    {
        FaceExtraGroup_140cb00d0* group = state->unk370.entries[groupIndex];
        if (group != 0 && entryIndex < group->count)
        {
            TemplateEntry_140cb00d0* entry = group->entries[entryIndex];
            if (entry != 0)
            {
                TintEntries_140cb00d0* extraEntries;
                {
                    NPC_140cb00d0* target = state->unk060;
                    if (FUN_140da4320(DAT_145aa4388) == target)
                        extraEntries = DAT_145aa4388->unkD00;
                    else
                        extraEntries = target->unk300;
                }

                TintEntry_140cb00d0* tintEntry = 0;
                if (extraEntries != 0)
                    tintEntry = FUN_1402a4780(extraEntries, entry->id);

                if (tintEntry != 0)
                {
                    if ((entry->flags & 1) > 0)
                        intensity = DAT_142c4b1f0;
                    else
                        intensity = (float)tintEntry->intensity * DAT_142c4b198;
                }
                else
                {
                    Race_140cb00d0* race = state->unk060->unk1B8;
                    if (race != 0)
                    {
                        RaceTintEntry_140cb00d0* raceEntry = FUN_140604140(race, entry->id);
                        if (raceEntry != 0)
                            intensity = raceEntry->unk08();
                    }
                }
            }
        }
    }

    return intensity;
}
}   // namespace f4m_140cb00d0

// @f4 0x140cb0440
namespace f4m_140cb0440 {
struct Entry_140cb0440
{
    char pad[0x18];
    uint32_t kind;     // 0x18
    char pad1c[0x24];
    uint32_t value;    // 0x40
};

struct Row_140cb0440
{
    Entry_140cb0440* Get(uint32_t i) const { if (i < count) { Entry_140cb0440** d = entries; return d[i]; } return 0; }
    Entry_140cb0440** entries;   // 0x00
    char pad08[8];
    uint32_t count;              // 0x10
};

struct Entry_140cb0440;
struct Table_140cb0440
{
    char pad[0x370];
    Row_140cb0440** rows;        // 0x370
    char pad378[8];
    uint32_t rowCount;           // 0x380
};

uint32_t FUN_140cb0440(Table_140cb0440* table, uint32_t row, uint32_t column)
{
    uint32_t result = 0;
    if (row < table->rowCount)
    {
        Row_140cb0440* r = table->rows[row];
        if (r)
        {
            Entry_140cb0440* e = r->Get(column);
            if (e)
            {
                uint32_t kind = e->kind;
                if (kind - 7 <= 6 || kind == 0xf)
                    result = e->value;
            }
        }
    }
    return result;
}
}   // namespace f4m_140cb0440

// @f4 0x140cb0490
namespace f4m_140cb0490 {
namespace detail
{
    template <class C, bool I> class BSFixedString;
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& text);

// An entry whose localised name sits at 0x08.
struct Entry_140cb0490
{
    void*                                  unk00;
    detail::BSFixedString<char, true>*     unused;
};

// An array: data, then a 32-bit count at 0x10.
template <class T> struct Array_140cb0490
{
    T*       data;  // 0x00
    void*    unk08;
    uint32_t count; // 0x10
};

struct Object_140cb0490
{
    const char* FUN_140cb0490(uint32_t group, uint32_t index) const;

    uint8_t                              unk000[0x370];
    Array_140cb0490<char*>**             groups;     // 0x370
    void*                                unk378;
    uint32_t                             groupCount; // 0x380
};

// The localised text of entry [group][index], or null.
const char* Object_140cb0490::FUN_140cb0490(uint32_t group, uint32_t index) const
{
    if (group < groupCount)
    {
        Array_140cb0490<char*>* entries = groups[group];
        if (entries && index < entries->count)
        {
            char* entry = entries->data[index];
            if (entry)
            {
                return GetTextAfterLocalizationId_1401b2e10(*(const detail::BSFixedString<char, true>*)(entry + 8));
            }
        }
    }
    return NULL;
}
}   // namespace f4m_140cb0490

// @f4 0x140cb0640
namespace f4m_140cb0640 {
struct SubItem {
    unsigned char unk0[0x30];
    unsigned int unk30;
    unsigned char unk34[0xc];
    unsigned char flags;
};

struct Entry {
    SubItem* item;
    float f;
    unsigned int unkC;
    unsigned char unk10[0x8];
};

struct Node {
    unsigned char unk0[0x18];
    unsigned int type;
    unsigned short unk1c;
    unsigned char unk1e[0x12];
    Entry* entries;
};

struct Bucket {
    Node** nodes;
    unsigned char unk8[8];
    unsigned int count;
};

struct GlobalMgr {
    unsigned char unk0[0x3228];
    BSSpinLock lock;
};

struct Host {
    unsigned char unk0[0x60];
    void* unk60;
    unsigned char unk68[0x308];
    Bucket** buckets;
    unsigned char unk378[8];
    unsigned int bucketCount;
    unsigned char unk384[0x190];
    unsigned char dirty;

    void Apply(unsigned int bIdx, unsigned int nIdx, unsigned int eIdx);
};

extern GlobalMgr* DAT_1458d0880;
extern void* DAT_145aa4388;
extern void FUN_1405bdd00(void* a, unsigned short b, float c, unsigned int d);
extern void* FUN_140da4320(void* mgr);
extern void FUN_140eb8ac0(void* mgr, unsigned short b, float c, unsigned int d);

void Host::Apply(unsigned int bIdx, unsigned int nIdx, unsigned int eIdx) {
    if (bIdx < bucketCount) {
        Bucket* b = buckets[bIdx];
        if (b && nIdx < b->count) {
            DAT_1458d0880->lock.Lock();
            Node* n = b->nodes[nIdx];
            if (n && ((unsigned int)(n->type - 7) <= 6 || n->type == 0xf)) {
                Entry* e = &n->entries[eIdx];
                SubItem* it = e->item;
                float f = e->f;
                unsigned int val = (it->flags & 2) ? 0 : it->unk30;
                FUN_1405bdd00(unk60, n->unk1c, f, val);
                if (FUN_140da4320(DAT_145aa4388) == unk60) {
                    SubItem* it2 = n->entries[eIdx].item;
                    unsigned int val2 = (it2->flags & 2) ? 0 : it2->unk30;
                    FUN_140eb8ac0(DAT_145aa4388, n->unk1c, f, val2);
                }
                dirty = 1;
            }
            DAT_1458d0880->lock.Unlock();
        }
    }
}
}   // namespace f4m_140cb0640

// @f4 0x140cb07a0
namespace f4m_140cb07a0 {
// addr: 0x140cb07a0
// src: PC_PDB_2019 0x140cb07a0
// src: reasoned, layout from PC_PDB_2019 0x140cb07a0
template <class T> class BSTArray_140cb07a0 {
public:
  class iterator_140cb07a0 {
  public:
    T* p;
    iterator_140cb07a0(T* a) : p(a) {}
    T& operator*() const { return *p; }
    iterator_140cb07a0& operator++() { ++p; return *this; }
    bool operator!=(const iterator_140cb07a0& o) const { return p != o.p; }
  };
  T* data; unsigned long long cap; unsigned int size;
  iterator_140cb07a0 begin() { return iterator_140cb07a0(size == 0 ? 0 : data); }
  iterator_140cb07a0 end() { return iterator_140cb07a0(size == 0 ? 0 : data + size); }
};
class Entry_140cb07a0 { public: char pad[0x1c]; unsigned short id; };
class TESNPC_140cb07a0 {
public:
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
  virtual void v10(); virtual void v11(); virtual void v12();
  virtual void AddChange(unsigned int a);
  void FUN_1405bdd00(unsigned short a, float b, unsigned int c);
};
class Actor_140cb07a0 { public: TESNPC_140cb07a0* FUN_140da4320() const; };
class PlayerCharacter_140cb07a0 : public Actor_140cb07a0 { public: void FUN_140eb8ac0(unsigned short a, float b, unsigned int c); };
extern PlayerCharacter_140cb07a0* DAT_145aa4388;
class BGSChargenUtils_140cb07a0 {
public:
  char pad0[0x60];
  TESNPC_140cb07a0* pTargetNPC;
  char pad1[0x370 - 0x68];
  BSTArray_140cb07a0<BSTArray_140cb07a0<Entry_140cb07a0*>*> faceExtras;
  char pad2[0x514 - 0x388];
  bool needsUpdate;
  void FUN_140cb07a0();
};
void BGSChargenUtils_140cb07a0::FUN_140cb07a0() {
  for (BSTArray_140cb07a0<Entry_140cb07a0*>* a : faceExtras) {
    for (Entry_140cb07a0* x : *a) {
      pTargetNPC->FUN_1405bdd00(x->id, 0.0f, 0xffffffff);
      if (DAT_145aa4388->FUN_140da4320() == pTargetNPC)
        DAT_145aa4388->FUN_140eb8ac0(x->id, 0.0f, 0xffffffff);
    }
  }
  pTargetNPC->AddChange(0x800);
  needsUpdate = true;
}
}   // namespace f4m_140cb07a0

// @f4 0x140cb08b0
namespace f4m_140cb08b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x60];
    Object4* m60; // +0x60
    uint8_t pad68[0x308];
    void* m370; // +0x370
    uint8_t pad378[0x8];
    unsigned int m380; // +0x380
    uint8_t pad384[0x4];
    unsigned int m388; // +0x388
    uint8_t pad38c[0x188];
    unsigned char m514; // +0x514
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned int m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x1c];
    unsigned short m1c; // +0x1c
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13(int);
};

extern void* DAT_145aa4388;
void FUN_1405bdd00(void*, int, float, int);
void* FUN_140da4320(void*);
void FUN_140eb8ac0(void*, int, float, int);

void FUN_140cb08b0(Object* apArg1, int apArg2)
{
    if ((unsigned int)apArg2 < apArg1->m380 && (((void**)apArg1->m370)[(unsigned int)apArg2]) != 0)
    {
        Object2* sub = (Object2*)(((void**)apArg1->m370)[(unsigned int)apArg2]);
        if (apArg1->m388 < sub->m10)
        {
            Object3* sub2 = (Object3*)(((void**)sub->m0)[(unsigned int)apArg1->m388]);
            FUN_1405bdd00(apArg1->m60, sub2->m1c, 0.0f, -1);
            if ((void*)FUN_140da4320(DAT_145aa4388) == (void*)apArg1->m60)
            {
                FUN_140eb8ac0(DAT_145aa4388, sub2->m1c, 0.0f, -1);
            }
            apArg1->m60->vf13(0x800);
            apArg1->m514 = 1;
            apArg1->m388 = 0xffffffff;
            return;
        }
        apArg1->m388 = 0xffffffff;
        return;
    }
    apArg1->m388 = 0xffffffff;
}
}   // namespace f4m_140cb08b0

// @f4 0x140cb0980
namespace f4m_140cb0980 {
// BGSChargenUtils::GetHasFaceExtrasApplied: whether any face-extra tint of the target NPC is applied with a value
// above zero.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& r) const { return p != r.p; }
    };
    const T* QBegin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const T* QEnd() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
    const_iterator begin() const { return const_iterator(QBegin()); }
    const_iterator end() const { return const_iterator(QEnd()); }
};

namespace BGSCharacterTint
{
    namespace Template
    {
        class Entry
        {
        public:
            unsigned short QID() const { return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x1c); }
        };
    }

    class Entry
    {
    public:
        unsigned char QValue() const { return *(reinterpret_cast<const unsigned char*>(this) + 0x12); }
    };

    class Entries
    {
    public:
        Entry* GetEntryByID(unsigned short ausID) const;
    };
}

class TESNPC
{
public:
    BGSCharacterTint::Entries* QTintEntries() const { return *reinterpret_cast<BGSCharacterTint::Entries* const*>(reinterpret_cast<const char*>(this) + 0x300); }
};


typedef BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator> TintTemplateArray;

class BGSChargenUtils
{
public:
    bool GetHasFaceExtrasApplied() const;

    TESNPC* QTargetNPC() const { return *reinterpret_cast<TESNPC* const*>(reinterpret_cast<const char*>(this) + 0x60); }
    const BSTArray<TintTemplateArray*, BSTArrayHeapAllocator>& QFaceExtraEntries() const { return *reinterpret_cast<const BSTArray<TintTemplateArray*, BSTArrayHeapAllocator>*>(reinterpret_cast<const char*>(this) + 0x370); }
};

// src: PC_PDB_2019 0x140cb0980
bool BGSChargenUtils::GetHasFaceExtrasApplied() const
{
    BGSCharacterTint::Entries* pTints = QTargetNPC()->QTintEntries();
    if (pTints)
    {
        typedef BSTArray<TintTemplateArray*, BSTArrayHeapAllocator>::const_iterator GroupIt;
        GroupIt itGroup = QFaceExtraEntries().begin();
        GroupIt itGroupEnd = QFaceExtraEntries().end();
        if (itGroup != itGroupEnd)
        {
            for (; itGroup != itGroupEnd; ++itGroup)
            {
                const TintTemplateArray& rEntries = **itGroup;
                for (TintTemplateArray::const_iterator it = rEntries.begin(), itEnd = rEntries.end(); it != itEnd; ++it)
                {
                    BGSCharacterTint::Entry* pEntry = pTints->GetEntryByID((*it)->QID());
                    if (pEntry && pEntry->QValue() * 0.01f > 0.0f)
                        return true;
                }
            }
            return false;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_140cb0980

// @f4 0x140cb0ac0
namespace f4m_140cb0ac0 {
class NiAVObject;
class BSFaceGenNiNode;
class AIProcess {
public:
  static void SetFaceGenLoadPending(void *);
  static void ClearFaceGenLoadPending(void *);
};
class TESObjectREFR;
template <unsigned I, unsigned A> class BSUntypedPointerHandle {};
template <class R, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle(const BSPointerHandle &h) : value(h.value) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class TESObjectREFR {
public:
  struct Methods {
    void *referenceFunctions[140];
    NiAVObject *(*Get3D)(TESObjectREFR *);
  } *methods;
  RefHandle GetHandle();
};
class Actor : public TESObjectREFR {
public:
  char referenceState[0x2f8];
  AIProcess *currentProcess;
  char stateBeforeFlags[0x138];
  unsigned moreFlags;
  bool CanScaleFaceBones() const { return ((moreFlags >> 5) & 1) != 0; }
};
class TESNPC;
class BSFaceGenManager {
public:
  void FUN_14067a5d0(TESNPC *, NiAVObject *, bool, bool, void (*)(void *),
                     void (*)(void *), void *, void **);
};
class BSFixedString;
extern BSFaceGenManager *DAT_1458d0880;
extern void FUN_140d8a1f0(Actor *, bool, unsigned, bool, unsigned);
extern void FUN_140cb9d90(const BSFixedString &, float &);
extern void FUN_1405b1810(const TESNPC *, NiAVObject *, bool);
extern BSFaceGenNiNode *FUN_140e78a10(AIProcess *);
extern bool FUN_140e461d0(const AIProcess *);

struct MorphTable {
  struct Entry {
    const BSFixedString &key;
    float value;
    Entry *next;
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};
class BGSChargenUtils;
struct ApplyMorph {
  BSFaceGenNiNode *&head;
  BGSChargenUtils *owner;
};
extern void FUN_140cb44e0(MorphTable *, const ApplyMorph &);
class BGSChargenUtils {
public:
  char eventSource[0x58];
  Actor &rTargetActor;
  TESNPC *pTargetNPC;
  char appearance[0x4e0 - 0x68];
  struct {
    void *allocator;
    MorphTable table;
  } MorphSliderDeltas;
  unsigned uiLastCharacterPreset;
  bool bNeedsCustomizationUpdate, bNeedsFaceUpdate, bNeedsBodyUpdate,
      bNeedsMorphUpdate, bNeedsFullUpdate;
  char textureHandles[0x540 - 0x519];
  void *spCustomizationData;
  void DoUpdate();
};
// src: PC_PDB_2019 0x140cb0ac0
void BGSChargenUtils::DoUpdate() {
  if (bNeedsFaceUpdate && bNeedsBodyUpdate)
    bNeedsFullUpdate = true;
  if (bNeedsFullUpdate) {
    FUN_140d8a1f0(&rTargetActor, false, 0, true, 0);
    {
      MorphTable &table = MorphSliderDeltas.table;
      MorphTable::Entry *entry = table.entries;
      if (entry) {
        unsigned left = table.capacity;
        while (left--) {
          if (entry->next) {
            FUN_140cb9d90(entry->key, entry->value);
            entry->next = 0;
          }
          ++entry;
        }
      } else
        table.capacity = 0;
      table.lastFree = table.freeCount = table.capacity;
    }
    bNeedsCustomizationUpdate = false;
    bNeedsMorphUpdate = false;
  } else if (bNeedsFaceUpdate) {
    if (rTargetActor.CanScaleFaceBones()) {
      NiAVObject *root = rTargetActor.methods->Get3D(&rTargetActor);
      FUN_1405b1810(pTargetNPC, root, false);
    } else {
      FUN_140d8a1f0(&rTargetActor, false, 0, true, 0);
      {
        MorphTable &table = MorphSliderDeltas.table;
        MorphTable::Entry *entry = table.entries;
        if (entry) {
          unsigned left = table.capacity;
          while (left--) {
            if (entry->next) {
              FUN_140cb9d90(entry->key, entry->value);
              entry->next = 0;
            }
            ++entry;
          }
        } else
          table.capacity = 0;
        table.lastFree = table.freeCount = table.capacity;
      }
      bNeedsCustomizationUpdate = false;
    }
    bNeedsMorphUpdate = false;
  } else if (bNeedsBodyUpdate) {
    FUN_140d8a1f0(&rTargetActor, false, 0, true, 12);
    {
      MorphTable &table = MorphSliderDeltas.table;
      MorphTable::Entry *entry = table.entries;
      if (entry) {
        unsigned left = table.capacity;
        while (left--) {
          if (entry->next) {
            FUN_140cb9d90(entry->key, entry->value);
            entry->next = 0;
          }
          ++entry;
        }
      } else
        table.capacity = 0;
      table.lastFree = table.freeCount = table.capacity;
    }
    bNeedsCustomizationUpdate = false;
    bNeedsMorphUpdate = false;
  } else if (bNeedsMorphUpdate) {
    Actor &actor = rTargetActor;
    AIProcess *process = actor.currentProcess;
    BSFaceGenNiNode *phead = FUN_140e78a10(process);
    ApplyMorph apply = {phead, this};
    FUN_140cb44e0(&MorphSliderDeltas.table, apply);
    {
      MorphTable &table = MorphSliderDeltas.table;
      MorphTable::Entry *entry = table.entries;
      if (entry) {
        unsigned left = table.capacity;
        while (left--) {
          if (entry->next) {
            FUN_140cb9d90(entry->key, entry->value);
            entry->next = 0;
          }
          ++entry;
        }
      } else
        table.capacity = 0;
      table.lastFree = table.freeCount = table.capacity;
    }
    bNeedsMorphUpdate = false;
  }
  if (bNeedsCustomizationUpdate &&
      (!rTargetActor.currentProcess ||
       !FUN_140e461d0(rTargetActor.currentProcess))) {
    RefHandle href = rTargetActor.GetHandle();
    BSFaceGenManager *manager = DAT_1458d0880;
    manager->FUN_14067a5d0(
        pTargetNPC, rTargetActor.methods->Get3D(&rTargetActor), true, false,
        AIProcess::SetFaceGenLoadPending, AIProcess::ClearFaceGenLoadPending,
        reinterpret_cast<void *>(size_t(href.value)), &spCustomizationData);
    bNeedsCustomizationUpdate = false;
  }
  bNeedsFullUpdate = false;
  bNeedsFaceUpdate = false;
  bNeedsBodyUpdate = false;
}
}   // namespace f4m_140cb0ac0

// @f4 0x140cb0e20
namespace f4m_140cb0e20 {
uint64_t FUN_140d8a1f0(uint64_t, uint32_t, uint32_t, uint8_t, uint32_t);

uint64_t FUN_140cb0e20(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint64_t callResult1 = FUN_140d8a1f0(value1, 0, 0, 1, 0);
    return callResult1;
}
}   // namespace f4m_140cb0e20

// @f4 0x140cb0e80
namespace f4m_140cb0e80 {
void FUN_140cb11a0(void*, void*, uint32_t, uint32_t);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls FUN_140cb11a0).
void FUN_140cb0e80(void* p0, uint32_t p1, uint32_t p2)
{
    FUN_140cb11a0(p0, (static_cast<char*>(p0) + 0x390), p1, p2);
}
}   // namespace f4m_140cb0e80

// @f4 0x140cb0ea0
namespace f4m_140cb0ea0 {
void FUN_140cb1420(void*, void*);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls FUN_140cb1420).
void FUN_140cb0ea0(void* p0)
{
    FUN_140cb1420(p0, (static_cast<char*>(p0) + 0x390));
}
}   // namespace f4m_140cb0ea0

// @f4 0x140cb0ec0
namespace f4m_140cb0ec0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140cb0ec0(char* arg0)
{
    *reinterpret_cast<uint32_t*>((arg0 + 0x400)) = 0x8;
    *reinterpret_cast<uint32_t*>((arg0 + 0x40C)) = 0xFFFFFFFF;
    *reinterpret_cast<uint32_t*>((arg0 + 0x404)) = 0xFFFFFFFF;
    *reinterpret_cast<uint32_t*>((arg0 + 0x408)) = 0x0;
}
}   // namespace f4m_140cb0ec0

// @f4 0x140cb0ef0
namespace f4m_140cb0ef0 {
void FUN_140cb11a0(void*, void*, uint32_t, uint32_t);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls FUN_140cb11a0).
void FUN_140cb0ef0(void* p0, uint32_t p1, uint32_t p2)
{
    FUN_140cb11a0(p0, (static_cast<char*>(p0) + 0x400), p1, p2);
}
}   // namespace f4m_140cb0ef0

// @f4 0x140cb0f10
namespace f4m_140cb0f10 {
void FUN_140cb1420(void*, void*);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls FUN_140cb1420).
void FUN_140cb0f10(void* p0)
{
    FUN_140cb1420(p0, (static_cast<char*>(p0) + 0x400));
}
}   // namespace f4m_140cb0f10

// @f4 0x140cb0f30
namespace f4m_140cb0f30 {
extern bool FUN_140cb1910(void*, void*);

// src: REASONED dispatches the two referenced objects before setting the observed flag.
void DispatchAndSetFlagAt518(uint8_t* context) {
    FUN_140cb1910(*reinterpret_cast<void**>(context + 0x58),
                  *reinterpret_cast<void**>(context + 0x68));
    context[0x518] = 1;
}
}   // namespace f4m_140cb0f30
