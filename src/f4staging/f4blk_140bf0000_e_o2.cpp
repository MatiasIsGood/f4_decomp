// src/f4staging/f4blk_140bf0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"

// @f4 0x140bfe160
namespace f4m_140bfe160 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

class Object_FUN_140bf66b0
{
public:
    Object_FUN_140bf66b0(void* arg) throw();
    virtual ~Object_FUN_140bf66b0() throw();
    char body[0x1e8 - 8];
};

struct OwnedPtr_140bfe160
{
    Object_FUN_140bf66b0* p;

    explicit OwnedPtr_140bfe160(Object_FUN_140bf66b0* object) throw() : p(object) {}
    ~OwnedPtr_140bfe160() throw() { if (p) delete p; }
    OwnedPtr_140bfe160& operator=(OwnedPtr_140bfe160& other) throw()
    {
        if (this != &other)
        {
            if (other.p != p)
            {
                if (p) delete p;
                p = other.p;
            }
            other.p = 0;
        }
        return *this;
    }
};

void FUN_140bfe160(OwnedPtr_140bfe160* dst, void* arg)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x1e8, 0, false);
    OwnedPtr_140bfe160 made(memory ? new (memory) Object_FUN_140bf66b0(arg) : 0);
    *dst = made;
}
}   // namespace f4m_140bfe160

// @f4 0x140bfe210
namespace f4m_140bfe210 {
extern void FUN_141b10d00(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140bfe210 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140bfe210* FUN_140bfe210(Rec140bfe210* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    FUN_141b10d00(rec->slot18);
    return rec;
}
}   // namespace f4m_140bfe210

// @f4 0x140bfe240
namespace f4m_140bfe240 {
extern void FUN_141b10d00(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140bfe240 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140bfe240* FUN_140bfe240(Rec140bfe240* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    FUN_141b10d00(rec->slot18);
    return rec;
}
}   // namespace f4m_140bfe240

// @f4 0x140bfe270
namespace f4m_140bfe270 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor60ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x60);
    return fields;
}
}   // namespace f4m_140bfe270

// @f4 0x140bfe2d0
namespace f4m_140bfe2d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140bfe2d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140bfe2d0

// @f4 0x140bfe3b0
namespace f4m_140bfe3b0 {
uint8_t FUN_140153cc0(char*);
void FUN_140d14a80(char*, char*);
extern char* DAT_1458d0788;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140bfe3b0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        uint8_t result3 = FUN_140153cc0(value2);
        if (result3 != 0) {
            uint8_t value4 = *reinterpret_cast<uint8_t*>((value2 + 0x1A));
            if (value4 == 0x30) {
                char* value5 = DAT_1458d0788;
                FUN_140d14a80(value5, value2);
            }
        }
    }
    return arg0;
}
}   // namespace f4m_140bfe3b0

// @f4 0x140bfe410
namespace f4m_140bfe410 {
void FUN_140bfe630(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140bfe410(char* arg0, char* arg1)
{
    FUN_140bfe630(arg0);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x40));
    *reinterpret_cast<uint32_t*>((arg0 + 0x40)) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0x44));
    *reinterpret_cast<uint32_t*>((arg0 + 0x44)) = value3;
    uint16_t value4 = *reinterpret_cast<uint16_t*>((arg1 + 0x48));
    *reinterpret_cast<uint16_t*>((arg0 + 0x48)) = value4;
    uint16_t value5 = *reinterpret_cast<uint16_t*>((arg1 + 0x4A));
    *reinterpret_cast<uint16_t*>((arg0 + 0x4A)) = value5;
    uint16_t value6 = *reinterpret_cast<uint16_t*>((arg1 + 0x4C));
    *reinterpret_cast<uint16_t*>((arg0 + 0x4C)) = value6;
    char* value7 = *reinterpret_cast<char**>((arg1 + 0x50));
    *reinterpret_cast<char**>((arg0 + 0x50)) = value7;
    return arg0;
}
}   // namespace f4m_140bfe410

