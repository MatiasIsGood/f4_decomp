// src/f4staging/f4blk_141b80000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x141b81060
namespace f4m_141b81060 {
// src: PC_PDB_2019 0x141b81060
// BSResource::`anonymous namespace'::ExtensionToDB::`scalar deleting destructor'

extern "C" {
    void FUN_141b80780(void* table);
    void FUN_141b0f2e0(char* mgr, void* pData, bool align);
    void FUN_141b0f450(char* cbuffer, unsigned int* fence);
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
    extern void* DAT_145c07ed0;   // BSResource::pinstanceS
}

typedef struct {
    unsigned char pad0[0x18];
    void* table;   // +0x18 (scatter-table subobject)
} ExtensionToDB;

void* BSResource_scalar_deleting_destructor(ExtensionToDB* this_, unsigned int flags)
{
    FUN_141b80780(&this_->table);
    DAT_145c07ed0 = 0;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, this_, false);
    }
    return this_;
}
}   // namespace f4m_141b81060

// @f4 0x141b810d0
namespace f4m_141b810d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b80ab0(void*, int);

void* FUN_141b810d0(void* apArg1, int apArg2)
{
    FUN_141b80ab0(apArg1, apArg2);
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
}   // namespace f4m_141b810d0

// @f4 0x141b81130
namespace f4m_141b81130 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b80c00(void*, int);

void* FUN_141b81130(void* apArg1, int apArg2)
{
    FUN_141b80c00(apArg1, apArg2);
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
}   // namespace f4m_141b81130

// @f4 0x141b81190
namespace f4m_141b81190 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVLocationTraverser@BSResource@@)
namespace BSResource {
    class LocationTraverser {
    public:
        virtual ~LocationTraverser() {}
    };
}

// src: RTTI (slot 0 of BSResource::LocationTraverser's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::LocationTraverser* object, unsigned int flags)
{
    object->BSResource::LocationTraverser::~LocationTraverser();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b81190

// @f4 0x141b811e0
namespace f4m_141b811e0 {
// Table BSResource::Location's subobjects are entered on. Only the entry at +0x10 is reached here.
struct LocationVftable
{
    void* entry0;
    void* entry1;
    void (*entry10)(void);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern const LocationVftable DAT_142c5bb68;

void FUN_141b0f450(void* manager, uint32_t* state);

namespace BSResource
{
    namespace
    {
        // src: RTTI ".?AULocationTree@?A0xf274e698@BSResource@@"
        struct LocationTree
        {
            void* Destroy(unsigned int flags);

            const LocationVftable* vftable;   // +0x00
            unsigned char state;              // +0x08
        };

        // Slot 0 of LocationTree's table. Lets go of the subobject: it puts the object back on
        // BSResource::Location's table, runs the table's routine while the state byte is set and,
        // when asked, hands the block back to the allocator. The object pointer comes back.
        void* LocationTree::Destroy(unsigned int flags)
        {
            this->vftable = &DAT_142c5bb68;

            if (this->state != 0)
            {
                this->vftable->entry10();
            }

            if ((flags & 1) != 0)
            {
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }

                DAT_1438cc980.Deallocate(this, false);
            }

            return this;
        }
    }
}
}   // namespace f4m_141b811e0

// @f4 0x141b81250
namespace f4m_141b81250 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned);
void  FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSResource
{
    // src: RTTI
    class StreamBase
    {
    public:
        // Only installs the vtable.
        StreamBase() {}
        virtual void unk00();

        void* FUN_141b81250(uint32_t flags);
    };
}

// The deleting destructor of the null stream, written out by hand.
void* BSResource::StreamBase::FUN_141b81250(uint32_t flags)
{
    this->StreamBase::StreamBase();
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_141b81250

// @f4 0x141b812a0
namespace f4m_141b812a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e13828[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141b812a0(void** self, uint32_t flags) {
    *self = DAT_142e13828;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b812a0

// @f4 0x141b812f0
namespace f4m_141b812f0 {
extern void* DAT_142e13828[];extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Allocator DAT_1438cc980;void FUN_141b71640(void*);struct Object{void* vtable;void* field08;void* field10;void* data;Object* FUN_141b812f0(unsigned);};Object* Object::FUN_141b812f0(unsigned flags){FUN_141b71640(data);vtable=DAT_142e13828;if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(this,false);}return this;}
}   // namespace f4m_141b812f0

// @f4 0x141b81360
namespace f4m_141b81360 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e13828[];
extern unsigned char DAT_142e13ae8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b71640(void*, int);

void* FUN_141b81360(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e13ae8;
    FUN_141b71640(apArg1->m8, apArg2);
    apArg1->m0 = DAT_142e13828;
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
}   // namespace f4m_141b81360

// @f4 0x141b81400
namespace f4m_141b81400 {
struct BSTEventSinkBSResource_NameFoundEvent;  // BSTEventSink<BSResource::NameFoundEvent>

// BSTArray<BSTEventSink<BSResource::NameFoundEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_NameFoundEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSResource_NameFoundEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSResource_NameFoundEventPtrArray::Add(BSTEventSinkBSResource_NameFoundEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSResource_NameFoundEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSResource_NameFoundEvent**>(data)[index]) BSTEventSinkBSResource_NameFoundEvent*(item);
    }
    return index;
}
}   // namespace f4m_141b81400

