// src/f4staging/f4blk_1424d0000_7_f4_mbstarrayheap-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x1424d75d0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1424d75d0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424d75d0 (function, parameter and local names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout names of the stand-in types; untouched
// ranges are gaps named by their offset)

class BSNavmeshObstacleData;
class NavMesh;
class TESObjectREFR;

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_NM_PATH = 0x4a
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter and Leave with their parameters): the thread's
// memory context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (base, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the dereference and the arrow): the count is the
// object's reference-counted base
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

protected:
    T* m_pObject;
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    const T* operator->() const { return pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: base, the pointer constructor, the destructor, the
// dereference, the arrow and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*pCurrent); }
    T* operator->() const { return const_cast<T*>(pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, begin and end)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() {}

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }
};

// src: PDB 1.10.155 (base, the assignments with their parameters, the size, 0x10; the flag-only kit
// NiPoint3A header carries no assignment from a NiPoint3, so it is written here over the kit's NiPoint3)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    const NiPoint3A& operator=(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
        return *this;
    }
    const NiPoint3A& operator=(const NiPoint3A& arRhs);

    uint8_t unknown00c[0x4]; // 0c
};

// src: PDB 1.10.155 (the assignment with its parameter, members at their offsets, the size, 0x10)
class NiPoint4
{
public:
    const NiPoint4& operator=(const NiPoint4& arRhs)
    {
        float fw = arRhs.v.w;
        float fz = arRhs.v.z;
        float fy = arRhs.v.y;
        float fx = arRhs.v.x;
        v.x = fx;
        v.y = fy;
        v.z = fz;
        v.w = fw;
        return *this;
    }

    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

// src: PDB 1.10.155 (member at its offset, the size, 0x30)
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3]; // 00
};

// src: PDB 1.10.155 (the default constructor, members at their offsets, the size, 0x40)
class NiTransform
{
public:
    NiTransform() { m_fScale = 1.0f; }

    NiMatrix3 m_Rotate;   // 00
    NiPoint3 m_Translate; // 30
    float m_fScale;       // 3c
};

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x10; the flag-only kit TESObjectREFR header
// carries no member list, so the form id accessor is written here with the PDB's member)
class TESObjectREFR
{
public:
    unsigned int GetFormID() const { return iFormID; }

private:
    uint8_t unknown000[0x14]; // 00
    unsigned int iFormID;     // 14
    uint8_t unknown018[0x110 - 0x18]; // 18
};

// src: PDB 1.10.155 (class, members at their offsets and QTimeMS, the size, 0x40)
class BSTimer
{
public:
    unsigned __int64 QTimeMS() const { return uiLastTime; }

    uint8_t unknown000[0x18];          // 00
    unsigned __int64 uiLastTime;       // 18
    uint8_t unknown020[0x40 - 0x20];   // 20
};

// appTimer (src: PDB 1.10.155), a .data global with no name in the shared map
extern BSTimer DAT_145b5b6c0;

// src: PDB 1.10.155 (nested classes, members at their offsets, the sizes, 0x60 and 0x18)
class BSNavmeshMath
{
public:
    class OrientedBoundingBox
    {
    public:
        NiTransform Transform;     // 00
        NiPoint3 MinLocalPos;      // 40
        NiPoint3 MaxLocalPos;      // 4c
        uint8_t unknown058[0x8];   // 58
    };

    class AxisAlignedBoundingBox
    {
    public:
        AxisAlignedBoundingBox(const OrientedBoundingBox& arOrientedBoundingBox);

        NiPoint3 Min; // 00
        NiPoint3 Max; // 0c
    };
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0x150; untouched ranges are gaps named by their offset)
class BSNavmeshObstacleData : public NiRefObject
{
public:
    uint8_t unknown010[0x10];          // 10
    NiPoint3A Center;                  // 20
    uint8_t unknown030[0x40];          // 30
    NiMatrix3 Orientation;             // 70
    uint8_t unknown0a0[0x20];          // a0
    NiPoint3A BoxMin;                  // c0
    NiPoint3A BoxMax;                  // d0
    NiPoint3A aabbMin;                 // e0
    NiPoint3A aabbMax;                 // f0
    uint8_t unknown100[0x150 - 0x100]; // 100
};

// src: PDB 1.10.155 (class, the nested operation record, members at their offsets, the size, 0xa0; untouched ranges
// are gaps named by their offset)
class DynamicNavmesh
{
public:
    struct OperationRecord;

    void UpdateNavmeshTransformsForObject(const TESObjectREFR* const apRef, const NiTransform& arTransform, const unsigned char aLayer);

    struct OperationRecord
    {
        unsigned int uiParentID;     // 00
        unsigned char Layer;         // 04
        uint8_t unknown005[0xb];     // 05
        BSNavmeshMath::OrientedBoundingBox Bounds;                 // 10
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmeshToInject; // 70
        BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;       // 78
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA;        // 90
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spUndercutObstaclesA; // a8
    };

private:
    uint8_t unknown000[0x68]; // 00
    BSTArray<OperationRecord, BSTArrayHeapAllocator> OperationsA; // 68
    uint8_t unknown080[0x8];                                      // 80
    BSSpinLock kUpdateOperationsLock;                             // 88
    uint8_t unknown090[0x8];                                      // 90
    float LastModificationTime;                                   // 98
    bool bNeedsBuild;                                             // 9c
    bool bWaitingForPathManager;                                  // 9d
    uint8_t unknown09e[0x2];                                      // 9e
};

// src: PC_PDB_2019 0x1424d75d0
void DynamicNavmesh::UpdateNavmeshTransformsForObject(const TESObjectREFR* const apRef, const NiTransform& arTransform,
                                                      const unsigned char aLayer)
{
    AutoMemContext memContext(MC_NM_PATH, false, __FILE__, __LINE__);
    const unsigned int uiFormID = apRef->GetFormID(); // the parent form id every record is compared against (the PDB lists no such local)
    BSAutoLock<BSSpinLock> lock(kUpdateOperationsLock);
    for (OperationRecord& operation : OperationsA)
    {
        if (operation.uiParentID == uiFormID)
        {
            operation.Layer = aLayer;
            operation.Bounds.Transform = arTransform;
            for (NiPointer<BSNavmeshObstacleData>& spObstacle : operation.spUndercutObstaclesA)
            {
                BSNavmeshObstacleData* pObstacle = spObstacle; // Q14: the obstacle pointer the bounds setup reads, kept for the bytes (1,199 B with it, 1,202 B without; the PDB lists no such local)
                pObstacle->Orientation = arTransform.m_Rotate;
                pObstacle->Center = arTransform.m_Translate;
                BSNavmeshMath::OrientedBoundingBox obb;
                obb.Transform = arTransform;
                obb.MinLocalPos = pObstacle->BoxMin;
                obb.MaxLocalPos = pObstacle->BoxMax;
                BSNavmeshMath::AxisAlignedBoundingBox aabb(obb);
                spObstacle->aabbMin = aabb.Min;
                spObstacle->aabbMax = aabb.Max;
            }
            LastModificationTime = DAT_145b5b6c0.QTimeMS() * 0.001f;
            bNeedsBuild = true;
        }
    }
}
}   // namespace f4m_1424d75d0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