// @f4 0x140bfe460
namespace f4m_140bfe460 {
void FUN_140bfe630(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140bfe460(char* arg0, char* arg1, char* arg2)
{
    FUN_140bfe630(arg0);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x40));
    *reinterpret_cast<uint32_t*>((arg0 + 0x40)) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0x44));
    *reinterpret_cast<uint32_t*>((arg0 + 0x44)) = value3;
    uint16_t value4 = *reinterpret_cast<uint16_t*>((arg1 + 0x48));
    *reinterpret_cast<uint16_t*>((arg0 + 0x48)) = value4;
    uint16_t value5 = *reinterpret_cast<uint16_t*>((arg1 + 0x4A));
    *reinterpret_cast<uint16_t*>((arg0 + 0x4A)) = value5;
    uint16_t value6 = *reinterpret_cast<uint16_t*>((arg1 + 0x4C));
    *reinterpret_cast<uint16_t*>((arg0 + 0x4C)) = value6;
    char* value7 = *reinterpret_cast<char**>(arg2);
    *reinterpret_cast<char**>((arg0 + 0x50)) = value7;
    return arg0;
}
}   // namespace f4m_140bfe460

// @f4 0x140bfe590
namespace f4m_140bfe590 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140bffcc0(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the WorkshopMenu creator with the UI, creating the UI on first use.  src: STRING "WorkshopMenu"
Registration* FUN_140bfe590(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "WorkshopMenu", FUN_140bffcc0, argument);
    return registration;
}
}   // namespace f4m_140bfe590

// @f4 0x140bfe630
namespace f4m_140bfe630 {
extern "C" bool FUN_140153cc0(void* self);
extern "C" void FUN_140d14a80(void* self, void* ptr);
extern "C" void* DAT_1458d0788;

struct Cls_140bfe630 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
};

struct RefCounted_140bfe630 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" Cls_140bfe630* FUN_140bfe630(Cls_140bfe630* self, Cls_140bfe630* src)
{
    self->unk00 = src->unk00;
    void* rsi = src->unk00;
    if (rsi != nullptr && FUN_140153cc0(rsi) && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rsi) + 0x1a) == 0x30) {
        FUN_140d14a80(DAT_1458d0788, rsi);
    }
    self->unk08 = src->unk08;
    self->unk10 = src->unk10;
    void* rax = src->unk10;
    if (rax != nullptr) {
        RefCounted_140bfe630* rc = reinterpret_cast<RefCounted_140bfe630*>(rax);
        _InterlockedIncrement(&rc->refCount);
    }
    self->unk10 = rax;
    self->unk18 = src->unk18;
    self->unk20 = src->unk20;
    self->unk28 = src->unk28;
    self->unk2c = src->unk2c;
    self->unk30 = src->unk30;
    self->unk34 = src->unk34;
    self->unk38 = src->unk38;
    return self;
}
}   // namespace f4m_140bfe630

// @f4 0x140bfe6e0
namespace f4m_140bfe6e0 {
extern "C" void FUN_140bfe630(void* self, void* other);

struct Obj_140bfe6e0 {
    uint8_t unk00[0x40];
    uint32_t unk40;
    uint32_t unk44;
    uint16_t unk48;
    uint16_t unk4a;
    uint16_t unk4c;
};

extern "C" Obj_140bfe6e0* FUN_140bfe6e0(Obj_140bfe6e0* self, Obj_140bfe6e0* other)
{
    FUN_140bfe630(self, other);
    self->unk40 = other->unk40;
    self->unk44 = other->unk44;
    self->unk48 = other->unk48;
    self->unk4a = other->unk4a;
    self->unk4c = other->unk4c;
    return self;
}
}   // namespace f4m_140bfe6e0

// @f4 0x140bfe740
namespace f4m_140bfe740 {
uint32_t FUN_1401ee7d0(char*);
uint32_t FUN_1401ee810(char*);
uint32_t FUN_1401ee850(char*);
uint32_t FUN_1401ee890(char*);
uint32_t FUN_1401ee8d0(char*);
uint32_t FUN_1401ee910(char*);
uint32_t FUN_1401ee950(char*);
uint32_t FUN_1401eeb10(char*);
uint32_t FUN_1401eeb70(char*);
uint32_t FUN_1401eebd0(char*);
uint32_t FUN_1401eec30(char*);
uint32_t FUN_1401ee9d0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140bfe740(char* arg0, char* arg1)
{
    uint32_t result1 = FUN_1401ee7d0(arg1);
    *reinterpret_cast<uint32_t*>(arg0) = result1;
    uint32_t result2 = FUN_1401ee810(arg1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x4)) = result2;
    uint32_t result3 = FUN_1401ee850(arg1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = result3;
    uint32_t result4 = FUN_1401ee890(arg1);
    *reinterpret_cast<uint32_t*>((arg0 + 0xC)) = result4;
    uint32_t result5 = FUN_1401ee8d0(arg1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = result5;
    uint32_t result6 = FUN_1401ee910(arg1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x14)) = result6;
    uint32_t result7 = FUN_1401ee950(arg1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = result7;
    uint32_t result8 = FUN_1401eeb10(arg1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x1C)) = result8;
    uint32_t result9 = FUN_1401eeb70(arg1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x20)) = result9;
    uint32_t result10 = FUN_1401eebd0(arg1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x24)) = result10;
    uint32_t result11 = FUN_1401eec30(arg1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x2C)) = result11;
    uint32_t result12 = FUN_1401ee9d0(arg1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x28)) = result12;
    return arg0;
}
}   // namespace f4m_140bfe740

