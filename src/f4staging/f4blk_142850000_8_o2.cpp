// src/f4staging/f4blk_142850000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x142858050
namespace f4m_142858050 {
namespace BSContainer
{
enum ForEachResult
{
    kContinue = 1,
    kStop = 0
};
}

class NiBound
{
public:
    float Center[3];
    float fRadius;
};

class NiAVObject
{
public:
    uint64_t BaseObjectData[22];
    NiBound WorldBound;
    uint64_t TransformAndParentData[9];
    union
    {
        uint8_t ucFlagsLow;
        uint64_t uiFlags;
    };
};

class BSCullingGroup
{
public:
    void Add(NiAVObject* apObject, const NiBound& arBound, unsigned int auiFlags);
};

extern BSCullingGroup DAT_1467233c0;
extern BSCullingGroup DAT_146723530;

class NiNodeChildArray
{
public:
    void* pVtable;
    NiAVObject** pBase;
    unsigned short usAllocSize;
    unsigned short usSize;
    unsigned short usFilledSize;
    unsigned short usGrowBy;
};

struct DrawWorldFilterFunctor
{
    const bool* pSkipSecondGroup;

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        if ((apChild->ucFlagsLow & 1) == 0)
        {
            unsigned char ucFlag = static_cast<unsigned char>(~(apChild->uiFlags >> 40));
            if (ucFlag & 1)
                DAT_1467233c0.Add(apChild, apChild->WorldBound, 0);
            else if (!*pSkipSecondGroup)
                DAT_146723530.Add(apChild, apChild->WorldBound, 0);
        }
        return BSContainer::kContinue;
    }
};

class NiNode
{
public:
    uint64_t BaseAVObjectData[36];
    NiNodeChildArray m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;

    BSContainer::ForEachResult FUN_142858050(const DrawWorldFilterFunctor& aFunctor) const;
};

// src: PC_PDB_2019 0x142858050
BSContainer::ForEachResult NiNode::FUN_142858050(const DrawWorldFilterFunctor& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; eResult == BSContainer::kContinue && i < m_kChildren.usSize; ++i)
    {
        NiAVObject* pChild = m_kChildren.pBase[i];
        if (pChild)
            eResult = aFunctor(pChild);
    }
    return eResult;
}
}   // namespace f4m_142858050

