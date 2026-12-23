// src/f4staging/f4blk_142120000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x142120000
namespace f4m_142120000 {
struct Object
{
	void** pVtable;
	char pad08[0xc0];
	unsigned __int64 uc8;
	unsigned __int64 ud0;
};
extern void* DAT_142eb9a40[];
void FUN_14210e7e0(Object* apThis);

Object* FUN_142120000(Object* apThis)
{
	FUN_14210e7e0(apThis);
	apThis->pVtable = DAT_142eb9a40;
	apThis->uc8 = 0;
	apThis->ud0 = 0;
	return apThis;
}
}   // namespace f4m_142120000

// @f4 0x142120060
namespace f4m_142120060 {
void FUN_1422f38e0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142120060(void* apArg1, int apArg2)
{
    FUN_1422f38e0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142120060

// @f4 0x142120090
namespace f4m_142120090 {
extern "C" {
    extern char DAT_142eae230[];
    void FUN_14211e360(void* base);
    void FUN_140003110(void* block);
}

struct TargetObject {
    void* vptr;             // offset 0
    char pad[0x90];         // offsets 8..0x97
    char subobject;         // offset 0x98
};

extern "C" void* FUN_142120090(TargetObject* self, int flags) {
    self->vptr = DAT_142eae230;
    FUN_14211e360(&self->subobject);
    if (flags & 1)
        FUN_140003110(self);
    return self;
}
}   // namespace f4m_142120090

// @f4 0x1421200e0
namespace f4m_1421200e0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);
extern "C" void* DAT_146591a08;

extern "C" void FUN_1421200e0(void* self)
{
    void* global = DAT_146591a08;
    EnterCriticalSection(reinterpret_cast<uint8_t*>(global) + 0x888);
    ++*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x20);
    LeaveCriticalSection(reinterpret_cast<uint8_t*>(global) + 0x888);
}
}   // namespace f4m_1421200e0

// @f4 0x142120230
namespace f4m_142120230 {
// A bucket of the engine's hierarchical global-object table: each bucket holds
// two pointer slots, one of which is selected at every level of the lookup.
struct TableBucket {
    void* slots[2];
};

struct TableManager;

// The leaf produced by the final index; its 0x28 field owns the manager.
struct TableEntry {
    char pad[0x28];
    TableManager* manager;
};

// The manager carries a Windows critical section and a lock-required flag.
struct TableManager {
    char pad0[0x98];
    void* lockStorage;
    char pad1[0x20];
    bool useLock;
    char pad2[7];
    void* helperTarget;
};

extern "C" TableBucket* DAT_1465819f0;
extern "C" void* FUN_1422f4a60(void* target, void* arg3, void* arg4);
extern "C" void __declspec(dllimport) EnterCriticalSection(void* lock);
extern "C" void __declspec(dllimport) LeaveCriticalSection(void* lock);

// A scoped lock over the manager's critical section.
struct LockGuard {
    void* lock;
    LockGuard(void* value) : lock(value) { EnterCriticalSection(lock); }
    ~LockGuard() { LeaveCriticalSection(lock); }
};

// src: reasoned name -- resolve a global object from the packed table key and
// dispatch into its helper, taking the object's critical section when needed.
void* LookupAndDispatchGlobal(void* /*context*/, uint64_t key, void* arg3, void* arg4)
{
    TableBucket* level0 = (TableBucket*)DAT_1465819f0[(key >> 52) & 0xfff].slots[1];
    TableBucket* level1 = (TableBucket*)level0[(key >> 40) & 0xfff].slots[0];
    TableBucket* level2 = (TableBucket*)level1[(key >> 28) & 0xfff].slots[0];
    void** leaf = (void**)(level2[(key >> 20) & 0xff].slots[0]);
    TableEntry* entry = (TableEntry*)leaf[(key >> 12) & 0xff];
    TableManager* manager = entry->manager;

    if (manager->useLock) {
        LockGuard guard(&manager->lockStorage);
        return FUN_1422f4a60(manager->helperTarget, arg3, arg4);
    }
    return FUN_1422f4a60(manager->helperTarget, arg3, arg4);
}
}   // namespace f4m_142120230

// @f4 0x142120400
namespace f4m_142120400 {
extern void* DAT_146591a08;
void FUN_1422f39c0(void*);

void FUN_142120400()
{
    FUN_1422f39c0(DAT_146591a08);
}
}   // namespace f4m_142120400