// @f4 0x140bfe820
namespace f4m_140bfe820 {
struct NewInventoryMenuItemLoadTask;

struct NewInventoryMenuItemLoadTask
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    uint8_t pad68[0x20];
    unsigned int m88; // +0x88
    uint8_t pad8c[0x1c];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    unsigned int mb0; // +0xb0
    uint8_t padb4[0x4];
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    void* me0; // +0xe0
    float me8; // +0xe8
    int mec; // +0xec
    int mf0; // +0xf0
};

extern unsigned char DAT_142c6f038[];
extern unsigned char DAT_142c6f0f0[];
extern unsigned char DAT_142d28c78[];
extern unsigned char DAT_142d28d30[];
void FUN_141b10d00(void*);
void FUN_141ca8880(void*, int, int, unsigned char);

void* FUN_140bfe820(NewInventoryMenuItemLoadTask* apThis, void* apFormToLoad, void* apBound, void* apTempRef, int auiUniqueIndex, float afAlpha, int aCount)
{
    FUN_141ca8880(apThis, 0 + 3, 0, 1);
    apThis->m0 = DAT_142c6f038;
    apThis->m60 = DAT_142c6f0f0;
    apThis->m88 = 0x80000000;
    FUN_141b10d00(&apThis->ma8);
    apThis->mb0 = 0xffffffff;
    apThis->m0 = DAT_142d28c78;
    apThis->m60 = DAT_142d28d30;
    apThis->mb8 = 0;
    apThis->mc0 = 0;
    apThis->mc8 = 0;
    (&apThis->me8)[0] = afAlpha;
    apThis->md0 = apFormToLoad;
    apThis->mec = auiUniqueIndex;
    apThis->md8 = apBound;
    apThis->me0 = apTempRef;
    apThis->mf0 = aCount;
    return apThis;
}
}   // namespace f4m_140bfe820

// @f4 0x140bfe910
namespace f4m_140bfe910 {
uint64_t FUN_140bfe820(float, uint64_t, uint64_t, uint64_t, uint32_t, float, uint32_t);

extern unsigned char DAT_142d28d58[];
extern unsigned char DAT_142d28e10[];

uint64_t FUN_140bfe910(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, float arg6, uint64_t arg7)
{
    FUN_140bfe820(arg6, arg2, arg3, arg4, static_cast<uint32_t>(arg5), arg6, static_cast<uint32_t>(arg7));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d28d58);
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = reinterpret_cast<uintptr_t>(DAT_142d28e10);
    return arg1;
}
}   // namespace f4m_140bfe910

// @f4 0x140bfe960
namespace f4m_140bfe960 {
struct FixedString {
    const char* text;
};

struct WorkshopMenuPromptRequest {
    const void* dispatch;
    void* messageData;
    FixedString inputAction;
    FixedString prompt;
    float duration;
    bool visible;
};

extern const void* const DAT_142d29348[];
extern FixedString DAT_145a59220;
extern uint32_t DAT_145a59228;
extern const char* DAT_143732320;
extern float DAT_1437835d8;

void FUN_140ba8aa0(WorkshopMenuPromptRequest*);
void FUN_141b41d40(FixedString*, const char*);
void FUN_141b41ed0(FixedString*, const FixedString*);
void FUN_141b427f0(FixedString*, const char*);
void FUN_142bc3ae0();
int FUN_142936bcc(void (*cleanup)());

WorkshopMenuPromptRequest* FUN_140bfe960(WorkshopMenuPromptRequest* request)
{
    FUN_140ba8aa0(request);
    request->dispatch = DAT_142d29348;

    const uint32_t initialized = DAT_145a59228;
    if (!(initialized & 1)) {
        DAT_145a59228 = initialized | 1;
        FUN_141b41d40(&DAT_145a59220, "TogglePOV");
        FUN_142936bcc(FUN_142bc3ae0);
    }

    FUN_141b41ed0(&request->inputAction, &DAT_145a59220);
    FUN_141b427f0(&request->prompt, DAT_143732320);
    request->visible = true;
    request->duration = DAT_1437835d8;
    return request;
}
}   // namespace f4m_140bfe960