// @f4 0x1428580f0
namespace f4m_1428580f0 {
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

// A bounding sphere.  src: RTTI (NiBound); layout src: reasoned
struct NiBound {
    float center[3];
    float radius;
};

// The collision object of a scene-graph object.  src: RTTI
class NiCollisionObject;

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound worldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> collisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_e531183cf5a275a93cf716eba281f0df_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_1428580f0(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

// src: RTTI
class BSCullingGroup {
public:
    // BSCullingGroup::Add  // src: modding community (Buffout 4 PDB)
    void FUN_141cccc30(NiAVObject* object, NiBound& bound, uint32_t flags);
};

// _lambda_e531183cf5a275a93cf716eba281f0df_: adds each child to a culling group (its type has no name in C++).
struct AddToGroupE531183c {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        group->FUN_141cccc30(child, child->worldBound, 0);
        return BSContainer::kContinue;
    }

    BSCullingGroup* group;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::FUN_1428580f0<AddToGroupE531183c>(AddToGroupE531183c& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace f4m_1428580f0

// @f4 0x142858160
namespace f4m_142858160 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void FUN_142857f70(void* a, void* b);

class Manager {
public:
    uint8_t pad0[0x1d8];
    uint8_t data;
    uint8_t pad1d9[0x17];
    long lockWord;

    void FUN_142858160(void* value);
};

void Manager::FUN_142858160(void* value)
{
    long* lock = &lockWord;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    FUN_142857f70(&data, value);
    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace f4m_142858160

// @f4 0x1428581f0
namespace f4m_1428581f0 {
namespace BSDeferredDecal
{
    class BSDFDecal;
}

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    unsigned int Add(const T& aValue)
    {
        unsigned int uiCapacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(T));
        if (uiIndex != (unsigned int)-1) {
            ConstructItems<const T&>(uiIndex, 1, aValue);
        }
        return uiIndex;
    }
    bool Insert(unsigned int auiIndex, const T& aValue);
private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

template <class T, class Functor, class Allocator, class Key>
unsigned int FindFirstGreaterThanSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, Functor& arFunctor);

template <class T, class Functor, class Allocator>
unsigned int SortedInsertLast(BSTArray<T, Allocator>& arArray, const T& arValue, Functor& arFunctor);

typedef int DecalCompare(BSDeferredDecal::BSDFDecal*, BSDeferredDecal::BSDFDecal*);

// src: PC_PDB_2019 0x1428581f0
template <>
unsigned int SortedInsertLast<BSDeferredDecal::BSDFDecal*, DecalCompare, BSScrapArrayAllocator>(
    BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>& arArray, BSDeferredDecal::BSDFDecal* const& aValue,
    DecalCompare& arFunctor)
{
    unsigned int uiIndex = FindFirstGreaterThanSorted<BSDeferredDecal::BSDFDecal*, DecalCompare, BSScrapArrayAllocator, BSDeferredDecal::BSDFDecal*>(arArray, aValue, arFunctor);
    if (uiIndex == (unsigned int)-1) {
        return arArray.Add(aValue);
    }
    arArray.Insert(uiIndex, aValue);
    return uiIndex;
}
}   // namespace f4m_1428581f0

// @f4 0x142858290
namespace f4m_142858290 {
// src: PC_PDB_2019 0x142858290
// BSVisit::TraverseScenegraphGeometries<lambda> (BSShader/DrawWorld.cpp): depth-first walk over a scene graph, calling
// the visitor on each geometry until it asks to stop.

class NiNode;
class BSGeometry;

// src: RTTI / vtable layout; fields from PC_PDB_2019 (NiAVObject) (slot 4 IsNode and slot 8 IsGeometry return this in NiNode and BSGeometry)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual BSGeometry* IsGeometry();

    char pad08[0xbc - 0x08];         // NiObjectNET data, transforms, bound centre: not used here
    float m_kWorldBoundRadius;       // bc NiBound m_kWorldBound.m_fRadius
    char padc0[0x108 - 0xc0];
    uint64_t m_uFlags;               // 108 NiTFlags<unsigned __int64, NiAVObject>
};

class BSGeometry : public NiAVObject
{
};

class NiNode : public NiAVObject
{
public:
    char pad120[0x120 - sizeof(NiAVObject)];   // NiNode data before the children, not used here
    void* childrenVtable;       // 120 NiTObjectArray<NiPointer<NiAVObject>>
    NiAVObject** children;      // 128
    uint16_t childrenCapacity;  // 130
    uint16_t childrenSize;      // 132
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    // The DrawWorld.cpp lambda this traversal was instantiated with: flags every geometry (bit 11) and gives it a
    // unit world-bound radius.
    struct DrawWorldGeometryFunctor
    {
        BSVisitControl operator()(BSGeometry* geometry) const
        {
            geometry->m_uFlags |= 0x800;
            geometry->m_kWorldBoundRadius = 1.0f;
            return kContinue;
        }
    };

    // src: modding community (BSVisit::TraverseScenegraphGeometries, depth-first walk calling the functor on each geometry)
    template <class Functor>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* object, const Functor& visitor)
    {
        BSVisitControl result = kContinue;
        if (object) {
            BSGeometry* geometry = object->IsGeometry();
            if (geometry) {
                result = visitor(geometry);
            } else {
                NiNode* node = object->IsNode();
                if (node) {
                    uint32_t count = node->childrenSize;
                    for (uint32_t i = 0; i < count; ++i) {
                        if (result == kStop)
                            break;
                        NiAVObject* child = node->children[i];
                        result = TraverseScenegraphGeometries(child, visitor);
                    }
                }
            }
        }
        return result;
    }

    template BSVisitControl TraverseScenegraphGeometries<DrawWorldGeometryFunctor>(NiAVObject* object, const DrawWorldGeometryFunctor& visitor);
}
}   // namespace f4m_142858290

