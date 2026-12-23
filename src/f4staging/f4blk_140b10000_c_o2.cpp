// src/f4staging/f4blk_140b10000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140b1c060
namespace f4m_140b1c060 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool RemoveElements(void* pdata, uint32_t idx, int32_t count);
    };

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    uint32_t pad0C;
    void* mValue;
    uint64_t DataAux;

    void ClearElements() {
        if ((Type & 0x8F) == 9) {
            pObjectInterface->RemoveElements(mValue, 0, -1);
        }
    }
};

} // namespace GFx
} // namespace Scaleform

struct ModChoiceEntry {
    void* mod;
    uint32_t flags;
    uint32_t pad0C;
};

struct ModChoiceArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    struct Range {
        ModChoiceEntry* first;
        ModChoiceEntry* second;
    };

    Range GetRange() {
        Range r;
        r.second = 0;
        r.first = 0;
        if (size) {
            r.first = static_cast<ModChoiceEntry*>(data);
            r.second = r.first + size;
        }
        return r;
    }
};

struct ModSlotEntry {
    uint64_t unk00;
    void* unk08;
    ModChoiceArray* pChoices;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

class ExamineMenu;

struct SwitchModLambda {
    Scaleform::GFx::Value* aEntryList;
    ExamineMenu* self;
};

int32_t FUN_140b23d50(SwitchModLambda* lambda, void* mod, uint32_t flags);

class ExamineMenu {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
protected:
    virtual void SwitchMod(int aiIndex, Scaleform::GFx::Value& aEntryList);
public:
    virtual void v34();
    virtual void v35();
    virtual void UpdateModList(bool abFlag);

