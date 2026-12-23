// src/f4staging/f4blk_140c10000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140c12200
namespace f4m_140c12200 {
struct GlobalState_140c1f290;

struct TrackedObject_140c12200
{
    uint8_t unk00[0x70];                 
    uint32_t flags;                      
};

struct SecondArg_140c12200
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    TrackedObject_140c12200* object;     
};

struct Element_140c12200
{
    int32_t key;                         
    float amount;                        
};

struct ElementArray_140c12200
{
    uint64_t unk00;                      
    Element_140c12200* items;            
    uint64_t unk10;                      
    uint32_t count;                      
};

struct Context_140c12200
{
    void* unk00;                         
    void* unk08;                         
    ElementArray_140c12200* array;       
};

extern "C" GlobalState_140c1f290* DAT_145aa4388;

void* FUN_14006fad0(TrackedObject_140c12200* object);
float FUN_14006d1d0(SecondArg_140c12200* arg);
void FUN_140560d00(int code, void* data, void* first, void* second, float* out);
int FUN_140af15e0(void* handle);

int FUN_140c12200(Context_140c12200* context, SecondArg_140c12200* arg)
{
    TrackedObject_140c12200* object = arg->object;
    if (object == 0)
        goto earlyReturn;
    if ((uint8_t)(object->flags >> 15) & 1)
        goto earlyReturn;

    void* handle = FUN_14006fad0(object);
    float value = FUN_14006d1d0(arg);
    FUN_140560d00(0x1d, (*reinterpret_cast<void**>(&DAT_145aa4388)), context->unk00, context->unk08, &value);

    if (handle != 0 && value > 0.0f)
    {
        int match = FUN_140af15e0(handle);
        ElementArray_140c12200* array = context->array;
        uint32_t count = array->count;
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < count; ++i)
        {
            if (index != 0xFFFFFFFF)
                break;
            if (match == array->items[i].key)
                index = i;
        }
        if (index != 0xFFFFFFFF)
            array->items[index].amount += value;
    }

earlyReturn:
    return 1;
}
}   // namespace f4m_140c12200

// @f4 0x140c12330
namespace f4m_140c12330 {
struct RefObject_140c12330
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;
};

struct Handle_140c12330
{
    ~Handle_140c12330() throw()
    {
        RefObject_140c12330* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }
    void* pad00;
    RefObject_140c12330* object;
};

struct Globals_140c12330
{
    char pad00[0xa8];
    void* valueA8;
};

struct Source_140c12330
{
    char pad00[0x20];
    void* key;
};

struct Pair_140c12330
{
    uint32_t id;
    float value;
};

struct Table_140c12330
{
    char pad00[8];
    Pair_140c12330* data;
    char pad10[8];
    uint32_t count;
};

struct Modifier_140c12330
{
    float* scale;
    float* base;
    Table_140c12330* table;
};

Handle_140c12330 FUN_1402f7b50(void* source, void* extra) throw();
Globals_140c12330* FUN_14006b1f0() throw();
uint32_t FUN_140af1610(void* source) throw();

int FUN_140c12330(Modifier_140c12330* self, Source_140c12330* source, int amount)
{
    Handle_140c12330 handle = FUN_1402f7b50(source, 0);
    float total = (float)amount;
    void* key = source->key;
    if (key == FUN_14006b1f0()->valueA8)
        total += *self->base * *self->scale;
    uint32_t id = FUN_140af1610(source);
    Table_140c12330* table = self->table;
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = 0; i < table->count && found == (uint32_t)-1; ++i)
    {
        if (id == table->data[i].id)
            found = i;
    }
    if (found != (uint32_t)-1)
    {
        total *= *self->base;
        table->data[found].value += total;
    }
    return 1;
}
}   // namespace f4m_140c12330

// @f4 0x140c12430
namespace f4m_140c12430 {
// src: PC_PDB_2019 0x140c12430

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad00[0x10];
        Stack* pNextStack;          // +0x10 (smart pointer)
        void* pExtra;               // +0x18
        unsigned int uiCount;       // +0x20
        bool IsHidden() const { return static_cast<bool>((ucFlags >> 5) & 1); }
        unsigned short ucFlags;     // +0x24
    };

    void* pObject;          // +0x00
    Stack* pStackData;      // +0x08 (smart pointer)
};

namespace InventoryUserUIUtils
{
    bool IsValidItem(const BGSInventoryItem& arItem, unsigned int auiStackIndex);
}

struct InventoryItemClosure;