// @f4 0x142858440
namespace f4m_142858440 {
extern float DAT_145c08e30;
extern float DAT_145c08e34;
extern float DAT_145c08e38;

// The scene-graph objects this traversal walks.  The vtable slots used here are the
// geometry lookup (slot 8) and the node lookup (slot 4); the remaining slots keep
// their ordering so the lookups land on the same entries.
struct NiAVObject {
    virtual NiAVObject* CloneNode() = 0;
    virtual void UnusedVf1() = 0;
    virtual void UnusedVf2() = 0;
    virtual void UnusedVf3() = 0;
    virtual NiAVObject* GetNode() = 0;
    virtual void UnusedVf5() = 0;
    virtual void UnusedVf6() = 0;
    virtual void UnusedVf7() = 0;
    virtual NiAVObject* GetGeometry() = 0;

    char reserved0[0xa0 - 8];
    float worldTranslateX;
    float worldTranslateY;
    float worldTranslateZ;
    char reserved1[0x108 - 0xac];
    uint64_t flags;
    char reserved2[0x128 - 0x110];
    NiAVObject** children;
    char reserved3[0x132 - 0x130];
    uint16_t childCount;
};

namespace BSVisit {

enum BSVisitControl {
    VisitContinue = 0,
    VisitStop = 1
};

struct lambda_a13b353f7d9ceb866cfdb1a8ac317256 {
};

// src: PC_PDB_2019 0x142858440
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject,
                                            const lambda_a13b353f7d9ceb866cfdb1a8ac317256& visitor)
{
    BSVisitControl result = VisitContinue;
    if (apAVObject) {
        NiAVObject* geometry = apAVObject->GetGeometry();
        if (geometry) {
            // Clear the geometry's fade flag and nudge its world translation.
            geometry->flags &= 0xfffffffffffff7ffULL;
            float newZ = DAT_145c08e38 + geometry->worldTranslateZ;
            float newX = DAT_145c08e30 + geometry->worldTranslateX;
            float newY = DAT_145c08e34 + geometry->worldTranslateY;
            geometry->worldTranslateZ = newZ;
            geometry->worldTranslateX = newX;
            geometry->worldTranslateY = newY;
        } else {
            NiAVObject* node = apAVObject->GetNode();
            if (node) {
                uint32_t i = 0;
                uint32_t count = node->childCount;
                for (; i < count; ++i) {
                    if (result == VisitStop)
                        break;
                    NiAVObject** slot = node->children + i;
                    NiAVObject* child = *slot;
                    result = TraverseScenegraphGeometries(child, visitor);
                }
            }
        }
    }
    return result;
}

} // namespace BSVisit
}   // namespace f4m_142858440

// @f4 0x142858550
namespace f4m_142858550 {
struct Point3_142858550 {
    float x, y, z;
    Point3_142858550 operator-(const Point3_142858550& p) const {
        Point3_142858550 r;
        r.x = x - p.x;
        r.y = y - p.y;
        r.z = z - p.z;
        return r;
    }
    Point3_142858550& operator-=(const Point3_142858550& p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
        return *this;
    }
};

extern Point3_142858550 DAT_145c08e30;

struct Node_142858550;
struct Leaf_142858550;

class Object_142858550 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_142858550* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_142858550* AsLeaf();
};

struct Node_142858550 {
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120;
    Object_142858550** children;
    uint16_t capacity;
    uint16_t count;
};

struct Leaf_142858550 {
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098;
    Point3_142858550 translate;
};

