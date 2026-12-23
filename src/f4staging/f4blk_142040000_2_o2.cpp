// src/f4staging/f4blk_142040000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x142042030
namespace f4m_142042030 {
// src: REASONED compares the selected unsigned field with zero.
bool IsDwordAt1E4Positive(const uint32_t* fields) {
    return fields[121] > 0;
}
}   // namespace f4m_142042030

// @f4 0x142042050
namespace f4m_142042050 {
struct FUN_142042050_Struct
{
    uint8_t unk00[0x1e4];
    volatile long refCount;
};

extern "C" void FUN_142042050(FUN_142042050_Struct* self, uint8_t flag)
{
    if (flag != 0)
    {
        _InterlockedIncrement(&self->refCount);
        return;
    }

    _InterlockedDecrement(&self->refCount);
}
}   // namespace f4m_142042050

// @f4 0x142042070
namespace f4m_142042070 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile int32_t iLock;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiKey, unsigned int auiStart);
}

namespace Scaleform {
    class RefCountVImpl {
    public:
        void AddRef();
        void Release();

        void* pVtbl;
        int32_t iRefCount;
    };

}

class IMenu : public Scaleform::RefCountVImpl {
public:
    uint8_t kMovieData[0x48];   // movie view, menu object and depth data
    uint32_t uiMenuFlags;       // 0x58
    uint8_t kInputData[0x5];
    bool bMenuVisible;          // 0x61
};

struct UIMenuEntry {
    IMenu* spMenu;
    void* pCreateFunc;
    void* pUnused;
};

struct UIMenuMapEntry {
    BSFixedString kKey;
    UIMenuEntry kValue;
    UIMenuMapEntry* pNext;
};

class UIMenuMap {
public:
    UIMenuMapEntry* Find(const BSFixedString& arKey, unsigned int auiHash) const
    {
        UIMenuMapEntry* pFound = 0;
        if (pEntries) {
            UIMenuMapEntry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey.pData == arKey.pData) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiCapacity;        // 0x0c
    uint32_t uiPad10;
    uint32_t uiPad14;
    UIMenuMapEntry* pSentinel;  // 0x18
    void* pAllocatorPad;
    UIMenuMapEntry* pEntries;   // 0x28
};

extern BSReadWriteLock DAT_1465774b8;

class UI {
public:
    bool IsMenuVisible(const BSFixedString& aMenuName);

    uint8_t kBaseData[0x1a8];
    UIMenuMap MenuMap;          // 0x1a8
};

// src: PC_PDB_2019 0x142042070
bool UI::IsMenuVisible(const BSFixedString& aMenuName)
{
    IMenu* pMenu = 0;
    DAT_1465774b8.LockForRead();

    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aMenuName.pData, 0);

    UIMenuMapEntry* pFound = MenuMap.Find(aMenuName, uiHash);

    if (pFound) {
        if (pFound->kValue.spMenu)
            pFound->kValue.spMenu->AddRef();
        pMenu = pFound->kValue.spMenu;
    }
    DAT_1465774b8.UnlockRead();

    bool bVisible = pMenu && (pMenu->uiMenuFlags & 0x40) > 0 && pMenu->bMenuVisible;
    if (pMenu)
        pMenu->Release();
    return bVisible;
}
}   // namespace f4m_142042070

