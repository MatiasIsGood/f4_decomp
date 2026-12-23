// src/f4staging/f4blk_140260000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <string.h>

// @f4 0x1402610b0
namespace f4m_1402610b0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_1402610b0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_1402610b0

// @f4 0x140261110
namespace f4m_140261110 {
namespace std
{
    template<class Char>
    struct char_traits;

    template<class Char, class Traits>
    class basic_streambuf
    {
    public:
        virtual ~basic_streambuf();
        virtual void _Lock();
        virtual void _Unlock();
    };

    template<class Char, class Traits>
    class basic_ios
    {
    public:
        __declspec(dllimport) basic_streambuf<Char, Traits>* rdbuf() const;
    };

    template<class Char, class Traits>
    class basic_ostream : virtual public basic_ios<Char, Traits> {};
}

typedef std::basic_ostream<char, std::char_traits<char> > OutputStream;

struct StreamBufferLock
{
    OutputStream* stream;

    void FUN_140261110();
};

void StreamBufferLock::FUN_140261110()
{
    if (stream->rdbuf())
        stream->rdbuf()->_Unlock();
}
}   // namespace f4m_140261110

// @f4 0x140261170
namespace f4m_140261170 {
struct ObjectB;

struct ObjectA
{
    virtual void unknown000();
    virtual void unknown008();
    virtual ObjectB* unknown010();
};

struct ObjectB
{
    virtual void unknown000(int value);
};

void FUN_140261170(ObjectA** objectPtr)
{
    ObjectA* object = *objectPtr;
    if (object != NULL)
    {
        ObjectB* result = object->unknown010();
        if (result != NULL)
            result->unknown000(1);
    }
}
}   // namespace f4m_140261170

// @f4 0x1402611a0
namespace f4m_1402611a0 {
struct BasicOstreamVtable
{
    uint8_t pad00[4];
    int32_t offset04;
};

struct BasicOstream
{
    BasicOstreamVtable* vtable;
};

struct BasicStreambuf;
struct BasicStreambufVtable
{
    uint8_t pad00[0x10];
    void (*Unknown10)(BasicStreambuf*);
};

struct BasicStreambuf
{
    BasicStreambufVtable* vtable;
};

extern "C" __declspec(dllimport) void FUN_142c17690(void* stream);
extern "C" __declspec(dllimport) BasicStreambuf* FUN_142c17668(const void* ios);

// src: PC_PDB_2019 0x1402611a0
void FUN_1402611a0(void* self)
{
    FUN_142c17690(*(void**)self);
    BasicOstreamVtable* vtable = (*(BasicOstream**)self)->vtable;
    BasicOstream* ios = (BasicOstream*)((uint8_t*)(*(BasicOstream**)self) + vtable->offset04);
    BasicStreambuf* streambuf = FUN_142c17668(ios);
    if (streambuf)
    {
        vtable = (*(BasicOstream**)self)->vtable;
        ios = (BasicOstream*)((uint8_t*)(*(BasicOstream**)self) + vtable->offset04);
        streambuf = FUN_142c17668(ios);
        BasicStreambufVtable* streambufVtable = streambuf->vtable;
        streambufVtable->Unknown10(streambuf);
    }
}
}   // namespace f4m_1402611a0

// @f4 0x140261300
namespace f4m_140261300 {
class Source_140261300
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void* Clone();      // 0x50
};

class PointerArray_140261300 : public BSTArrayHeapAllocator
{
public:
    uint32_t FUN_140261300(Source_140261300* source);

    BSTArrayBase base;      // 0x10
    void** items() { return (void**)data; }
};

uint32_t PointerArray_140261300::FUN_140261300(Source_140261300* source)
{
    void* clone = source->Clone();
    if (clone)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t capacity = this->capacity;
        uint32_t index = base.AddUninitialized(functor, capacity, 8);
        if (index != 0xffffffff)
        {
            void** item = items() + index;
            if (item)
                *item = clone;
        }
    }
    return 0;
}
}   // namespace f4m_140261300

// @f4 0x140261380
namespace f4m_140261380 {
// The stream base this object embeds at +0xa8.  src: CRT (iostream)
namespace std {

template<class _Elem>
struct char_traits;

class ios_base {
};

template<class _Elem, class _Traits>
class basic_ios : public ios_base {
public:
    __declspec(dllimport) virtual ~basic_ios();
};

}

// The object being torn down; its stream base lives at +0xa8.
struct Self
{
    unsigned char padA8[0xa8];
    std::basic_ios<char, std::char_traits<char> > ios;   // 0xa8
};

extern "C" void FUN_140260ff0(void* sub);

// Tears down the embedded stream base.
extern "C" void FUN_140261380(Self* self)
{
    FUN_140260ff0(&self->ios);
    self->ios.std::basic_ios<char, std::char_traits<char> >::~basic_ios();
}
}   // namespace f4m_140261380

