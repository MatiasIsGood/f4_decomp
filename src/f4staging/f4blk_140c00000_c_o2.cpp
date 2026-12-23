// src/f4staging/f4blk_140c00000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140c0c0f0
namespace f4m_140c0c0f0 {
// mov eax, dword ptr [rip -> DAT_145a69310]. // src: reasoned name

extern "C" { extern int DAT_145a69310; }

int FUN_140c0c0f0(void)
{
    return DAT_145a69310;
}
}   // namespace f4m_140c0c0f0

// @f4 0x140c0c260
namespace f4m_140c0c260 {
// addr: 0x140c0c260
// src: public symbol name, PC_PDB_2019 0x140c0c260

struct PipboyValue_140c0c260;

// PipboyValue::GetId
extern "C" unsigned int FUN_140c47b10(const PipboyValue_140c0c260* self);

struct Iter_140c0c260
{
    PipboyValue_140c0c260** p;
    Iter_140c0c260(PipboyValue_140c0c260** q) : p(q) {}
    Iter_140c0c260(unsigned int n, PipboyValue_140c0c260** q) : p(!n ? 0 : q + n) {}
    ~Iter_140c0c260() {}
    bool operator!=(const Iter_140c0c260& o) const { return p != o.p; }
    Iter_140c0c260& operator++() { ++p; return *this; }
    PipboyValue_140c0c260* operator*() const { return *p; }
};

struct SortedItems_140c0c260
{
    PipboyValue_140c0c260** data;
    unsigned int cap;
    unsigned int pad2[1];
    unsigned int size;

    Iter_140c0c260 begin() const { return Iter_140c0c260(size ? data : 0); }
    Iter_140c0c260 end() const { return Iter_140c0c260(size ? data + size : 0); }
};

class PipboyInventoryData_140c0c260
{
public:
    unsigned int FUN_140c0c260(unsigned int aValueID) const;

    unsigned char m_bases[0x150];
    SortedItems_140c0c260 m_sortedItems;
};

unsigned int PipboyInventoryData_140c0c260::FUN_140c0c260(unsigned int aValueID) const
{
    unsigned int index = 0;
    bool found = false;

    for (Iter_140c0c260 it(!m_sortedItems.size ? 0 : m_sortedItems.data); !found && it != Iter_140c0c260(m_sortedItems.size, m_sortedItems.data); ++it)
    {
        if (FUN_140c47b10(*it) == aValueID)
            found = true;
        else
            ++index;
    }

    return found ? index : 0xFFFFFFFF;
}
}   // namespace f4m_140c0c260

// @f4 0x140c0c330
namespace f4m_140c0c330 {
// src: PC_PDB_2019 0x140c0c330

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern "C" BSFixedString DAT_145a694a0;  // the "version" member name

class PipboyValue {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void SetDirty();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            SetDirty();
        }
    }
    char pad08[0x10];
    T Value;  // 0x18
};

class PipboyObject {
public:
    struct Entry {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x24];
    unsigned int uiCapacity;  // 0x24
    char pad28[0x8];
    Entry* pSentinel;  // 0x30
    char pad38[0x8];
    Entry* pEntries;  // 0x40
};

class PipboyInventoryData {
public:
    const unsigned int QInventoryVersion() const;

    char pad00[0xE8];
    PipboyObject& rInventoryObject;  // 0xE8
};

const unsigned int PipboyInventoryData::QInventoryVersion() const
{
    PipboyValue* pValue = 0;
    rInventoryObject.GetMember(DAT_145a694a0, pValue);
    PipboyPrimitiveValue<unsigned int>* pVersion = static_cast<PipboyPrimitiveValue<unsigned int>*>(pValue);
    unsigned int uiVersion = 0;
    if (pVersion) {
        uiVersion = pVersion->Value;
    }
    return uiVersion;
}
}   // namespace f4m_140c0c330

// @f4 0x140c0c3d0
namespace f4m_140c0c3d0 {
// src: PC_PDB_2019 0x140c0c3d0 (PipboyInventoryData::RepopulateItemCards)

struct Data_140c0c3d0;

struct Elem_140c0c3d0
{
    void* first;
    void* second;
};

void FUN_140c05110(Data_140c0c3d0* data);
void FUN_140c05130(Data_140c0c3d0* data);
void FUN_140c0a020(void* a, void* b);
void FUN_140c15dd0(void* array, Data_140c0c3d0** owner);

struct Data_140c0c3d0
{
    char pad[0x168];
    char array[0xc];            // 0x168
    uint32_t size;              // 0x174
    uint32_t count;             // 0x178
    uint32_t count2;            // 0x17c
    char pad2[0x190 - 0x180];
    Elem_140c0c3d0* elems;      // 0x190

    void FUN_140c0c3d0(bool flag);
};

void Data_140c0c3d0::FUN_140c0c3d0(bool flag)
{
    if (size - count != 0 && flag)
    {
        FUN_140c05110(this);
        Data_140c0c3d0* self = this;
        FUN_140c15dd0(array, &self);
        Elem_140c0c3d0* e = elems;
        if (e)
        {
            int32_t n = size;
            if (n)
            {
                do
                {
                    --n;
                    if (e->second)
                    {
                        FUN_140c0a020(e, e);
                        e->second = 0;
                    }
                    ++e;
                } while (n != 0);
            }
        }
        else
            size = 0;
        count = size;
        count2 = size;
        FUN_140c05130(this);
    }
}
}   // namespace f4m_140c0c3d0