class PipboyInventoryData
{
    friend struct InventoryItemClosure;

private:
    void AddItemToData(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack, unsigned int auiStackIndex);
};

// The item lambda of the inventory rebuild: adds every valid stack of an item.
struct InventoryItemClosure
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arInventoryItem) const;
    PipboyInventoryData* pThis;
};

BSContainer::ForEachResult InventoryItemClosure::operator()(const BGSInventoryItem& arInventoryItem) const
{
    unsigned int uiIndex = 0;
    const BGSInventoryItem::Stack* pStack = arInventoryItem.pStackData;
    bool bDone = false;
    do {
        if (pStack) {
            if (!pStack->IsHidden() && InventoryUserUIUtils::IsValidItem(arInventoryItem, uiIndex) && pStack->uiCount > 0)
                pThis->AddItemToData(&arInventoryItem, pStack, uiIndex);
            pStack = pStack->pNextStack;
            ++uiIndex;
        } else {
            bDone = true;
        }
    } while (!bDone);
    return BSContainer::kContinue;
}
}   // namespace f4m_140c12430

// @f4 0x140c124d0
namespace f4m_140c124d0 {
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        unsigned char pad[0x20];
        unsigned int count;
        unsigned short flags;

        bool IsFlagSet() const { return ((flags >> 5) & 1) != 0; }
    };
};

namespace InventoryUserUIUtils
{
    bool IsValidItem(const BGSInventoryItem& item, unsigned int index);
}

struct InventoryAddClosure;

class PipboyInventoryData
{
private:
    void AddItemToData(const BGSInventoryItem* item, const BGSInventoryItem::Stack* stack, unsigned int index);

    friend int FUN_140c124d0(InventoryAddClosure* self, BGSInventoryItem::Stack* stack);
};

struct InventoryAddClosure
{
    const BGSInventoryItem* item;
    unsigned int* index;
    PipboyInventoryData** data;
};

int FUN_140c124d0(InventoryAddClosure* self, BGSInventoryItem::Stack* stack)
{
    if (!stack->IsFlagSet()
        && InventoryUserUIUtils::IsValidItem(*self->item, *self->index)
        && stack->count > 0)
    {
        (*self->data)->AddItemToData(self->item, stack, *self->index);
    }
    ++(*self->index);
    return 1;
}
}   // namespace f4m_140c124d0

// @f4 0x140c12d70
namespace f4m_140c12d70 {
// src: PC_PDB_2019 0x140c12d70 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c49db8[];
bool FUN_1401a6c20(uint8_t*, uint32_t);
uint32_t FUN_1401a6cd0(uint8_t*);
uint32_t FUN_141b10d80(uint8_t*, uint8_t*, uint32_t, uint32_t);
uint8_t* FUN_1401a7c70(uint8_t*, uint32_t);
uint8_t* FUN_140c10370(uint8_t*, uint8_t*, uint8_t*);

uint32_t FUN_140c12d70(uint8_t* a0, uint8_t* a1)
{
    uint64_t l18[2];
    bool r0;
    uint32_t r1;
    uint8_t* r2;
    uint64_t t3;
    uint8_t* r4;
    uint64_t t5;
    uint32_t t6;
    uint32_t r7;
    if (((uint32_t)*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x1a) == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0)))) {
        r0 = FUN_1401a6c20(a1, 0);
        if (((uint8_t)r0 != (uint8_t)0x0)) {
            r1 = FUN_1401a6cd0(a1);
            r2 = FUN_1401a7c70(a1, r1);
            t3 = *(uint64_t*)(a0 + 0x8);
            r4 = FUN_140c10370((uint8_t*)t3, a1, r2);
            if (((uint64_t)r4 != (uint64_t)0)) {
                t5 = *(uint64_t*)(a0 + 0x10);
                t6 = *(uint32_t*)((uint8_t*)(uint8_t*)t5 + 0x10);
                *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c49db8;
                *(uint64_t*)((uint8_t*)l18 + 0x8) = t5;
                r7 = FUN_141b10d80((uint8_t*)(t5 + (uint64_t)0x18), ((uint8_t*)l18), t6, 8);
                if ((r7 != 0xffffffffu)) {
                    if (((*(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x8) + ((uint64_t)r7 * (uint64_t)8)) != (uint64_t)0)) {
                        *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x8) + ((uint64_t)r7 * (uint64_t)8))) = (uint64_t)r4;
                        return 1;
                    } else {
                        return 1;
                    }
                } else {
                    return 1;
                }
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace f4m_140c12d70

