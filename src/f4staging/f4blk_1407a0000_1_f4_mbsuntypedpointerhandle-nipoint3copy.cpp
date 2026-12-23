// src/f4staging/f4blk_1407a0000_1_f4_mbsuntypedpointerhandle-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1407a1c40
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1407a1c40 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x1407a1c40 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes no member names are
// gaps named by their offset)

class HandleManager;
class TESObjectREFR;
class BSPathingAvoidNode;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IDebugText;
class BSPathingRequest;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefCountPolicy> class BSTSmartPointer;

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }
    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }
protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }
    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters, the nested ObjectType); GetSmartPointer as
// the engine's header defines it, with the body of the game's own copy of this instance (0x140023740): the handle's
// entry gives the object, kept only while the entry is in use, of the handle's age, and still names that entry; the
// non-const overload also clears a stale handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base NiPointer over the interface's object type, the constructor from a handle and its parameter)
template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TInterface::ObjectType>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<typename TInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TInterface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0x110 - 0x30];
};

// src: PC_PDB_2019 0x140d86620 (GetLength); src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    float GetLength() const;

    // Actor::GetCurrentPathingRequest (src: PDB 1.10.155): the shared map has no name at this address.
    bool FUN_140dae8e0(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRetPathingRequest) const;
    // Actor::GetWidth (src: PDB 1.10.155): the shared map has no name at this address.
    float FUN_140d86590() const;

    uint8_t unknown110[0x490 - 0x110];
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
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
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (members pPtr, the constructors, the destructor, GetPtr, the dereference and operator!)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (base, virtual slots 0 to 7, the statics fDefaultActorRadiusC and fDefaultActorHeightC; the
// size, 0x140)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* apDest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText* apDebugText) const;
    virtual bool UpdateRequest();

    static const float fDefaultActorRadiusC;
    static const float fDefaultActorHeightC;

    uint8_t unknown00c[0x134];
};

// src: PDB 1.10.155 (base; the size, 0x180; the members at their offsets)
class PathingRequestFlyLand : public BSPathingRequest
{
public:
    virtual ~PathingRequestFlyLand();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* apDest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);

    // PathingRequestFlyLand::GetClassType (src: PDB 1.10.155): the shared map has no name at this address.
    static unsigned int FUN_140795140();

    uint8_t unknown140[0x20];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLandingRef;  // 160
    NiPoint3 GroundLocation;                                                     // 164
    uint8_t unknown170[0x10];
};

// src: PDB 1.10.155 (class template BSTArray: base allocator and base, the member template Add with its parameters,
// declared only)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    template <class T0, class U1, class U2>
    unsigned int Add(T0 aP0, U1 aP1, U2 aP2);
};

// src: PDB 1.10.155 (base, member m_uiRefCount; the size, 0x20)
template <class T, class TAllocator>
class BSTArrayRefCounted : public BSTArray<T, TAllocator>
{
public:
    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (base)
class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>
{
};

namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Scaleform::Alg::Max: its parameters)
        template <class T>
        inline const T Max(T a, T b)
        {
            return a > b ? a : b;
        }
    }
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// The function is PathBuilderFlight::AddAvoidNodesForLandingActors.
// src: PDB 1.10.155 (the lambda type and its captures in their order, and its call operator)
class lambda_1db7676fbd2852e8a0e9941fb0a58241
{
public:
    BSContainer::ForEachResult operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* aActor) const;

    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& arspRef;
    BSPathingAvoidNodeArray& arAvoidNodeA;
};

// src: PDB 1.10.155 0x1407a1c40 (the lambda's call operator)
BSContainer::ForEachResult lambda_1db7676fbd2852e8a0e9941fb0a58241::operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* aActor) const
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(*aActor);
    if (!spactor)
        return BSContainer::Continue;

    if (spactor.getPtr() == arspRef.getPtr())
        return BSContainer::Continue;

    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spcurRequest;
    spactor->FUN_140dae8e0(spcurRequest);
    if (!spcurRequest)
        return BSContainer::Continue;

    if (spcurRequest->GetType() == PathingRequestFlyLand::FUN_140795140())
    {
        PathingRequestFlyLand* pFlyLand = static_cast<PathingRequestFlyLand*>(spcurRequest.GetPtr());
        if (pFlyLand)
        {
            arAvoidNodeA.Add(pFlyLand->GroundLocation, Scaleform::Alg::Max(spactor->FUN_140d86590(), spactor->GetLength()) * 0.5f, 1.0f);
        }
    }

    return BSContainer::Continue;
}
}   // namespace f4m_1407a1c40
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
