// src/f4staging/f4blk_140130000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14013a090
namespace f4m_14013a090 {
// Engine heap; the state word reaches 2 once it is set up.
struct MemoryManager
{
    void FUN_141b0f450(int* initState);              // finishes setting the heap up
    void FUN_141b0f2e0(void* block, bool aligned);  // frees a block
};

extern MemoryManager DAT_1438cc980;
extern int           DAT_1438cce00;

struct PrioritizedEntry
{
    uint8_t unk00;
    uint8_t priority;  // 01: higher sorts first
};

// Entry list kept sorted by descending priority.
struct PrioritizedEntryList
{
    uint32_t           unk00;
    uint8_t            count;  // 04
    PrioritizedEntry** items;  // 08
};

struct PrioritizedEntryOwner
{
    PrioritizedEntry** FUN_140139e60(uint8_t capacity);  // allocates an item array
    void FUN_14013a090(PrioritizedEntry* entry);

    void*                 unk00;
    PrioritizedEntryList* entries;  // 08
};

// Inserts entry ahead of the first item with a lower priority, reallocating the item array.
void PrioritizedEntryOwner::FUN_14013a090(PrioritizedEntry* entry)
{
    uint8_t newCount = entries->count + 1;
    PrioritizedEntry** newItems = FUN_140139e60(newCount);

    uint32_t written = 0;
    bool inserted = false;
    for (uint32_t index = 0; index < entries->count; ++index) {
        if (entry->priority > entries->items[index]->priority && !inserted) {
            newItems[written++] = entry;
            inserted = true;
        }
        newItems[written++] = entries->items[index];
    }
    if (!inserted) {
        newItems[written] = entry;
    }

    PrioritizedEntry** oldItems = entries->items;
    if (DAT_1438cce00 != 2) {
        DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
    }
    DAT_1438cc980.FUN_141b0f2e0(oldItems, false);
    entries->count = newCount;
    entries->items = newItems;
}
}   // namespace f4m_14013a090

// @f4 0x14013a1a0
namespace f4m_14013a1a0 {
// src: PC_PDB_2019 0x14013a1a0

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class StageObject
{
public:
    virtual void Destroy(int aFlags);
};

class BSFixedString
{
public:
    ~BSFixedString();

private:
    void* m_data;
};

class DestructibleObjectStage
{
public:
    uint16_t unk00;                        // 0x00
    uint8_t unk02;                         // 0x02
    uint8_t unk03;                         // 0x03
    uint32_t unk04;                        // 0x04
    void* unk08;                           // 0x08
    void* unk10;                           // 0x10
    uint32_t unk18;                        // 0x18
    uint32_t unk1C;                        // 0x1c
    StageObject* pObject;                  // 0x20
    BSFixedString name;                    // 0x28
};

class DestructibleObjectData
{
public:
    uint32_t unk00;                        // 0x00
    uint8_t numStages;                     // 0x04
    uint8_t unk05;                         // 0x05
    uint8_t unk06;                         // 0x06
    uint8_t unk07;                         // 0x07
    DestructibleObjectStage** stages;      // 0x08
};

extern "C"
{
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

class MemoryManager
{
public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abUnk);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiFence);
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    DestructibleObjectStage** AllocateStages(unsigned char auiCount);
    void RemoveStage(unsigned int aiIndex);

    DestructibleObjectData* pData;         // 0x08
};

void BGSDestructibleObjectForm::RemoveStage(unsigned int aiIndex)
{
    unsigned char count = this->pData->numStages;
    if (count == 0)
        return;
    if (aiIndex >= count)
        return;

    unsigned char newCount = count - 1;
    DestructibleObjectStage** ppNewStages = this->AllocateStages(newCount);

    unsigned int uiDest = 0;
    for (unsigned int i = 0; i < this->pData->numStages; ++i)
    {
        if (i != aiIndex)
        {
            ppNewStages[uiDest++] = this->pData->stages[i];
        }
        else
        {
            DestructibleObjectStage* pStage = this->pData->stages[i];
            if (pStage)
            {
                if (pStage->pObject)
                    pStage->pObject->Destroy(1);
                pStage->name.~BSFixedString();
                MemoryManager::GetSingleton()->Deallocate(pStage, false);
            }
        }
    }

    DestructibleObjectStage** ppOldStages = this->pData->stages;
    MemoryManager::GetSingleton()->Deallocate(ppOldStages, false);
    this->pData->numStages = newCount;
    this->pData->stages = ppNewStages;
}
}   // namespace f4m_14013a1a0

// @f4 0x14013a2f0
namespace f4m_14013a2f0 {
struct Data_14013a2f0 { char pad00[4]; uint8_t count; };
struct Entry_14013a2f0 { char pad00[8]; Data_14013a2f0* data; };

Entry_14013a2f0* FUN_14013a360();

bool FUN_14013a2f0()
{
    Entry_14013a2f0* entry = FUN_14013a360();
    if (!entry)
        return false;
    Data_14013a2f0* data = entry->data;
    return data && data->count > 0;
}
}   // namespace f4m_14013a2f0