// @f4 0x141b81460
namespace f4m_141b81460 {
void FUN_141b41ca0(uint64_t);
void FUN_141b82a50(uint64_t, uint64_t, uint64_t);
uint64_t FUN_141b7e4e0(uint64_t, uint64_t);
void FUN_141b7ea70(uint64_t, uint64_t);
void FUN_141b41e60(uint64_t);

void FUN_141b81460(int64_t argument1,uint64_t argument2)

{
  char value1;
  uint8_t auStackX_8 [8];
  
  FUN_141b41ca0((uint64_t)(auStackX_8));
  FUN_141b82a50((uint64_t)(argument1),(uint64_t)(auStackX_8),(uint64_t)(argument2));
  value1 = (char)(FUN_141b7e4e0((uint64_t)(argument1 + 0x18),(uint64_t)(auStackX_8)));
  if (value1 == '\0') {
    FUN_141b7ea70((uint64_t)(argument1 + 0x18),(uint64_t)(auStackX_8));
  }
  FUN_141b41e60((uint64_t)(auStackX_8));
  return;
}
}   // namespace f4m_141b81460

// @f4 0x141b814c0
namespace f4m_141b814c0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_141b814c0(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_141b814c0

// @f4 0x141b81510
namespace f4m_141b81510 {
struct BSTEventSinkBSResource_NameFoundEvent;  // BSTEventSink<BSResource::NameFoundEvent>

// BSTArray<BSTEventSink<BSResource::NameFoundEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_NameFoundEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSResource_NameFoundEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b81510

// @f4 0x141b81540
namespace f4m_141b81540 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_141b81540 {
    Node_141b81540* next;
};

extern "C" void FUN_141b81540(void* self, Node_141b81540** head)
{
    Node_141b81540* node = *head;
    if (node != nullptr) {
        do {
            Node_141b81540* cur = node;
            node = node->next;
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, cur, false);
        } while (node != nullptr);
    }
}
}   // namespace f4m_141b81540

// @f4 0x141b815f0
namespace f4m_141b815f0 {
extern unsigned char DAT_143847680[];
extern unsigned char DAT_145c07ed0[];
extern unsigned char DAT_145c07f90[];
extern unsigned char DAT_145c07f94[];
extern unsigned char DAT_145c07fac[];
extern unsigned char DAT_145c07fb4[];
extern unsigned char DAT_145c07fb8[];
extern unsigned char DAT_145c08bc0[];

struct LockState {
    volatile uint64_t owner; // +0x0
};

LockState* FUN_141b10910(void* storage);

void* FUN_141b815f0()
{
    uint8_t* buffer = (uint8_t*)DAT_145c07f90;
    void* storage = DAT_145c07f94;
    *(void**)DAT_145c07ed0 = buffer;
    *FUN_141b10910(storage);
    uint64_t zero = 0;
    uint64_t dataAddress = (uint64_t)(uintptr_t)DAT_143847680;
    *(uint64_t*)DAT_145c07fac = zero;
    *(uint64_t*)DAT_145c07fb8 = dataAddress;
    *(uint32_t*)DAT_145c07fb4 = (uint32_t)zero;
    *(uint64_t*)DAT_145c08bc0 = zero;
    return buffer;
}
}   // namespace f4m_141b815f0

// @f4 0x141b81700
namespace f4m_141b81700 {
extern "C" {
    void FUN_141b80780(void* param_rcx);
}

extern "C" uint64_t DAT_145c07ed0;

void FUN_141b81700(void* param_rcx)
{
    void* param_rcx_adj = (void*)((uint8_t*)param_rcx + 0x18);
    FUN_141b80780(param_rcx_adj);
    DAT_145c07ed0 = 0;
}
}   // namespace f4m_141b81700

