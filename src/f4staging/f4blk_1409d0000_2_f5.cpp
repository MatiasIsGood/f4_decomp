// src/f4staging/f4blk_1409d0000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1409d2c70
namespace f4m_1409d2c70 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESBoundObject: TESForm at 0; the base object a reference is made from)
// src: reasoned name (the members up to the flags at 130 that this callback tests)
class TESBoundObject : public TESForm
{
public:
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    uint64_t unk40;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
    uint64_t unk58;                         // 58
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    uint64_t unkb8;                         // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint8_t uiObjectFlags;                  // 130  bit 1 tested here
};

class TESObjectCELL;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30
    void* animationGraphEventSink;          // 38
    void* inventoryListEventSink;           // 40
    void* animationGraphManagerHolder;      // 48
    void* keywordFormBase;                  // 50
    void* actorValueOwner;                  // 58
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a rotation, a position and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESBoundObject* pObjectReference;       // e0

    // src: PC_PDB_2019 0x1403f8540
    float GetScale() const;
    // src: PC_PDB_2019 0x14040f5b0
    float GetDistanceSqFromPoint(const NiPoint3& arPoint) const;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

extern const float DAT_1436e49f8;

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/PowerArmor.cpp: the point searched around and the found flag,
// both captured by reference)
struct lambda_8b84efe274851cdef829927212ac9d4d
{
    const NiPoint3& kPoint;
    bool& bFound;

    BSContainer::ForEachResult operator()(const uint32_t& __formal, BSPointerHandle<TESObjectREFR>& ahRef) const;
};


// src: PC_PDB_2019 0x1409d2c70
// Sets the found flag once a reference whose base object has flag bit 1 lies within its scaled radius of the
// point; the search stops as soon as the flag is set.
BSContainer::ForEachResult lambda_8b84efe274851cdef829927212ac9d4d::operator()(const uint32_t&,
    BSPointerHandle<TESObjectREFR>& ahRef) const
{
    // Look the reference up by its handle and read its base object.
    // Q14: the lookup fills a plain pointer and a second holder takes over the release; the base object is read
    // from the plain pointer before that holder is declared. With the holder declared first (or one holder handed
    // straight to the lookup) the missing reference skips straight to the end, and the code differs from the game's.
    NiPointer<TESObjectREFR> pref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, pref);
    TESBoundObject* pBase = pref ? pref->pObjectReference : 0;
    BSScopedHandleRef<TESObjectREFR> spref(pref);
    if (pBase && (pBase->uiObjectFlags & 2)) {
        // The radius grows with the reference's scale; compare squared distances.
        float fFactor = DAT_1436e49f8;
        float fRadiusSq = spref->GetScale() * fFactor * fFactor;
        float fDistanceSq = spref->GetDistanceSqFromPoint(kPoint);
        if (fDistanceSq < spref->GetScale() * fRadiusSq)
            bFound = true;
    }
    // Go on searching until one is found.
    return bFound ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_1409d2c70