// @f4 0x140bfe9f0
namespace f4m_140bfe9f0 {
struct BGSPerk;  // BGSPerk
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BGSPerk*, BSScrapArrayAllocator>
struct BGSPerkPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140bfe9f0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSPerkPtrArrayScrap::FUN_140bfe9f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140bfe9f0

// @f4 0x140bfea20
namespace f4m_140bfea20 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140bfea20();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140bfea20()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140bfea20

// @f4 0x140bfea50
namespace f4m_140bfea50 {
extern void FUN_141289d20(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_140bfea50(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_141289d20(data);
                data += 0x60;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_140bfea50

// @f4 0x140bfeac0
namespace f4m_140bfeac0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_141b11250(BSTArrayHeapAllocator*) throw();

class Shared_140bfeac0
{
public:
    virtual void* Delete(uint32_t flags);
    char pad08[0x28];
    volatile long refCount;     // 0x30
};

struct Element_140bfeac0
{
    Shared_140bfeac0* object;
    char pad08[0x10];

    ~Element_140bfeac0() throw()
    {
        Shared_140bfeac0* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->Delete(1);
    }
};

struct StoredArray_140bfeac0
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void FUN_140bfeac0();
};

void StoredArray_140bfeac0::FUN_140bfeac0()
{
    if (allocator.data)
    {
        Element_140bfeac0* it = (Element_140bfeac0*)allocator.data;
        if (entries.size)
        {
            uint64_t i = entries.size;
            do
            {
                it->~Element_140bfeac0();
                ++it;
                --i;
            } while (i != 0);
        }
        allocator.Deallocate();
        entries.size = 0;
    }
    FUN_141b10fc0(&entries);
    FUN_141b11250(&allocator);
}
}   // namespace f4m_140bfeac0

// @f4 0x140bfebd0
namespace f4m_140bfebd0 {
uint8_t FUN_140153cc0(char*);
void FUN_140d14c30(char*, char*);
extern char* DAT_1458d0788;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140bfebd0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        uint8_t result2 = FUN_140153cc0(value1);
        if (result2 != 0) {
            uint8_t value3 = *reinterpret_cast<uint8_t*>((value1 + 0x1A));
            if (value3 == 0x30) {
                char* value4 = DAT_1458d0788;
                FUN_140d14c30(value4, value1);
            }
            return;
        }
    }
}
}   // namespace f4m_140bfebd0

// @f4 0x140bfecf0
namespace f4m_140bfecf0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct FXWorkshopMenu;
struct Object2_140bfecf0;
struct Object3_140bfecf0;
struct Object4_140bfecf0;
struct Object5_140bfecf0;
struct Object6_140bfecf0;
struct Object7_140bfecf0;
struct Object8_140bfecf0;
struct Object9_140bfecf0;
struct Object10_140bfecf0;
struct Object11_140bfecf0;
struct Object12_140bfecf0;
struct Object13_140bfecf0;
struct Object14_140bfecf0;
struct Object15_140bfecf0;
struct Object16_140bfecf0;
struct Object17_140bfecf0;
struct Object18_140bfecf0;
struct Object19_140bfecf0;
struct Object20_140bfecf0;
struct Object21_140bfecf0;
struct Object22_140bfecf0;
struct Object23_140bfecf0;
struct Object24_140bfecf0;
struct Object25_140bfecf0;
struct Object26_140bfecf0;
struct Object27_140bfecf0;
struct Object28_140bfecf0;
struct Object29_140bfecf0;
struct Object30_140bfecf0;
struct Object31_140bfecf0;
struct Object32_140bfecf0;
struct Object33_140bfecf0;
struct Object34_140bfecf0;
struct Object35_140bfecf0;
struct Object36_140bfecf0;
struct Object37_140bfecf0;
struct Object38_140bfecf0;
struct Object39_140bfecf0;
struct Object40_140bfecf0;

