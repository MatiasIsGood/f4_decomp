// src/f4staging/f4blk_140410000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140416dc0
namespace f4m_140416dc0 {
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

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope;
// it is only made from a pointer that was found, so it drops the reference without a null test)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSAudioManager)
class BSAudioManager
{
public:
    // src: PC_PDB_2019 0x141accf70
    float GetListenerDistanceSq(const NiPoint3& arPos) const;
};

// src: PC_PDB_2019 0x141ac9a70 (BSAudioManager::QPlatformInstance)
BSAudioManager& FUN_141ac9a70();
// src: PC_PDB_2019 0x140416b50 (`anonymous namespace'::StartLoopingSoundOnRefr)
void FUN_140416b50(TESObjectREFR& arRef, uint16_t usFlags);
// src: PC_PDB_2019 0x140416d10 (`anonymous namespace'::StopLoopingSoundOnRefr)
void FUN_140416d10(TESObjectREFR& arRef, uint16_t usFlags);
extern const uint16_t DAT_1436ea1a0;

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace RefrAudioUtils
{
    // src: PC_PDB_2019 (RefrAudioUtils::RefrLoopingSoundEntry)
    // src: reasoned name (the members: the distance at which the sound plays, and whether it is playing)
    class RefrLoopingSoundEntry
    {
    public:
        uint64_t unk00;             // 00
        uint64_t unk08;             // 08
        float fMaxDistanceSq;       // 10
        bool bPlaying;              // 14
    };
}

// src: PC_PDB_2019 (BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;               // 00
};

// src: PC_PDB_2019 (the closure of a lambda in Shared/TESForms/World/TESObjectREFR.cpp; it captures nothing)
struct lambda_95acb38feef556d7018db3c4fdc1d21f
{
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR>& aRefHndl,
        const BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry>& arEntry, bool& arRemove) const;
};

// src: PC_PDB_2019 0x140416dc0
// Starts or stops the looping sound of one reference by the listener's distance; a reference that is gone is
// marked for removal from the table.
BSContainer::ForEachResult lambda_95acb38feef556d7018db3c4fdc1d21f::operator()(BSPointerHandle<TESObjectREFR>& aRefHndl,
    const BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry>& arEntry, bool& arRemove) const
{
    // Look the reference up by its handle.
    // Q14: the lookup goes through an inline helper, and the owning holder is made inside the branch where the
    // reference was found; one owning holder filled at the top tests the pointer again before the release and
    // moves the removal block.
    NiPointer<TESObjectREFR> spfound(LookupRefByHandle(aRefHndl));
    if (spfound) {
        BSScopedHandleRef<TESObjectREFR> spref(spfound);
        // How far the listener is from the reference, squared.
        float fDistanceSq = FUN_141ac9a70().GetListenerDistanceSq(spref->location);
        if (arEntry->bPlaying && fDistanceSq > arEntry->fMaxDistanceSq) {
            // Out of range: stop the sound.
            FUN_140416d10(*spref, DAT_1436ea1a0);
            arEntry->bPlaying = false;
        } else if (!arEntry->bPlaying && fDistanceSq <= arEntry->fMaxDistanceSq) {
            // Back in range: start the sound again.
            FUN_140416b50(*spref, 0);
            arEntry->bPlaying = true;
        }
    } else {
        // The reference no longer exists: drop its entry.
        arRemove = true;
    }
    // Go on with the next entry.
    return BSContainer::kContinue;
}
}   // namespace f4m_140416dc0