// @f4 0x1402613a4
namespace f4m_1402613a4 {
void FUN_1402614e0(void* p);

void FUN_1402613a4(void* p)
{
    int offset = *(int*)((uint8_t*)p - 4);
    FUN_1402614e0((uint8_t*)p - offset);
}
}   // namespace f4m_1402613a4

// @f4 0x1402613b0
namespace f4m_1402613b0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_1402613b0(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402613b0

// @f4 0x140261430
namespace f4m_140261430 {
// src: PC_PDB_2019 0x140261430
// std::basic_filebuf<char,std::char_traits<char> >::`scalar deleting destructor'

extern "C" {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void* const PTR_142c17608;  // __imp_?eback@?$basic_streambuf@...@std@@IEBAPEADXZ
extern void* const PTR_142c17628;  // __imp_?setg@?$basic_streambuf@...@std@@IEAAXPEAD00@Z
extern void* const PTR_142c175e8;  // __imp_??1?$basic_streambuf@...@std@@UEAA@XZ
}

void FUN_140262a90(void* self);                      // std::basic_filebuf<...>::close
void FUN_141b0f450(char* mgr, unsigned int* state);  // MemoryManager::UpdateInitState
void FUN_141b0f2e0(char* mgr, void* p, bool align);  // MemoryManager::Deallocate

extern "C" char DAT_142c67398[];  // ??_7?$basic_filebuf@DU?$char_traits@D@std@@@std@@6B@

struct BasicFilebuf
{
    void* vftable;     // 0x00
    char pad1[0x60];   // 0x08..0x67
    char* _Set_eback;  // 0x68
    char* _Set_egptr;  // 0x70
    char pad2[0x10];   // 0x78..0x87
    bool _Closef;      // 0x88
    char pad3[7];      // 0x89..0x8f
    void* _Myfile;     // 0x90
    ~BasicFilebuf() {}
    void operator delete(void* p)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, p, false);
    }
};

void* FUN_140261430(void* p, unsigned int flags)
{
    BasicFilebuf* self = (BasicFilebuf*)p;
    self->vftable = DAT_142c67398;
    if (self->_Myfile != 0)
    {
        char* eback = ((char* (__stdcall*)(void*))PTR_142c17608)(self);
        if (eback == (char*)self + 0x80)
            ((void (__stdcall*)(void*, char*, char*, char*))PTR_142c17628)(self, self->_Set_eback, self->_Set_egptr, self->_Set_egptr);
    }
    if (self->_Closef)
        FUN_140262a90(self);
    ((void (__stdcall*)(void*))PTR_142c175e8)(self);
    if (flags & 1)
        delete self;
    return p;
}
}   // namespace f4m_140261430

// @f4 0x1402614e0
namespace f4m_1402614e0 {
// src: PC_PDB_2019 0x1402614e0
// std::basic_ofstream<char,std::char_traits<char> >::`scalar deleting destructor'

extern "C" {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_140260ff0(void*);
// __imp_??1?$basic_ios@DU?$char_traits@D@std@@@std@@UEAA@XZ at 0x142c17650
extern void* const PTR_142c17650;
}
void FUN_141b0f450(char*, int*);

typedef struct {
    void Deallocate(void*, bool);
} MemoryManager;

void* __stdcall FUN_1402614e0(void* self, unsigned int flags)
{
    char* base = (char*)self - 0xa8;
    FUN_140260ff0(base + 0xa8);
    ((void (__stdcall*)(void*))PTR_142c17650)(base + 0xa8);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(base, false);
    }
    return base;
}
}   // namespace f4m_1402614e0

// @f4 0x140261560
namespace f4m_140261560 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c67040;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140261560(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c67040;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140261560

// @f4 0x1402615b0
namespace f4m_1402615b0 {
struct MemoryManager;

struct ErrorCategory
{
    const void* const* vtable;
};

extern const void* const DAT_142c67040[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

ErrorCategory* FUN_1402615b0(ErrorCategory* category, uint32_t deletionFlags)
{
    category->vtable = DAT_142c67040;
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, category, false);
    }
    return category;
}
}   // namespace f4m_1402615b0

