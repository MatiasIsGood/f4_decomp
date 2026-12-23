// src/f4staging/f4blk_140260000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xutility>
#include <stdio.h>
#include <windows.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140260050
namespace f4m_140260050 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140260050(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140260050

// @f4 0x1402600e0
namespace f4m_1402600e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402600e0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402600e0

// @f4 0x140260130
namespace f4m_140260130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140260130(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140260130

// @f4 0x1402601b0
namespace f4m_1402601b0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402601b0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402601b0

// @f4 0x1402601d0
namespace f4m_1402601d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402601d0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402601d0

// @f4 0x140260520
namespace f4m_140260520 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_140261300(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_140260520(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_140261300(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_140260520(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140260520

// @f4 0x1402605f0
namespace f4m_1402605f0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

template <class Element>
Element* AllocateElements(size_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<Element*>(FUN_141b0efd0(&DAT_1438cc980, count * sizeof(Element), 0, false));
}

template <class Element>
Element* AllocateArray(size_t count)
{
    Element* memory = 0;
    if (count)
    {
        if (count > SIZE_MAX / sizeof(Element) || !(memory = AllocateElements<Element>(count)))
            std::_Xbad_alloc();
    }
    return memory;
}

char* FUN_1402605f0(size_t count)
{
    return AllocateArray<char>(count);
}
}   // namespace f4m_1402605f0

// @f4 0x140260650
namespace f4m_140260650 {
bool FUN_140260650(uint8_t* out, FILE* stream)
{
    int c = fgetc(stream);
    if (c == -1)
        return false;
    *out = (uint8_t)c;
    return true;
}
}   // namespace f4m_140260650

// @f4 0x140260680
namespace f4m_140260680 {
bool FUN_140260680(char character, FILE* stream)
{
    return fputc(character, stream) != -1;
}
}   // namespace f4m_140260680

// @f4 0x1402606a0
namespace f4m_1402606a0 {
bool FUN_1402606a0(const uint8_t& character, FILE* stream)
{
    return ungetc(character, stream) != -1;
}
}   // namespace f4m_1402606a0

// @f4 0x140260800
namespace f4m_140260800 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140260800(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140260800

// @f4 0x140260820
namespace f4m_140260820 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140260820Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown140260820Functor& functor, uint32_t count, uint32_t itemSize);

namespace NVFlex {
struct DebrisTemplate;
}

// A BSTArray<NVFlex::DebrisTemplate*> on the heap allocator.  src: PC_PDB_2019 0x140260820
class Unknown140260820 {
public:
    // The copy constructor.  src: PC_PDB_2019 0x140260820
    Unknown140260820* FUN_140260820(const Unknown140260820& aCopy);

    NVFlex::DebrisTemplate* const* begin() const
    {
        NVFlex::DebrisTemplate* const* first = nullptr;
        if (base.size) {
            first = static_cast<NVFlex::DebrisTemplate* const*>(allocator.data);
        }
        return first;
    }
    NVFlex::DebrisTemplate* const* end() const
    {
        NVFlex::DebrisTemplate* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<NVFlex::DebrisTemplate* const*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown140260820Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(NVFlex::DebrisTemplate*));
    }

    void Add(NVFlex::DebrisTemplate* const& item)
    {
        Unknown140260820Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(NVFlex::DebrisTemplate*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<NVFlex::DebrisTemplate**>(allocator.data) + index) NVFlex::DebrisTemplate*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown140260820* Unknown140260820::FUN_140260820(const Unknown140260820& aCopy)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    NVFlex::DebrisTemplate* const* item = aCopy.begin();
    NVFlex::DebrisTemplate* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_140260820

// @f4 0x140260910
namespace f4m_140260910 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140260910(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140260910

// @f4 0x140260930
namespace f4m_140260930 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140260930(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140260930

// @f4 0x140260950
namespace f4m_140260950 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140260950(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140260950

// @f4 0x140260970
namespace f4m_140260970 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140260970(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140260970

// @f4 0x1402609e0
namespace f4m_1402609e0 {
// src: PC_PDB_2019 0x1402609e0 (declaration types; members are read and written at byte offsets)

extern uint32_t DAT_1458e1150;
extern uint8_t DAT_142c67398[];
extern uint8_t* DAT_142c175e0;
extern uint8_t* DAT_142c17648;

uint64_t FUN_1402609e0(uint64_t a0, uint64_t a1)
{
    uint64_t v0;
    uint32_t t0;
    ((void (*)())DAT_142c175e0)();
    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x88) = (uint8_t)0x0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0) = (uint64_t)DAT_142c67398;
    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x81) = (uint8_t)0x0;
    ((void (*)(uint64_t))DAT_142c17648)(a0);
    if ((a1 != (uint64_t)0)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x38) = a1;
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x40) = a1;
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18) = (a1 + (uint64_t)0x10);
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20) = (a1 + (uint64_t)0x10);
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x50) = (a1 + (uint64_t)8);
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x58) = (a1 + (uint64_t)8);
        v0 = a1;
    } else {
        v0 = (uint64_t)0;
    }
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x90) = v0;
    t0 = DAT_1458e1150;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x78) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x84) = t0;
    return a0;
}
}   // namespace f4m_1402609e0