int FUN_142858550(Object_142858550* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_142858550* leaf = object->AsLeaf()) {
            leaf->translate = leaf->translate - DAT_145c08e30;
        } else if (Node_142858550* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_142858550* child = node->children[i];
                result = FUN_142858550(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_142858550

// @f4 0x142858650
namespace f4m_142858650 {
// BSVisit::TraverseScenegraphGeometries<<lambda_f68f0bc275c1b350f78baf816925f043> >
// src: PC_PDB_2019 0x142858650
class NiNode;
class BSGeometry;
class BSTriShape;

class NiAVObject
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual NiNode* IsNode();          // slot 4
    virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual void vf09();
    virtual BSTriShape* IsTriShape();  // slot 10
};

class BSGeometry : public NiAVObject
{
public:
    char pad008[0xbc - 0x8];
    float fAlpha;              // +0xbc
    char pad0c0[0x108 - 0xc0];
    unsigned __int64 uiFlags;  // +0x108
};

template <class T> class NiTObjectArray
{
public:
    T* m_pBase;                    // +0x00
    unsigned short m_usMaxSize;    // +0x08
    unsigned short m_usSize;       // +0x0a
    unsigned short m_usESize;      // +0x0c
    unsigned short m_usGrowBy;     // +0x0e
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class NiNode : public NiAVObject
{
public:
    char pad008[0x128 - 0x8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren; // +0x128
};


namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };

template <class F> BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, F& visitor)
{
    BSVisitControl eResult = kContinue;
    if (apAVObject)
    {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry)
        {
            eResult = visitor(pGeometry);
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount && eResult != kStop; ++i)
                    eResult = TraverseScenegraphGeometries(pNode->m_kChildren.GetAt(i), visitor);
            }
        }
    }
    return eResult;
}
}

struct Lambda_142858650
{
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const
    {
        apGeometry->uiFlags |= 0x800;
        apGeometry->fAlpha = 1.0f;
        return BSVisit::kContinue;
    }
};

template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<Lambda_142858650>(NiAVObject*, Lambda_142858650&);
}   // namespace f4m_142858650

// @f4 0x142858720
namespace f4m_142858720 {
class BSDeferredDecal_BSDFDecal;  // BSDeferredDecal::BSDFDecal
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSDeferredDecal::BSDFDecal*>: a BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>.
class BSDeferredDecal_BSDFDecalPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSDeferredDecal_BSDFDecalPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSDeferredDecal_BSDFDecalPtrScrapArray* BSDeferredDecal_BSDFDecalPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(BSDeferredDecal_BSDFDecal*));
    return this;
}
}   // namespace f4m_142858720

// @f4 0x142858790
namespace f4m_142858790 {
class BSDeferredDecal_BSDFDecal;  // BSDeferredDecal::BSDFDecal
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>
class BSDeferredDecal_BSDFDecalPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSDeferredDecal_BSDFDecalPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSDeferredDecal_BSDFDecalPtrScrapBSTArray* BSDeferredDecal_BSDFDecalPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(BSDeferredDecal_BSDFDecal*));
    return this;
}
}   // namespace f4m_142858790