// @f4 0x140261600
namespace f4m_140261600 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c67040;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140261600(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c67040;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140261600

// @f4 0x140261650
namespace f4m_140261650 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140261650(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140261650

// @f4 0x1402616b0
namespace f4m_1402616b0 {
struct NVFlex_DebrisTemplate;  // NVFlex::DebrisTemplate

// BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator>
struct NVFlex_DebrisTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1402616b0(NVFlex_DebrisTemplate* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NVFlex_DebrisTemplatePtrArray::FUN_1402616b0(NVFlex_DebrisTemplate* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NVFlex_DebrisTemplate*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NVFlex_DebrisTemplate**>(data)[index]) NVFlex_DebrisTemplate*(item);
    }
    return index;
}
}   // namespace f4m_1402616b0

// @f4 0x140261710
namespace f4m_140261710 {
struct NVFlex_ExplosionTemplate;  // NVFlex::ExplosionTemplate

// BSTArray<NVFlex::ExplosionTemplate*, BSTArrayHeapAllocator>
struct NVFlex_ExplosionTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140261710(NVFlex_ExplosionTemplate* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NVFlex_ExplosionTemplatePtrArray::FUN_140261710(NVFlex_ExplosionTemplate* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NVFlex_ExplosionTemplate*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NVFlex_ExplosionTemplate**>(data)[index]) NVFlex_ExplosionTemplate*(item);
    }
    return index;
}
}   // namespace f4m_140261710

// @f4 0x140261770
namespace f4m_140261770 {
struct BSTriShape;  // BSTriShape

// BSTArray<BSTriShape*, BSTArrayHeapAllocator>
struct BSTriShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140261770(BSTriShape* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTriShapePtrArray::FUN_140261770(BSTriShape* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTriShape*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTriShape**>(data)[index]) BSTriShape*(item);
    }
    return index;
}
}   // namespace f4m_140261770

// @f4 0x1402617d0
namespace f4m_1402617d0 {
struct ArrayItem_1402617d0
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ItemContainer_1402617d0
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

struct Functor_1402617d0
{
    void** unk00;
    BSTArrayHeapAllocator* unk08;
};

extern void* DAT_142c4a948[4];
extern void* DAT_142c496c8[4];

void FUN_140260820(ArrayItem_1402617d0* item, void* source, uint64_t wordIndex);

uint32_t FUN_1402617d0(ItemContainer_1402617d0* array, void* source)
{
    const uint32_t capacity = array->storage.capacity;
    Functor_1402617d0 functor;
    functor.unk00 = DAT_142c4a948;
    functor.unk08 = &array->storage;
    const uint32_t index = array->base.AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), capacity, 0x18);
    functor.unk00 = DAT_142c496c8;
    const uint64_t wordIndex = static_cast<uint64_t>(index) * 3;
    ArrayItem_1402617d0* item = reinterpret_cast<ArrayItem_1402617d0*>(static_cast<uint64_t*>(array->storage.data) + wordIndex);
    if (item)
        FUN_140260820(item, source, wordIndex);
    return index;
}
}   // namespace f4m_1402617d0

// @f4 0x140261850
namespace f4m_140261850 {
// NiPoint3
struct NiPoint3 {
    NiPoint3(const NiPoint3& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(NiPoint3&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t NiPoint3Array::Add(NiPoint3&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPoint3));
    new (&static_cast<NiPoint3*>(data)[index]) NiPoint3(static_cast<NiPoint3&&>(item));
    return index;
}
}   // namespace f4m_140261850

// @f4 0x1402618c0
namespace f4m_1402618c0 {
struct NVFlex_CreatureTemplate;  // NVFlex::CreatureTemplate

// BSTArray<NVFlex::CreatureTemplate*, BSTArrayHeapAllocator>
struct NVFlex_CreatureTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_CreatureTemplatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlex_CreatureTemplate*));
}
}   // namespace f4m_1402618c0

// @f4 0x140261900
namespace f4m_140261900 {
struct NVFlex_DebrisTemplate;  // NVFlex::DebrisTemplate

// BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator>
struct NVFlex_DebrisTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_DebrisTemplatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlex_DebrisTemplate*));
}
}   // namespace f4m_140261900

// @f4 0x140261940
namespace f4m_140261940 {
struct NVFlex_ExplosionTemplate;  // NVFlex::ExplosionTemplate

// BSTArray<NVFlex::ExplosionTemplate*, BSTArrayHeapAllocator>
struct NVFlex_ExplosionTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_ExplosionTemplatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlex_ExplosionTemplate*));
}
}   // namespace f4m_140261940

// @f4 0x140261980
namespace f4m_140261980 {
struct BSTriShape;  // BSTriShape

// BSTArray<BSTriShape*, BSTArrayHeapAllocator>
struct BSTriShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTriShapePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTriShape*));
}
}   // namespace f4m_140261980