// @f4 0x142120410
namespace f4m_142120410 {
extern void* DAT_146591a08;
void FUN_1422f3af0(void*);

void FUN_142120410()
{
    FUN_1422f3af0(DAT_146591a08);
}
}   // namespace f4m_142120410

// @f4 0x142120420
namespace f4m_142120420 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Object k10;
};

void FUN_1422f2250(void*, unsigned __int64);

void FUN_142120420(Object* apThis)
{
	FUN_1422f2250(&apThis->k10, apThis->u0);
}
}   // namespace f4m_142120420

// @f4 0x142120430
namespace f4m_142120430 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x38 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Item* item;
    char unknown030[0x8];
    Member member;

    void FUN_142120430();
};

void FUN_1422f2250(Member* member, Item* item);

// Hands the item to the member.
void Owner::FUN_142120430()
{
    FUN_1422f2250(&member, item);
}
}   // namespace f4m_142120430

// @f4 0x142120440
namespace f4m_142120440 {
extern void* DAT_1465819f0;
extern void* DAT_146591a08;
void FUN_1422f38e0(void*);
void FUN_1422f3ee0(void*);

void FUN_142120440()
{
    if (DAT_1465819f0 != 0)
    {
        if (DAT_146591a08 != 0)
        {
            FUN_1422f3ee0(DAT_146591a08);
            DAT_1465819f0 = 0;
            FUN_1422f38e0(DAT_146591a08);
            DAT_146591a08 = 0;
        }
    }
}
}   // namespace f4m_142120440

// @f4 0x142120490
namespace f4m_142120490 {
extern void* DAT_146591a08;
void FUN_1422f3b70(void*);

void FUN_142120490()
{
    FUN_1422f3b70(DAT_146591a08);
}
}   // namespace f4m_142120490

// @f4 0x142120560
namespace f4m_142120560 {
struct GlobalManager_142120560
{
    uint8_t unk00[0x888]; 
    CRITICAL_SECTION criticalSection; 
};

struct Data_142120560
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
};

extern GlobalManager_142120560* DAT_146591a08;
extern void* DAT_146577eb0;

void* FUN_1422f3ca0(GlobalManager_142120560* manager, const char* name, int mode, Data_142120560* data);

void* FUN_142120560(const Data_142120560* source)
{
    if (DAT_146591a08 != 0)
    {
        CRITICAL_SECTION* criticalSection = &DAT_146591a08->criticalSection;
        EnterCriticalSection(criticalSection);
        if (DAT_146577eb0 != 0)
        {
            LeaveCriticalSection(criticalSection);
            return 0;
        }
        Data_142120560 data = *source;
        data.unk30 = 1;
        DAT_146577eb0 = FUN_1422f3ca0(DAT_146591a08, "Global", 0, &data);
        LeaveCriticalSection(criticalSection);
        return DAT_146577eb0;
    }
    return 0;
}
}   // namespace f4m_142120560

// @f4 0x142120620
namespace f4m_142120620 {
struct DisplayHeapDescriptor {
  DisplayHeapDescriptor() {
    arena = 0;
    flags = 8;
    minimumAlignment = 16;
    granularity = 0x4000;
    reserve = 0x4000;
    threshold = 0x40000;
    limit = 0;
    heapId = 1;
  }
  uint32_t flags;
  uint64_t minimumAlignment;
  uint64_t granularity;
  uint64_t reserve;
  uint64_t threshold;
  uint64_t limit;
  uint64_t heapId;
  uint64_t arena;
};
extern void *FUN_142120560(const DisplayHeapDescriptor *descriptor);

// src: reasoned creation of the global display heap with its default descriptor.
void *CreateDefaultDisplayHeap() {
  DisplayHeapDescriptor descriptor;
  return FUN_142120560(&descriptor);
}
}   // namespace f4m_142120620

// @f4 0x142120670
namespace f4m_142120670 {
extern void* DAT_146591a08;
void FUN_1422f3ff0(void*);

void FUN_142120670()
{
    FUN_1422f3ff0(DAT_146591a08);
}
}   // namespace f4m_142120670

// @f4 0x142120770
namespace f4m_142120770 {
extern void* DAT_146591a08;
void FUN_1422f4110(void*);

void FUN_142120770()
{
    FUN_1422f4110(DAT_146591a08);
}
}   // namespace f4m_142120770

