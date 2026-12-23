// src/f4staging/f4blk_141d00000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <type_traits>

// @f4 0x141d02060
namespace f4m_141d02060 {
struct BSGraphics_Texture;  // BSGraphics::Texture

// BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator>
struct BSGraphics_TexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGraphics_TexturePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d02060

// @f4 0x141d02090
namespace f4m_141d02090 {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSCombinedTriShape_WorldDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d02090

// @f4 0x141d020c0
namespace f4m_141d020c0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern const NiPoint3 DAT_145c08da0;

struct __declspec(align(16)) NiMatrix3 {
    float rows[3][4];
};
struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
    NiTransform() : scale(1.0f) {}
};
struct NiBound {
    NiPoint3 center;
    float radius;
    NiBound() : center(DAT_145c08da0), radius(0.0f) {}
};

class BSCombinedTriShape {
public:
    struct WorldData {
        NiTransform local, world, previousWorld;
        NiBound localBound, worldBound;
        unsigned char remainingData[16];
        WorldData() {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141d020c0
void BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    BSCombinedTriShape::WorldData* next = static_cast<BSCombinedTriShape::WorldData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSCombinedTriShape::WorldData;
}
}   // namespace f4m_141d020c0

// @f4 0x141d02170
namespace f4m_141d02170 {
// Does nothing (an empty override or callback).
void FUN_141d02170()
{
}
}   // namespace f4m_141d02170

// @f4 0x141d02180
namespace f4m_141d02180 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141d02180(void* apArg1)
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
}   // namespace f4m_141d02180

// @f4 0x141d02210
namespace f4m_141d02210 {
class NiRTTI;
class BSCombinedTriShape;
extern const NiRTTI DAT_14609bf50;

// src: RTTI identifies the receiver of FUN_141d02210. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSCombinedTriShape_GetRTTI(const BSCombinedTriShape*)
{
    return &DAT_14609bf50;
}
}   // namespace f4m_141d02210

// @f4 0x141d02220
namespace f4m_141d02220 {
// FUN_141d02220: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_141d02220 {
    void FUN_141d02220(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_141d02220::FUN_141d02220(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 8);
}
}   // namespace f4m_141d02220

// @f4 0x141d02260
namespace f4m_141d02260 {
// FUN_141d02260: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 240-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_141d02260 {
    void FUN_141d02260(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_141d02260::FUN_141d02260(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 240);
}
}   // namespace f4m_141d02260

// @f4 0x141d022a0
namespace f4m_141d022a0 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

// The engine's heap-backed array of physics records.  src: reasoned name
class PhysicsRecordArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10
};

void FUN_141d020c0(PhysicsRecordArray* array, uint32_t first, uint32_t last);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t count, uint32_t itemSize);

bool FUN_141d022a0(PhysicsRecordArray* array, uint32_t capacity, uint32_t size)
{
    uint32_t reserveSize = size;
    if (capacity > size)
        reserveSize = capacity;

    array->base.size = 0;
    HeapAllocatorFunctor allocator(array);
    bool allocated = FUN_141b10d50(&array->base, allocator, reserveSize, 240);
    if (allocated && size)
    {
        FUN_141d020c0(array, 0, size);
        array->base.size = size;
    }
    return allocated;
}
}   // namespace f4m_141d022a0

// @f4 0x141d02330
namespace f4m_141d02330 {
class BSCombinedTriShape;

BSCombinedTriShape* FUN_141d02330(BSCombinedTriShape* self)
{
    return self;
}
}   // namespace f4m_141d02330

