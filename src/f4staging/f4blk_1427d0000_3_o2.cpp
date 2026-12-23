// src/f4staging/f4blk_1427d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1427d3090
namespace f4m_1427d3090 {
struct BSFadeNode_FlattenedGeometryData;  // BSFadeNode::FlattenedGeometryData

// BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>
struct BSFadeNode_FlattenedGeometryDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFadeNode_FlattenedGeometryDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSFadeNode::FlattenedGeometryData) */);
}
}   // namespace f4m_1427d3090

// @f4 0x1427d30d0
namespace f4m_1427d30d0 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class BSFadeNode
{
public:
    // An element of the array; its fields are not identified yet.
    struct FlattenedGeometryData
    {
        uint64_t unk00;
        uint64_t unk08;
        NiPointer<NiRefObject> unk10;
        uint64_t unk18;
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x1427d30d0
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace f4m_1427d30d0

// @f4 0x1427d3150
namespace f4m_1427d3150 {
void FUN_141b11720(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_1427d3150(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_141b11720(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_1427d3150

// @f4 0x1427d3190
namespace f4m_1427d3190 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

extern const NiPoint3 DAT_145c08da0;
class BSGeometry;

class BSFadeNode {
public:
    struct FlattenedGeometryData {
        NiPoint3 center;
        float radius;
        BSGeometry* geometry;
        unsigned flags;

        FlattenedGeometryData() : center(DAT_145c08da0), radius(0.0f), geometry(0), flags(0) {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x1427d3190
void BSTArray<T, Allocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T;
}

template void BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned, unsigned);
}   // namespace f4m_1427d3190

// @f4 0x1427d31f0
namespace f4m_1427d31f0 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class BSGeometry : public NiRefObject {};
class NiBound {
public:
    NiPoint3 center;
    float fRadius;
};

class BSFadeNode {
public:
    struct FlattenedGeometryData {
        NiBound bound;
        NiPointer<BSGeometry> geometry;
        unsigned int flags;
    };
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1427d31f0
void BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSFadeNode::FlattenedGeometryData Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Element();
}
}   // namespace f4m_1427d31f0

// @f4 0x1427d3290
namespace f4m_1427d3290 {
struct NiRTTI;
extern const NiRTTI DAT_146721a10;

class BSFadeNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFadeNode::GetRTTI() const
{
    return &DAT_146721a10;
}
}   // namespace f4m_1427d3290

// @f4 0x1427d32a0
namespace f4m_1427d32a0 {
uint32_t FUN_1427d32a0(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x228);
}
}   // namespace f4m_1427d32a0

// @f4 0x1427d32b0
namespace f4m_1427d32b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int unk18;
};

int FUN_1427d32b0(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1427d32b0

// @f4 0x1427d32c0
namespace f4m_1427d32c0 {
extern "C" float DAT_1438c4e18[];

float FUN_1427d32c0(int32_t index)
{
    float val = DAT_1438c4e18[index];
    return val;
}
}   // namespace f4m_1427d32c0

// @f4 0x1427d32f0
namespace f4m_1427d32f0 {
struct Object_1427d32f0 {
    char pad00[0x108];
    uint64_t flags;  // 108
};

// Bit 51 of the flags at +0x108.
uint32_t FUN_1427d32f0(Object_1427d32f0* object)
{
    return (object->flags >> 51) & 1;
}
}   // namespace f4m_1427d32f0

// @f4 0x1427d3300
namespace f4m_1427d3300 {
struct Object_1427d3300 {
    char pad00[0x108];
    uint64_t flags;  // 108
};

// Bit 32 of the flags at +0x108.
uint32_t FUN_1427d3300(Object_1427d3300* object)
{
    return (object->flags >> 32) & 1;
}
}   // namespace f4m_1427d3300

// @f4 0x1427d3310
namespace f4m_1427d3310 {
// mov eax, dword ptr [rip -> DAT_1438c4ea0]. // src: reasoned name

extern "C" { extern int DAT_1438c4ea0; }

int FUN_1427d3310(void)
{
    return DAT_1438c4ea0;
}
}   // namespace f4m_1427d3310

// @f4 0x1427d3320
namespace f4m_1427d3320 {
struct Object_1427d3320 {
    char pad00[0x108];
    uint64_t flags;  // 108
};

// Bit 33 of the flags at +0x108.
uint32_t FUN_1427d3320(Object_1427d3320* object)
{
    return (object->flags >> 33) & 1;
}
}   // namespace f4m_1427d3320

// @f4 0x1427d3330
namespace f4m_1427d3330 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    int unk14;
};

int FUN_1427d3330(UnkObject* self) {
    return self->unk14;
}
}   // namespace f4m_1427d3330

// @f4 0x1427d3750
namespace f4m_1427d3750 {
struct RefCountedObject
{
    virtual void vf0();
    virtual void* vf1();
    long refCount;
};

struct FlattenedGeometryData
{
    uint8_t pad0[0x10];
    RefCountedObject* spGeometry;
    uint64_t m18;
};

extern "C" bool FUN_141b10ff0(void*, uint32_t, uint32_t);
extern "C" bool FUN_141b11070(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
extern "C" void FUN_1427d3190(void*, uint32_t, uint32_t);
extern "C" void FUN_1427d31f0(void*, uint32_t, uint32_t);

class BSTArray_FlattenedGeometryData : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool FUN_1427d3750(uint32_t aiNewSize);
};

bool BSTArray_FlattenedGeometryData::FUN_1427d3750(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        if (data != nullptr)
        {
            if (size != 0)
            {
                FlattenedGeometryData* entry = (FlattenedGeometryData*)data;
                uint64_t count = size;
                do
                {
                    RefCountedObject* obj = entry->spGeometry;
                    if (obj != nullptr)
                    {
                        long newCount = _InterlockedDecrement(&obj->refCount);
                        if (newCount == 0)
                        {
                            obj->vf1();
                        }
                    }
                    entry++;
                    count--;
                } while (count != 0);
            }
            size = 0;
        }
    }
    else
    {
        uint32_t oldSize = size;
        if (aiNewSize == oldSize)
        {
            result = true;
        }
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
            {
                result = FUN_141b10ff0(this, aiNewSize, 0x20);
            }
            else
            {
                result = FUN_141b11070(this, aiNewSize, oldSize, 0, 0, 0x20);
            }
            if (result)
            {
                FUN_1427d3190(this, size, aiNewSize - size);
            }
        }
        else if (aiNewSize < oldSize)
        {
            FUN_1427d31f0(this, aiNewSize, oldSize - aiNewSize);
        }
        else
        {
            FUN_1427d3190(this, oldSize, aiNewSize - oldSize);
        }
    }
    if (result)
    {
        size = aiNewSize;
    }
    return result;
}
}   // namespace f4m_1427d3750