// @f4 0x141b81760
namespace f4m_141b81760 {
struct Result1;
struct Object;

struct Result1
{
	void** pVtable;
	unsigned int u8;
	unsigned int uc;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e134d8[];
extern void* DAT_142e139a8[];
void FUN_141b0f450(void*, void*);
void FUN_1401b66d0(unsigned __int64, Result1*);

void FUN_141b81760(Object* apThis, unsigned __int64 auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->pVtable = DAT_142e134d8;
	r1->u8 = apThis->u8;
	r1->uc = apThis->uc & 1;
	r1->pVtable = DAT_142e139a8;
	}
	FUN_1401b66d0(auiArg1, r1);
}
}   // namespace f4m_141b81760

// @f4 0x141b817e0
namespace f4m_141b817e0 {
// Does nothing (an empty override or callback).
void FUN_141b817e0()
{
}
}   // namespace f4m_141b817e0

// @f4 0x141b817f0
namespace f4m_141b817f0 {
struct ArgumentBlock
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018;
};

void FUN_141b7ee80(uint64_t object, uint64_t source, ArgumentBlock* block);

void FUN_141b817f0(uint64_t object, uint64_t source, uint64_t primary, uint64_t secondary, uint8_t flag, uint64_t value)
{
    ArgumentBlock block;
    block.unknown000 = primary;
    block.unknown008 = secondary;
    block.unknown010 = value;
    block.unknown018 = flag;
    FUN_141b7ee80(object, source, &block);
}
}   // namespace f4m_141b817f0

// @f4 0x141b81820
namespace f4m_141b81820 {
// Arguments forwarded to every search path's location.
struct LocationStreamArgs
{
    void* stream;
    void* location;
    void* unk10;
    bool readOnly;
};

class GlobalPaths
{
public:
    int FUN_141b81820(const char* path, void* stream, void* location, bool readOnly, void* unk10);
    int FUN_141b7ef40(const char* path, const LocationStreamArgs& args);
};

int GlobalPaths::FUN_141b81820(const char* path, void* stream, void* location, bool readOnly, void* unk10)
{
    LocationStreamArgs args = { stream, location, unk10, readOnly };
    return FUN_141b7ef40(path, args);
}
}   // namespace f4m_141b81820

// @f4 0x141b81850
namespace f4m_141b81850 {
struct ArgumentBlock
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018;
};

void FUN_141b7f030(uint64_t object, uint64_t source, ArgumentBlock* block);

void FUN_141b81850(uint64_t object, uint64_t source, uint64_t primary, uint64_t secondary, uint8_t flag, uint64_t value)
{
    ArgumentBlock block;
    block.unknown000 = primary;
    block.unknown008 = secondary;
    block.unknown010 = value;
    block.unknown018 = flag;
    FUN_141b7f030(object, source, &block);
}
}   // namespace f4m_141b81850

// @f4 0x141b81880
namespace f4m_141b81880 {
// A reference-counted pointer slot.  src: reasoned name
struct SmartPtr {
    void* ptr;  // +0x00
};

// The null resource of the BSResource stream layer.  src: RTTI (BSResource::`anonymous namespace'::DevNull)
struct DevNull {
    char pad00[0x18];
    SmartPtr stream18;  // +0x18
    SmartPtr stream20;  // +0x20
};

void* FUN_140125260(void* dst, const void* src);

// Copies the selected stream pointer into the destination slot and reports the object.  src: reasoned name
int FUN_141b81880(DevNull* self, void* unused, SmartPtr* dst, DevNull** out, bool upper)
{
    SmartPtr* src = upper ? &self->stream20 : &self->stream18;
    FUN_140125260(dst, src);
    *out = self;
    return 0;
}
}   // namespace f4m_141b81880

// @f4 0x141b818c0
namespace f4m_141b818c0 {
struct ArgumentBlock
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018;
};

void FUN_141b7f0f0(uint64_t object, uint64_t source, ArgumentBlock* block);

void FUN_141b818c0(uint64_t object, uint64_t source, uint64_t primary, uint64_t secondary, uint8_t flag, uint64_t value)
{
    ArgumentBlock block;
    block.unknown000 = primary;
    block.unknown008 = secondary;
    block.unknown010 = value;
    block.unknown018 = flag;
    FUN_141b7f0f0(object, source, &block);
}
}   // namespace f4m_141b818c0

// @f4 0x141b818f0
namespace f4m_141b818f0 {
struct ArgumentBlock
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018;
};

void FUN_141b7f1b0(uint64_t object, uint64_t source, ArgumentBlock* block);

