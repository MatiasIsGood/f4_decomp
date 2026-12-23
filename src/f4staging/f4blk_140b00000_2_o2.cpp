// src/f4staging/f4blk_140b00000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140b02070
namespace f4m_140b02070 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* FUN_1420f1890(void* memory, void* source, void* argument);
void* FUN_141b0efd0(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void FUN_140b02070(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = FUN_1420f1890(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_140b02070

// @f4 0x140b02140
namespace f4m_140b02140 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* FUN_1420f1890(void* memory, void* source, void* argument);
void* FUN_141b0efd0(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void FUN_140b02140(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = FUN_1420f1890(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_140b02140

// @f4 0x140b02380
namespace f4m_140b02380 {
void FUN_1401a3480(void*, void*, void*);

void* FUN_140b02380(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1401a3480(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_140b02380

// @f4 0x140b023c0
namespace f4m_140b023c0 {
void FUN_1401a3480(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140b023c0(char* p0, char* p1, void* p2, char* p3)
{
    FUN_1401a3480(p0, p2);
    char* v2 = *reinterpret_cast<char**>(p3);
    *reinterpret_cast<char**>((p0 + 0x8)) = v2;
    *reinterpret_cast<char**>((p0 + 0x10)) = p1;
    return p0;
}
}   // namespace f4m_140b023c0

// @f4 0x140b02480
namespace f4m_140b02480 {
struct MenuManager;

extern MenuManager* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

MenuManager* FUN_1420419c0(unsigned char* source);
void FUN_140b03570();
void FUN_142043cf0(MenuManager* manager, const char* name, void (*create)(), void* context);

void* FUN_140b02480(void* object, void* context)
{
    MenuManager* manager = DAT_1458d0898;
    if (manager == NULL)
    {
        manager = FUN_1420419c0(DAT_145a66dd0);
        DAT_1458d0898 = manager;
    }
    FUN_142043cf0(manager, "BarterMenu", FUN_140b03570, context);
    return object;
}
}   // namespace f4m_140b02480

// @f4 0x140b02550
namespace f4m_140b02550 {
void FUN_140a9c060(void* apThis);

void* FUN_140b02550(void* apThis)
{
	FUN_140a9c060(apThis);
	return apThis;
}
}   // namespace f4m_140b02550

// @f4 0x140b02650
namespace f4m_140b02650 {
extern "C" void FUN_1420502b0(void* self);
extern "C" int DAT_1438cce04;

struct __declspec(novtable) UIMessage
{
    virtual void MessageVirtual();
    uint8_t m_auGap08[0x10];
    __forceinline UIMessage() { FUN_1420502b0(this); }
};

struct InventoryUpdateData : UIMessage
{
    uint32_t m_uField18;    // 0x18
    uint8_t  m_auGap1c[4];
    void*    m_pField20;    // 0x20

    InventoryUpdateData();
    virtual void UpdateVirtual();
};

InventoryUpdateData::InventoryUpdateData()
{
    m_uField18 = DAT_1438cce04;
    void** slot = &m_pField20;
    *slot = NULL;
}
}   // namespace f4m_140b02650

// @f4 0x140b02780
namespace f4m_140b02780 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_140b03d80(TableEntry* entry, void** value);
void FUN_1401a3530(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_140b02780(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_140b03d80(entry, &entry->value);
                entry->next = NULL;
                FUN_1401a3530(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_140b02780

// @f4 0x140b02850
namespace f4m_140b02850 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_140b03d90(void* key, void* val);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140b02850(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                FUN_140b03d90(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_140b02850

// @f4 0x140b029d0
namespace f4m_140b029d0 {
// The BSTArray base destructors are not declared in the shared header yet.
void FUN_141b10fc0(void* p);
void FUN_141b11250(void* p);
void FUN_140aa1470(BSTArrayHeapAllocator* heap, bool release);
void FUN_140a9cd20(void* self);

struct Owner {
    char unknown[0x60];
    BSTArrayHeapAllocator heap; // data and capacity of the array block
    uint32_t count;             // number of elements in the array
};

void FUN_140b029d0(Owner* self)
{
    FUN_140aa1470(&self->heap, true);
    FUN_141b10fc0(&self->count);
    FUN_141b11250(&self->heap);
    FUN_140a9cd20(self);
}
}   // namespace f4m_140b029d0

// @f4 0x140b02c40
namespace f4m_140b02c40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_140b02850(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140b02c40(char* arg0, char* arg1, char* arg2)
{
    if (arg2 != 0) {
        FUN_140b02850((arg2 + 0x8));
        int value2 = DAT_1438cce00;
        if (value2 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg2, false);
    }
    return 1;
}
}   // namespace f4m_140b02c40

// @f4 0x140b02ce0
namespace f4m_140b02ce0 {
void FUN_140af9fc0(char*);
void FUN_140b0ae40(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b02ce0(char* arg0, uint8_t arg1)
{
    if (arg1 == 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
        FUN_140af9fc0(value1);
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
    FUN_140b0ae40(value3, 0);
}
}   // namespace f4m_140b02ce0

// @f4 0x140b02d10
namespace f4m_140b02d10 {
void FUN_140afa6e0(char*, uint32_t);
void FUN_140b0ae40(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b02d10(char* arg0, uint8_t arg1)
{
    if (arg1 == 0) {
        uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x18));
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
        FUN_140afa6e0(value2, value1);
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0x10));
    FUN_140b0ae40(value4, 0);
}
}   // namespace f4m_140b02d10

// @f4 0x140b02d40
namespace f4m_140b02d40 {
void FUN_140afa220(char*);
void FUN_140b0ae40(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b02d40(char* arg0, uint8_t arg1)
{
    if (arg1 == 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
        FUN_140afa220(value1);
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
    FUN_140b0ae40(value3, 0);
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x10));
    *reinterpret_cast<uint8_t*>((value5 + 0x578)) = 0;
}
}   // namespace f4m_140b02d40

// @f4 0x140b02d80
namespace f4m_140b02d80 {
char* FUN_14204a830();
void FUN_14204cb90(char*, char*, uint32_t);
void FUN_140b0ae40(char*, uint32_t);
extern char* DAT_1458d0ac8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b02d80(char* arg0, uint8_t arg1)
{
    if (arg1 == 0) {
        char* value1 = DAT_1458d0ac8;
        char* result2 = FUN_14204a830();
        FUN_14204cb90(value1, result2, 3);
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0x10));
    FUN_140b0ae40(value4, 0);
    char* value6 = *reinterpret_cast<char**>((arg0 + 0x10));
    *reinterpret_cast<uint8_t*>((value6 + 0x578)) = 0;
}
}   // namespace f4m_140b02d80

// @f4 0x140b02dd0
namespace f4m_140b02dd0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  bool operator==(const BSPointerHandle &rhs) const { return this->value == rhs.value; }
};

class TESForm {
public:
  virtual ~TESForm() throw();
  char formData[0x18];
};
class TESBoundObject;
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  ObjectRefHandle GetHandle() throw();
};
class Actor : public TESObjectREFR {
public:
  bool CalculateSellsBuysObject(TESBoundObject *apObject, bool abBuying, bool abStolen, bool abBypassStolenCheck,
                                bool abBypassKeywordCheck) throw();
};
class PlayerCharacter : public Actor {
public:
  bool IsFriendAnOwner(TESForm *apOwner, int aiValue) const throw();
};
extern PlayerCharacter *DAT_145aa4388;
static inline PlayerCharacter *GetPlayer() { return DAT_145aa4388; }

extern bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) throw();

class ExtraDataList {
public:
  TESForm *GetOwner() const throw();
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    virtual ~Stack() throw();
    char stackData[0x8];
    Stack *pNextStack;
    ExtraDataList *pExtra;
  };
  TESBoundObject *pObject;
  Stack *pStackData;

  bool IsQuestObject(unsigned int auiStackID) const throw();
  int GetInventoryValue(unsigned int auiStackID, bool abScale) const throw();
  template <class F> __forceinline void FindValidStack(const F &arFunctor) const {
    Stack *pstack = pStackData;
    bool bstop = false;
    while (!bstop && pstack) {
      bstop = arFunctor(pstack);
      pstack = pstack->pNextStack;
    }
  }
};

namespace InventoryUserUIUtils {
bool IsValidItem(const BGSInventoryItem &arItem, unsigned int auiStackID) throw();
}

struct StolenCheck {
  bool &bitemIsStolen;
  const BGSInventoryItem &arItem;
  unsigned int &stackID;
  __forceinline StolenCheck(bool &abItemIsStolen, const BGSInventoryItem &aItem, unsigned int &aStackID)
      : bitemIsStolen(abItemIsStolen), arItem(aItem), stackID(aStackID) {}
  __forceinline bool operator()(BGSInventoryItem::Stack *apStack) const {
    TESForm *powner = apStack->pExtra->GetOwner();
    bitemIsStolen = powner && !GetPlayer()->IsFriendAnOwner(powner, arItem.GetInventoryValue(stackID++, false));
    return bitemIsStolen;
  }
};

class InventoryFilterFunc {
public:
  virtual bool operator()(const BGSInventoryItem &arItem, unsigned int aStackID) const = 0;
  ObjectRefHandle hInventoryRef;
};

namespace nsBarterMenu {
class ValidFunc : public InventoryFilterFunc {
public:
  virtual bool operator()(const BGSInventoryItem &arItem, unsigned int aStackID) const;
  char pad[0x8];
  Actor *pVendor;
};

// src: PC_PDB_2019 0x140b02dd0
bool ValidFunc::operator()(const BGSInventoryItem &arItem, unsigned int aStackID) const {
  if (!InventoryUserUIUtils::IsValidItem(arItem, aStackID) ||
      (hInventoryRef == DAT_145aa4388->GetHandle() && arItem.IsQuestObject(0)))
    return false;
  bool bitemIsStolen = false;
  unsigned int stackID = 0;
  StolenCheck check(bitemIsStolen, arItem, stackID);
  arItem.FindValidStack(check);
  NiPointer<TESObjectREFR> spinventoryRef;
  FUN_14000ac90(hInventoryRef, spinventoryRef);
  return !pVendor || pVendor->CalculateSellsBuysObject(arItem.pObject, hInventoryRef == DAT_145aa4388->GetHandle(),
                                                       bitemIsStolen, false, false);
}
} // namespace nsBarterMenu
}   // namespace f4m_140b02dd0

// @f4 0x140b02f70
namespace f4m_140b02f70 {
void FUN_140afa220(char*);
void FUN_140b0ae40(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b02f70(char* arg0, uint8_t arg1)
{
    if (arg1 == 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
        FUN_140afa220(value1);
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
    FUN_140b0ae40(value3, 0);
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x10));
    *reinterpret_cast<uint8_t*>((value5 + 0x578)) = 0;
}
}   // namespace f4m_140b02f70

// @f4 0x140b02fd0
namespace f4m_140b02fd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1401a3530(void*, int);

void* FUN_140b02fd0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_1401a3530(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140b02fd0