// @f4 0x142858800
namespace f4m_142858800 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_142858800(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_142858800

// @f4 0x142858820
namespace f4m_142858820 {
extern "C" {
void FUN_141b114f0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142858820: construct the array allocator and base, then return it.
void* FUN_142858820(void* array)
{
    FUN_141b114f0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142858820

// @f4 0x142858870
namespace f4m_142858870 {
// src: PC_PDB_2019 0x142858870 (BSShader/DrawWorld.cpp)
// BSGeometryListCullingProcess::BSGeometryListCullingProcess: culling process that collects the visible geometry into
// a flat list with alpha groups.

class NiVisibleArray;
class NiAVObject;
class NiBound;

void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator) throw();   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b10d00(BSTArrayBase* apBase) throw();                 // BSTArrayBase::BSTArrayBase

// A BSTArray<T, BSTArrayHeapAllocator> as its constructor sees it.  src: reasoned name (layout from BSTArray.h)
template <class T>
struct HeapArray142858870
{
    HeapArray142858870()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

// src: PC_PDB_2019 (BSCullingProcess, reduced)
class BSCullingProcess
{
public:
    BSCullingProcess(NiVisibleArray* apVisibleSet) throw();
    virtual ~BSCullingProcess();

    char unk008[0x1A0 - 0x08];
};

// src: PC_PDB_2019 (BSGeometryListCullingProcess)
class BSGeometryListCullingProcess : public BSCullingProcess
{
public:
    BSGeometryListCullingProcess(NiVisibleArray* apVisibleSet);
    virtual ~BSGeometryListCullingProcess();

    void ClearCollectedGeometry() throw();

    HeapArray142858870<NiAVObject*> pObjectA;                 // +0x1A0
    HeapArray142858870<unsigned int> AlphaGroupStartIndexA;   // +0x1B8
    HeapArray142858870<unsigned int> AlphaGroupStopIndexA;    // +0x1D0
    HeapArray142858870<const NiBound*> AlphaGroupBoundA;      // +0x1E8
    HeapArray142858870<bool> AlphaGroupZPrePassA;             // +0x200
    const NiBound* pAlphaGroupBound;                          // +0x218
    int uiAlphaGroupIndex;                                    // +0x220
    bool bAlphaGroupZPrePass;                                 // +0x224
    bool bGroupingAlphas;                                     // +0x225
};

BSGeometryListCullingProcess::BSGeometryListCullingProcess(NiVisibleArray* apVisibleSet)
    : BSCullingProcess(apVisibleSet),
      pAlphaGroupBound(0),
      uiAlphaGroupIndex(0),
      bAlphaGroupZPrePass(true),
      bGroupingAlphas(false)
{
    ClearCollectedGeometry();
}
}   // namespace f4m_142858870

// @f4 0x142858bc0
namespace f4m_142858bc0 {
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

    void FUN_142858bc0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142858bc0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142858bc0

// @f4 0x142858bf0
namespace f4m_142858bf0 {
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

    void FUN_142858bf0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142858bf0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142858bf0

// @f4 0x142858c20
namespace f4m_142858c20 {
struct NiBound;  // NiBound
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NiBound*, BSTArrayHeapAllocator>
struct NiBoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142858c20();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiBoundPtrArray::FUN_142858c20()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142858c20

// @f4 0x142858c60
namespace f4m_142858c60 {
void FUN_142859260(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11790(void*);

void FUN_142858c60(void* apArg1)
{
    FUN_142859260(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11790(apArg1);
}
}   // namespace f4m_142858c60

// @f4 0x142858cf0
namespace f4m_142858cf0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142858cf0(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_142858cf0

// @f4 0x142858d30
namespace f4m_142858d30 {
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
RefCell42a* FUN_142858d30(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_142858d30

// @f4 0x142858db0
namespace f4m_142858db0 {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt0StrideF0(const uint8_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 0xf0;
}
}   // namespace f4m_142858db0

// @f4 0x142858dc0
namespace f4m_142858dc0 {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt0Stride170(const uint8_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 0x170;
}
}   // namespace f4m_142858dc0

// @f4 0x142858dd0
namespace f4m_142858dd0 {
struct UnkObject {
    void* unk00;
};

void* FUN_142858dd0(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142858dd0

// @f4 0x142858de0
namespace f4m_142858de0 {
struct UnkObject {
    void* unk00;
};

void* FUN_142858de0(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142858de0

// @f4 0x142858df0
namespace f4m_142858df0 {
struct UnkObject {
    void* unk00;
};

void* FUN_142858df0(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142858df0

// @f4 0x142858e00
namespace f4m_142858e00 {
struct UnkObject {
    void* unk00;
};

void* FUN_142858e00(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142858e00

// @f4 0x142858e10
namespace f4m_142858e10 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_142858e10(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_142858e10

// @f4 0x142858e20
namespace f4m_142858e20 {
struct Object_142858e20
{
    Object_142858e20& FUN_142858e20();

    uint64_t value; // 0x00
};

// Advances the value by 0x170 and returns the object.
Object_142858e20& Object_142858e20::FUN_142858e20()
{
    value += 0x170;
    return *this;
}
}   // namespace f4m_142858e20

// @f4 0x142858e30
namespace f4m_142858e30 {
// src: PC_PDB_2019 0x14282c700

extern "C" char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* FUN_142858e30(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace f4m_142858e30

// @f4 0x142858fb0
namespace f4m_142858fb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142977b10(void*, int);

void* FUN_142858fb0(void* apArg1, int apArg2)
{
    FUN_142977b10(apArg1, apArg2);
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
}   // namespace f4m_142858fb0