// @f4 0x1427d38b0
namespace f4m_1427d38b0 {
class MemoryManager;
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiCloningProcess;

// src: RTTI (.?AVBSLeafAnimNode@@); the fields this function copies
struct BSLeafAnimNodeCloneView {
    uint8_t unk00[8];
};

void* FUN_1427d3a10(void* memory);   // the constructor; returns the object
void FUN_1427d0450(BSLeafAnimNodeCloneView* object, BSLeafAnimNodeCloneView* clone, NiCloningProcess& process);  // copies the members

// src: RTTI (slot 26 of BSLeafAnimNode's vtable) and Gamebryo (CreateClone): a new BSLeafAnimNode on the engine heap (0x1e0 bytes, 16-byte aligned) with the base members copied.
BSLeafAnimNodeCloneView* CreateClone(BSLeafAnimNodeCloneView* object, NiCloningProcess& process)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x1e0, 0x10, true);
    BSLeafAnimNodeCloneView* clone = memory ? static_cast<BSLeafAnimNodeCloneView*>(FUN_1427d3a10(memory)) : 0;
    FUN_1427d0450(object, clone, process);
    return clone;
}
}   // namespace f4m_1427d38b0

// @f4 0x1427d3940
namespace f4m_1427d3940 {
void FUN_1427d0450();

void FUN_1427d3940(void)
{
    FUN_1427d0450();
    return;
}
}   // namespace f4m_1427d3940

// @f4 0x1427d3950
namespace f4m_1427d3950 {
void FUN_141b98560();

void FUN_1427d3950(void)
{
    FUN_141b98560();
    return;
}
}   // namespace f4m_1427d3950

// @f4 0x1427d3960
namespace f4m_1427d3960 {
void FUN_141b985b0();

void FUN_1427d3960(void)
{
    FUN_141b985b0();
    return;
}
}   // namespace f4m_1427d3960

// @f4 0x1427d3970
namespace f4m_1427d3970 {
unsigned char FUN_141b98650();

bool FUN_1427d3970()
{
    unsigned char result = FUN_141b98650();
    return result != 0;
}
}   // namespace f4m_1427d3970

// @f4 0x1427d3990
namespace f4m_1427d3990 {
void FUN_141b986e0();

void FUN_1427d3990(void)
{
    FUN_141b986e0();
    return;
}
}   // namespace f4m_1427d3990

