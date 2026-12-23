// src/f4staging/f4blk_140800000_f_o2_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "BSTEventSink.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocatorBase.h"
#include <intrin.h>

// @f4 0x14080fe60
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_14080fe60 {
// src: PC_PDB_2019 0x14080fe60 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, layouts)
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (member, the default and copy constructors, the dereference, the conversion and the comparison
// with a pointer, Acquire); the smallest stand-in this function needs, with no destructor member declared
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator==(TObject* apObject) const { return m_pObject == apObject; }
    bool operator!=(TObject* apObject) const { return m_pObject != apObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (base, the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
    BSPointerHandle() : Handle() {}

    BSPointerHandle& operator=(const BSPointerHandle& arOther)
    {
        this->iBits = arOther.iBits;
        return *this;
    }

    bool operator==(const BSPointerHandle& arOther) const { return this->iBits == arOther.iBits; }
    bool operator!=(const BSPointerHandle& arOther) const { return this->iBits != arOther.iBits; }
};

class HandleManager;

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters, the handle-reference overload)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PDB 1.10.155 (the class template over NiPointer<TESObjectREFR>, the constructor from the handle)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
};

// TESObjectREFR::pPlayerRefr (src: PDB 1.10.155), a static member the shared map does not name
extern TESObjectREFR* DAT_1459d6fd0;

// src: PDB 1.10.155 (member, QID)
class TESCameraState
{
public:
    unsigned int QID() { return uiID; }

    uint8_t unknown000[0x20];
    unsigned int uiID;
    uint8_t unknown024[0x4];
};

// src: PDB 1.10.155 (member, GetPtr, the dereference and the conversion)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }

private:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;
class NiNode;

// src: PDB 1.10.155 (members, the size 0x38)
class TESCamera
{
public:
    virtual ~TESCamera();

    uint8_t unknown008[0x18];
    NiPointer<NiNode> spCameraRoot;
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spCurrentState;
    uint8_t unknown030[0x8];
};

// src: PDB 1.10.155 (base, members, QCameraEquals, Force1stPerson and StartTempForced3rdPerson)
class PlayerCamera : public TESCamera
{
public:
    void Force1stPerson();
    void StartTempForced3rdPerson();
    // Q14: the state test written as a ternary in an inline helper; the bytes need that form
    bool QThirdPersonState() const { return spCurrentState.GetPtr() ? spCurrentState.GetPtr()->QID() >= 8 : false; }

    uint8_t unknown038[0xa8];
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> CameraStatesA[13];

private:
    bool QCameraEquals(unsigned int auiState) const;

    friend class BGSSynchronizedAnimationInstance;
};

// The player camera's instance: the pinstanceS of BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera,
// BSTSingletonSDMOpStaticBuffer<PlayerCamera> > >::QInstancePtr (src: PDB 1.10.155), not named in the shared map
extern PlayerCamera* DAT_1458ceb28;

// src: PDB 1.10.155 (struct template, members, the iterator)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}
    BSTArrayIterator() : pCurrent(0) {}

    T& operator*() const { return *pCurrent; }
    T* operator->() const { return pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    bool operator==(const BSTArrayIterator& arOther) const { return pCurrent == arOther.pCurrent; }

    T* pCurrent;
};

struct CharacterData;

// src: PDB 1.10.155 (the nested allocator and its base); the nested class is defined out of class, as the lint
// otherwise compares its bare name with another shared header's
template <unsigned int ByteAlignment>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};

template <unsigned int ByteAlignment>
class BSTAlignedHeapArrayAllocator<ByteAlignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase
{
public:
    void* QBuffer() { return pBuffer; }
    const void* QBuffer() const { return pBuffer; }
};

// src: PDB 1.10.155 (class template over the kit's BSTArrayBase: begin, end, the size and the buffer); a private
// stand-in until include/ has the instantiation
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

// src: PDB 1.10.155 (struct, members, size 0x150)
struct CharacterData
{
    uint8_t unknown000[0x100];
    BSFixedString sEventName;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefr;
    uint8_t unknown10C[0x34];
    bool bMarkComputed;
    bool bLead;
    bool bAddedToScene;
    bool bRemovedEarly;
    bool bFlaggedForEarlyRemoval;
    bool bForcedTo3rdPerson;
    uint8_t unknown146[0xa];
};

// src: PDB 1.10.155 (base, size 4)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

class BSTransformDeltaEvent;

// src: PDB 1.10.155 (class, bases, members, size 0xc0, SwitchPlayerPerspective)
class BGSSynchronizedAnimationInstance : public BSIntrusiveRefCounted, public BSTEventSink<BSTransformDeltaEvent>
{
public:
    void SwitchPlayerPerspective(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahPlayerRef);

    BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator> CurSceneCharactersA;
    uint8_t unknown028[0x6c];
    float fTotalSyncTime;
    uint8_t unknown098[0x28];
};

// src: PC_PDB_2019 0x14080fe60
void BGSSynchronizedAnimationInstance::SwitchPlayerPerspective(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahPlayerRef)
{
    if (DAT_1458ceb28->QCameraEquals(3))
        return;
    TESObjectREFR* pPlayerRef = BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >(ahPlayerRef); // $S6
    if (!pPlayerRef)
        return;
    if (pPlayerRef == DAT_1459d6fd0)
    {
        if (DAT_1458ceb28->QThirdPersonState())
        {
            DAT_1458ceb28->Force1stPerson();
        }
        else
        {
            DAT_1458ceb28->StartTempForced3rdPerson();
            BSTArrayIterator<CharacterData> kIter = CurSceneCharactersA.begin();
            BSTArrayIterator<CharacterData>& rIter = kIter; // Q14: a reference to the loop iterator, kept for the bytes (the PDB lists no such local)
            for (BSTArrayIterator<CharacterData> kEnd = CurSceneCharactersA.end(); rIter != kEnd; ++rIter)
            {
                if (rIter->hRefr == ahPlayerRef)
                {
                    rIter->bForcedTo3rdPerson = true;
                    break;
                }
            }
        }
        fTotalSyncTime = -0.2f;
    }
    pPlayerRef->DecRefCount();
}
}   // namespace f4m_14080fe60
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