// @f4 0x140c0ce10
namespace f4m_140c0ce10 {
struct ActorValueInfo;
struct ActorValue;
struct EffectSetting;

struct EffectItemData
{
    uint8_t data[0x10];
};

struct TESCondition
{
    uint8_t data[8];
};

struct EffectItem
{
    EffectItemData data;
    EffectSetting* pEffectSetting;
    float fRawCost;
    TESCondition Conditions;
};

struct BSStringT
{
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

struct BSString;

struct PipboyInventoryData
{
    static void GetAbbrev(EffectItem const* apEffect, BSStringT& arOutAbbrev);
};

extern char DAT_142c4bb83;
extern const char* DAT_143731180;

void FUN_140044040(void* str, const char* text, size_t length);
void* FUN_14006b1f0();
int FUN_14006e490(void* str, const char* format, ...);
const char* FUN_14069f620(void* info);
const char* FUN_14069f7f0(void* info);

// src: PC_PDB_2019 0x140c0ce10
void PipboyInventoryData::GetAbbrev(EffectItem const* apEffect, BSStringT& arOutAbbrev)
{
    FUN_140044040(&arOutAbbrev, &DAT_142c4bb83, 0);
    void* effectData = *(void**)((uint8_t*)apEffect + 0x10);
    void* info = *(void**)((uint8_t*)effectData + 0xd8);
    if (info == 0)
        return;
    if (FUN_14069f7f0(info) != 0)
    {
        void* effect = *(void**)((uint8_t*)apEffect + 0x10);
        if (*(uint32_t*)((uint8_t*)effect + 0xd0) == 0x22)
        {
            void* value = *(void**)((uint8_t*)effect + 0xd8);
            void* instance = FUN_14006b1f0();
            if (*(void**)((uint8_t*)instance + 0xd8) == value)
            {
                const char* format = DAT_143731180;
                const char* abbrev = FUN_14069f7f0(info);
                FUN_14006e490(&arOutAbbrev, format, abbrev);
                return;
            }
            effect = *(void**)((uint8_t*)apEffect + 0x10);
            value = *(void**)((uint8_t*)effect + 0xd8);
            instance = FUN_14006b1f0();
            if (*(void**)((uint8_t*)instance + 8) == value)
            {
                const char* format = DAT_143731180;
                const char* abbrev = FUN_14069f7f0(info);
                FUN_14006e490(&arOutAbbrev, format, abbrev);
                return;
            }
        }
        const char* abbrev = FUN_14069f7f0(info);
        FUN_140044040(&arOutAbbrev, abbrev, 0);
        return;
    }
    const char* name = FUN_14069f620(info);
    FUN_140044040(&arOutAbbrev, name, 0);
}
}   // namespace f4m_140c0ce10

// @f4 0x140c0cf10
namespace f4m_140c0cf10 {
// src: RTTI (PipboyInventoryData, event sink at +0x98). Under the data's lock,
// handles a change of the player's inventory: rebuilds everything, or adds,
// updates or removes the changed item.

struct InventoryItem
{
    uint8_t pad00[0x24];
    uint16_t flags;              // +0x24
};

struct InventoryChangeEvent
{
    uint16_t type;
    uint16_t pad02;
    uint32_t ownerID;            // +0x04
    void*    object;             // +0x08
    uint32_t unk10;
    uint32_t itemID;             // +0x14
};

struct PipboyInventoryData;

extern uint32_t DAT_145aa4390;
extern void* DAT_145aa4388;
void FUN_140c05110(PipboyInventoryData* data);
void FUN_140c05130(PipboyInventoryData* data);
void FUN_140c11880(PipboyInventoryData* data);
void FUN_140c11040(PipboyInventoryData* data);
void* FUN_1403fdf70(void* player, void* object);
InventoryItem* FUN_1401a7c70(void* list, uint32_t id);
bool FUN_140aed570(void* list, InventoryItem* item);
void FUN_140c10b60(PipboyInventoryData* data, void* list);
void FUN_140c11300(PipboyInventoryData* data, void* list);

struct InventoryChangeSink
{
    void* vtbl;
    int FUN_140c0cf10(InventoryChangeEvent* event);
    PipboyInventoryData* Owner() { return (PipboyInventoryData*)((uint8_t*)this - 0x98); }
};

int InventoryChangeSink::FUN_140c0cf10(InventoryChangeEvent* event)
{
    if (event->ownerID == DAT_145aa4390)
    {
        PipboyInventoryData* data = Owner();
        FUN_140c05110(data);
        if (event->type == 4)
        {
            FUN_140c11880(data);
            FUN_140c11040(data);
        }
        else if (event->object)
        {
            void* list = FUN_1403fdf70(DAT_145aa4388, event->object);
            InventoryItem* item = FUN_1401a7c70(list, event->itemID);
            uint16_t type = event->type;
            if (type == 3 || (item && !(bool)((item->flags >> 5) & 1)))
            {
                if (type == 2)
                {
                    if (FUN_140aed570(list, item))
                        FUN_140c10b60(data, list);
                }
                else if (type == 1)
                {
                    FUN_140c10b60(data, list);
                }
                else if (type == 0)
                {
                    FUN_140c10b60(data, list);
                }
                else if (type == 3)
                {
                    FUN_140c11300(data, list);
                }
            }
        }
        FUN_140c05130(data);
    }
    return 0;
}
}   // namespace f4m_140c0cf10
