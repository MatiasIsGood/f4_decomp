// src/f4staging/f4blk_140c20000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include "BSTArray.h"

// @f4 0x140c2c2a0
namespace f4m_140c2c2a0 {
void FUN_140c47ac0(char*, void*);
extern char DAT_142d2b650[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140c2c2a0(char* arg0, uint8_t arg1, void* arg2)
{
    FUN_140c47ac0(arg0, arg2);
    *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = arg1;
    *reinterpret_cast<char**>(arg0) = DAT_142d2b650;
    return arg0;
}
}   // namespace f4m_140c2c2a0

// @f4 0x140c2c390
namespace f4m_140c2c390 {
void FUN_140c47ac0(char*, void*);
void FUN_141b42770(char*, void*);
void FUN_141b427e0(void*);
extern char DAT_142d2b618[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140c2c390(char* arg0, void* arg1, void* arg2)
{
    FUN_140c47ac0(arg0, arg2);
    *reinterpret_cast<char**>(arg0) = DAT_142d2b618;
    FUN_141b42770((arg0 + 0x18), arg1);
    FUN_141b427e0(arg1);
    return arg0;
}
}   // namespace f4m_140c2c390

// @f4 0x140c2c430
namespace f4m_140c2c430 {
// src: PC_PDB_2019 0x140c2c430
// Game/Interface/PipboyMapData.cpp

template <class T>
struct PipboyThrottleSettings
{
	PipboyThrottleSettings() throw();

	float DelayMs;
	std::function<bool (T, T)> Predicate;
};

template <>
PipboyThrottleSettings<float>::PipboyThrottleSettings() throw()
{
	DelayMs = -1.0f;
	Predicate = nullptr;
}
}   // namespace f4m_140c2c430

// @f4 0x140c2c6d0
namespace f4m_140c2c6d0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140c2c6d0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x18));
    if (value1 == 0) {
        *reinterpret_cast<char**>((arg0 + 0x18)) = value1;
        return arg0;
    }
    char* value2 = *reinterpret_cast<char**>(value1);
    if (value1 == arg1) {
        char* result4 = (*reinterpret_cast<char* (***)(char*, char*)>(value1))[0](value1, arg0);
        *reinterpret_cast<char**>((arg0 + 0x18)) = result4;
        return arg0;
    }
    char* result3 = (*reinterpret_cast<char* (***)(char*, uint32_t)>(value1))[0](value1, 0);
    *reinterpret_cast<char**>((arg0 + 0x18)) = result3;
    return arg0;
}
}   // namespace f4m_140c2c6d0

// @f4 0x140c2c730
namespace f4m_140c2c730 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140c2c730(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x18));
    if (value1 == 0) {
        *reinterpret_cast<char**>((arg0 + 0x18)) = value1;
        return arg0;
    }
    char* value2 = *reinterpret_cast<char**>(value1);
    if (value1 == arg1) {
        char* result4 = (*reinterpret_cast<char* (***)(char*, char*)>(value1))[0](value1, arg0);
        *reinterpret_cast<char**>((arg0 + 0x18)) = result4;
        return arg0;
    }
    char* result3 = (*reinterpret_cast<char* (***)(char*, uint32_t)>(value1))[0](value1, 0);
    *reinterpret_cast<char**>((arg0 + 0x18)) = result3;
    return arg0;
}
}   // namespace f4m_140c2c730

// @f4 0x140c2c790
namespace f4m_140c2c790 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140c2c790(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x18));
    if (value1 == 0) {
        *reinterpret_cast<char**>((arg0 + 0x18)) = value1;
        return arg0;
    }
    char* value2 = *reinterpret_cast<char**>(value1);
    if (value1 == arg1) {
        char* result4 = (*reinterpret_cast<char* (***)(char*, char*)>(value1))[0](value1, arg0);
        *reinterpret_cast<char**>((arg0 + 0x18)) = result4;
        return arg0;
    }
    char* result3 = (*reinterpret_cast<char* (***)(char*, uint32_t)>(value1))[0](value1, 0);
    *reinterpret_cast<char**>((arg0 + 0x18)) = result3;
    return arg0;
}
}   // namespace f4m_140c2c790