// @f4 0x1427d39a0
namespace f4m_1427d39a0 {
void FUN_141b98770();

void FUN_1427d39a0(void)
{
    FUN_141b98770();
    return;
}
}   // namespace f4m_1427d39a0

// @f4 0x1427d39b0
namespace f4m_1427d39b0 {
struct MemoryManager;
class BSLeafAnimNode;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BSLeafAnimNode* FUN_1427d3a10(BSLeafAnimNode* node);

BSLeafAnimNode* FUN_1427d39b0()
{
    const size_t nodeSize = 0x1e0;
    const uint32_t nodeAlignment = 16;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    BSLeafAnimNode* node = static_cast<BSLeafAnimNode*>(
        FUN_141b0efd0(&DAT_1438cc980, nodeSize, nodeAlignment, true));
    if (node)
        node = FUN_1427d3a10(node);
    return node;
}
}   // namespace f4m_1427d39b0

// @f4 0x1427d3a10
namespace f4m_1427d3a10 {
extern "C" void FUN_1427d04c0(void* self);
extern "C" float FUN_141b12f80();
extern "C" void* DAT_143086328;
extern "C" float DAT_1438c4fe0;
extern "C" float DAT_1438c4ff8;

struct BSLeafAnimNode_1427d3a10 {
    void* vtable;
    uint8_t unk08[0x1b8];
    uint32_t unk1c0;
    float f1c4;
    float f1c8;
    float f1cc;
    uint32_t unk1d0;
};

extern "C" BSLeafAnimNode_1427d3a10* FUN_1427d3a10(BSLeafAnimNode_1427d3a10* self)
{
    FUN_1427d04c0(self);
    self->vtable = &DAT_143086328;
    self->unk1c0 = 0;
    self->f1c4 = DAT_1438c4fe0;
    self->f1c8 = DAT_1438c4ff8;
    self->unk1d0 = 0;
    float f = FUN_141b12f80();
    self->f1cc = f;
    return self;
}
}   // namespace f4m_1427d3a10

// @f4 0x1427d3a80
namespace f4m_1427d3a80 {
extern "C" void FUN_1427d0560(void* self);
extern "C" float FUN_141b12f80();
extern "C" void* DAT_143086328;
extern "C" float DAT_1438c4fe0;
extern "C" float DAT_1438c4ff8;

struct BSLeafAnimNode_1427d3a10 {
    void* vtable;
    uint8_t unk08[0x1b8];
    uint32_t unk1c0;
    float f1c4;
    float f1c8;
    float f1cc;
    uint32_t unk1d0;
};

extern "C" BSLeafAnimNode_1427d3a10* FUN_1427d3a80(BSLeafAnimNode_1427d3a10* self)
{
    FUN_1427d0560(self);
    self->vtable = &DAT_143086328;
    self->unk1c0 = 0;
    self->f1c4 = DAT_1438c4fe0;
    self->f1c8 = DAT_1438c4ff8;
    self->unk1d0 = 0;
    float f = FUN_141b12f80();
    self->f1cc = f;
    return self;
}
}   // namespace f4m_1427d3a80

// @f4 0x1427d3af0
namespace f4m_1427d3af0 {
struct DispatchObject1427d3af0 { const void* dispatch; };
extern const char DAT_143086328[];
void FUN_1427d0a00(DispatchObject1427d3af0* self);

void FUN_1427d3af0(DispatchObject1427d3af0* self)
{
    self->dispatch = DAT_143086328;
    FUN_1427d0a00(self);
}
}   // namespace f4m_1427d3af0