struct FXWorkshopMenu
{
    ~FXWorkshopMenu();
    uint8_t pad0[0xb0];
    Object40_140bfecf0* mb0; // +0xb0
    Object39_140bfecf0* mb8; // +0xb8
    Object38_140bfecf0* mc0; // +0xc0
    Object37_140bfecf0* mc8; // +0xc8
    Object36_140bfecf0* md0; // +0xd0
    Object35_140bfecf0* md8; // +0xd8
    Object34_140bfecf0* me0; // +0xe0
    Object33_140bfecf0* me8; // +0xe8
    Object32_140bfecf0* mf0; // +0xf0
    Object31_140bfecf0* mf8; // +0xf8
    Object30_140bfecf0* m100; // +0x100
    Object29_140bfecf0* m108; // +0x108
    Object28_140bfecf0* m110; // +0x110
    Object27_140bfecf0* m118; // +0x118
    Object26_140bfecf0* m120; // +0x120
    Object25_140bfecf0* m128; // +0x128
    Object24_140bfecf0* m130; // +0x130
    Object23_140bfecf0* m138; // +0x138
    Object22_140bfecf0* m140; // +0x140
    Object21_140bfecf0* m148; // +0x148
    Object20_140bfecf0* m150; // +0x150
    Object19_140bfecf0* m158; // +0x158
    Object18_140bfecf0* m160; // +0x160
    Object17_140bfecf0* m168; // +0x168
    Object16_140bfecf0* m170; // +0x170
    Object15_140bfecf0* m178; // +0x178
    Object14_140bfecf0* m180; // +0x180
    Object13_140bfecf0* m188; // +0x188
    Object12_140bfecf0* m190; // +0x190
    Object11_140bfecf0* m198; // +0x198
    Object10_140bfecf0* m1a0; // +0x1a0
    Object9_140bfecf0* m1a8; // +0x1a8
    Object8_140bfecf0* m1b0; // +0x1b0
    Object7_140bfecf0* m1b8; // +0x1b8
    Object6_140bfecf0* m1c0; // +0x1c0
    Object5_140bfecf0* m1c8; // +0x1c8
    Object4_140bfecf0* m1d0; // +0x1d0
    Object3_140bfecf0* m1d8; // +0x1d8
    Object2_140bfecf0* m1e0; // +0x1e0
};

struct Object2_140bfecf0
{
    virtual void vf0(int);
};

struct Object3_140bfecf0
{
    virtual void vf0(int);
};

struct Object4_140bfecf0
{
    virtual void vf0(int);
};

struct Object5_140bfecf0
{
    virtual void vf0(int);
};

struct Object6_140bfecf0
{
    virtual void vf0(int);
};

struct Object7_140bfecf0
{
    virtual void vf0(int);
};

struct Object8_140bfecf0
{
    virtual void vf0(int);
};

struct Object9_140bfecf0
{
    virtual void vf0(int);
};

struct Object10_140bfecf0
{
    virtual void vf0(int);
};

struct Object11_140bfecf0
{
    virtual void vf0(int);
};

struct Object12_140bfecf0
{
    virtual void vf0(int);
};

struct Object13_140bfecf0
{
    virtual void vf0(int);
};

struct Object14_140bfecf0
{
    virtual void vf0(int);
};

struct Object15_140bfecf0
{
    virtual void vf0(int);
};

struct Object16_140bfecf0
{
    virtual void vf0(int);
};

struct Object17_140bfecf0
{
    virtual void vf0(int);
};

struct Object18_140bfecf0
{
    virtual void vf0(int);
};

struct Object19_140bfecf0
{
    virtual void vf0(int);
};

struct Object20_140bfecf0
{
    virtual void vf0(int);
};

struct Object21_140bfecf0
{
    virtual void vf0(int);
};

struct Object22_140bfecf0
{
    virtual void vf0(int);
};

struct Object23_140bfecf0
{
    virtual void vf0(int);
};

struct Object24_140bfecf0
{
    virtual void vf0(int);
};

struct Object25_140bfecf0
{
    virtual void vf0(int);
};

struct Object26_140bfecf0
{
    virtual void vf0(int);
};

struct Object27_140bfecf0
{
    virtual void vf0(int);
};

struct Object28_140bfecf0
{
    virtual void vf0(int);
};