// @f4 0x14013a330
namespace f4m_14013a330 {
uint64_t FUN_14013a360();

uint32_t FUN_14013a330()
{
    const uint64_t callResult1 = FUN_14013a360();
    if (!(callResult1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x8);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2);
            return value3;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_14013a330

// @f4 0x14013a360
namespace f4m_14013a360 {
struct Form_14013a360 {
    char unk00[0x1a];
    unsigned char formType;
};

// src: PC_PDB_2019 0x14013a360
void* fn_14013a360(Form_14013a360* f) {
    void* res = 0;
    if (f) {
        switch (f->formType) {
        case 0x21:
            res = (char*)f + 0x140;
            break;
        case 0x30:
            res = (char*)f + 0x158;
            break;
        case 0x1f:
        case 0x2b:
            res = (char*)f + 0xe0;
            break;
        case 0x23:
        case 0x26:
        case 0x2f:
        case 0x8f:
            res = (char*)f + 0xe8;
            break;
        case 0x1e:
            res = (char*)f + 0x100;
            break;
        case 0x1d:
            res = (char*)f + 0xa0;
            break;
        case 0x22:
        case 0x2c:
            res = (char*)f + 0xf0;
            break;
        case 0x1b:
        case 0x1c:
        case 0x20:
        case 0x29:
        case 0x2a:
        case 0x37:
            res = (char*)f + 0xb8;
            break;
        case 0x33:
            res = (char*)f + 0xb0;
            break;
        case 0x2d:
            res = (char*)f + 0x138;
            break;
        default:
            break;
        }
    }
    return res;
}
}   // namespace f4m_14013a360

// @f4 0x14013a4c0
namespace f4m_14013a4c0 {
// An element of the pointer array: the compared key sits at offset 0x20.
struct ArrayEntry14013A4C0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    void* key;
};

// The array object reached through the sub-object returned by FUN_14013a360.
struct PointerArray14013A4C0 {
    uint32_t size;
    uint8_t count;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    ArrayEntry14013A4C0** data;
};

struct SubObject14013A4C0 {
    void* unk00;
    PointerArray14013A4C0* array;
};

extern "C" SubObject14013A4C0* FUN_14013a360(void* a1);

int FUN_14013a4c0(void* a1, void* a2)
{
    SubObject14013A4C0* sub = FUN_14013a360(a1);
    if (!sub)
        return -1;

    PointerArray14013A4C0* array = sub->array;
    if (!array)
        return -1;

    uint32_t count = array->count;
    uint32_t index = 0;
    if (!count)
        return -1;

    ArrayEntry14013A4C0** data = array->data;
    for (; index < count; ++index) {
        ArrayEntry14013A4C0* entry = data[index];
        if (entry->key == a2)
            return index;
    }
    return -1;
}
}   // namespace f4m_14013a4c0

// @f4 0x14013a520
namespace f4m_14013a520 {
struct ItemEntry_14013a520 {
    uint8_t unk00[0x20];
    void* value;                 
};

struct ItemList_14013a520 {
    uint8_t unk00[4];
    uint8_t count;               
    uint8_t unk05[3];
    ItemEntry_14013a520** items; 
};

struct ItemHolder_14013a520 {
    uint8_t unk00[8];
    ItemList_14013a520* list;    
};

ItemHolder_14013a520* FUN_14013a360(void* owner);

void* FUN_14013a520(void* owner, int index)
{
    ItemHolder_14013a520* holder = FUN_14013a360(owner);
    if (holder == 0 || index == -1)
        return 0;

    ItemList_14013a520* list = holder->list;
    if (list == 0)
        return 0;

    if (index >= list->count)
        return 0;

    ItemEntry_14013a520* entry = list->items[index];
    return entry->value;
}
}   // namespace f4m_14013a520

// @f4 0x14013a590
namespace f4m_14013a590 {
struct Context
{
    void* unknown000;
    uint32_t* value;
};

class Interface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual float unknown018(uint64_t value);
};

struct Object
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
    uint8_t unknown01b[0x3d];
    Interface unknown058;
};

struct Manager
{
    uint8_t unknown000[0xd8];
    uint64_t unknown0d8;
};

Manager* FUN_14006b1f0();

int64_t FUN_14013a590(Context* context, Object* object)
{
    if (object != NULL)
    {
        Object* selected = (object->unknown01a == 0x41) ? object : NULL;
        if (selected != NULL)
        {
            Manager* manager = FUN_14006b1f0();
            return (int64_t)selected->unknown058.unknown018(manager->unknown0d8);
        }
    }
    return *context->value;
}
}   // namespace f4m_14013a590
