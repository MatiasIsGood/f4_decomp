// src/f4staging/f4blk_140240000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140241160
namespace f4m_140241160 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*) throw();

class BSFixedString {
    const char* data;
public:
    ~BSFixedString() throw();
};

extern unsigned DAT_1438cce04;   // the invalid handle value
extern float DAT_1436dbde0;   // default snap point query radius (48)

class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& aRhs) { uiHandle = aRhs.uiHandle; return *this; }
    unsigned uiHandle;
};

class TESObjectREFR;
template<class T> class BSPointerHandle : public BSUntypedPointerHandle {};

class hknpShape : public hkReferencedObject {};
class bhkNPCollisionObject;

namespace BSConnectPoint {
class Parent {
public:
    long refCount;
    BSFixedString ParentName, Name;

    static void operator delete(void* ptr) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(ptr, false);
    }
};
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            delete previous;
    }
    __forceinline void reset() {
        T* previous = pPtr;
        if (previous) {
            pPtr = 0;
            if (_InterlockedDecrement(&previous->refCount) == 0)
                delete previous;
        }
    }
    T* pPtr;
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() throw() {}
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator : BSTArrayIteratorBase {
        iterator(T* apPtr) : pPtr(apPtr) {}
        T& operator*() const { return *pPtr; }
        iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const iterator& aRhs) const { return pPtr != aRhs.pPtr; }
        T* pPtr;
    };
    __forceinline iterator begin() const {
        T* first = 0;
        if (size) first = static_cast<T*>(data);
        return iterator(first);
    }
    __forceinline iterator end() const {
        T* last;
        if (!size) last = 0;
        else last = static_cast<T*>(data) + size;
        return iterator(last);
    }
    __forceinline void DestructItems(unsigned aiStartIndex, unsigned aiCount) {
        T* first = static_cast<T*>(data) + aiStartIndex;
        for (unsigned i = 0; i < aiCount; ++i)
            first[i].~T();
    }
    __forceinline void clear() {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    }
    __forceinline void ClearAndFree() {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
};

namespace Workshop {
struct PlacementItemData {
    void Clear();

    BSPointerHandle<TESObjectREFR> hPlacementItem;
    BSTArray<hknpShape*> DropProxyA;
    BSTArray<bhkNPCollisionObject*> BodyA;
    BSTArray<BSTSmartPointer<BSConnectPoint::Parent> > SnapPointsA;
    BSTSmartPointer<BSConnectPoint::Parent> spRecenterPoint;
    hkAabb DropProxyExtents;
    float SinkDepth;
    float ZOffset;
    float IntersectTolerance;
    float SnapPointQueryRadius;
    float ForwardCastZRot;
    float XYBoundOverride;
    float XBoundMinOverride;
    float XBoundMaxOverride;
    float YBoundMinOverride;
    float YBoundMaxOverride;
    float ZBoundMinOverride;
    float ZBoundMaxOverride;
    unsigned DropProxyIndex;
    bool AnythingIsGround;
    bool ClampUp;
    bool ForwardCast;
    bool Recenter;
    bool IgnoreSimpleIntersection;
    bool AllowUnsupportedStacking;
    bool IsSet;
    bool MustSnap;
    bool StacksWhenSnapped;
};

// src: PC_PDB_2019 0x140241160
void PlacementItemData::Clear() {
    IsSet = false;
    hPlacementItem = BSPointerHandle<TESObjectREFR>();
    SinkDepth = 0.0f;
    ZOffset = 0.0f;
    IntersectTolerance = 0.0f;
    ForwardCastZRot = 0.0f;
    XYBoundOverride = 0.0f;
    XBoundMinOverride = 0.0f;
    XBoundMaxOverride = 0.0f;
    YBoundMinOverride = 0.0f;
    YBoundMaxOverride = 0.0f;
    ZBoundMinOverride = 0.0f;
    ZBoundMaxOverride = 0.0f;
    DropProxyIndex = 0;
    SnapPointQueryRadius = DAT_1436dbde0;
    AnythingIsGround = false;
    ClampUp = false;
    ForwardCast = false;
    Recenter = false;
    IgnoreSimpleIntersection = false;
    AllowUnsupportedStacking = false;
    MustSnap = false;
    StacksWhenSnapped = false;
    spRecenterPoint.reset();
    for (hknpShape* shape : DropProxyA) {
        if (shape)
            shape->removeReference();
    }
    DropProxyA.clear();
    BodyA.clear();
    SnapPointsA.ClearAndFree();
}
}
}   // namespace f4m_140241160

// @f4 0x140241d40
namespace f4m_140241d40 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};
struct NiQuaternion { float w, x, y, z; };
struct BSIntrusiveRefCounted { long refCount; };

namespace BSConnectPoint {
class Parent : public BSIntrusiveRefCounted {
    BSFixedString ParentName, Name;
    NiQuaternion Rot;
    NiPoint3 Pos;
    float fScale;
public:
    static void operator delete(void* ptr) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(ptr, false);
    }
};
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefPolicy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            delete previous;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> ParentPtr;
template<>
// src: PC_PDB_2019 0x140241d40
void BSTArray<ParentPtr, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    ParentPtr* first = static_cast<ParentPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~ParentPtr();
}
}   // namespace f4m_140241d40