struct Object29_140bfecf0
{
    virtual void vf0(int);
};

struct Object30_140bfecf0
{
    virtual void vf0(int);
};

struct Object31_140bfecf0
{
    virtual void vf0(int);
};

struct Object32_140bfecf0
{
    virtual void vf0(int);
};

struct Object33_140bfecf0
{
    virtual void vf0(int);
};

struct Object34_140bfecf0
{
    virtual void vf0(int);
};

struct Object35_140bfecf0
{
    virtual void vf0(int);
};

struct Object36_140bfecf0
{
    virtual void vf0(int);
};

struct Object37_140bfecf0
{
    virtual void vf0(int);
};

struct Object38_140bfecf0
{
    virtual void vf0(int);
};

struct Object39_140bfecf0
{
    virtual void vf0(int);
};

struct Object40_140bfecf0
{
    virtual void vf0(int);
};

void FUN_1420f16d0(void*);

// src: PC_PDB_2019 0x140bfecf0
FXWorkshopMenu::~FXWorkshopMenu()
{
    if (this->m1e0 != 0)
    {
        this->m1e0->vf0(1);
    }
    if (this->m1d8 != 0)
    {
        this->m1d8->vf0(1);
    }
    if (this->m1d0 != 0)
    {
        this->m1d0->vf0(1);
    }
    if (this->m1c8 != 0)
    {
        this->m1c8->vf0(1);
    }
    if (this->m1c0 != 0)
    {
        this->m1c0->vf0(1);
    }
    if (this->m1b8 != 0)
    {
        this->m1b8->vf0(1);
    }
    if (this->m1b0 != 0)
    {
        this->m1b0->vf0(1);
    }
    if (this->m1a8 != 0)
    {
        this->m1a8->vf0(1);
    }
    if (this->m1a0 != 0)
    {
        this->m1a0->vf0(1);
    }
    if (this->m198 != 0)
    {
        this->m198->vf0(1);
    }
    if (this->m190 != 0)
    {
        this->m190->vf0(1);
    }
    if (this->m188 != 0)
    {
        this->m188->vf0(1);
    }
    if (this->m180 != 0)
    {
        this->m180->vf0(1);
    }
    if (this->m178 != 0)
    {
        this->m178->vf0(1);
    }
    if (this->m170 != 0)
    {
        this->m170->vf0(1);
    }
    if (this->m168 != 0)
    {
        this->m168->vf0(1);
    }
    if (this->m160 != 0)
    {
        this->m160->vf0(1);
    }
    if (this->m158 != 0)
    {
        this->m158->vf0(1);
    }
    if (this->m150 != 0)
    {
        this->m150->vf0(1);
    }
    if (this->m148 != 0)
    {
        this->m148->vf0(1);
    }
    if (this->m140 != 0)
    {
        this->m140->vf0(1);
    }
    if (this->m138 != 0)
    {
        this->m138->vf0(1);
    }
    if (this->m130 != 0)
    {
        this->m130->vf0(1);
    }
    if (this->m128 != 0)
    {
        this->m128->vf0(1);
    }
    if (this->m120 != 0)
    {
        this->m120->vf0(1);
    }
    if (this->m118 != 0)
    {
        this->m118->vf0(1);
    }
    if (this->m110 != 0)
    {
        this->m110->vf0(1);
    }
    if (this->m108 != 0)
    {
        this->m108->vf0(1);
    }
    if (this->m100 != 0)
    {
        this->m100->vf0(1);
    }
    if (this->mf8 != 0)
    {
        this->mf8->vf0(1);
    }
    if (this->mf0 != 0)
    {
        this->mf0->vf0(1);
    }
    if (this->me8 != 0)
    {
        this->me8->vf0(1);
    }
    if (this->me0 != 0)
    {
        this->me0->vf0(1);
    }
    if (this->md8 != 0)
    {
        this->md8->vf0(1);
    }
    if (this->md0 != 0)
    {
        this->md0->vf0(1);
    }
    if (this->mc8 != 0)
    {
        this->mc8->vf0(1);
    }
    if (this->mc0 != 0)
    {
        this->mc0->vf0(1);
    }
    if (this->mb8 != 0)
    {
        this->mb8->vf0(1);
    }
    if (this->mb0 != 0)
    {
        this->mb0->vf0(1);
    }
    FUN_1420f16d0(this);
}
}   // namespace f4m_140bfecf0