// @f4 0x140c2c810
namespace f4m_140c2c810 {
extern "C" void FUN_140c2df80(void* self);
extern "C" void FUN_141b0f450(void* lock, void* owner);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void FUN_141b14580(void* heap, void* ptr);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void FUN_140c2c810(void* self)
{
    FUN_140c2df80(self);
    void* ptr = *reinterpret_cast<void**>(self);
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = FUN_141b0e470(&DAT_1438cc980);
        FUN_141b14580(heap, ptr);
        *reinterpret_cast<void**>(self) = nullptr;
    }
}
}   // namespace f4m_140c2c810

// @f4 0x140c2c870
namespace f4m_140c2c870 {
struct BSTEventSinkPlayerUpdateEvent;  // BSTEventSink<PlayerUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140c2c870();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerUpdateEventPtrArray::FUN_140c2c870()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140c2c870

// @f4 0x140c2c8b0
namespace f4m_140c2c8b0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140c2c8b0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140c2c8b0

// @f4 0x140c2c950
namespace f4m_140c2c950 {
// Global state and the manager object used by the free path.
extern "C" {
    extern int DAT_1438cce00;
    extern char DAT_1438cc980;
}

extern "C" void FUN_140c2df80(void* a);
extern "C" void FUN_141b0f450(void* a, int* b);
extern "C" void* FUN_141b0e470(void* a);
extern "C" void FUN_141b14580(void* a, void* b);

struct Obj {
    void* ptr;
};

void FUN_140c2c950(Obj* self)
{
    FUN_140c2df80(self);
    void* p = self->ptr;
    if (p)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* mgr = FUN_141b0e470(&DAT_1438cc980);
        FUN_141b14580(mgr, p);
        self->ptr = 0;
    }
}
}   // namespace f4m_140c2c950

// @f4 0x140c2c9e0
namespace f4m_140c2c9e0 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void FUN_140c2eac0(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_140c2c9e0(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_140c2eac0(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140c2c9e0

// @f4 0x140c2cb30
namespace f4m_140c2cb30 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a697b0;

struct EventSource140c2cb30 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140c2cb30();
};
// BSTEventSource destructor.
void FUN_140c2c8b0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140c2cb30::FUN_140c2cb30()
{
    FUN_140c2c8b0(source);
    vftable = DAT_142c4b900;
    DAT_145a697b0 = NULL;
}
}   // namespace f4m_140c2cb30

// @f4 0x140c2cb60
namespace f4m_140c2cb60 {
extern "C" void* DAT_142d2b9b8;
extern "C" void* DAT_142d2b9f0;
extern "C" void* DAT_142d2b650;
extern "C" uint32_t FUN_140c47b10();
extern "C" void FUN_140c46b60(void* self, void* ptr, uint32_t value);
extern "C" void FUN_140c47af0(void* self);

struct FUN_140c2cb60_Struct {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* vtable20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;
};

extern "C" void FUN_140c2cb60(FUN_140c2cb60_Struct* self)
{
    self->vtable = &DAT_142d2b9b8;
    self->vtable20 = &DAT_142d2b9f0;
    uint32_t value = FUN_140c47b10();
    FUN_140c46b60(self->unk28, &self->vtable20, value);

    void* p = self->unk68;
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x50;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        uint8_t flag = (p != base) ? 1 : 0;
        typedef void (*Fn)(void*, uint8_t);
        reinterpret_cast<Fn>(vt[4])(p, flag);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }

    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        uint8_t flag = (q != base) ? 1 : 0;
        typedef void (*Fn)(void*, uint8_t);
        reinterpret_cast<Fn>(vt[4])(q, flag);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }

    self->vtable = &DAT_142d2b650;
    FUN_140c47af0(self);
}
}   // namespace f4m_140c2cb60