// @f4 0x140c12fd0
namespace f4m_140c12fd0 {
// src: PC_PDB_2019 0x140c12fd0 (`anonymous namespace'::GetItemCardDamageEntry, PipboyInventoryData.cpp)

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed);
}

// src: PC_PDB_2019 (BSFixedString, reduced to its handle)
struct PipboyMemberName
{
    bool operator==(const PipboyMemberName& other) const { return data == other.data; }
    bool operator!=(const PipboyMemberName& other) const { return data != other.data; }

    const char* data;
};

// src: symbol map (PipboyObject::GetMember<PipboyArray>, bound under this name)
struct Owner_140b99210;
void* ScatterTableFindValue_140b99210(Owner_140b99210* object, const unsigned __int64& name);

// src: symbol map (PipboyArray::GetSize, bound under this name)
struct ObjectWithValue28;
unsigned int ReadValue28(const ObjectWithValue28* object);

extern unsigned __int64 DAT_145a69388;    // member name of the item's damage list
extern PipboyMemberName DAT_145a693c0;    // member name of a damage entry's type

class PipboyValue;

// src: PC_PDB_2019 (BSTScatterTableEntry<K, V>)
struct PipboyMemberEntry
{
    PipboyMemberName key;       // 00
    PipboyValue* value;         // 08
    PipboyMemberEntry* pNext;   // 10
};

// src: PC_PDB_2019 (PipboyValue)
class PipboyValue
{
public:
    virtual ~PipboyValue();
};

// src: PC_PDB_2019 (PipboyPrimitiveValue<unsigned int>)
class PipboyUIntValue : public PipboyValue
{
public:
    unsigned __int64 parentLink;   // 08
    unsigned __int64 id;           // 10
    unsigned int value;            // 18
};

// src: PC_PDB_2019 (PipboyObject; MemberMap is a BSTHashMap<BSFixedString, PipboyValue*>)
class PipboyObject : public PipboyValue
{
public:
    unsigned __int64 parentLink;   // 08
    unsigned __int64 id;           // 10
    unsigned __int64 mapPad;       // 18
    unsigned int mapPad2;          // 20
    unsigned int uiSize;           // 24
    unsigned int uiFree;           // 28
    unsigned int uiLastFree;       // 2c
    PipboyMemberEntry* pSentinel;  // 30
    unsigned __int64 mapPad3;      // 38
    PipboyMemberEntry* pEntries;   // 40

    const PipboyMemberEntry* Find(const PipboyMemberName& name) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)name.data, 0);
        if (!pEntries)
            return 0;
        const PipboyMemberEntry* p = &pEntries[hash & (uiSize - 1)];
        if (!p || !p->pNext)
            return 0;
        const PipboyMemberEntry* pFound = 0;
        do
        {
            if (p->key == name)
            {
                pFound = p;
                break;
            }
            p = p->pNext;
            if (!p)
                break;
        } while (p != pSentinel);
        return pFound;
    }

    PipboyValue* GetMember(const PipboyMemberName& name) const
    {
        const PipboyMemberEntry* p = Find(name);
        return p ? p->value : 0;
    }
};

// src: PC_PDB_2019 (PipboyArray: BSTArray<PipboyValue*> elements at 0x18)
class PipboyArray : public PipboyValue
{
public:
    unsigned __int64 parentLink;   // 08
    unsigned __int64 id;           // 10
    PipboyValue** elements;        // 18
};

namespace
{
    PipboyObject* GetItemCardDamageEntry(PipboyObject* apItemObj, unsigned int aDamageType)
    {
        PipboyObject* pResult = 0;
        if (apItemObj)
        {
            PipboyArray* pDamages = static_cast<PipboyArray*>(
                ScatterTableFindValue_140b99210(reinterpret_cast<Owner_140b99210*>(apItemObj), DAT_145a69388));
            unsigned int i = 0;
            do
            {
                if (i >= ReadValue28(reinterpret_cast<ObjectWithValue28*>(pDamages)))
                    break;
                PipboyObject* pEntry = static_cast<PipboyObject*>(pDamages->elements[i]);
                if (pEntry)
                {
                    PipboyUIntValue* pType = static_cast<PipboyUIntValue*>(pEntry->GetMember(DAT_145a693c0));
                    if (pType && pType->value == aDamageType)
                        pResult = pEntry;
                }
                ++i;
            } while (!pResult);
        }
        return pResult;
    }
}
}   // namespace f4m_140c12fd0
