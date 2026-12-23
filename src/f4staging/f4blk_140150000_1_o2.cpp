// src/f4staging/f4blk_140150000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>

// @f4 0x1401510c0
namespace f4m_1401510c0 {
struct TESFile;

struct TESFileArray {
    TESFile** data;
    uint32_t size;

    bool WouldEqual(const TESFileArray& arArray, TESFile* apLast) const;
};

// src: PC_PDB_2019 0x1401510c0
bool TESFileArray::WouldEqual(const TESFileArray& arArray, TESFile* apLast) const
{
    uint32_t otherSize = arArray.size;
    bool equal = (size - 1 == otherSize);
    uint32_t index = 0;
    if (equal) {
        while (equal && index < otherSize) {
            equal = (data[index] == arArray.data[index]);
            ++index;
        }
        if (equal) {
            equal = (data[index] == apLast);
        }
    }
    return equal;
}
}   // namespace f4m_1401510c0

// @f4 0x140151330
namespace f4m_140151330 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct OwnedBuffer {
    void* data;
};

struct BufferArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern BufferArray DAT_1458d36a0;

// Frees every buffer in the global list and empties it.
void FUN_140151330() {
    for (uint32_t i = 0; i < DAT_1458d36a0.base.size; ++i) {
        OwnedBuffer* buffer = static_cast<OwnedBuffer**>(DAT_1458d36a0.allocator.data)[i];
        if (buffer) {
            void* data = buffer->data;
            if (data) {
                GetMemoryManager().Deallocate(data, false);
                buffer->data = 0;
            }
            GetMemoryManager().Deallocate(buffer, false);
        }
    }
    if (DAT_1458d36a0.allocator.data) {
        DAT_1458d36a0.allocator.Deallocate();
        DAT_1458d36a0.base.size = 0;
    }
}
}   // namespace f4m_140151330

// @f4 0x140151420
namespace f4m_140151420 {
struct ArrayOwner;

struct ItemArray_140151420 {
    void** data;      
    uint32_t unk08;   
};

struct ItemList_140151420 {
    ItemArray_140151420* items; 
};

bool FUN_140131f50(void* item);

void* FUN_140151420(ItemList_140151420* list, bool requireMatch)
{
    void* found = 0;
    if (list->items != 0) {
        uint32_t index = 0;
        while (index < list->items->unk08) {
            void* item = list->items->data[index];
            if (item != 0 && FUN_140131f50(item)) {
                found = item;
                if (requireMatch)
                    break;
            }
            ++index;
        }
    }
    return found;
}
}   // namespace f4m_140151420