// @f4 0x1427d3b10
namespace f4m_1427d3b10 {
// src: modding community (NiPoint3, NiBound: center and radius)
struct LeafAnimPoint3 {
    float x;
    float y;
    float z;
};

struct LeafAnimBound {
    LeafAnimPoint3 center;
    float radius;
};

// src: reasoned layout from this function: the camera (world position at +0xA0, a radius at +0x194)
struct LeafAnimCamera {
    uint8_t unk000[0xa0];
    LeafAnimPoint3 worldPosition;  // A0
    uint8_t unk0AC[0x194 - 0xac];
    float radius;  // 194
};

// src: modding community (NiUpdateData-style argument: its camera at +0x18, a flag at +0x11C)
struct LeafAnimUpdateData {
    uint8_t unk000[0x18];
    LeafAnimCamera* camera;  // 18
    uint8_t unk020[0x11c - 0x20];
    bool animate;            // 11C
};

extern bool DAT_1438c4e44;  // leaf animation enabled
extern int DAT_1438c4e6c;   // the value the node takes after an update

// src: RTTI (.?AVBSLeafAnimNode@@, a NiNode); fields from this function
struct LeafAnimNodeView {
    uint8_t unk000[0x1b0];
    int unk1B0;  // 1B0
};

void FUN_1427d2710(LeafAnimNodeView* node, const LeafAnimBound* bound, float* amount);  // how strongly the camera affects the node
void FUN_1427d1660(LeafAnimNodeView* node, float amount);                             // applies it
void FUN_1427d0ba0(LeafAnimNodeView* node, LeafAnimUpdateData* data);         // the base class's version of this slot

// src: RTTI (slot 57 of BSLeafAnimNode's vtable); the function's name is not known. When leaf animation is on and
// the update asks for it, feeds the camera's position and radius to the node's animation, then runs the base slot.
void FUN_1427d3b10(LeafAnimNodeView* node, LeafAnimUpdateData* data)
{
    if (DAT_1438c4e44 && data->animate) {
        LeafAnimCamera* camera = data->camera;
        float amount = 0.0f;
        LeafAnimBound bound;
        bound.center = camera->worldPosition;
        bound.radius = camera->radius;
        FUN_1427d2710(node, &bound, &amount);
        FUN_1427d1660(node, amount);
        node->unk1B0 = DAT_1438c4e6c;
    }
    FUN_1427d0ba0(node, data);
}
}   // namespace f4m_1427d3b10

// @f4 0x1427d3bc0
namespace f4m_1427d3bc0 {
extern float DAT_1438c4fd0;
struct Object_1427d3bc0 {
    char pad00[0x1c4];
    float value;  // 1C4
};

// The value at +0x1c4 scaled by the global at 0x1438c4fd0.
float FUN_1427d3bc0(Object_1427d3bc0* object)
{
    return DAT_1438c4fd0 * object->value;
}
}   // namespace f4m_1427d3bc0

// @f4 0x1427d3be0
namespace f4m_1427d3be0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_1427d3a10(void* object);

void FUN_1427d3be0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* slot = DAT_1438cc980.Allocate(0x1e0, 0x10, true);
    if (slot != NULL)
        FUN_1427d3a10(slot);
}
}   // namespace f4m_1427d3be0

// @f4 0x1427d3c30
namespace f4m_1427d3c30 {
extern const void* const DAT_143086328[];
void FUN_1427d0a00(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSLeafAnimNode; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSLeafAnimNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143086328;
    FUN_1427d0a00(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_1427d3c30

// @f4 0x1427d3c90
namespace f4m_1427d3c90 {
struct NiRTTI;
extern const NiRTTI DAT_146721a38;

class BSLeafAnimNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSLeafAnimNode::GetRTTI() const
{
    return &DAT_146721a38;
}
}   // namespace f4m_1427d3c90

// @f4 0x1427d3ca0
namespace f4m_1427d3ca0 {
class BSLeafAnimNode;

BSLeafAnimNode* FUN_1427d3ca0(BSLeafAnimNode* self)
{
    return self;
}
}   // namespace f4m_1427d3ca0

// @f4 0x1427d3cb0
namespace f4m_1427d3cb0 {
class BSLeafAnimNode;

BSLeafAnimNode* FUN_1427d3cb0(BSLeafAnimNode* self)
{
    return self;
}
}   // namespace f4m_1427d3cb0

// @f4 0x1427d3cc0
namespace f4m_1427d3cc0 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void FUN_141b0f450(MemoryManager*,int*);
struct Clone;
struct ArrayState {void* field0;void* field8;void* field10;void FUN_1427d47e0(ArrayState*);};
struct Object {
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
void* field198;
void* field1a0;
void* field1a8;
void* field1b0;
void* field1b8;
void* field1c0;
void* field1c8;
void* field1d0;
void* field1d8;
int field1e0,field1e4,field1e8,field1ec;ArrayState first,second;Object* FUN_1427d4230();void FUN_1427d3940(Object*,Clone*);Object* FUN_1427d3cc0(Clone*);};
Object* Object::FUN_1427d3cc0(Clone* clone){if(DAT_1438cce00!=2)FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);Object* result=(Object*)DAT_1438cc980.Allocate(sizeof(Object),16,true);if(result)result=result->FUN_1427d4230();else result=0;FUN_1427d3940(result,clone);first.FUN_1427d47e0(&result->first);second.FUN_1427d47e0(&result->second);result->field1e0=field1e0;result->field1e4=field1e4;result->field1e8=field1e8;return result;}
}   // namespace f4m_1427d3cc0

// @f4 0x1427d3d90
namespace f4m_1427d3d90 {
// Copy the base subobject, the two trailing arrays and the three scalar fields.

void FUN_1427d3940(char* a, char* b);
void FUN_1427d47e0(char* a, char* b);

void FUN_1427d3d90(char* self, char* other)
{
    FUN_1427d3940(self, other);
    FUN_1427d47e0(self + 0x1f0, other + 0x1f0);
    FUN_1427d47e0(self + 0x208, other + 0x208);

    int* s = (int*)(self + 0x1e0);
    int* o = (int*)(other + 0x1e0);
    o[0] = s[0];
    o[1] = s[1];
    o[2] = s[2];
}
}   // namespace f4m_1427d3d90

// @f4 0x1427d3e00
namespace f4m_1427d3e00 {
class NiStream;

class StreamBuffer
{
public:
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual uint64_t Read(void* dst, uint32_t size) = 0;

