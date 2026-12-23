// src/f4staging/f4blk_1408a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_48.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x1408a4200
namespace f4m_1408a4200 {
template <>
class BSTSmallArrayHeapAllocator<384>
{
public:
    __declspec(align(8)) unsigned char ExtendedBuffer[0x188];
};

class CombatDelegateBase
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

template <class T, class Allocator>
class BSTArray;

template <class T, int N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(this->ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(this->ExtendedBuffer + 8) : *reinterpret_cast<T**>(this->ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(this->ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(this->ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1408a4200
template <>
template <>
bool BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48> >::CopyTo<CombatDelegateBase, BSTSmallArrayHeapAllocator<384> >(BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384> >(&arDestArray), uiCapacity, size, sizeof(CombatDelegateBase)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1408a4200

// @f4 0x1408a43c0
namespace f4m_1408a43c0 {
void FUN_1409b3be0(void*);
void FUN_1408a4420(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* FUN_1408a43c0(void* apArg1)
{
    FUN_1409b3be0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &FUN_1408a4420;
    return apArg1;
}
}   // namespace f4m_1408a43c0

// @f4 0x1408a43f0
namespace f4m_1408a43f0 {
void FUN_1409b3be0(void*);
void FUN_1408a4450(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* FUN_1408a43f0(void* apArg1)
{
    FUN_1409b3be0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &FUN_1408a4450;
    return apArg1;
}
}   // namespace f4m_1408a43f0

// @f4 0x1408a4420
namespace f4m_1408a4420 {
extern float DAT_145ac7a08;  // the current game time, in seconds

// src: reasoned name. The part that keeps a time stamp at +0x68 (stored as raw bits).
struct StampedPart {
    char unk00[0x68];
    uint32_t stampBits;  // 68
};

// src: reasoned name. The object found for the owner: its part at +0x48.
struct StampedObject {
    char unk00[0x48];
    StampedPart* part;  // 48
};

StampedObject* FUN_1409b3c20(void* owner);  // the object for the owner

// src: reasoned name (the second parameter is unused). Stamps the owner's object's part with the current game time.
void FUN_1408a4420(void* owner, void* unused)
{
    StampedObject* object = FUN_1409b3c20(owner);
    float now = DAT_145ac7a08;
    object->part->stampBits = *(uint32_t*)&now;
}
}   // namespace f4m_1408a4420

// @f4 0x1408a4450
namespace f4m_1408a4450 {
extern "C" void* FUN_1409b3c20(void* self);
extern "C" void FUN_1411f8bf0(void* a, void* b);
extern "C" void FUN_14089ed70(void* self);

struct Cls_1408a4450 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void FUN_1408a4450(void* self, Cls_1408a4450* arg)
{
    void* r = FUN_1409b3c20(self);
    if (arg->unk14 == 2 && arg->unk10 != 4) {
        FUN_1411f8bf0(arg->unk00, arg->unk08);
        FUN_14089ed70(r);
    }
}
}   // namespace f4m_1408a4450

// @f4 0x1408a4490
namespace f4m_1408a4490 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_1408a4490(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1408a4490

// @f4 0x1408a44e0
namespace f4m_1408a44e0 {
struct Entry_1408a44e0 {
    char pad[0x30];
    uint32_t id;        // 0x30
    uint32_t flags;     // 0x34

    bool IsBit0() const { return (flags >> 0) & 1; }
    bool IsBit1Clear() const { return (~(flags >> 1)) & 1; }
    bool IsBit4() const { return (flags >> 4) & 1; }
    bool IsBit14() const { return (flags >> 14) & 1; }
};

struct Array_1408a44e0 {
    Entry_1408a44e0** data;     // 0x00
    char pad[0x8];
    uint32_t size;              // 0x10
};

int FUN_1408a44e0(Array_1408a44e0* array, const uint32_t* id, uint32_t start) {
    int result = -1;
    for (uint32_t i = start; i < array->size && result == -1; ++i) {
        Entry_1408a44e0* entry = array->data[i];
        if (entry->id == *id) {
            if (entry->IsBit1Clear() && entry->IsBit0() && !entry->IsBit14()) {
                if (!entry->IsBit4())
                    result = i;
            }
        }
    }
    return result;
}
}   // namespace f4m_1408a44e0

// @f4 0x1408a4560
namespace f4m_1408a4560 {
struct Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t id;
    uint32_t flags;

    bool IsEnabled() const { return (flags & 1) != 0; }
    bool IsLive() const { return !((flags >> 1) & 1); }
    bool IsHidden() const { return ((flags >> 4) & 1) != 0; }
    bool IsLocked() const { return ((flags >> 14) & 1) != 0; }
};

struct EntryArray {
    Entry** entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t count;
};

// Returns the index of the first usable entry at or after start whose id matches, or -1.
uint32_t FUN_1408a4560(EntryArray* array, const uint32_t& id, uint32_t start)
{
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = start; i < array->count && found == 0xFFFFFFFF; ++i) {
        Entry* entry = array->entries[i];
        if (entry->id == id && entry->IsLive() && entry->IsEnabled() && !entry->IsLocked() && !entry->IsHidden()) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_1408a4560

// @f4 0x1408a45e0
namespace f4m_1408a45e0 {
struct Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t id;
    uint32_t flags;

    bool IsEnabled() const { return (flags & 1) != 0; }
    bool IsLive() const { return !((flags >> 1) & 1); }
    bool IsHidden() const { return ((flags >> 4) & 1) != 0; }
    bool IsLocked() const { return ((flags >> 14) & 1) != 0; }
};

struct EntryArray {
    Entry** entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t count;
};

// Returns the index of the first usable entry at or after start whose id matches, or -1.
uint32_t FUN_1408a45e0(EntryArray* array, const uint32_t& id, uint32_t start)
{
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = start; i < array->count && found == 0xFFFFFFFF; ++i) {
        Entry* entry = array->entries[i];
        if (entry->id == id && entry->IsLive() && entry->IsEnabled() && !entry->IsLocked() && !entry->IsHidden()) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_1408a45e0

// @f4 0x1408a4660
namespace f4m_1408a4660 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_1408a4660(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1408a4660

// @f4 0x1408a46b0
namespace f4m_1408a46b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_1408a46b0(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1408a46b0

// @f4 0x1408a4700
namespace f4m_1408a4700 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_1408a4700(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1408a4700

// @f4 0x1408a4750
namespace f4m_1408a4750 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_1408a4750(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1408a4750

// @f4 0x1408a47a0
namespace f4m_1408a47a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_1408a47a0(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1408a47a0

// @f4 0x1408a47f0
namespace f4m_1408a47f0 {
class Object_1408a47f0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual uint32_t GetType();         // 0x10

    char pad08[0x18 - 0x8];
    uint64_t id;                        // 0x18
};

struct Array_1408a47f0
{
    Object_1408a47f0** data;            // 0x00
    char pad08[0x10 - 0x8];
    uint32_t size;                      // 0x10
};

// Finds the first object at or after the start index with the id (and, when the type filter is set, the type).
uint32_t FUN_1408a47f0(Array_1408a47f0* array, const uint64_t* id, uint32_t start, const uint32_t* const* type)
{
    uint32_t result = 0xffffffff;
    uint32_t count = array->size;
    for (uint32_t i = start; i < count && result == 0xffffffff; ++i)
    {
        Object_1408a47f0* object = array->data[i];
        if (object->id == *id)
        {
            if (**type == 0 || object->GetType() == **type)
                result = i;
        }
    }
    return result;
}
}   // namespace f4m_1408a47f0

// @f4 0x1408a48e0
namespace f4m_1408a48e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_1408a48e0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1408a48e0

// @f4 0x1408a4930
namespace f4m_1408a4930 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_1408a4930(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1408a4930

// @f4 0x1408a4980
namespace f4m_1408a4980 {
// src: PDB 1.10.155 - Find<CombatDelegateBase, ArrayEqualFunctor, BSTSmallArrayHeapAllocator<48>, CombatDelegateBase>

// src: PDB 1.10.155
struct CombatDelegateBase {
    void* pObjectPtrPointer;
    uint32_t pObjectPtrOffset;
    void* pFunction;
};

// src: PDB 1.10.155
struct SmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    uint32_t padding;
    union {
        CombatDelegateBase Buffer[2];
        CombatDelegateBase* pExternal;
    };
};

// src: PDB 1.10.155
struct CombatDelegateArray {
    SmallArrayCore ExtendedBuffer;
    uint32_t iSize;
};

unsigned int FUN_1408a4980(const CombatDelegateArray* arArray,
                           const CombatDelegateBase* arValue,
                           unsigned int aiStartIndex)
{
    unsigned int iSize = arArray->iSize;
    unsigned int foundIndex = 0xFFFFFFFFu;

    if (aiStartIndex < iSize)
    {
        do
        {
            if (foundIndex != 0xFFFFFFFFu)
                break;

            const SmallArrayCore& core = arArray->ExtendedBuffer;
            const CombatDelegateBase* p_Buffer;
            if ((core.uiUsingInternalBuffer & 0x80000000u) != 0)
                p_Buffer = core.Buffer;
            else
                p_Buffer = core.pExternal;

            const CombatDelegateBase& candidate = p_Buffer[aiStartIndex];
            if (candidate.pObjectPtrPointer == arValue->pObjectPtrPointer &&
                candidate.pObjectPtrOffset == arValue->pObjectPtrOffset &&
                candidate.pFunction == arValue->pFunction)
            {
                foundIndex = aiStartIndex;
            }

            ++aiStartIndex;
        } while (aiStartIndex < iSize);
    }

    return foundIndex;
}
}   // namespace f4m_1408a4980

// @f4 0x1408a4a00
namespace f4m_1408a4a00 {
// src: PC_PDB_2019 0x1408a4a00
// BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>::ForEach of the 1.10.155 symbol set
// (Game/AI/Combat/CombatController.cpp): hands every static obstacle node of the array to the
// combat pathing request as a sphere avoid node.

// The preferred area cost of an obstacle avoid node.  src: PDB 1.10.155
extern float DAT_1437243b0;

// src: PDB 1.10.155 (20 bytes)
struct StaticAvoidNode
{
    enum FLAGS
    {
        OBSTACLE = 0x1
    };

    NiPoint3 Location;      // 0x00
    float fRadius;          // 0x0C
    uint32_t uiFlags;       // 0x10
};

// src: PDB 1.10.155 (36 bytes)
class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_SPHERE = 0x0,
        AVOID_NODE_CYLINDER = 0x1,
        AVOID_NODE_SPHERE_ACTOR = 0x2,
        AVOID_NODE_SPHERE_TARGET = 0x3,
        AVOID_NODE_SPHERE_THREAT = 0x4,
        AVOID_NODE_SPHERE_OBSTACLE = 0x5
    };

    NiPoint3 Point1;            // 0x00
    NiPoint3 Point2;            // 0x0C
    float fRadius;              // 0x18
    float fCost;                // 0x1C
    AVOID_NODE_TYPE eType;      // 0x20
};

// src: PDB 1.10.155 (0x1411edb70)
class CombatPathingRequest
{
public:
    void AddAvoidNode(const BSPathingAvoidNode& arNode);
};

typedef int BSContainer_ForEachResult;
struct SetupPathingRequestFunctor
{
    CombatPathingRequest** apRequest;
    __forceinline void operator()(const NiPoint3& kPoint, float fRadius) const
    {
        BSPathingAvoidNode kAvoidNode;
        kAvoidNode.eType = BSPathingAvoidNode::AVOID_NODE_SPHERE_OBSTACLE;
        kAvoidNode.Point1.x = kPoint.x; kAvoidNode.Point1.y = kPoint.y; kAvoidNode.Point1.z = kPoint.z;
        kAvoidNode.fRadius = fRadius;
        kAvoidNode.fCost = DAT_1437243b0;
        (*apRequest)->AddAvoidNode(kAvoidNode);
    }
};
struct AvoidNodeFunctor
{
    const SetupPathingRequestFunctor* arFunctor;
    __forceinline BSContainer_ForEachResult operator()(const StaticAvoidNode& arNode) const
    {
        if ((arNode.uiFlags & StaticAvoidNode::OBSTACLE) != 0)
            (*arFunctor)(arNode.Location, arNode.fRadius);
        return 1;
    }
};

int FUN_1408a4a00(BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>* aArray, const AvoidNodeFunctor* aFunctor)
{
    StaticAvoidNode* begin;
    if (aArray->size == 0) begin = nullptr; else begin = static_cast<StaticAvoidNode*>(aArray->data);
    StaticAvoidNode* end;
    if (aArray->size == 0) end = nullptr; else end = static_cast<StaticAvoidNode*>(aArray->data) + aArray->size;
    while (begin != end)
    {
        (*aFunctor)(*begin);
        ++begin;
    }
    return 1;
}
}   // namespace f4m_1408a4a00

// @f4 0x1408a4ac0
namespace f4m_1408a4ac0 {
struct Element
{
    uint8_t unknown000[0x38];
};

struct ElementArray
{
    uint8_t unknown000[0x8];
    Element* begin;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct Callback
{
    void* function;
};

struct Visitor
{
    Callback* callback;
};

void FUN_1411ede10(void* function, Element* element);

uint32_t FUN_1408a4ac0(ElementArray* array, Visitor* visitor)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
        FUN_1411ede10(visitor->callback->function, element);
    return 1;
}
}   // namespace f4m_1408a4ac0

// @f4 0x1408a4b20
namespace f4m_1408a4b20 {
// Pathing node element: 72 bytes. // src: PDB 1.10.155
struct BSPathingNode
{
    char reserved[72];
};

// Combat area: its sixth virtual checks a pathing location. // src: PDB 1.10.155
struct CombatArea
{
    virtual void Unused0() {}
    virtual void Unused1() {}
    virtual void Unused2() {}
    virtual void Unused3() {}
    virtual void Unused4() {}
    virtual unsigned char CheckLocation(const BSPathingNode* apLocation, float aRadius) { return 0; }
};

// CombatController, up to the active combat area pointer. // src: PDB 1.10.155
struct CombatController
{
    char reserved[0xf8];
    CombatArea* pActiveCombatArea;
};

// State captured by CheckMovement's lambda. // src: PDB 1.10.155
struct PathingNodeFunctor
{
    const CombatController* pController;
};

// BSTArray<BSPathingNode, BSTArrayHeapAllocator>. // src: PDB 1.10.155
struct PathingNodeArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// BSTArray<BSPathingNode, BSTArrayHeapAllocator>::ForEach<lambda> // src: PDB 1.10.155
int FUN_1408a4b20(PathingNodeArray* aArray, const PathingNodeFunctor* aFunctor)
{
    BSPathingNode* begin;
    if (aArray->size == 0)
        begin = nullptr;
    else
        begin = reinterpret_cast<BSPathingNode*>(aArray->data);

    BSPathingNode* end;
    if (aArray->size == 0)
        end = nullptr;
    else
        end = reinterpret_cast<BSPathingNode*>(aArray->data) + aArray->size;

    if (begin != end)
    {
        int accepted;
        do
        {
            CombatArea* area = aFunctor->pController->pActiveCombatArea;
            accepted = area->CheckLocation(begin, 0.0f) != 0;
            if (accepted != 1)
                break;
            ++begin;
        } while (begin != end);
        return accepted;
    }
    return 1;
}
}   // namespace f4m_1408a4b20

// @f4 0x1408a4bd0
namespace f4m_1408a4bd0 {
// Each element is tested against two values carried by the caller's context.
int FUN_1408a4d10(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_1408a4bd0(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_1408a4d10(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1408a4bd0

// @f4 0x1408a4d10
namespace f4m_1408a4d10 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_1408a4d10(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_1408a4d10(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_1408a4d10

// @f4 0x1408a4f50
namespace f4m_1408a4f50 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A string from the global string pool.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    // BSFixedString::QString  // src: modding community (Buffout 4 PDB)
    const char* FUN_141b41fe0();
    // BSFixedString::operator=  // src: modding community (Buffout 4 PDB)
    BSFixedString& FUN_141b41ed0(BSFixedString& other);

    const char* data;
};

// A combat behavior tree.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (its name at +8)
class CombatBehaviorTree {
public:
    uint64_t pad00;
    BSFixedString name;
};

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveString  // src: modding community (Buffout 4 PDB)
    void FUN_140d09b30(const char* string, uint32_t flags);
};

// A hash table: names to combat behavior trees.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class TreeTable {
public:
    struct Entry {
        BSFixedString key;
        CombatBehaviorTree* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_9d2c03ea0a9d25c86e5aec29f846fd2d_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1408a4f50(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_9d2c03ea0a9d25c86e5aec29f846fd2d_: saves each name with the name of its tree (its type has no name in C++).
struct SaveTreeNames {
    BSContainer::ForEachResult operator()(BSFixedString& name, CombatBehaviorTree*& tree)
    {
        buffer->FUN_140d09b30(name.FUN_141b41fe0(), 0);
        buffer->FUN_140d09b30(tree->name.FUN_141b41fe0(), 0);
        return BSContainer::kContinue;
    }

    BGSSaveGameBuffer*& buffer;
};

// Calls the functor on each used entry until it says to stop.
template <>
void TreeTable::FUN_1408a4f50<SaveTreeNames>(SaveTreeNames& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1408a4f50