// @f4 0x1401514f0
namespace f4m_1401514f0 {
struct TESFileArray;  // TESFileArray

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESFileArray*, TESFileArray*>: tells whether two items are the same.
struct TESFileArrayEqualFunctor {
    bool operator()(const TESFileArray* a, const TESFileArray* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_1401514f0(TESFileArrayPtrArray& array, TESFileArray*& key, uint32_t start, TESFileArrayEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESFileArray**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401514f0

// @f4 0x140151540
namespace f4m_140151540 {
struct TESFileArray;  // TESFileArray

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140151540(TESFileArrayPtrArray& array, TESFileArray*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESFileArray**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140151540

// @f4 0x140151590
namespace f4m_140151590 {
extern "C" {
    void FUN_1401518d0(void* param1, uint32_t param2);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_1;
    uint32_t unk_field_2;
};

TargetObject* FUN_140151590(TargetObject* self, uint32_t unk_arg1) {
    self->unk_field_0 = 0;
    self->unk_field_1 = unk_arg1;
    FUN_1401518d0(self, unk_arg1);
    return self;
}
}   // namespace f4m_140151590

// @f4 0x1401515d0
namespace f4m_1401515d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1401515d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1401515d0

// @f4 0x1401515f0
namespace f4m_1401515f0 {
extern "C" void FUN_141b0ecc0(void* self, uint64_t size, uint32_t align);

struct FUN_1401515f0_Struct {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" FUN_1401515f0_Struct* FUN_1401515f0(FUN_1401515f0_Struct* self, uint32_t count)
{
    FUN_141b0ecc0(self, static_cast<uint64_t>(count) << 3, 8);
    void* data = self->unk00;
    self->unk10 = count;
    self->unk08 = data;
    return self;
}
}   // namespace f4m_1401515f0

// @f4 0x140151630
namespace f4m_140151630 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140151630(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140151630

// @f4 0x140151690
namespace f4m_140151690 {
struct TESFileArray;  // TESFileArray
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140151690();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESFileArrayPtrArray::FUN_140151690()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140151690

// @f4 0x1401516d0
namespace f4m_1401516d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1401516d0(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_1401516d0

// @f4 0x140151790
namespace f4m_140151790 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140151790 {
    void* head;
};

extern "C" Cls_140151790* FUN_140151790(Cls_140151790* self, uint32_t flags)
{
    void* node = self->head;
    if (node != nullptr) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
        self->head = nullptr;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140151790

// @f4 0x140151830
namespace f4m_140151830 {
struct TESFileArray;  // TESFileArray

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140151830(TESFileArray* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t TESFileArrayPtrArray::FUN_140151830(TESFileArray* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(TESFileArray*));
    if (index != (uint32_t)-1) {
        new (&static_cast<TESFileArray**>(data)[index]) TESFileArray*(item);
    }
    return index;
}
}   // namespace f4m_140151830

// @f4 0x140151890
namespace f4m_140151890 {
struct TESFileArray;  // TESFileArray

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFileArrayPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESFileArray*));
}
}   // namespace f4m_140151890

// @f4 0x1401518d0
namespace f4m_1401518d0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_1401518d0_Struct
{
    void* data;
    uint32_t count;
};

extern "C" void FUN_1401518d0(FUN_1401518d0_Struct* self)
{
    uint32_t count = self->count;
    if (count != 0) {
        uint64_t size = static_cast<uint64_t>(count) << 3;
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        self->data = FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    } else {
        self->data = nullptr;
    }
}
}   // namespace f4m_1401518d0

// @f4 0x140151940
namespace f4m_140151940 {
struct TESFileArray;  // TESFileArray

// BSTArray<TESFileArray*, BSTArrayHeapAllocator>
struct TESFileArrayPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESFileArrayPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140151940

// @f4 0x140151980
namespace f4m_140151980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140151980(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140151980

// @f4 0x1401519f0
namespace f4m_1401519f0 {
// Does nothing (an empty override or callback).
void FUN_1401519f0()
{
}
}   // namespace f4m_1401519f0

// @f4 0x140151a00
namespace f4m_140151a00 {
// Returns the pointer stored at the start of the object.
void* FUN_140151a00(void** object)
{
    return *object;
}
}   // namespace f4m_140151a00

// @f4 0x140151a10
namespace f4m_140151a10 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

struct Buffer_140151a10
{
    void* data;     // 0x00
    int size;       // 0x08

    void FUN_1401518d0();
    void FUN_140151a10(int newSize);
};

void Buffer_140151a10::FUN_140151a10(int newSize)
{
    if (newSize != size)
    {
        void* old = data;
        if (old)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, old, false);
            data = 0;
        }
        size = newSize;
        FUN_1401518d0();
    }
}
}   // namespace f4m_140151a10

// @f4 0x140151af0
namespace f4m_140151af0 {
// Object whose vtable is installed here (src: RTTI IFormFactory).
struct IFormFactory {
    const void* const* vtable;
};

// vtable of IFormFactory (src: RTTI .?AVIFormFactory@@)
extern const void* const DAT_142c4d018[];

// src: RTTI (constructor of IFormFactory with nothing to do but install its vtable)
void ConstructIFormFactory(IFormFactory* object)
{
    object->vtable = DAT_142c4d018;
}
}   // namespace f4m_140151af0

// @f4 0x140151b10
namespace f4m_140151b10 {
// IFormFactory, virtual function slot 4 (RTTI). Not implemented in this
// build: returns 0.
class IFormFactory
{
public:
    virtual int FUN_140151b10();
};

int IFormFactory::FUN_140151b10()
{
    return 0;
}
}   // namespace f4m_140151b10

// @f4 0x140151b20
namespace f4m_140151b20 {
// Number of bytes in this record's serialised form.
uint32_t FUN_140151b20()
{
    return 0x7e;
}
}   // namespace f4m_140151b20

// @f4 0x140151b30
namespace f4m_140151b30 {
// Returns the constant slot count 9.
int FUN_140151b30()
{
    return 9;
}
}   // namespace f4m_140151b30

// @f4 0x140151b40
namespace f4m_140151b40 {
// IFormFactory virtual slot 7 (src: RTTI): null stub that returns zero.
int FUN_140151b40()
{
    return 0;
}
}   // namespace f4m_140151b40

// @f4 0x140151b50
namespace f4m_140151b50 {
// Object whose vtable is installed here (src: RTTI IFormFactory::IFactoryVisitor).
struct IFormFactory_IFactoryVisitor {
    const void* const* vtable;
};

// vtable of IFormFactory::IFactoryVisitor (src: RTTI .?AVIFactoryVisitor@IFormFactory@@)
extern const void* const DAT_142c59740[];

// src: RTTI (constructor of IFormFactory::IFactoryVisitor with nothing to do but install its vtable)
void ConstructIFormFactory_IFactoryVisitor(IFormFactory_IFactoryVisitor* object)
{
    object->vtable = DAT_142c59740;
}
}   // namespace f4m_140151b50

// @f4 0x140151b70
namespace f4m_140151b70 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);
extern "C" char DAT_1458d36c3;
extern "C" uint64_t DAT_1458d3bf0[];

extern "C" uint64_t FUN_140151b70(uint8_t index)
{
    if (DAT_1458d36c3 == 0) {
        FUN_142936d38(DAT_1458d3bf0, 0, 0x4F8);
        DAT_1458d36c3 = 1;
    }
    if (index < 0x9F) {
        return DAT_1458d3bf0[index];
    }
    return 0;
}
}   // namespace f4m_140151b70

// @f4 0x140151bd0
namespace f4m_140151bd0 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);
extern "C" uint8_t DAT_1458d36c3;
extern "C" uint8_t DAT_1458d3bf0;

extern "C" void FUN_140151bd0(uint8_t index, void* value)
{
    if (DAT_1458d36c3 == 0) {
        FUN_142936d38(&DAT_1458d3bf0, 0, 0x4F8);
        DAT_1458d36c3 = 1;
    }
    if (index < 0x9F) {
        reinterpret_cast<void**>(&DAT_1458d3bf0)[index] = value;
    }
}
}   // namespace f4m_140151bd0

// @f4 0x140151c30
namespace f4m_140151c30 {
extern bool DAT_1458d36c3;              // the table has been cleared once
extern void* DAT_1458d3bf0[0x9F];       // one entry per form type

// Clears the entry for the form type, clearing the whole table on first use.
void FUN_140151c30(uint8_t formType)
{
    if (!DAT_1458d36c3)
    {
        memset(DAT_1458d3bf0, 0, sizeof(DAT_1458d3bf0));
        DAT_1458d36c3 = true;
    }
    if (formType < 0x9F)
        DAT_1458d3bf0[formType] = 0;
}
}   // namespace f4m_140151c30

// @f4 0x140151c90
namespace f4m_140151c90 {
class DispatchInterface140151c90_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint8_t DAT_1458d36c3;
extern unsigned char DAT_1458d3bf0[];

void FUN_140151c90(uint64_t arg1)
{
    const uint8_t value61 = DAT_1458d36c3;
    if (value61 == 0) {
        return;
    } else {
        uint64_t loopValue1 = static_cast<uint64_t>(1);
        uint32_t loopValue2 = 0;
        uint64_t loopValue3 = reinterpret_cast<uintptr_t>(DAT_1458d3bf0);
        for (;;) {
            if (static_cast<uint32_t>(loopValue1) != 1) {
                return;
            } else {
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(loopValue3);
                if (!(value531 == 0)) {
                    const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg1);
                    loopValue1 = value611;
                    const uint64_t callResult671 = reinterpret_cast<DispatchInterface140151c90_43*>(arg1)->Invoke(value531);
                    loopValue1 = callResult671;
                }
                loopValue2 = (loopValue2 + 1);
                loopValue3 = (loopValue3 + 8);
                if (loopValue2 < 0x9f) {
                    continue;
                } else {
                    return;
                }
            }
        }
    }
}
}   // namespace f4m_140151c90

// @f4 0x140151d00
namespace f4m_140151d00 {
// IFactoryVisitor vtable: VisitFactory is the second slot.
struct IFactoryVisitorVtbl
{
    void (*destructor)(void* visitor);
    int (*VisitFactory)(void* visitor, const void* factory);
};

struct ObjectFactoryVisitor
{
    const IFactoryVisitorVtbl* vftable;
    void* visitor;
};

extern const unsigned char DAT_142c59a20[];
extern unsigned char DAT_1458d36c3;
extern const void* DAT_1458d3bf0[];

// FUN_140151d00 - IFormFactory::VisitObjectFactories  // src: PDB 1.10.155
void FUN_140151d00(void* arVisitor)
{
    const IFactoryVisitorVtbl* vtable = (const IFactoryVisitorVtbl*)DAT_142c59a20;
    ObjectFactoryVisitor kvisitor;
    kvisitor.visitor = arVisitor;
    kvisitor.vftable = vtable;

    if (DAT_1458d36c3)
    {
        int result = 1;
        const void** factory = DAT_1458d3bf0;
        for (unsigned int index = 0; index < 0x9F; ++index)
        {
            if (result != 1)
                break;
            const void* current = *factory;
            if (current != nullptr)
            {
                result = vtable->VisitFactory(&kvisitor, current);
                vtable = kvisitor.vftable;
            }
            ++factory;
        }
    }
}
}   // namespace f4m_140151d00

// @f4 0x140151d80
namespace f4m_140151d80 {
// The visitor walked over the registered object types.  src: RTTI
// (??_7ObjectTypeFinder@?A0x19cde8d0@@6B@)
struct ObjectTypeFinder {
    struct Vtable {
        void* slot0;                                                    // 0x00
        int32_t (*visit)(ObjectTypeFinder* finder, void* object);       // 0x08
    };
    Vtable* vtable;   // 0x00
    int32_t type;     // 0x08
    int32_t pad;      // 0x0c
    void* result;     // 0x10
};

extern "C" unsigned char DAT_142c59a38[];
extern unsigned char DAT_1458d36c3;
extern void* DAT_1458d3bf0[0x9f];

// Looks the object type up in the registered type table.  src: reasoned name
void* ObjectType_FindByType(int32_t type)
{
    void* result = 0;
    if (type < 0x7e) {
        ObjectTypeFinder finder;
        finder.vtable = (ObjectTypeFinder::Vtable*)DAT_142c59a38;
        finder.type = type;
        finder.result = result;
        if (DAT_1458d36c3 != 0) {
            int32_t status = 1;
            for (uint32_t i = 0; i < 0x9f; ++i) {
                if (status != 1)
                    break;
                void* object = DAT_1458d3bf0[i];
                if (object != 0)
                    status = finder.vtable->visit(&finder, object);
            }
        }
        result = finder.result;
    }
    return result;
}
}   // namespace f4m_140151d80

// @f4 0x140151e10
namespace f4m_140151e10 {
extern void* DAT_1458d36f0[]; // a global table indexed by a byte

// Reasoned: registers an entry in the global table; returns the registrar.
struct FUN_140151e10_Registrar
{
    FUN_140151e10_Registrar* FUN_140151e10(uint8_t index, void* entry);
};

FUN_140151e10_Registrar* FUN_140151e10_Registrar::FUN_140151e10(uint8_t index, void* entry)
{
    DAT_1458d36f0[index] = entry;
    return this;
}
}   // namespace f4m_140151e10