    uint64_t position; // +0x08
};

class NiStream
{
public:
    void ReadLinkID();

    char pad00[0x398];
    StreamBuffer* buffer; // +0x398
};

extern "C" bool FUN_141b10ff0(BSTArrayHeapAllocator* self, uint32_t count, uint32_t itemSize);
extern "C" bool FUN_141b11070(BSTArrayHeapAllocator* self, uint32_t minCount, uint32_t frontCount,
    uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTreeNodeArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize)
    {
        bool result = true;
        if (newSize == 0) {
            if (this->data)
                size = 0;
        } else if (newSize != size) {
            if (newSize > this->capacity) {
                if (this->capacity == 0)
                    result = FUN_141b10ff0(this, newSize, sizeof(T));
                else
                    result = FUN_141b11070(this, newSize, size, 0, 0, sizeof(T));
                if (!result)
                    return false;
            }
        }
        size = newSize;
        return result;
    }
};

class BSLeafAnimNode
{
public:
    virtual void LoadBinary(NiStream& stream);

    char pad08[0x1e0];
};

class BSTreeNode : public BSLeafAnimNode
{
public:
    virtual void LoadBinary(NiStream& stream);

    uint32_t field1e8;
    BSTreeNodeArray<uint64_t, BSTArrayHeapAllocator> childArray;  // +0x1f0
    BSTreeNodeArray<uint64_t, BSTArrayHeapAllocator> extraArray;  // +0x208
};

// src: PC_PDB_2019 0x1427d3e00
void BSTreeNode::LoadBinary(NiStream& stream)
{
    BSLeafAnimNode::LoadBinary(stream);

    int count;
    StreamBuffer* buf = stream.buffer;
    buf->position += buf->Read(&count, sizeof(count));
    for (int i = 0; i < count; ++i)
        stream.ReadLinkID();
    childArray.SetSize(count);

    buf = stream.buffer;
    buf->position += buf->Read(&count, sizeof(count));
    for (int i = 0; i < count; ++i)
        stream.ReadLinkID();
    extraArray.SetSize(count);
    field1e8 = count;
}
}   // namespace f4m_1427d3e00

// @f4 0x1427d3f80
namespace f4m_1427d3f80 {
class NiStream;
class NiObject;
NiObject* FUN_141bba1a0(NiStream& stream);  // NiStream::GetObjectFromLinkID

// src: RTTI (.?AVBSTreeNode@@, a BSLeafAnimNode); its two bone lists, filled from link IDs
struct TreeNodeLinkView {
    uint8_t unk000[0x1f0];
    NiObject** bones1;       // 1F0
    void* unk1F8;
    uint32_t bones1Count;    // 200
    uint32_t unk204;
    NiObject** bones2;       // 208
    void* unk210;
    uint32_t bones2Count;    // 218
};

void FUN_1427d3960(TreeNodeLinkView* node, NiStream& stream);  // the base node's LinkObject

// src: modding community (NiObject::LinkObject, slot 28, overridden by BSTreeNode) and RTTI. Links the base node, then
// resolves both bone lists from the stream's link IDs.
void LinkObject(TreeNodeLinkView* node, NiStream& stream)
{
    FUN_1427d3960(node, stream);
    unsigned int i = 0;
    while (i < node->bones1Count) {
        NiObject** bones = node->bones1;
        bones[i++] = FUN_141bba1a0(stream);
    }
    for (unsigned int j = 0; j < node->bones2Count; ++j) {
        NiObject** bones = node->bones2;
        bones[j] = FUN_141bba1a0(stream);
    }
}
}   // namespace f4m_1427d3f80