// @f4 0x141d02340
namespace f4m_141d02340 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141d02340(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141d02340

// @f4 0x141d02350
namespace f4m_141d02350 {
class MemoryManager;

struct ReferencedResourceStorag141d02350 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141d018d0(ReferencedResourceStorag141d02350* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_141d02350(ReferencedResourceStorag141d02350* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_141d018d0(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_141d02350

// @f4 0x141d023c0
namespace f4m_141d023c0 {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSCombinedTriShape_WorldDataArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 240  /* sizeof(BSCombinedTriShape::WorldData) */);
}
}   // namespace f4m_141d023c0

// @f4 0x141d02420
namespace f4m_141d02420 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_141d01ff0(Object*);

void FUN_141d02420(Object* apThis, unsigned int auiArg1)
{
	if ((unsigned int)auiArg1 != apThis->u8)
	{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u0 = 0;
	}
	apThis->u8 = (unsigned int)auiArg1;
	FUN_141d01ff0(apThis);
	}
}
}   // namespace f4m_141d02420

// @f4 0x141d024a0
namespace f4m_141d024a0 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

class BSCombinedTriShape
{
public:
    // An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
    struct WorldData
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
        uint64_t unkA0;
        uint64_t unkA8;
        uint64_t unkB0;
        uint64_t unkB8;
        uint64_t unkC0;
        uint64_t unkC8;
        uint64_t unkD0;
        uint64_t unkD8;
        uint64_t unkE0;
        uint64_t unkE8;
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x141d024a0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = FUN_141b10ff0(this, newSize, sizeof(T));
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_141d024a0

// @f4 0x141d025e0
namespace f4m_141d025e0 {
// src: PC_PDB_2019 0x141d025e0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142e34ec8[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* FUN_141b0efd0(uint8_t*, uint64_t, uint32_t, bool);
uint8_t* FUN_141b94ee0(uint8_t*);
void FUN_141b0f450(uint8_t*, uint8_t*);

struct Slot32 {
    uint8_t b[32];
    static void* operator new[](size_t sz)
    {
        if (*(uint32_t*)DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
};

struct Slot4 {
    uint8_t b[4];
    static void* operator new[](size_t sz)
    {
        if (*(uint32_t*)DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
};

uint64_t FUN_141d025e0(uint64_t a0, uint32_t a1, uint32_t a2)
{
    uint8_t* r0;
    uint8_t* r1;
    FUN_141b94ee0((uint8_t*)a0);
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x24) = a1;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0) = (uint64_t)DAT_142e34ec8;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x20) = a2;
    r0 = (uint8_t*)new Slot32[a2];
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x10) = (uint64_t)r0;
    r1 = (uint8_t*)new Slot4[a2];
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18) = (uint64_t)r1;
    return a0;
}
}   // namespace f4m_141d025e0

// @f4 0x141d026c0
namespace f4m_141d026c0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};
extern void* DAT_142e34ec8[];
void FUN_141b94ee0(Object* apThis);

Object* FUN_141d026c0(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142e34ec8;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_141d026c0

// @f4 0x141d027a0
namespace f4m_141d027a0 {
struct Record
{
    std::aligned_storage<32, 8>::type payload;
};

struct RecordTable
{
    void* allocator;
    uint32_t count;
    uint32_t capacity;
    Record* records;
    uint32_t* identifiers;

    void FUN_141d027a0(uint32_t index, const Record& record, uint32_t identifier);
};

void RecordTable::FUN_141d027a0(uint32_t index, const Record& record, uint32_t identifier)
{
    memcpy_s(&records[index], sizeof(Record), &record, sizeof(Record));
    identifiers[index] = identifier;
}
}   // namespace f4m_141d027a0

// @f4 0x141d027f0
namespace f4m_141d027f0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_141d027f0
{
    explicit ScopedMemoryContext_141d027f0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141d027f0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class DistantBlockBase_FUN_141b94ee0
{
public:
    DistantBlockBase_FUN_141b94ee0() throw();
    virtual ~DistantBlockBase_FUN_141b94ee0();

    char pad08[0x10 - 0x8];
};

class BSDistantObjectInstanceDataBlock : public DistantBlockBase_FUN_141b94ee0
{
public:
    BSDistantObjectInstanceDataBlock() throw() : a(0), b(0), c(0) {}
    virtual ~BSDistantObjectInstanceDataBlock();

    void* a;
    void* b;
    void* c;
};

class Owner_141d027f0
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25();
    virtual BSDistantObjectInstanceDataBlock* FUN_141d027f0(void* arg);
};

void FUN_141d028d0(Owner_141d027f0* self, BSDistantObjectInstanceDataBlock* block, void* arg) throw();

BSDistantObjectInstanceDataBlock* Owner_141d027f0::FUN_141d027f0(void* arg)
{
    ScopedMemoryContext_141d027f0 scope(0x3b);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x28, 0, false);
    BSDistantObjectInstanceDataBlock* block = memory ? new (memory) BSDistantObjectInstanceDataBlock() : 0;
    FUN_141d028d0(this, block, arg);
    return block;
}
}   // namespace f4m_141d027f0