void FUN_141b818f0(uint64_t object, uint64_t source, uint64_t primary, uint64_t secondary, uint8_t flag, uint64_t value)
{
    ArgumentBlock block;
    block.unknown000 = primary;
    block.unknown008 = secondary;
    block.unknown010 = value;
    block.unknown018 = flag;
    FUN_141b7f1b0(object, source, &block);
}
}   // namespace f4m_141b818f0

// @f4 0x141b81920
namespace f4m_141b81920 {
struct ArgumentBlock
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018;
};

void FUN_141b7f2a0(uint64_t object, uint64_t source, ArgumentBlock* block);

void FUN_141b81920(uint64_t object, uint64_t source, uint64_t primary, uint64_t secondary, uint8_t flag, uint64_t value)
{
    ArgumentBlock block;
    block.unknown000 = primary;
    block.unknown008 = secondary;
    block.unknown010 = value;
    block.unknown018 = flag;
    FUN_141b7f2a0(object, source, &block);
}
}   // namespace f4m_141b81920

// @f4 0x141b819f0
namespace f4m_141b819f0 {
extern char* FUN_141b41fe0(void* slot);

struct FileSystem {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual int Method(char* path);
};

void FUN_141b819f0(void* self, char* suffix) {
    char buffer[260];
    int ok = 1;
    uint32_t i = 0;
    while (i < *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x28) && ok) {
        void** entries = *reinterpret_cast<void***>(static_cast<char*>(self) + 0x18);
        char* path = FUN_141b41fe0(entries + i);
        strcpy_s(buffer, 260, path);
        strcat_s(buffer, 260, suffix);
        ok = reinterpret_cast<FileSystem*>(*reinterpret_cast<void**>(static_cast<char*>(self) + 0x30))->Method(buffer);
        ++i;
    }
    if (ok) {
        reinterpret_cast<FileSystem*>(*reinterpret_cast<void**>(static_cast<char*>(self) + 0x30))->Method(suffix);
    }
}
}   // namespace f4m_141b819f0

// @f4 0x141b81a90
namespace f4m_141b81a90 {
class Interface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual int unknown040(void* target);
};

struct Object
{
    uint8_t unknown000[0x10];
    Interface* first;
    Interface* second;
};

int FUN_141b81a90(Object* object, void* target)
{
    Interface* first = object->first;
    int result = 0;
    if (!first || (result = first->unknown040(target)) != 0)
    {
        Interface* second = object->second;
        if (second)
            result = second->unknown040(target);
    }
    return result;
}
}   // namespace f4m_141b81a90

// @f4 0x141b81c40
namespace f4m_141b81c40 {
// src: reasoned; a two-word value passed by value
struct Pair_141b81c40 {
    void* first;
    void* second;
    Pair_141b81c40(void* first, void* second) : first(first), second(second) {}
};

void* FUN_141b7f750(void* object, void* key, const Pair_141b81c40& pair);

// src: reasoned; FUN_141b7f750 with the last two values packed into a pair. Name unknown.
void* FUN_141b81c40(void* object, void* key, void* first, void* second)
{
    return FUN_141b7f750(object, key, Pair_141b81c40(first, second));
}
}   // namespace f4m_141b81c40

// @f4 0x141b81c60
namespace f4m_141b81c60 {
// src: reasoned; a two-word value passed by value
struct Pair_141b81c60 {
    void* first;
    void* second;
    Pair_141b81c60(void* first, void* second) : first(first), second(second) {}
};

void* FUN_141b7f590(void* object, void* key, const Pair_141b81c60& pair);

// src: reasoned; FUN_141b7f590 with the last two values packed into a pair. Name unknown.
void* FUN_141b81c60(void* object, void* key, void* first, void* second)
{
    return FUN_141b7f590(object, key, Pair_141b81c60(first, second));
}
}   // namespace f4m_141b81c60

// @f4 0x141b81c80
namespace f4m_141b81c80 {
typedef uint64_t (*StoredCallback1)();
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_141b81c80(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)



{

  int64_t *value1;

  uint64_t value2;

  

  value2 = 0;

  if ((*(int64_t **)(argument1 + 0x10) != (int64_t *)0x0) &&

     (value2 = (*reinterpret_cast<const StoredCallback1*>((**(int64_t **)(argument1 + 0x10) + 0x30)))(), (int)value2 == 0)) {

    return value2;

  }

  value1 = *(int64_t **)(argument1 + 0x18);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));

  }

  return value2;

}
}   // namespace f4m_141b81c80

