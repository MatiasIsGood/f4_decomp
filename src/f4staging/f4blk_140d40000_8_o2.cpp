// src/f4staging/f4blk_140d40000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140d48060
namespace f4m_140d48060 {
void* FUN_142936d38(void* destination, int value, size_t size); // memset (the statically linked CRT copy)

struct Reader_140d48060;
void FUN_140d467d0(Reader_140d48060* reader);

struct Reader_140d48060
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual bool ReadLine(char* buffer); // slot 4

    void FUN_140d48060(); // skip to the end
};

void Reader_140d48060::FUN_140d48060()
{
    {
        char buffer[0x80];
        FUN_142936d38(buffer, 0, sizeof(buffer));
        while (ReadLine(buffer))
        {
        }
    }
    FUN_140d467d0(this);
}
}   // namespace f4m_140d48060

// @f4 0x140d480d0
namespace f4m_140d480d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern char* DAT_1458e0ae0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d480d0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        int value2 = DAT_1438cce00;
        if (value2 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
        *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
        DAT_1458e0ae0 = 0;
        return;
    }
    DAT_1458e0ae0 = 0;
}
}   // namespace f4m_140d480d0

// @f4 0x140d48140
namespace f4m_140d48140 {
void FUN_141b41e60(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d48140(char* arg0)
{
    FUN_141b41e60((arg0 + 0x18));
    FUN_141b41e60((arg0 + 0x10));
    FUN_141b41e60((arg0 + 0x8));
}
}   // namespace f4m_140d48140

// @f4 0x140d48170
namespace f4m_140d48170 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);