// @f4 0x141d028d0
namespace f4m_141d028d0 {
// src: PC_PDB_2019 0x141d028d0

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

class NiCloningProcess {
public:
    char pad0[0x10];
};

class NiObject {
public:
    virtual ~NiObject();
    char pad0[8];
    void CopyMembers(NiObject* pkDest, NiCloningProcess& kCloning);
};

class BSDistantObjectInstanceDataBlock : public NiObject {
public:
    void* pData;
    unsigned int* pIDs;
    unsigned int uiInstanceCount;
    unsigned int uiObject;
    void CopyMembers(BSDistantObjectInstanceDataBlock* pkDest, NiCloningProcess& kCloning);
};

class MemoryManager {
public:
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bDebug);
    void Deallocate(void* pMemory, bool bAligned);
protected:
    static void UpdateInitState(char*, unsigned int*);
    friend void BSDistantObjectInstanceDataBlock::CopyMembers(
        BSDistantObjectInstanceDataBlock*, NiCloningProcess&);
};

extern "C" void FUN_141b0f450(char*, unsigned int*);

struct Instance {
    char pad[0x20];
    static void* operator new[](size_t n)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)DAT_1438cc980)->Allocate(n, 0, false);
    }
};

struct InstanceID {
    unsigned int value;
    static void* operator new[](size_t n)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)DAT_1438cc980)->Allocate(n, 0, false);
    }
};

void BSDistantObjectInstanceDataBlock::CopyMembers(
    BSDistantObjectInstanceDataBlock* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);

    void* pData = pkDest->pData;
    if (pData) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(pData, false);
    }

    pkDest->pData = new Instance[uiInstanceCount];
    pkDest->pIDs = (unsigned int*)new InstanceID[uiInstanceCount];
    pkDest->uiInstanceCount = uiInstanceCount;
    pkDest->uiObject = uiObject;
}
}   // namespace f4m_141d028d0

// @f4 0x141d029f0
namespace f4m_141d029f0 {
// src: PC_PDB_2019 0x141d029f0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* FUN_141b0efd0(uint8_t*, uint64_t, uint32_t, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);
void FUN_141b94a40();

struct Slot32 {
    uint8_t b[32];
    static void* operator new[](size_t sz)
    {
        if (*(uint32_t*)DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
};

struct Slot4 {
    uint8_t b[4];
    static void* operator new[](size_t sz)
    {
        if (*(uint32_t*)DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
};

void FUN_141d029f0(uint8_t* self, uint8_t* a1)
{
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint64_t t3;
    uint64_t t4;
    uint64_t r5;
    uint32_t t6;
    uint8_t* r7;
    uint32_t t8;
    uint64_t t9;
    uint64_t t10;
    uint64_t r11;
    uint32_t t12;
    uint8_t* r13;
    uint32_t t14;
    uint64_t t15;
    uint64_t t16;
    uint64_t r17;
    FUN_141b94a40();
    t0 = *(uint64_t*)(a1 + 0x398);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x28))(t0, (self + 0x24), 4);
    *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) + r2);
    t3 = *(uint64_t*)(a1 + 0x398);
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
    r5 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x28))(t3, (self + 0x20), 4);
    *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) + r5);
    t6 = *(uint32_t*)(self + 0x20);
    r7 = (uint8_t*)new Slot32[t6];
    t8 = *(uint32_t*)(self + 0x20);
    *(uint64_t*)(self + 0x10) = (uint64_t)r7;
    t9 = *(uint64_t*)(a1 + 0x398);
    t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t9);
    r11 = ((uint64_t (*)(uint64_t, uint8_t*, uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t10 + 0x28))(t9, r7, ((uint64_t)t8 << (uint8_t)0x5));
    *(uint64_t*)((uint8_t*)(uint8_t*)t9 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t9 + 0x8) + r11);
    t12 = *(uint32_t*)(self + 0x20);
    r13 = (uint8_t*)new Slot4[t12];
    t14 = *(uint32_t*)(self + 0x20);
    *(uint64_t*)(self + 0x18) = (uint64_t)r13;
    t15 = *(uint64_t*)(a1 + 0x398);
    t16 = *(uint64_t*)((uint8_t*)(uint8_t*)t15);
    r17 = ((uint64_t (*)(uint64_t, uint8_t*, uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t16 + 0x28))(t15, r13, ((uint64_t)t14 << (uint8_t)0x2));
    *(uint64_t*)((uint8_t*)(uint8_t*)t15 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t15 + 0x8) + r17);
}
}   // namespace f4m_141d029f0