// @f4 0x141b81cf0
namespace f4m_141b81cf0 {
namespace BSResource {

enum ErrorCode
{
    kErrorSuccess = 0,
};

struct Info;
struct LocationTraverser;
struct Location;

struct LocationVTable
{
    void* reserved[7];
    ErrorCode (*DoGetInfo_2)(Location* aThis, const char* apPath, Info* arResult, LocationTraverser* apTraverser);
};

struct Location
{
    LocationVTable* vtable; // src: PDB 1.10.155
};

struct LocationTree : Location
{
    void* basePadding;
    Location* pLhs; // src: PDB 1.10.155
    Location* pRhs; // src: PDB 1.10.155
};

} // namespace BSResource

// BSResource::`anonymous namespace'::LocationTree::DoGetInfo_2  // src: PDB 1.10.155
BSResource::ErrorCode FUN_141b81cf0(BSResource::LocationTree* pThis, const char* apPath, BSResource::Info* arResult, BSResource::LocationTraverser* apTraverser)
{
    BSResource::Location* pLhs = pThis->pLhs;
    BSResource::ErrorCode result = BSResource::kErrorSuccess;
    if (!pLhs || (result = pLhs->vtable->DoGetInfo_2(pLhs, apPath, arResult, apTraverser)) != 0)
    {
        BSResource::Location* pRhs = pThis->pRhs;
        if (pRhs)
            return pRhs->vtable->DoGetInfo_2(pRhs, apPath, arResult, apTraverser);
    }
    return result;
}
}   // namespace f4m_141b81cf0

// @f4 0x141b81d60
namespace f4m_141b81d60 {
namespace BSResource {
namespace {

// Null-object resource standing in where a real resource would be. (src: RTTI)
class DevNull {
public:
    virtual int FUN_141b81d60();
};

} // namespace
} // namespace BSResource

int BSResource::DevNull::FUN_141b81d60()
{
    return 0;
}
}   // namespace f4m_141b81d60

// @f4 0x141b81e50
namespace f4m_141b81e50 {
int FUN_141b81e50()
{
    return 0;
}
}   // namespace f4m_141b81e50

// @f4 0x141b81e60
namespace f4m_141b81e60 {
// A callback that has nothing to give: clears the pointer it is handed in its fourth argument and returns 0.
// The first three arguments are not read.
int FUN_141b81e60(void* a_unused1, void* a_unused2, void* a_unused3, void** a_out)
{
	*a_out = 0;
	return 0;
}
}   // namespace f4m_141b81e60

// @f4 0x141b81e70
namespace f4m_141b81e70 {
// A callback that has nothing to give: clears the pointer it is handed in its fourth argument and returns 0.
// The first three arguments are not read.
int FUN_141b81e70(void* a_unused1, void* a_unused2, void* a_unused3, void** a_out)
{
	*a_out = 0;
	return 0;
}
}   // namespace f4m_141b81e70

// @f4 0x141b81e80
namespace f4m_141b81e80 {
namespace BSResource {
namespace { class DevNull; }
class LocationTraverser;
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };

// src: RTTI and the modding community virtual interface.
ErrorCode DoTraversePrefix(DevNull*, const char*, LocationTraverser&)
{
    return ErrorCode::kNotExist;
}
}
}   // namespace f4m_141b81e80

// @f4 0x141b81f30
namespace f4m_141b81f30 {
void* FUN_141b7f910(void* object, void* key, void** value);

// src: reasoned; FUN_141b7f910 with the address of the third argument. Name unknown.
void* FUN_141b81f30(void* object, void* key, void* value)
{
    void* local = value;
    return FUN_141b7f910(object, key, &local);
}
}   // namespace f4m_141b81f30

// @f4 0x141b81f50
namespace f4m_141b81f50 {
typedef uint64_t (*StoredCallback1)();
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);

uint64_t FUN_141b81f50(int64_t argument1,uint64_t argument2,uint64_t argument3)



{

  int64_t *value1;

  uint64_t value2;

  

  value2 = 0;

  if ((*(int64_t **)(argument1 + 0x10) != (int64_t *)0x0) &&

     (value2 = (*reinterpret_cast<const StoredCallback1*>((**(int64_t **)(argument1 + 0x10) + 0x28)))(), (int)value2 == 0)) {

    return value2;

  }

  value1 = *(int64_t **)(argument1 + 0x18);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3));

  }

  return value2;

}
}   // namespace f4m_141b81f50

// @f4 0x141b81fb0
namespace f4m_141b81fb0 {
// Does nothing (an empty override or callback).
void FUN_141b81fb0()
{
}
}   // namespace f4m_141b81fb0