// @f4 0x140260b90
namespace f4m_140260b90 {
struct StrRep_140260b90 {
    union { char buf[16]; char* ptr; };
    uint64_t size;
    uint64_t cap;
};

void FUN_1402627d0(void* self, const char* s, uint64_t n);

StrRep_140260b90* FUN_140260b90(StrRep_140260b90* self, const char* s)
{
    self->cap = 15;
    self->size = 0;
    self->buf[0] = 0;
    uint64_t n;
    if (!*s) n = 0; else n = strlen(s);
    FUN_1402627d0(self, s, n);
    return self;
}
}   // namespace f4m_140260b90

// @f4 0x140260bf0
namespace f4m_140260bf0 {
struct Object
{
	volatile unsigned char u0;
	char pad01[0xf];
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
};
void FUN_140262900(Object* apThis);

Object* FUN_140260bf0(Object* apThis)
{
	apThis->u18 = 0xf;
	apThis->u10 = 0;
	apThis->u0 = 0;
	FUN_140262900(apThis);
	return apThis;
}
}   // namespace f4m_140260bf0

// @f4 0x140260c50
namespace f4m_140260c50 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140260c50(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140260c50

// @f4 0x140260cc0
namespace f4m_140260cc0 {
// src: PC_PDB_2019 0x140260cc0 (declaration types; members are read and written at byte offsets)

extern uint8_t* DAT_142c17668;

uint64_t FUN_140260cc0(uint8_t* a0, uint8_t* a1)
{
    uint64_t t0;
    int32_t t1;
    uint64_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t t5;
    uint64_t r6;
    *(uint64_t*)(a0) = (uint64_t)a1;
    t0 = *(uint64_t*)(a1);
    t1 = *(int32_t*)((uint8_t*)(uint8_t*)t0 + 0x4);
    r2 = ((uint64_t (*)(uint64_t))DAT_142c17668)(((uint64_t)(int64_t)t1 + (uint64_t)a1));
    if ((r2 != (uint64_t)0)) {
        t3 = *(uint64_t*)(a0);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        t5 = *(int32_t*)((uint8_t*)(uint8_t*)t4 + 0x4);
        r6 = ((uint64_t (*)(uint64_t, uint64_t))DAT_142c17668)(((uint64_t)(int64_t)t5 + t3), t3);
        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)r6) + 0x8))(r6);
    }
    return (uint64_t)a0;
}
}   // namespace f4m_140260cc0

// @f4 0x140260d30
namespace f4m_140260d30 {
struct StreamBuf_140260d30 {
    virtual void unk00();
    virtual void unk08();
};

struct VTable_140260d30 {
    uint32_t unk00;              
    int32_t unk04;               
};

struct Stream_140260d30 {
    VTable_140260d30* vtable;    
};

struct Result_140260d30 {
    Stream_140260d30* stream;    
    uint8_t good;                
};

extern StreamBuf_140260d30* (*DAT_142c17668)(void* stream);
extern bool (*DAT_142c178c0)(void* stream);
extern void* (*DAT_142c17660)(void* stream);
extern void* (*DAT_142c176b0)(void* stream);

static inline void* getIos_140260d30(Stream_140260d30* stream)
{
    return reinterpret_cast<char*>(stream) + stream->vtable->unk04;
}

Result_140260d30* FUN_140260d30(Result_140260d30* out, Stream_140260d30* stream)
{
    out->stream = stream;

    if (DAT_142c17668(getIos_140260d30(stream)))
        DAT_142c17668(getIos_140260d30(out->stream))->unk08();

    if (DAT_142c178c0(getIos_140260d30(stream))) {
        if (DAT_142c17660(getIos_140260d30(stream)))
            DAT_142c176b0(DAT_142c17660(getIos_140260d30(stream)));
    }

    out->good = DAT_142c178c0(getIos_140260d30(stream));
    return out;
}
}   // namespace f4m_140260d30