// @f4 0x142042160
namespace f4m_142042160 {
struct Item {
    char pad00[0x58];
    unsigned char flags; // +0x58
};
struct Entry {
    __int64 key;      // +0x00
    Item* value;      // +0x08
    char pad10[0x10];
    Entry* next;      // +0x20
};
struct Owner {
    char pad000[0x1B4];
    unsigned int capacity; // +0x1B4 (power of two)
    char pad1B8[0x08];
    Entry* sentinel;       // +0x1C0 end-of-chain sentinel
    char pad1C8[0x08];
    Entry* entries;        // +0x1D0 bucket array
};
struct It { Entry* e; Entry* end; };

extern unsigned char g_1465774b8[]; // lock guarding the map
void FUN_141b10830(int* outHash, __int64 key, int seed);
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
void FUN_14210ebf0(Item* item, Entry* entries);
void FUN_14210ec90(Item* item);

inline It Find(Owner* owner, const __int64* keyPtr, unsigned int hash)
{
    It r; r.e = 0; r.end = 0;
    Entry* entries = owner->entries;
    if (!entries) return r;
    Entry* e = &entries[(owner->capacity - 1) & hash];
    if (!e || !e->next) return r;
    __int64 key = *keyPtr; // Q14: key is re-read here, after the empty-bucket checks
    do {
        if (e->key == key) { r.e = e; return r; }
        e = e->next;
    } while (e && e != owner->sentinel);
    return r;
}

int FUN_142042160(Owner* ownerArg, __int64* keyArg)
{
    Owner* owner = ownerArg; // Q14: copying the parameters frees their home slots for the hash local
    __int64* keyPtr = keyArg;
    int hash;
    Item* item = 0;

    FUN_141b10930(g_1465774b8);
    FUN_141b10830(&hash, *keyPtr, 0);
    It it = Find(owner, keyPtr, hash);
    if (it.e) {
        if (it.e->value) FUN_14210ebf0(it.e->value, owner->entries);
        item = it.e->value;
    }
    FUN_141b10bf0(g_1465774b8);

    unsigned char result = (item && (unsigned char)(item->flags & 0x40) > 0) ? 1 : 0; // Q14: unsigned byte compare gives the original jbe
    if (item) FUN_14210ec90(item);
    return result;
}
}   // namespace f4m_142042160

// @f4 0x142042250
namespace f4m_142042250 {
extern "C" void FUN_141b10930(void* lock);
extern "C" void FUN_141b10bf0(void* lock);
extern "C" void FUN_1420464d0(void* self, void* args);
extern "C" char DAT_1465774b0;

struct Cls_142042250 {
    uint8_t unk00[0x190];
};

struct Args_142042250 {
    void* unk00;
    void* unk08;
};

extern "C" uint8_t FUN_142042250(Cls_142042250* self, void* arg)
{
    FUN_141b10930(&DAT_1465774b0);
    uint8_t flag = 0;
    Args_142042250 args;
    args.unk00 = &flag;
    args.unk08 = arg;
    FUN_1420464d0(&self->unk00[0x190], &args);
    uint8_t result = flag;
    FUN_141b10bf0(&DAT_1465774b0);
    return result;
}
}   // namespace f4m_142042250

// @f4 0x1420422c0
namespace f4m_1420422c0 {
// src: REASONED compares the selected unsigned field with zero.
bool IsDwordAt1ECPositive(const uint32_t* fields) {
    return fields[123] > 0;
}
}   // namespace f4m_1420422c0

// @f4 0x1420422e0
namespace f4m_1420422e0 {
// FUN_1420422e0: true when the counter at +0x1f0 is non-zero.

struct CountedState
{
    bool FUN_1420422e0() const;

    unsigned char pad00[0x1f0];
    unsigned int count;
};

bool CountedState::FUN_1420422e0() const
{
    return count > 0;
}
}   // namespace f4m_1420422e0

// @f4 0x142042300
namespace f4m_142042300 {
// FUN_142042300: whether the 32-bit value at +0x1F4 is zero.
// src: reasoned (name unknown)
struct Object_142042300 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint32_t unk1F0;  // 1F0
    uint32_t value;  // 1F4

    bool FUN_142042300();
};

bool Object_142042300::FUN_142042300()
{
    return value == 0;
}
}   // namespace f4m_142042300

// @f4 0x142042320
namespace f4m_142042320 {
// src: REASONED compares the selected unsigned field with zero.
bool IsDwordAt1FCPositive(const uint32_t* fields) {
    return fields[127] > 0;
}
}   // namespace f4m_142042320