// @f4 0x141d02b50
namespace f4m_141d02b50 {
void FUN_141b94a50();

void FUN_141d02b50(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141d02b50

// @f4 0x141d02b60
namespace f4m_141d02b60 {
void FUN_141b94a60();

void FUN_141d02b60(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141d02b60

// @f4 0x141d02b70
namespace f4m_141d02b70 {
struct Instance_141d02b70 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
};

struct Record_141d02b70 {
    uint64_t unk00; 
    uint64_t unk08; 
    Instance_141d02b70* pData; 
    uint32_t* pIDs; 
    uint32_t uiInstanceCount; 
    uint32_t uiObject; 
};

class StreamWriter_141d02b70 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual uint64_t unk30(const void* buffer, uint32_t size);

    uint64_t position; 
};

struct Stream_141d02b70 {
    uint64_t unk000; 
    uint64_t unk008; 
    uint64_t unk010; 
    uint64_t unk018; 
    uint64_t unk020; 
    uint64_t unk028; 
    uint64_t unk030; 
    uint64_t unk038; 
    uint64_t unk040; 
    uint64_t unk048; 
    uint64_t unk050; 
    uint64_t unk058; 
    uint64_t unk060; 
    uint64_t unk068; 
    uint64_t unk070; 
    uint64_t unk078; 
    uint64_t unk080; 
    uint64_t unk088; 
    uint64_t unk090; 
    uint64_t unk098; 
    uint64_t unk0a0; 
    uint64_t unk0a8; 
    uint64_t unk0b0; 
    uint64_t unk0b8; 
    uint64_t unk0c0; 
    uint64_t unk0c8; 
    uint64_t unk0d0; 
    uint64_t unk0d8; 
    uint64_t unk0e0; 
    uint64_t unk0e8; 
    uint64_t unk0f0; 
    uint64_t unk0f8; 
    uint64_t unk100; 
    uint64_t unk108; 
    uint64_t unk110; 
    uint64_t unk118; 
    uint64_t unk120; 
    uint64_t unk128; 
    uint64_t unk130; 
    uint64_t unk138; 
    uint64_t unk140; 
    uint64_t unk148; 
    uint64_t unk150; 
    uint64_t unk158; 
    uint64_t unk160; 
    uint64_t unk168; 
    uint64_t unk170; 
    uint64_t unk178; 
    uint64_t unk180; 
    uint64_t unk188; 
    uint64_t unk190; 
    uint64_t unk198; 
    uint64_t unk1a0; 
    uint64_t unk1a8; 
    uint64_t unk1b0; 
    uint64_t unk1b8; 
    uint64_t unk1c0; 
    uint64_t unk1c8; 
    uint64_t unk1d0; 
    uint64_t unk1d8; 
    uint64_t unk1e0; 
    uint64_t unk1e8; 
    uint64_t unk1f0; 
    uint64_t unk1f8; 
    uint64_t unk200; 
    uint64_t unk208; 
    uint64_t unk210; 
    uint64_t unk218; 
    uint64_t unk220; 
    uint64_t unk228; 
    uint64_t unk230; 
    uint64_t unk238; 
    uint64_t unk240; 
    uint64_t unk248; 
    uint64_t unk250; 
    uint64_t unk258; 
    uint64_t unk260; 
    uint64_t unk268; 
    uint64_t unk270; 
    uint64_t unk278; 
    uint64_t unk280; 
    uint64_t unk288; 
    uint64_t unk290; 
    uint64_t unk298; 
    uint64_t unk2a0; 
    uint64_t unk2a8; 
    uint64_t unk2b0; 
    uint64_t unk2b8; 
    uint64_t unk2c0; 
    uint64_t unk2c8; 
    uint64_t unk2d0; 
    uint64_t unk2d8; 
    uint64_t unk2e0; 
    uint64_t unk2e8; 
    uint64_t unk2f0; 
    uint64_t unk2f8; 
    uint64_t unk300; 
    uint64_t unk308; 
    uint64_t unk310; 
    uint64_t unk318; 
    uint64_t unk320; 
    uint64_t unk328; 
    uint64_t unk330; 
    uint64_t unk338; 
    uint64_t unk340; 
    uint64_t unk348; 
    uint64_t unk350; 
    uint64_t unk358; 
    uint64_t unk360; 
    uint64_t unk368; 
    uint64_t unk370; 
    uint64_t unk378; 
    uint64_t unk380; 
    uint64_t unk388; 
    uint64_t unk390; 
    uint64_t unk398; 
    StreamWriter_141d02b70* writer; 
};

static inline void WriteBytes_141d02b70(Stream_141d02b70* stream, const void* buffer, uint32_t size)
{
    StreamWriter_141d02b70* writer = stream->writer;
    writer->position += writer->unk30(buffer, size);
}

template <typename T>
static inline void WriteArray_141d02b70(Stream_141d02b70* stream, Record_141d02b70* record, T* data)
{
    StreamWriter_141d02b70* writer = stream->writer;
    uint64_t count = record->uiInstanceCount;
    writer->position += writer->unk30(data, static_cast<uint32_t>(count * sizeof(T)));
}

void FUN_141b94a80(Record_141d02b70* record, Stream_141d02b70* stream);

// src: PC_PDB_2019 0x141d02b70
void FUN_141d02b70(Record_141d02b70* record, Stream_141d02b70* stream)
{
    FUN_141b94a80(record, stream);
    WriteBytes_141d02b70(stream, &record->uiObject, 4);
    WriteBytes_141d02b70(stream, &record->uiInstanceCount, 4);
    WriteArray_141d02b70(stream, record, record->pData);
    WriteArray_141d02b70(stream, record, record->pIDs);
}
}   // namespace f4m_141d02b70

// @f4 0x141d02c30
namespace f4m_141d02c30 {
void FUN_141b94a90();

void FUN_141d02c30(void)
{
    FUN_141b94a90();
    return;
}
}   // namespace f4m_141d02c30

// @f4 0x141d02d00
namespace f4m_141d02d00 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141d02c40();

void FUN_141d02d00(void)
{
    FUN_141d02c40();
    return;
}
}   // namespace f4m_141d02d00

// @f4 0x141d02d10
namespace f4m_141d02d10 {
class DispatchInterface141d02d10_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};

uint64_t FUN_141d02d10(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141d02d10_13*>(arg1)->Invoke(arg2, (static_cast<uint64_t>(static_cast<uint32_t>(arg3)) << 5));
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace f4m_141d02d10

// @f4 0x141d02d30
namespace f4m_141d02d30 {
class DispatchInterface141d02d30_10 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141d02d30(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141d02d30_10*>(arg1)->Invoke(arg2, (static_cast<uint32_t>(arg3) << 5));
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace f4m_141d02d30

// @f4 0x141d02d50
namespace f4m_141d02d50 {
class DispatchInterface141d02d50_1a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};

uint64_t FUN_141d02d50(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141d02d50_1a*>(value1)->Invoke(arg2, (static_cast<uint64_t>(static_cast<uint32_t>(arg3)) << 5));
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace f4m_141d02d50

// @f4 0x141d02d80
namespace f4m_141d02d80 {
class DispatchInterface141d02d80_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141d02d80(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141d02d80_17*>(value1)->Invoke(arg2, (static_cast<uint32_t>(arg3) << 5));
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace f4m_141d02d80

// @f4 0x141d02db0
namespace f4m_141d02db0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d02700(void*, int);

void* FUN_141d02db0(void* apArg1, int apArg2)
{
    FUN_141d02700(apArg1, apArg2);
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
}   // namespace f4m_141d02db0

// @f4 0x141d02e10
namespace f4m_141d02e10 {
class NiRTTI;
class BSDistantObjectInstanceDataBlock;
extern const NiRTTI DAT_14609bf60;

// src: RTTI identifies the receiver of FUN_141d02e10. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSDistantObjectInstanceDataBlock_GetRTTI(const BSDistantObjectInstanceDataBlock*)
{
    return &DAT_14609bf60;
}
}   // namespace f4m_141d02e10

// @f4 0x141d02e20
namespace f4m_141d02e20 {
struct MemoryManager {
    void *Allocate(uint64_t size, unsigned int alignment, bool inPlace);
};

struct RefCounted {
    uint64_t unk00;
    long refCount;              
};

struct Container {
    RefCounted *owner;          
    void *unk08;                
    void *unk10;                
    void *unk18;                
    void *unk20;                
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(void *lock, void *state);

Container *FUN_141d02e20(Container *self, RefCounted *owner)
{
    self->owner = owner;
    if (owner != 0)
        _InterlockedIncrement(&owner->refCount);

    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    self->unk08 = DAT_1438cc980.Allocate(0xbfff4, 0, false);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void *block = DAT_1438cc980.Allocate(0xffff0, 0, false);
    if (block != 0)
    {
        int count = 0xfffe;
        uint64_t *cursor = (uint64_t *)((uint8_t *)block + 8);
        do
        {
            --count;
            cursor[-1] = 0;
            cursor[0] = 0;
            cursor += 2;
        } while (count >= 0);
    }
    else
    {
        block = 0;
    }
    self->unk10 = block;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    self->unk18 = DAT_1438cc980.Allocate(0x5fffa, 0, false);

    return self;
}
}   // namespace f4m_141d02e20