// @f4 0x1402619c0
namespace f4m_1402619c0 {
struct BSTArrayNVFlex_DebrisTemplateBSTArrayHeapAllocator;  // BSTArray<NVFlex::DebrisTemplate*,BSTArrayHeapAllocator>

// BSTArray<BSTArray<NVFlex::DebrisTemplate*,BSTArrayHeapAllocator>, BSTArrayHeapAllocator>
struct BSTArrayNVFlex_DebrisTemplateBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArrayNVFlex_DebrisTemplateBSTArrayHeapAllocatorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSTArray<NVFlex::DebrisTemplate*,BSTArrayHeapAllocator>) */);
}
}   // namespace f4m_1402619c0

// @f4 0x140261a00
namespace f4m_140261a00 {
struct NiPoint3;  // NiPoint3

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPoint3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(NiPoint3) */);
}
}   // namespace f4m_140261a00

// @f4 0x140261a40
namespace f4m_140261a40 {
// src: tests corresponding flags in two groups whose starting bits are 44 and 54.
int ArePairedFlagsEqual(uint64_t flags, unsigned int index)
{
    uint64_t mask = (uint64_t(1) << (44 + index)) |
                    (uint64_t(1) << (54 + index));
    uint64_t selected = flags & mask;
    return selected == mask || selected == 0;
}
}   // namespace f4m_140261a40

// @f4 0x140261a80
namespace f4m_140261a80 {
struct NVFlex_CreatureTemplate;  // NVFlex::CreatureTemplate

// BSTArray<NVFlex::CreatureTemplate*, BSTArrayHeapAllocator>
struct NVFlex_CreatureTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_CreatureTemplatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140261a80

// @f4 0x140261ab0
namespace f4m_140261ab0 {
struct NVFlex_DebrisTemplate;  // NVFlex::DebrisTemplate

// BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator>
struct NVFlex_DebrisTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_DebrisTemplatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140261ab0

// @f4 0x140261ae0
namespace f4m_140261ae0 {
struct NVFlex_ExplosionTemplate;  // NVFlex::ExplosionTemplate

// BSTArray<NVFlex::ExplosionTemplate*, BSTArrayHeapAllocator>
struct NVFlex_ExplosionTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_ExplosionTemplatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140261ae0

// @f4 0x140261b10
namespace f4m_140261b10 {
struct BSTriShape;  // BSTriShape

// BSTArray<BSTriShape*, BSTArrayHeapAllocator>
struct BSTriShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTriShapePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140261b10

// @f4 0x140261b40
namespace f4m_140261b40 {
// BSTArray element/allocator helpers arrive as placeholders until the template lands.
void FUN_141b10fc0(void* p);
void FUN_141b11250(void* p);

// A dynamic array node: its allocator lives at offset 0 and the element count at 0x10.
struct ArrayNode {
    BSTArrayHeapAllocator alloc;
    uint32_t size;
};

// Clears the owned nodes, optionally releasing the outer node's own block.
void FUN_140261b40(ArrayNode* self, bool freeSelf)
{
    ArrayNode* p = (ArrayNode*)self->alloc.data;
    if (p) {
        uint32_t n = self->size;
        if (n) {
            size_t i = n;
            do {
                if (p->alloc.data) {
                    p->alloc.Deallocate();
                    p->size = 0;
                }
                FUN_141b10fc0(&p->size);
                FUN_141b11250(p);
                p = (ArrayNode*)((char*)p + sizeof(ArrayNode));
                --i;
            } while (i);
        }
        if (freeSelf)
            self->alloc.Deallocate();
        self->size = 0;
    }
}
}   // namespace f4m_140261b40

// @f4 0x140261bd0
namespace f4m_140261bd0 {
// Does nothing (an empty override or callback).
void FUN_140261bd0()
{
}
}   // namespace f4m_140261bd0

// @f4 0x140261be0
namespace f4m_140261be0 {
// Does nothing (an empty override or callback).
void FUN_140261be0()
{
}
}   // namespace f4m_140261be0

// @f4 0x140261bf0
namespace f4m_140261bf0 {
// Does nothing (an empty override or callback).
void FUN_140261bf0()
{
}
}   // namespace f4m_140261bf0

// @f4 0x140261c00
namespace f4m_140261c00 {
// Does nothing (an empty override or callback).
void FUN_140261c00()
{
}
}   // namespace f4m_140261c00

// @f4 0x140261c10
namespace f4m_140261c10 {
namespace NVFlex { struct DebrisTemplate; }

extern void FUN_141b111f0(BSTArrayHeapAllocator*);
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            FUN_141b111f0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }

private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator> DebrisTemplates;

template <>
// src: PC_PDB_2019 0x140261c10
void BSTArray<DebrisTemplates, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    DebrisTemplates* next = static_cast<DebrisTemplates*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~DebrisTemplates();
}
}   // namespace f4m_140261c10

// @f4 0x140261c80
namespace f4m_140261c80 {
// FUN_140261c80: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_140261c80 {
    void FUN_140261c80(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_140261c80::FUN_140261c80(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 8);
}
}   // namespace f4m_140261c80

// @f4 0x140261cc0
namespace f4m_140261cc0 {
namespace DirectX { namespace PackedVector {
typedef uint16_t HALF;
float XMConvertHalfToFloat(HALF Value);
}}

// src: PC_PDB_2019 0x140261cc0
float DirectX::PackedVector::XMConvertHalfToFloat(HALF Value) {
    uint32_t Mantissa = (uint32_t)(Value & 0x03FF);
    uint32_t Exponent;
    if ((Value & 0x7C00) != 0) {
        Exponent = (uint32_t)((Value >> 10) & 0x1F);
    } else if (Mantissa != 0) {
        Exponent = 1;
        do {
            Exponent--;
            Mantissa <<= 1;
        } while ((Mantissa & 0x0400) == 0);
        Mantissa &= 0x03FF;
    } else {
        Exponent = (uint32_t)-112;
    }
    uint32_t Result = ((Value & 0x8000) << 16) | ((Exponent + 112) << 23) | (Mantissa << 13);
    return reinterpret_cast<float*>(&Result)[0];
}
}   // namespace f4m_140261cc0

// @f4 0x140261d30
namespace f4m_140261d30 {
__m128 FUN_140261d30(const float* values)
{
    return _mm_loadu_ps(values);
}
}   // namespace f4m_140261d30

// @f4 0x140261d40
namespace f4m_140261d40 {
float FUN_140261cc0(uint32_t);

__m128 FUN_140261d40(uint64_t arg1)
{
    __m128 vectorValue1;
    const uint16_t value91 = *reinterpret_cast<const uint16_t*>(arg1);
    const float callResult121 = FUN_140261cc0(static_cast<uint32_t>(value91));
    const uint16_t value171 = *reinterpret_cast<const uint16_t*>(arg1 + 0x2);
    *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(&vectorValue1)) = callResult121;
    const float callResult271 = FUN_140261cc0(static_cast<uint32_t>(value171));
    const uint16_t value321 = *reinterpret_cast<const uint16_t*>(arg1 + 0x4);
    *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 4) = callResult271;
    const float callResult421 = FUN_140261cc0(static_cast<uint32_t>(value321));
    const uint16_t value471 = *reinterpret_cast<const uint16_t*>(arg1 + 0x6);
    *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 8) = callResult421;
    const float callResult571 = FUN_140261cc0(static_cast<uint32_t>(value471));
    *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 12) = callResult571;
    const __m128 value681 = _mm_load_ps(reinterpret_cast<const float*>(reinterpret_cast<uintptr_t>(&vectorValue1)));
    return value681;
}
}   // namespace f4m_140261d40

