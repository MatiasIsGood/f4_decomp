// src/f4staging/f4blk_1416e0000_b_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include <new>

// @f4 0x1416ebe00
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_1416ebe00 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiBinaryStream: vtable, then the absolute position at 0x08)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);    // slot 5 (+0x28)
    virtual unsigned __int64 DoWrite(const void* apBuffer, unsigned __int64 auiBytes);   // slot 6 (+0x30)

    // src: PC_PDB_2019 (NiBinaryStream::Read, kept copy 0x140135ec0)
    void Read(void* apBuffer, unsigned __int64 auiBytes) { m_uiAbsoluteCurrentPos += DoRead(apBuffer, auiBytes); }

    unsigned __int64 m_uiAbsoluteCurrentPos;   // 0x08
};

// src: PC_PDB_2019 (NiBinaryStreamLoad<T>, kept copy 0x141614360)
template <class T>
inline void NiBinaryStreamLoad(NiBinaryStream& binstream, T* value, unsigned int uiNumEls)
{
    binstream.Read(value, uiNumEls * sizeof(T));
}

// src: PC_PDB_2019 (NiStreamLoadBinary<T>)
template <class T>
inline void NiStreamLoadBinary(NiBinaryStream& binstream, T& value)
{
    NiBinaryStreamLoad(binstream, &value, 1);
}

class AnimationSpeedContour;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount)); }
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther)
    {
        T* pObject = arOther.pPtr;
        pPtr = pObject;
        if (pObject)
            RefManager<T>::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pPtr;
        if (pOld != apObject)
        {
            if (apObject)
                RefManager<T>::Acquire(apObject);
            pPtr = apObject;
            if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
        return *this;
    }

    T* pPtr;
};

struct AnimationSpeedBin;

// src: PC_PDB_2019 (AnimationSpeedContour: vtable, the intrusive count at 0x08, then its data)
class AnimationSpeedContour
{
public:
    virtual ~AnimationSpeedContour();
    virtual void unresolved_vfunc_1() = 0;
    virtual void unresolved_vfunc_2() = 0;
    virtual void FinishLoading(BSTArray<AnimationSpeedBin, BSTArrayHeapAllocator>* apMinA, BSTArray<AnimationSpeedBin, BSTArrayHeapAllocator>* apMaxA);   // slot 3
    virtual void unresolved_vfunc_4();
    virtual void LoadData(NiBinaryStream& arStream, unsigned int auiStreamVersionC);   // slot 5

    static bool LoadBinary(NiBinaryStream& arStream, unsigned int auiStreamVersionC, BSTSmartPointer<AnimationSpeedContour>& arspContour);

    unsigned int uiRefCount;                                           // 0x08
    BSTArray<AnimationSpeedBin, BSTArrayHeapAllocator> DirectionMinA;  // 0x10
    BSTArray<AnimationSpeedBin, BSTArrayHeapAllocator> DirectionMaxA;  // 0x28
    BSFixedString EventToReachNode;                                    // 0x40
    BSFixedString StateVariableToSet;                                  // 0x48
    int iStateToSet;                                                   // 0x50
    float fMoveStopDistanceSpeedFactor;                                // 0x54
};

// src: PC_PDB_2019 (IBSTCreator<AnimationSpeedContour>)
struct IBSTCreator_AnimationSpeedContour
{
    virtual ~IBSTCreator_AnimationSpeedContour();
    virtual AnimationSpeedContour* Create() const;   // slot 1
};

// The factory manager's creator table: one entry per registered contour type.
struct ContourCreatorEntry
{
    BSFixedString Key;                                        // 0x00
    const IBSTCreator_AnimationSpeedContour* pCreator;        // 0x08
    ContourCreatorEntry* pNext;                               // 0x10
};

// src: PC_PDB_2019 (BSTFactoryManager<BSFixedString,IBSTCreator<AnimationSpeedContour>,32,BSTSingletonImplicit>, the creator table)
struct ContourFactoryManager
{
    unsigned int uiUnknown00;                 // 0x000
    unsigned int uiUnknown04;                 // 0x004
    unsigned int uiUnknown08;                 // 0x008
    unsigned int uiCapacity;                  // 0x00c
    unsigned int uiUnknown10;                 // 0x010
    unsigned int uiUnknown14;                 // 0x014
    ContourCreatorEntry* pSentinel;           // 0x018
    char cUnknown020[0x300];                  // 0x020
    ContourCreatorEntry* pEntries;            // 0x320
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance
ContourFactoryManager& FUN_1416ee690();

namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiStart);
}

// LoadStringHelper<BSFixedString> (anonymous namespace, same source file)
void FUN_1416eced0(NiBinaryStream& arStream, BSFixedString& arString);