    uint64_t pad08[0x59]; // +0x08..+0x2CF
    BSTArrayHeapAllocator modSlotAlloc; // +0x2D0
    BSTArrayBase modSlotBase;           // +0x2E0
    uint32_t pad2E4;                    // +0x2E4
    uint32_t uiCurrentModIndex;         // +0x2E8
    uint32_t uiPreviousModIndex;        // +0x2EC
};

// src: PC_PDB_2019 0x140b1c060
void ExamineMenu::SwitchMod(int aiIndex, Scaleform::GFx::Value& aEntryList) {
    aEntryList.ClearElements();
    uiPreviousModIndex = uiCurrentModIndex;
    if (aiIndex >= 0 || aiIndex < static_cast<int>(modSlotBase.size)) {
        uiCurrentModIndex = aiIndex;
    }
    UpdateModList(true);

    SwitchModLambda lambda;
    lambda.aEntryList = &aEntryList;
    lambda.self = this;

    if (uiCurrentModIndex < modSlotBase.size) {
        if (static_cast<ModSlotEntry*>(modSlotAlloc.data)[uiCurrentModIndex].unk08 &&
            static_cast<ModSlotEntry*>(modSlotAlloc.data)[uiCurrentModIndex].pChoices) {
            ModChoiceArray* pChoices = static_cast<ModSlotEntry*>(modSlotAlloc.data)[uiCurrentModIndex].pChoices;
            ModChoiceArray::Range r = pChoices->GetRange();
            for (ModChoiceEntry* it = r.first; it != r.second; ++it) {
                if (FUN_140b23d50(&lambda, it->mod, it->flags) == 0) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140b1c060

// @f4 0x140b1c7c0
namespace f4m_140b1c7c0 {
struct BSReadWriteLock_140b1c7c0
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140b1c7c0
{
    explicit BSAutoWriteLock_140b1c7c0(BSReadWriteLock_140b1c7c0* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_140b1c7c0() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_140b1c7c0* lock;
};

struct Key_140b1c7c0
{
    uint64_t unused;            // 0x00
    uint32_t flags;             // 0x08
    uint32_t pad0c;
    char* heapName;             // 0x10

    const uint16_t* Name() const
    {
        return (flags & 0x80000000) ? (const uint16_t*)&heapName : (const uint16_t*)heapName;
    }
};

struct Node_140b1c7c0
{
    char pad00[8];
    char entries[0x18];                 // 0x08
    BSReadWriteLock_140b1c7c0 lock;     // 0x20
};

struct Entry_140b1c7c0
{
    Key_140b1c7c0 key;
    uint64_t pad18;
};

void* FUN_1401a3650(void* owner, const Key_140b1c7c0* key) throw();
void* FUN_140080680(void* entries, uint8_t kind) throw();
void* GetIndexedStackNodeValue(const void* stack, unsigned int index);

extern void* DAT_1458d4980;
extern Key_140b1c7c0 DAT_145a66bb0;

class CookingMenu_140b1c7c0
{
public:
    void* FUN_140b1c7c0();

    char pad00[0x3d0];
    Entry_140b1c7c0* entries;           // 0x3d0
    char pad3d8[8];
    uint32_t entryCount;                // 0x3e0
    char pad3e4[4];
    bool filterDisabled;                // 0x3e8
};

int FUN_140b1b280(CookingMenu_140b1c7c0* menu) throw();

void* CookingMenu_140b1c7c0::FUN_140b1c7c0()
{
    int index = FUN_140b1b280(this);
    const Key_140b1c7c0* key;
    if (!filterDisabled && index >= 0 && (uint32_t)index < entryCount)
        key = &entries[(uint32_t)index].key;
    else
        key = &DAT_145a66bb0;

    void* owner = FUN_1401a3650(DAT_1458d4980, key);
    if (owner)
    {
        Node_140b1c7c0* node = (Node_140b1c7c0*)GetIndexedStackNodeValue(owner, *key->Name());
        if (node)
        {
            void* found;
            {
                BSAutoWriteLock_140b1c7c0 guard(&node->lock);
                found = FUN_140080680(node->entries, 0x35);
            }
            return found;
        }
    }
    return 0;
}
}   // namespace f4m_140b1c7c0

// @f4 0x140b1c880
namespace f4m_140b1c880 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140b1c880(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x548));
    if (value1 == 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[42](arg0);
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0x548));
    char* value5 = value4 != 0 ? (arg0 + 0x548) : 0;
    return value5;
}
}   // namespace f4m_140b1c880

// @f4 0x140b1c950
namespace f4m_140b1c950 {
struct Entry {
    uint8_t pad0[0x8];
    uint32_t flags;
    uint32_t pad1;
    uint8_t* name;
    uint64_t extra;
};

struct Object {
    uint8_t pad0[0x3d0];
    Entry* entries;
    uint8_t pad3d8[0x8];
    uint32_t count;
    uint32_t pad3;
    uint8_t flag;
};

struct Item {
    uint8_t pad0[0x18];
    void* value;
};

extern Entry DAT_145a66bb0;
extern void* DAT_1458d4980;
int FUN_140b1b280(void* obj);
void* FUN_1401a3650(void* a, void* b);
Item* FUN_1401a7c70(void* a, uint32_t b);

void* FUN_140b1c950(Object* obj)
{
    int index = FUN_140b1b280(obj);
    Entry* entry;
    if (obj->flag == 0 && index >= 0 && (uint32_t)index < obj->count) {
        entry = obj->entries + (uint32_t)index;
    } else {
        entry = &DAT_145a66bb0;
    }
    void* found = FUN_1401a3650(DAT_1458d4980, entry);
    if (found != nullptr) {
        uint16_t* str;
        if (entry->flags & 0x80000000) {
            str = (uint16_t*)((uint8_t*)entry + 0x10);
        } else {
            str = (uint16_t*)entry->name;
        }
        Item* item = FUN_1401a7c70(found, *str);
        if (item != nullptr) {
            return item->value;
        }
    }
    return nullptr;
}
}   // namespace f4m_140b1c950

// @f4 0x140b1cc80
namespace f4m_140b1cc80 {
void FUN_1401e8650();

void FUN_140b1cc80(void)
{
    FUN_1401e8650();
    return;
}
}   // namespace f4m_140b1cc80