// @f4 0x140261db0
namespace f4m_140261db0 {
namespace std
{
    struct char_traits_char;
    template<class _Ty>
    struct allocator;
}

namespace std
{
    template<class _Elem, class _Traits, class _Alloc>
    class basic_string
    {
    public:
        void _Chassign(unsigned __int64 _Off, unsigned __int64 _Count, char _Ch);
    };
}

extern "C" void* memset(void*, int, size_t);

// src: PC_PDB_2019 0x140261db0
void std::basic_string<char, std::char_traits_char, std::allocator<char> >::_Chassign(unsigned __int64 _Off, unsigned __int64 _Count, char _Ch)
{
    unsigned __int64 off = _Off;
    if (_Count == 1)
    {
        char* data = reinterpret_cast<char*>(this);
        if (*reinterpret_cast<unsigned __int64*>(reinterpret_cast<uint8_t*>(this) + 0x18) >= 0x10)
            data = *reinterpret_cast<char**>(this);
        data[off] = _Ch;
        return;
    }

    char* data = reinterpret_cast<char*>(this);
    if (*reinterpret_cast<unsigned __int64*>(reinterpret_cast<uint8_t*>(this) + 0x18) >= 0x10)
        data = *reinterpret_cast<char**>(this);
    memset(data + off, static_cast<int>(static_cast<signed char>(_Ch)), static_cast<size_t>(_Count));
}
}   // namespace f4m_140261db0