// @f4 0x142120780
namespace f4m_142120780 {
extern uint64_t DAT_1465819f0;

uint64_t FUN_142120780(uint64_t argument1,uint64_t argument2)



{

  return *(uint64_t *)

          (*(int64_t *)

            (*(int64_t *)

              (*(int64_t *)

                (*(int64_t *)

                  (*(int64_t *)(DAT_1465819f0 + 8 + (argument2 >> 0x34) * 0x10) +

                  (uint64_t)((uint32_t)(argument2 >> 0x28) & 0xfff) * 0x10) +

                (uint64_t)((uint32_t)(argument2 >> 0x1c) & 0xfff) * 0x10) +

              (argument2 >> 0x14 & 0xff) * 0x10) + (argument2 >> 0xc & 0xff) * 8) + 0x28);

}
}   // namespace f4m_142120780

// @f4 0x142120850
namespace f4m_142120850 {
struct Arg1;
class Type_146577eb0;

struct Arg1
{
	char pad00[0x40];
	unsigned __int64 u40;
	unsigned __int64 u48;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34(Arg1*);
};

extern unsigned __int64 DAT_146591a08;
extern Type_146577eb0* DAT_146577eb0;
void FUN_1422f4310(unsigned __int64);

void FUN_142120850(void*, Arg1* apArg1)
{
	FUN_1422f4310(DAT_146591a08);
	apArg1->u40 = 0;
	apArg1->u48 = 0;
	DAT_146577eb0->V34(apArg1);
}
}   // namespace f4m_142120850

// @f4 0x142120a00
namespace f4m_142120a00 {
class ListNode;

// The operating system's lock; its fields are opaque here.
struct CriticalSection {
    uint64_t storage[5];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* section);

// The link part of a list node.
struct ListLink {
    __forceinline ListNode* End() throw();

    uint64_t unk00;
    ListNode* next;
};

// A list node; the 22nd virtual function reports how large it is.
class ListNode : public ListLink {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void Slot05() throw();
    virtual void Slot06() throw();
    virtual void Slot07() throw();
    virtual void Slot08() throw();
    virtual void Slot09() throw();
    virtual void Slot10() throw();
    virtual void Slot11() throw();
    virtual void Slot12() throw();
    virtual void Slot13() throw();
    virtual void Slot14() throw();
    virtual void Slot15() throw();
    virtual void Slot16() throw();
    virtual void Slot17() throw();
    virtual void Slot18() throw();
    virtual void Slot19() throw();
    virtual void Slot20() throw();
    virtual size_t GetSize() throw();
};

// Holds a critical section for as long as it lives.
struct LockGuard {
    LockGuard(CriticalSection* section) throw() : section(section) { EnterCriticalSection(section); }
    ~LockGuard() throw() { LeaveCriticalSection(section); }

    CriticalSection* section;
};

__forceinline ListNode* ListLink::End() throw() { return static_cast<ListNode*>(this); }

size_t FUN_1422f4f70(void* source) throw();

struct Registry {
    size_t FUN_142120a00() throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t flags;
    uint32_t unk3C;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    ListLink list;
    CriticalSection lock;
    uint64_t unkC0;
    void* source;
};

// Adds up the size of the source and of every node in the list while holding the lock.
size_t Registry::FUN_142120a00() throw()
{
    LockGuard guard(&lock);
    size_t total = 0;
    if (!(flags & 0x1000)) {
        total = FUN_1422f4f70(source);
    }
    for (ListNode* node = list.next; node != list.End(); node = node->next) {
        total += node->GetSize();
    }
    return total;
}
}   // namespace f4m_142120a00

// @f4 0x142120c80
namespace f4m_142120c80 {
extern unsigned char DAT_14657cab0[];
extern void* DAT_1465819f0;
extern void* DAT_146591a08;

void FUN_1422f1540(void*);
void FUN_1422f36e0(void*, void*);

void FUN_142120c80(void* object)
{
    if (DAT_1465819f0 == 0) {
        if (DAT_146591a08 == 0) {
            FUN_1422f1540(object);
            FUN_1422f36e0(DAT_14657cab0, object);
        }
    }
}
}   // namespace f4m_142120c80

// @f4 0x142120fd0
namespace f4m_142120fd0 {
// Scaleform::MemoryHeapPT::SetLimitHandler  // src: PDB 1.10.155

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct CriticalSectionGuard {
    explicit CriticalSectionGuard(void* section) : target(section) { EnterCriticalSection(target); }
    ~CriticalSectionGuard() { LeaveCriticalSection(target); }
    void* target;
};

void FUN_142120fd0(void* heap, void* handler)
{
    CriticalSectionGuard guard((char*)heap + 0x98);
    *(void**)((char*)(*(void**)((char*)heap + 0xc8)) + 0x748) = handler;
}
}   // namespace f4m_142120fd0