void FUN_140d48170(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_140d48170

// @f4 0x140d481b0
namespace f4m_140d481b0 {
void FUN_141b427e0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d481b0(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        FUN_141b427e0((arg0 + 0x8));
        FUN_141b427e0(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140d481b0

// @f4 0x140d481e0
namespace f4m_140d481e0 {
void FUN_140d46660(char*);
extern char DAT_142d18578[];
extern char* DAT_1459da118;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d481e0(char* arg0)
{
    FUN_140d46660((arg0 + 0x20));
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d18578;
    DAT_1459da118 = 0;
}
}   // namespace f4m_140d481e0

// @f4 0x140d48220
namespace f4m_140d48220 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140d48220(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140d48220

// @f4 0x140d48260
namespace f4m_140d48260 {
void FUN_141b159c0(char*);
extern void* DAT_142c17508;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d48260(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x50));
    reinterpret_cast<void (*)(char*)>(DAT_142c17508)(value1);
    FUN_141b159c0(arg0);
}
}   // namespace f4m_140d48260

// @f4 0x140d48280
namespace f4m_140d48280 {
extern "C" {
    void FUN_140d46560(void* param);
    void FUN_140d465e0(void* param);
}

extern "C" uint64_t DAT_145ac6110;

void FUN_140d48280(void* param) {
    DAT_145ac6110 = 0;
    FUN_140d46560((uint8_t*)param + 0x50);
    FUN_140d465e0(param);
}
}   // namespace f4m_140d48280

// @f4 0x140d482b0
namespace f4m_140d482b0 {
extern "C" {
    void FUN_140d46560(void* param);
    void FUN_140d465e0(void* param);
}

extern "C" uint64_t DAT_145ac6118;

void FUN_140d482b0(void* param) {
    DAT_145ac6118 = 0;
    FUN_140d46560((uint8_t*)param + 0x50);
    FUN_140d465e0(param);
}
}   // namespace f4m_140d482b0

// @f4 0x140d482e0
namespace f4m_140d482e0 {
extern "C" {
    void FUN_140d46560(void* param);
    void FUN_140d465e0(void* param);
}

extern "C" uint64_t DAT_145ac6120;

void FUN_140d482e0(void* param) {
    DAT_145ac6120 = 0;
    FUN_140d46560((uint8_t*)param + 0x50);
    FUN_140d465e0(param);
}
}   // namespace f4m_140d482e0

// @f4 0x140d48310
namespace f4m_140d48310 {
extern "C" {
    void FUN_140d46560(void* param);
    void FUN_140d465e0(void* param);
}

extern "C" uint64_t DAT_145ac6128;

void FUN_140d48310(void* param) {
    DAT_145ac6128 = 0;
    FUN_140d46560((uint8_t*)param + 0x50);
    FUN_140d465e0(param);
}
}   // namespace f4m_140d48310

// @f4 0x140d48340
namespace f4m_140d48340 {
extern "C" void FUN_140d46cc0(void* arg1);

extern "C" {
    extern uint64_t DAT_145a675a0;
}

extern "C" void FUN_140d48340(void* self)
{
    
    
    
    
    
    FUN_140d46cc0((uint8_t*)self + 8);
    DAT_145a675a0 = 0;
}
}   // namespace f4m_140d48340

// @f4 0x140d48380
namespace f4m_140d48380 {
class PtrArr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Manager {
    uint8_t pad0[0x10];
    PtrArr listData;
    PtrArr TransientRefA;
};

extern void* DAT_145a6ad70;
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);

static inline void ClearArr(PtrArr* a)
{
    if (a->data != 0)
    {
        a->Deallocate();
        a->size = 0;
    }
}

static inline void DestroyArr(PtrArr* a)
{
    ClearArr(a);
    FUN_141b10fc0((BSTArrayBase*)a);
    FUN_141b11250((BSTArrayHeapAllocator*)a);
}

void FUN_140d48380(Manager* apArg1)
{
    DestroyArr(&apArg1->TransientRefA);
    DestroyArr(&apArg1->listData);
    DAT_145a6ad70 = 0;
}
}   // namespace f4m_140d48380

// @f4 0x140d48400
namespace f4m_140d48400 {
// FUN_140d48400: tears down the given object, the one DAT_145a6bd90 points to: destroys it in place (its array's block
// goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a6bd90;

void FUN_140d48400(ItemRegistry* registry)
{
    registry->~ItemRegistry();
    DAT_145a6bd90 = 0;
}
}   // namespace f4m_140d48400

// @f4 0x140d48450
namespace f4m_140d48450 {
// FUN_140d48450: tears down the given object, the one DAT_145a6ab60 points to: destroys it in place (its array's block
// goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a6ab60;

void FUN_140d48450(ItemRegistry* registry)
{
    registry->~ItemRegistry();
    DAT_145a6ab60 = 0;
}
}   // namespace f4m_140d48450

// @f4 0x140d484c0
namespace f4m_140d484c0 {
// FUN_140d484c0: runs FUN_140d46340 on its part at +0x110, then FUN_140d462b0 on itself.
// src: reasoned (name unknown)
struct Inner_140d484c0 {
    uint64_t unk00;  // 00

    void FUN_140d46340();
};

struct Object_140d484c0 {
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
    Inner_140d484c0 part;  // 110

    void FUN_140d462b0();
    void FUN_140d484c0();
};

void Object_140d484c0::FUN_140d484c0()
{
    part.FUN_140d46340();
    FUN_140d462b0();
}
}   // namespace f4m_140d484c0

// @f4 0x140d484f0
namespace f4m_140d484f0 {
extern "C" {
    void FUN_140d46560(void* param);
    void FUN_140d465e0(void* param);
}

void FUN_140d484f0(void* self) {
    FUN_140d46560((uint8_t*)self + 0x50);
    FUN_140d465e0(self);
}
}   // namespace f4m_140d484f0

// @f4 0x140d48510
namespace f4m_140d48510 {
void FUN_140d462b0(void* storage);
void FUN_140d46340(void* storage);
void FUN_140d46560(void* storage);
void FUN_140d465e0(void* storage);

struct StorageRegistry;
extern StorageRegistry* DAT_145aa4728;
extern void* DAT_145ac6110;
extern void* DAT_145ac6118;
extern void* DAT_145ac6120;
extern void* DAT_145ac6128;
extern void* DAT_145ac6130;
extern void* DAT_145ac6138;
extern void* DAT_145ac6140;
extern void* DAT_145ac6148;
extern void* DAT_145ac6150;
extern void* DAT_145ac6158;
extern void* DAT_145ac6160;
extern void* DAT_145ac6168;
extern void* DAT_145ac6170;
extern void* DAT_145ac6178;
extern void* DAT_145ac6180;
extern void* DAT_145ac6188;
extern void* DAT_145ac6190;
extern void* DAT_145ac6198;
extern void* DAT_145ac61a0;
extern void* DAT_145ac61a8;
extern void* DAT_145ac61b0;
extern void* DAT_145ac61b8;
extern void* DAT_145ac61c0;
extern void* DAT_145ac61c8;

struct SmallStoragePair {
    uint8_t first[0x50];
    uint8_t second[0x110];

    void Clear(void*& active) {
        active = 0;
        FUN_140d46560(second);
        FUN_140d465e0(first);
    }
};

template<size_t TailSize>
struct LargeStoragePair {
    uint8_t first[0x110];
    uint8_t second[TailSize];

    void Clear(void*& active) {
        active = 0;
        FUN_140d46340(second);
        FUN_140d462b0(first);
    }
};

struct StorageRegistry {
    uint8_t unknown00[8];
    SmallStoragePair small[4];
    LargeStoragePair<0x538> group4;
    LargeStoragePair<0x510> group5;
    LargeStoragePair<0x530> group6;
    LargeStoragePair<0x530> group7;
    LargeStoragePair<0x528> group8;
    LargeStoragePair<0x518> group9;
    LargeStoragePair<0x510> group10;
    LargeStoragePair<0x510> group11;
    LargeStoragePair<0x520> group12;
    LargeStoragePair<0x518> group13;
    LargeStoragePair<0x518> group14;
    LargeStoragePair<0x538> group15;
    LargeStoragePair<0x538> group16;
    LargeStoragePair<0x518> group17;
    LargeStoragePair<0x518> group18;
    LargeStoragePair<0x510> group19;
    LargeStoragePair<0x510> group20;
    LargeStoragePair<0x410> group21;
    LargeStoragePair<0x410> group22;
    LargeStoragePair<0x410> group23;
};

// src: clears the active storage pointers and releases both containers of each group in reverse order.
void ReleaseStorageGroups(StorageRegistry* registry) {
    registry->group23.Clear(DAT_145ac61c8);
    registry->group22.Clear(DAT_145ac61c0);
    registry->group21.Clear(DAT_145ac61b8);
    registry->group20.Clear(DAT_145ac61b0);
    registry->group19.Clear(DAT_145ac61a8);
    registry->group18.Clear(DAT_145ac61a0);
    registry->group17.Clear(DAT_145ac6198);
    registry->group16.Clear(DAT_145ac6190);
    registry->group15.Clear(DAT_145ac6188);
    registry->group14.Clear(DAT_145ac6180);
    registry->group13.Clear(DAT_145ac6178);
    registry->group12.Clear(DAT_145ac6170);
    registry->group11.Clear(DAT_145ac6168);
    registry->group10.Clear(DAT_145ac6160);
    registry->group9.Clear(DAT_145ac6158);
    registry->group8.Clear(DAT_145ac6150);
    registry->group7.Clear(DAT_145ac6148);
    registry->group6.Clear(DAT_145ac6140);
    registry->group5.Clear(DAT_145ac6138);
    registry->group4.Clear(DAT_145ac6130);
    registry->small[3].Clear(DAT_145ac6128);
    registry->small[2].Clear(DAT_145ac6120);
    registry->small[1].Clear(DAT_145ac6118);
    registry->small[0].Clear(DAT_145ac6110);
    DAT_145aa4728 = 0;
}
}   // namespace f4m_140d48510

// @f4 0x140d488d0
namespace f4m_140d488d0 {
struct Object;

struct Member8_Object
{
	char data[0x20];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member28_Object k28;
};

extern unsigned __int64 DAT_1458d0ae0;
unsigned __int64 FUN_140d478b0(void*);
unsigned __int64 FUN_140d463d0(void*);

void FUN_140d488d0(Object* apThis)
{
	unsigned __int64 r0 = FUN_140d478b0(&apThis->k28);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_140d463d0(&apThis->k8);
	unsigned __int64 v1 = r1;
	DAT_1458d0ae0 = 0;
}
}   // namespace f4m_140d488d0

// @f4 0x140d48920
namespace f4m_140d48920 {
void FUN_1420b9c80(void* objectInterface, void* value, void* data) throw();
void FUN_142114350(void* value) throw();

// src: community, Scaleform GFx::Value; the managed bit lives in bit 6 of the type.
struct ScaleformValue_FUN_142114350
{
    ~ScaleformValue_FUN_142114350() throw() { FUN_142114350(this); }
    void* objectInterface;
    uint32_t type;
    uint32_t pad0c;
    void* value;
};

struct ScaleformValueInline
{
    ~ScaleformValueInline() throw()
    {
        if (IsManaged())
        {
            FUN_1420b9c80(objectInterface, this, value);
            objectInterface = 0;
        }
        type = 0;
    }
    bool IsManaged() const { return ((type >> 6) & 1) == 1; }
    void* objectInterface;
    uint32_t type;
    uint32_t pad0c;
    void* value;
};

extern class UISaveLoadManager* DAT_1459da208;

struct Singleton_140d48920
{
    ~Singleton_140d48920() throw() { DAT_1459da208 = 0; }
    void* unknown08;
};

// src: RTTI (class name)
class UISaveLoadManager : public Singleton_140d48920
{
public:
    virtual ~UISaveLoadManager() throw();

    ScaleformValue_FUN_142114350 first;     // 0x10
    ScaleformValueInline second;            // 0x28
};

UISaveLoadManager::~UISaveLoadManager() throw()
{
}
}   // namespace f4m_140d48920

// @f4 0x140d48980
namespace f4m_140d48980 {
extern "C" {
    void* DAT_142c17508[];
    void FUN_141b159c0(void* self);
}

struct HandleContainer {
    uint8_t unk00[0x50];
    void* handle;
};

void FUN_140d48980(HandleContainer* self) {
    void* handle = self->handle;
    typedef int32_t (__stdcall *CloseHandleFunc)(void*);
    CloseHandleFunc CloseHandle = (CloseHandleFunc)DAT_142c17508[0];
    
    CloseHandle(handle);
    FUN_141b159c0(self);
}
}   // namespace f4m_140d48980

// @f4 0x140d489a0
namespace f4m_140d489a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140d489a0(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_140d489a0

// @f4 0x140d489f0
namespace f4m_140d489f0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140d489f0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140d489f0

// @f4 0x140d48a30
namespace f4m_140d48a30 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140d48a30(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140d48a30

// @f4 0x140d48d10
namespace f4m_140d48d10 {
extern "C" void FUN_141b41ca0(void* self);
extern "C" void* FUN_141b41e70(void* self, const char* str);
extern "C" void FUN_141b41e60(void* self);

struct Cls_140d48d10 {
    void* unk00;
    void* unk08;
};

struct BSFixedString_140d48d10 {
    void* data;
};

extern "C" uint32_t FUN_140d48d10(Cls_140d48d10* self, void* obj)
{
    BSFixedString_140d48d10 str;
    uint32_t result = 1;
    FUN_141b41ca0(&str);
    void** vtbl = *reinterpret_cast<void***>(obj);
    const char* name = reinterpret_cast<const char* (*)(void*)>(vtbl[0x1d0 / 8])(obj);
    FUN_141b41e70(&str, name);
    if (str.data == self->unk08) {
        self->unk00 = obj;
        result = 0;
    }
    FUN_141b41e60(&str);
    return result;
}
}   // namespace f4m_140d48d10

// @f4 0x140d48d80
namespace f4m_140d48d80 {
void FUN_1412adbb0(char*);
extern char* DAT_1458d0ae8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d48d80(char* arg0, uint8_t arg1)
{
    if (arg1 == 2) {
        char* value1 = DAT_1458d0ae8;
        FUN_1412adbb0(value1);
    }
}
}   // namespace f4m_140d48d80

// @f4 0x140d48da0
namespace f4m_140d48da0 {
struct Object_140d48da0;
struct Object2_140d48da0;
struct Object3_140d48da0;
struct Object5_140d48da0;

struct Object_140d48da0
{
    Object2_140d48da0* m0; 
};

struct Object2_140d48da0
{
    virtual void* unk0(int);
    int m8; 
    uint8_t padc[0x11c];
    unsigned char m128; 
};

struct Object3_140d48da0
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10();
};

struct Object5_140d48da0
{
    virtual void unk0();
    virtual void* unk8();
    int m8; 
};

struct Object4_140d48da0
{
    uint8_t pad0[0x20];
};

void* FUN_140023740(void*, void*);
Object_140d48da0* FUN_140dadbf0(void*);
void* FUN_140f28710(void*);

bool FUN_140d48da0(void* apArg1, void* apArg2)
{
    Object4_140d48da0* tmp;
    tmp = 0;
    FUN_140023740(apArg2, &tmp);
    if (tmp != 0)
    {
        Object_140d48da0* result2 = (Object_140d48da0*)FUN_140dadbf0(tmp);
        Object2_140d48da0* value4 = result2->m0;
        if (result2->m0 != 0)
        {
            void* value3 = result2->m0;
            _InterlockedIncrement((long*)&result2->m0->m8);
            value4 = (Object2_140d48da0*)value3;
        }
        if (value4 != 0)
        {
            FUN_140f28710(value4);
            Object3_140d48da0* sub = (Object3_140d48da0*)&value4->m128;
            sub->unk10();
            if (_InterlockedDecrement((long*)&value4->m8) == 0)
            {
                value4->unk0(-1 + 2);
            }
        }
        Object5_140d48da0* sub2 = (Object5_140d48da0*)&tmp[1];
        long result6 = _InterlockedDecrement((long*)&sub2->m8);
        if ((result6 & 0x3ff) == 0)
        {
            sub2->unk8();
        }
    }
    return true;
}
}   // namespace f4m_140d48da0

// @f4 0x140d48e40
namespace f4m_140d48e40 {
void FUN_140f287d0(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d48e40(void* arg0, char* arg1)
{
    FUN_140f287d0(arg1);
    char* value2 = *reinterpret_cast<char**>((arg1 + 0x128));
    (*reinterpret_cast<void (***)(char*)>((arg1 + 0x128)))[2]((arg1 + 0x128));
    return 1;
}
}   // namespace f4m_140d48e40

// @f4 0x140d48ef0
namespace f4m_140d48ef0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d48ef0(char* arg0)
{
    *reinterpret_cast<uint8_t*>((arg0 + 0x4)) = 0x0;
    *reinterpret_cast<uint32_t*>(arg0) = 0x1D;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = 0x0;
    *reinterpret_cast<uint8_t*>((arg0 + 0xC)) = 0x0;
}
}   // namespace f4m_140d48ef0

// @f4 0x140d48f10
namespace f4m_140d48f10 {
// Layout of the object this routine initializes.
struct InitObject {
    uint32_t kind;
    uint8_t state;
    uint32_t value;
    uint8_t flags;
    uint64_t handle;
};

// Initialize a freshly allocated object to its default state.
void FUN_140d48f10(InitObject* self)
{
    uint8_t& state = self->state;
    state = 0;
    self->kind = 0x12;
    self->value = 0;
    self->flags = 0;
    self->handle = 0;
}
}   // namespace f4m_140d48f10

// @f4 0x140d48f30
namespace f4m_140d48f30 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields4And0And8AndCAnd10And14(uint8_t* fields) {
    fields[4] = 0x0;
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    fields[12] = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    fields[20] = 0;
}
}   // namespace f4m_140d48f30

// @f4 0x140d48f50
namespace f4m_140d48f50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d48f50(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_140d48f50

// @f4 0x140d48fa0
namespace f4m_140d48fa0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct BSPackedTask;

// src: RTTI (BSTMessageQueue<BSPackedTask>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTMessageQueue
{
public:
	virtual ~BSTMessageQueue() {}

	void* FUN_140d48fa0(unsigned int flags);
};

template <>
void* BSTMessageQueue<BSPackedTask>::FUN_140d48fa0(unsigned int flags)
{
	this->BSTMessageQueue::~BSTMessageQueue();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d48fa0

// @f4 0x140d48ff0
namespace f4m_140d48ff0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140d467d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d48ff0(void* apArg1, int apArg2)
{
    FUN_140d467d0(apArg1, apArg2);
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
}   // namespace f4m_140d48ff0