// @f4 0x140c2cc00
namespace f4m_140c2cc00 {
extern "C" void* DAT_142d2b970;
extern "C" void* DAT_142d2b9a8;
extern "C" void* DAT_142d2a6c0;
extern "C" uint32_t FUN_140c47b10(void* self);
extern "C" void FUN_140c46b60(void* a, void* b, uint32_t c);
extern "C" void FUN_140c47af0(void* self);

struct Cls_140c2cc00 {
    void* vtable;
    uint8_t unk08[0x18];
    void* vtable20;
    void* unk28;
    uint8_t unk30[0x20];
    void* unk50;
    uint8_t unk58[0x10];
    void* unk68;
};

extern "C" void FUN_140c2cc00(Cls_140c2cc00* self)
{
    self->vtable = &DAT_142d2b970;
    self->vtable20 = &DAT_142d2b9a8;
    uint32_t v = FUN_140c47b10(self);
    FUN_140c46b60(self->unk28, &self->vtable20, v);
    void* p = self->unk68;
    void* base = &self->unk50;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != base);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(base) + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(base) + 0x18);
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        bool flag = (q != base);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(q, flag);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(base) + 0x18) = nullptr;
    }
    self->vtable = &DAT_142d2a6c0;
    FUN_140c47af0(self);
}
}   // namespace f4m_140c2cc00

// @f4 0x140c2cca0
namespace f4m_140c2cca0 {
extern "C" void* DAT_142d2ba00;
extern "C" void* DAT_142d2ba38;
extern "C" void* DAT_142d2a618;
extern "C" void FUN_140c47af0(void* self);
extern "C" uint32_t FUN_140c47b10();
extern "C" void FUN_140c46b60(void* a, void* b, uint32_t c);

struct Cls_140c2cca0 {
    void* vtbl;
    uint8_t unk08[0x18];
    void* unk20;
    void* unk28;
    uint8_t unk30[0x20];
    uint8_t unk50[0x18];
    void* unk68;
};

extern "C" void FUN_140c2cca0(Cls_140c2cca0* self)
{
    self->vtbl = &DAT_142d2ba00;
    self->unk20 = &DAT_142d2ba38;
    uint32_t r = FUN_140c47b10();
    FUN_140c46b60(self->unk28, &self->unk20, r);
    void* rcx = self->unk68;
    uint8_t* rbx = self->unk50;
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        bool dl = (rcx != rbx);
        reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(rcx, dl);
        *reinterpret_cast<void**>(rbx + 0x18) = nullptr;
    }
    void* rcx2 = *reinterpret_cast<void**>(rbx + 0x18);
    if (rcx2 != nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(rcx2);
        bool dl2 = (rcx2 != rbx);
        reinterpret_cast<void(*)(void*, bool)>(vtbl2[4])(rcx2, dl2);
        *reinterpret_cast<void**>(rbx + 0x18) = nullptr;
    }
    self->vtbl = &DAT_142d2a618;
    FUN_140c47af0(self);
}
}   // namespace f4m_140c2cca0

// @f4 0x140c2cd50
namespace f4m_140c2cd50 {
extern uint8_t DAT_142d2b5e0[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_140c47af0(uint64_t);
extern void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);

void FUN_140c2cd50(uint64_t *argument1)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142d2b5e0);
  value1 = argument1[3];
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
    }
    FUN_141b0f2e0((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
    argument1[3] = 0;
  }
  FUN_140c47af0((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140c2cd50

// @f4 0x140c2cdc0
namespace f4m_140c2cdc0 {
void FUN_140c47af0(char*);
void FUN_141b427e0(void*);
extern char DAT_142d2b618[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c2cdc0(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x18)) = DAT_142d2b618;
    FUN_141b427e0((arg0 + 0x18));
    FUN_140c47af0(arg0);
}
}   // namespace f4m_140c2cdc0

// @f4 0x140c2cdf0
namespace f4m_140c2cdf0 {
extern "C" void FUN_140c2cdf0(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}
}   // namespace f4m_140c2cdf0

// @f4 0x140c2ce40
namespace f4m_140c2ce40 {
extern "C" void FUN_140c2ce40(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}
}   // namespace f4m_140c2ce40

// @f4 0x140c2ce90
namespace f4m_140c2ce90 {
extern "C" void FUN_140c2ce90(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}
}   // namespace f4m_140c2ce90

// @f4 0x140c2cf00
namespace f4m_140c2cf00 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_140c2cf00(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140c2cf00

// @f4 0x140c2cf30
namespace f4m_140c2cf30 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_140c2cf30(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140c2cf30

// @f4 0x140c2cf60
namespace f4m_140c2cf60 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_140c2cf60(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140c2cf60

// @f4 0x140c2cfe0
namespace f4m_140c2cfe0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_140c2cfe0();
};

void ObjectStub::FUN_140c2cfe0()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140c2cfe0