typedef BSTArray<BSTSmartPointer<AnimationSpeedContour>, BSTArrayHeapAllocator> ContourArray;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct HeapAllocatorFunctor
{
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArray::Clear: destroys the items and keeps the buffer.
inline void ClearContours(ContourArray& arArray)
{
    if (arArray.data)
    {
        BSTSmartPointer<AnimationSpeedContour>* pItems = static_cast<BSTSmartPointer<AnimationSpeedContour>*>(arArray.data);
        uint32_t uiSize = arArray.size;
        for (uint32_t i = 0; i < uiSize; ++i)
            pItems[i].~BSTSmartPointer();
        arArray.size = 0;
    }
}

// BSTArray::SetAllocSize through the array's own functor.
inline bool ReserveContours(ContourArray& arArray, uint32_t auiCount)
{
    HeapAllocatorFunctor kFunctor;
    kFunctor.vtable = DAT_142c4a948;
    kFunctor.allocator = &arArray;
    return arArray.SetAllocSize(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(kFunctor), arArray.capacity, auiCount, sizeof(BSTSmartPointer<AnimationSpeedContour>));
}

// BSTArray::Add.
inline uint32_t AddContour(ContourArray& arArray, const BSTSmartPointer<AnimationSpeedContour>& arItem)
{
    HeapAllocatorFunctor kFunctor;
    kFunctor.vtable = DAT_142c4a948;
    kFunctor.allocator = &arArray;
    uint32_t uiCapacity = arArray.capacity;
    uint32_t uiIndex = arArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(kFunctor), uiCapacity, sizeof(BSTSmartPointer<AnimationSpeedContour>));
    kFunctor.vtable = DAT_142c496c8;
    if (uiIndex != 0xffffffff)
        ::new (&static_cast<BSTSmartPointer<AnimationSpeedContour>*>(arArray.data)[uiIndex]) BSTSmartPointer<AnimationSpeedContour>(arItem);
    return uiIndex;
}

namespace SaveLoadBinaryHelpers
{
bool LoadContourArray(NiBinaryStream& arStream, unsigned int auiStreamVersionC, ContourArray& arContourA);
}

// src: PC_PDB_2019 0x1416eb8a0 (AnimationSpeedContour::LoadBinary, same source file)
bool AnimationSpeedContour::LoadBinary(NiBinaryStream& arStream, unsigned int auiStreamVersionC, BSTSmartPointer<AnimationSpeedContour>& arspContour)
{
    BSFixedString kTypeName;
    unsigned char cLength = 0;
    NiStreamLoadBinary(arStream, cLength);
    if (!cLength)
    {
        kTypeName = "";
    }
    else
    {
        MemoryManager::AutoScrapBuffer kBuffer(cLength, 8);
        char* pName = static_cast<char*>(kBuffer.pPtr);
        NiBinaryStreamLoad(arStream, pName, cLength);
        kTypeName = pName;
    }

    AnimationSpeedContour* pContour = 0;
    ContourFactoryManager& kManager = FUN_1416ee690();
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(kTypeName.pData), 0);
    if (kManager.pEntries)
    {
        ContourCreatorEntry* pEntry = &kManager.pEntries[uiCRC & (kManager.uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            while (pEntry->Key.pData != kTypeName.pData)
            {
                pEntry = pEntry->pNext;
                if (!pEntry || pEntry == kManager.pSentinel)
                {
                    pEntry = 0;
                    break;
                }
            }
            if (pEntry && pEntry->pCreator)
                pContour = pEntry->pCreator->Create();
        }
    }
    arspContour = pContour;

    if (arspContour.pPtr)
    {
        arspContour.pPtr->LoadData(arStream, auiStreamVersionC);
        if (auiStreamVersionC >= 4)
        {
            FUN_1416eced0(arStream, arspContour.pPtr->EventToReachNode);
            FUN_1416eced0(arStream, arspContour.pPtr->StateVariableToSet);
            NiStreamLoadBinary(arStream, arspContour.pPtr->iStateToSet);
        }
        if (auiStreamVersionC >= 5)
            NiStreamLoadBinary(arStream, arspContour.pPtr->fMoveStopDistanceSpeedFactor);
        arspContour.pPtr->FinishLoading(&arspContour.pPtr->DirectionMinA, &arspContour.pPtr->DirectionMaxA);
    }
    return arspContour.pPtr != 0;
}

// src: PC_PDB_2019 0x1416ebe00
bool SaveLoadBinaryHelpers::LoadContourArray(NiBinaryStream& arStream, unsigned int auiStreamVersionC, ContourArray& arContourA)
{
    bool bResult = false;
    unsigned int uinumContours = 0;
    NiStreamLoadBinary(arStream, uinumContours);
    ClearContours(arContourA);
    ReserveContours(arContourA, uinumContours);
    for (unsigned int i = 0; i < uinumContours; ++i)
    {
        BSTSmartPointer<AnimationSpeedContour> spchild;
        if (AnimationSpeedContour::LoadBinary(arStream, auiStreamVersionC, spchild))
        {
            bResult = true;
            AddContour(arContourA, spchild);
        }
    }
    return bResult;
}
}   // namespace f4m_1416ebe00
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