// @f4 0x140260de0
namespace f4m_140260de0 {
struct NVFlex_CreatureTemplate;  // NVFlex::CreatureTemplate
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::CreatureTemplate*, BSTArrayHeapAllocator>
struct NVFlex_CreatureTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140260de0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_CreatureTemplatePtrArray::FUN_140260de0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140260de0

// @f4 0x140260e20
namespace f4m_140260e20 {
struct NVFlex_DebrisTemplate;  // NVFlex::DebrisTemplate
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator>
struct NVFlex_DebrisTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140260e20();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_DebrisTemplatePtrArray::FUN_140260e20()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140260e20

// @f4 0x140260e60
namespace f4m_140260e60 {
struct NVFlex_ExplosionTemplate;  // NVFlex::ExplosionTemplate
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::ExplosionTemplate*, BSTArrayHeapAllocator>
struct NVFlex_ExplosionTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140260e60();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_ExplosionTemplatePtrArray::FUN_140260e60()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140260e60

// @f4 0x140260ea0
namespace f4m_140260ea0 {
struct BSTriShape;  // BSTriShape
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTriShape*, BSTArrayHeapAllocator>
struct BSTriShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140260ea0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTriShapePtrArray::FUN_140260ea0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140260ea0

// @f4 0x140260ee0
namespace f4m_140260ee0 {
// One BSTArray as laid out in memory: the heap block, then the element count.
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys an array whose elements are themselves arrays.
void FUN_140260ee0(ArrayStorage* array)
{
    ArrayStorage* items = static_cast<ArrayStorage*>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        for (uint32_t i = 0; i < count; ++i) {
            ArrayStorage* item = &items[i];
            if (item->allocator.data) {
                item->allocator.Deallocate();
                item->base.size = 0;
            }
            FUN_141b10fc0(&item->base);
            FUN_141b11250(&item->allocator);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}
}   // namespace f4m_140260ee0

// @f4 0x140260f80
namespace f4m_140260f80 {
extern "C" {
    extern uint8_t DAT_142c67398;
    extern char* (*DAT_142c17608)(void* obj);
    extern void (*DAT_142c17628)(void* obj, char* first, char* second, char* third);
    extern void (*DAT_142c175e8)(void* obj);
}

struct FileBuf_140260f80
{
    void* vptr;                 
    void* unk08;                
    void* unk10;                
    void* unk18;                
    void* unk20;                
    void* unk28;                
    void* unk30;                
    void* unk38;                
    void* unk40;                
    void* unk48;                
    void* unk50;                
    void* unk58;                
    void* unk60;                
    char* getStart;             
    char* getEnd;               
    void* unk78;                
    char unk80;                 
    char unk81;                 
    char unk82;                 
    char unk83;                 
    char unk84;                 
    char unk85;                 
    char unk86;                 
    char unk87;                 
    bool flag88;                
    uint8_t unk89;              
    uint8_t unk8a;              
    uint8_t unk8b;              
    uint8_t unk8c;              
    uint8_t unk8d;              
    uint8_t unk8e;              
    uint8_t unk8f;              
    void* field90;              
};

void FUN_140262a90(void* obj);

void FUN_140260f80(FileBuf_140260f80* obj)
{
    bool hasField = obj->field90 != 0;
    obj->vptr = &DAT_142c67398;
    if (hasField)
    {
        char* current = DAT_142c17608(obj);
        if (current == &obj->unk80)
        {
            DAT_142c17628(obj, obj->getStart, obj->getEnd, obj->getEnd);
        }
    }
    if (obj->flag88)
    {
        FUN_140262a90(obj);
    }
    DAT_142c175e8(obj);
}
}   // namespace f4m_140260f80

// @f4 0x140260ff0
namespace f4m_140260ff0 {
typedef __int64 (*Callback)(__int64, __int64, int);
typedef void (*Callback2)(__int64, __int64, __int64, __int64);
typedef void (*Callback3)(__int64);
extern __int64 DAT_142c175e8;
extern __int64 DAT_142c17608;
extern __int64 DAT_142c17628;
extern __int64 DAT_142c17680;
extern unsigned char DAT_142c67398[];
extern unsigned char DAT_142c67418[];
void FUN_140262a90(__int64);

void FUN_140260ff0(__int64 obj)
{
    __int64 value2;
    __int64 ptr = *(__int64*)((char*)obj - 0xa8);
    __int64 ptr2 = obj + -160;
    *(__int64*)((char*)(__int64)*(int*)((char*)ptr + 4) + obj - 168) = (__int64)DAT_142c67418;
    __int64 ptr3 = *(int*)((char*)*(__int64*)((char*)obj - 0xa8) + 4);
    unsigned int value = (unsigned int)ptr3 + -168;
    *(int*)((char*)ptr3 + obj - 172) = value;
    *(__int64*)ptr2 = (__int64)DAT_142c67398;
    if (*(__int64*)((char*)ptr2 + 0x90) != 0) {
        if (((Callback)DAT_142c17608)(ptr2, ptr3, (int)value) == ptr2 + 128) {
            value2 = *(__int64*)((char*)ptr2 + 0x70);
            ((Callback2)DAT_142c17628)(ptr2, *(__int64*)((char*)ptr2 + 0x68), value2, value2);
        }
    }
    if (*(unsigned char*)((char*)ptr2 + 0x88) != 0) {
        FUN_140262a90(ptr2);
    }
    ((Callback3)DAT_142c175e8)(ptr2);
    ((Callback3)DAT_142c17680)(obj + -152);
}
}   // namespace f4m_140260ff0
