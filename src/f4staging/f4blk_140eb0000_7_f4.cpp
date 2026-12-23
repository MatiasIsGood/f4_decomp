// src/f4staging/f4blk_140eb0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140eb76e0
namespace f4m_140eb76e0 {
class TESWorldSpace;
class TESObjectREFR {
public:
    TESWorldSpace* GetWorldspace();
};

class Actor : public TESObjectREFR {};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    uint32_t handle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle : public Handle {};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
};

typedef BSTArray<BSPointerHandle<TESObjectREFR>> MapMarkerArray;
class TESWorldSpace {
public:
    TESWorldSpace* GetParentWorldSimple() const;
    void BuildMapMarkerList(MapMarkerArray& markers, bool includeHidden);
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& event);
};
namespace LocationMarkerArrayUpdate {
struct Event { bool worldspaceChanged; };
}
extern "C" BSTEventSource<LocationMarkerArrayUpdate::Event>* FUN_140ec31e0();

class PlayerCharacter : public Actor {
public:
    void RefreshMapMarkerArray();
    void ClearMapMarkerArray();

private:
    unsigned char playerState[0x738];
    MapMarkerArray mapMarkerArray;
    unsigned char mapMarkerState[0x160];
    TESWorldSpace* mapMarkerWorldSpace;
};

extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" BSSpinLock DAT_145ac7c28;

// src: PC_PDB_2019 0x140eb76e0
void PlayerCharacter::RefreshMapMarkerArray()
{
    BSAutoLock<BSSpinLock> lock(DAT_145ac7c28);
    TESWorldSpace* worldSpace = DAT_145aa4388->GetWorldspace();
    if ((worldSpace && mapMarkerWorldSpace != worldSpace) || (mapMarkerWorldSpace && mapMarkerArray.empty())) {
        bool sharesWorldSpace = false;
        for (TESWorldSpace* cached = mapMarkerWorldSpace; !sharesWorldSpace && cached;
             cached = cached->GetParentWorldSimple()) {
            for (TESWorldSpace* current = worldSpace; !sharesWorldSpace && current;
                 current = current->GetParentWorldSimple())
                sharesWorldSpace = current == cached;
        }

        ClearMapMarkerArray();
        if (worldSpace)
            mapMarkerWorldSpace = worldSpace;
        TESWorldSpace* root = mapMarkerWorldSpace;
        while (root->GetParentWorldSimple())
            root = root->GetParentWorldSimple();
        root->BuildMapMarkerList(mapMarkerArray, false);

        LocationMarkerArrayUpdate::Event event = { !sharesWorldSpace };
        FUN_140ec31e0()->Notify(event);
    }
}
}   // namespace f4m_140eb76e0

// @f4 0x140eb7a80
namespace f4m_140eb7a80 {
// src: PC_PDB_2019 0x140eb7a80

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t QRefCount() const { return m_uiRefCount & 0x3ff; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class TESForm {
public:
    virtual ~TESForm();
    uint8_t unk08[0x20 - 0x08];
};

class Actor;

template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

extern BSUntypedPointerHandle<21, 5> DAT_1438cce04;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    void Reset() { this->iHandle = DAT_1438cce04.iHandle; }
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class Actor : public TESForm, public BSHandleRefObject {
public:
    void ClearCachedFactionFightReaction(bool abAll);

    // A handle to this actor, or the null handle when nothing references it yet.
    BSPointerHandle<Actor> GetHandle()
    {
        BSPointerHandle<Actor> hHandle;
        if (QRefCount() == 0) {
            hHandle.Reset();
            return hHandle;
        }
        return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
    }
};

// The actor a handle refers to, if any.
inline NiPointer<Actor> GetActor(const BSPointerHandle<Actor>& arHandle)
{
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arHandle, spActor);
    return spActor;
}

class PlayerCharacter : public Actor {
public:
    void SetAssumedIdentity(Actor* apAssumedIdentity);

    uint8_t unk30[0xcec - 0x30];
    BSPointerHandle<Actor> hAssumedIdentity;
};

// Replaces the actor whose identity the player has assumed; faction reactions are recomputed once.
void PlayerCharacter::SetAssumedIdentity(Actor* apAssumedIdentity)
{
    bool bCleared = false;
    if (GetActor(hAssumedIdentity)) {
        hAssumedIdentity.Reset();
        ClearCachedFactionFightReaction(true);
        bCleared = true;
    }
    if (apAssumedIdentity) {
        hAssumedIdentity = apAssumedIdentity->GetHandle();
        if (!bCleared)
            ClearCachedFactionFightReaction(true);
    }
}
}   // namespace f4m_140eb7a80

// @f4 0x140eb7c50
namespace f4m_140eb7c50 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};
class TESFaction;

// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// An actor.  src: RTTI (Actor), PC_PDB_2019 (Actor::IsInFaction at vtable slot 0x850)
class Actor : public TESObjectREFR {
public:
    // vtable slots 0x008-0x848 are not used here
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4a0();
    virtual void Unk4a8();
    virtual void Unk4b0();
    virtual void Unk4b8();
    virtual void Unk4c0();
    virtual void Unk4c8();
    virtual void Unk4d0();
    virtual void Unk4d8();
    virtual void Unk4e0();
    virtual void Unk4e8();
    virtual void Unk4f0();
    virtual void Unk4f8();
    virtual void Unk500();
    virtual void Unk508();
    virtual void Unk510();
    virtual void Unk518();
    virtual void Unk520();
    virtual void Unk528();
    virtual void Unk530();
    virtual void Unk538();
    virtual void Unk540();
    virtual void Unk548();
    virtual void Unk550();
    virtual void Unk558();
    virtual void Unk560();
    virtual void Unk568();
    virtual void Unk570();
    virtual void Unk578();
    virtual void Unk580();
    virtual void Unk588();
    virtual void Unk590();
    virtual void Unk598();
    virtual void Unk5a0();
    virtual void Unk5a8();
    virtual void Unk5b0();
    virtual void Unk5b8();
    virtual void Unk5c0();
    virtual void Unk5c8();
    virtual void Unk5d0();
    virtual void Unk5d8();
    virtual void Unk5e0();
    virtual void Unk5e8();
    virtual void Unk5f0();
    virtual void Unk5f8();
    virtual void Unk600();
    virtual void Unk608();
    virtual void Unk610();
    virtual void Unk618();
    virtual void Unk620();
    virtual void Unk628();
    virtual void Unk630();
    virtual void Unk638();
    virtual void Unk640();
    virtual void Unk648();
    virtual void Unk650();
    virtual void Unk658();
    virtual void Unk660();
    virtual void Unk668();
    virtual void Unk670();
    virtual void Unk678();
    virtual void Unk680();
    virtual void Unk688();
    virtual void Unk690();
    virtual void Unk698();
    virtual void Unk6a0();
    virtual void Unk6a8();
    virtual void Unk6b0();
    virtual void Unk6b8();
    virtual void Unk6c0();
    virtual void Unk6c8();
    virtual void Unk6d0();
    virtual void Unk6d8();
    virtual void Unk6e0();
    virtual void Unk6e8();
    virtual void Unk6f0();
    virtual void Unk6f8();
    virtual void Unk700();
    virtual void Unk708();
    virtual void Unk710();
    virtual void Unk718();
    virtual void Unk720();
    virtual void Unk728();
    virtual void Unk730();
    virtual void Unk738();
    virtual void Unk740();
    virtual void Unk748();
    virtual void Unk750();
    virtual void Unk758();
    virtual void Unk760();
    virtual void Unk768();
    virtual void Unk770();
    virtual void Unk778();
    virtual void Unk780();
    virtual void Unk788();
    virtual void Unk790();
    virtual void Unk798();
    virtual void Unk7a0();
    virtual void Unk7a8();
    virtual void Unk7b0();
    virtual void Unk7b8();
    virtual void Unk7c0();
    virtual void Unk7c8();
    virtual void Unk7d0();
    virtual void Unk7d8();
    virtual void Unk7e0();
    virtual void Unk7e8();
    virtual void Unk7f0();
    virtual void Unk7f8();
    virtual void Unk800();
    virtual void Unk808();
    virtual void Unk810();
    virtual void Unk818();
    virtual void Unk820();
    virtual void Unk828();
    virtual void Unk830();
    virtual void Unk838();
    virtual void Unk840();
    virtual void Unk848();
    virtual bool IsInFaction(const TESFaction* apFaction) const;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A NiPointer that takes its object from a handle.
// src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// The player.  src: PC_PDB_2019 PlayerCharacter (hAssumedIdentity at 0xcec)
class PlayerCharacter : public Actor {
public:
    virtual bool IsInFaction(const TESFaction* apFaction) const;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t unk6e0;
    uint64_t unk6e8;
    uint64_t unk6f0;
    uint64_t unk6f8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7a0;
    uint64_t unk7a8;
    uint64_t unk7b0;
    uint64_t unk7b8;
    uint64_t unk7c0;
    uint64_t unk7c8;
    uint64_t unk7d0;
    uint64_t unk7d8;
    uint64_t unk7e0;
    uint64_t unk7e8;
    uint64_t unk7f0;
    uint64_t unk7f8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8a0;
    uint64_t unk8a8;
    uint64_t unk8b0;
    uint64_t unk8b8;
    uint64_t unk8c0;
    uint64_t unk8c8;
    uint64_t unk8d0;
    uint64_t unk8d8;
    uint64_t unk8e0;
    uint64_t unk8e8;
    uint64_t unk8f0;
    uint64_t unk8f8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9a0;
    uint64_t unk9a8;
    uint64_t unk9b0;
    uint64_t unk9b8;
    uint64_t unk9c0;
    uint64_t unk9c8;
    uint64_t unk9d0;
    uint64_t unk9d8;
    uint64_t unk9e0;
    uint64_t unk9e8;
    uint64_t unk9f0;
    uint64_t unk9f8;
    uint64_t unka00;
    uint64_t unka08;
    uint64_t unka10;
    uint64_t unka18;
    uint64_t unka20;
    uint64_t unka28;
    uint64_t unka30;
    uint64_t unka38;
    uint64_t unka40;
    uint64_t unka48;
    uint64_t unka50;
    uint64_t unka58;
    uint64_t unka60;
    uint64_t unka68;
    uint64_t unka70;
    uint64_t unka78;
    uint64_t unka80;
    uint64_t unka88;
    uint64_t unka90;
    uint64_t unka98;
    uint64_t unkaa0;
    uint64_t unkaa8;
    uint64_t unkab0;
    uint64_t unkab8;
    uint64_t unkac0;
    uint64_t unkac8;
    uint64_t unkad0;
    uint64_t unkad8;
    uint64_t unkae0;
    uint64_t unkae8;
    uint64_t unkaf0;
    uint64_t unkaf8;
    uint64_t unkb00;
    uint64_t unkb08;
    uint64_t unkb10;
    uint64_t unkb18;
    uint64_t unkb20;
    uint64_t unkb28;
    uint64_t unkb30;
    uint64_t unkb38;
    uint64_t unkb40;
    uint64_t unkb48;
    uint64_t unkb50;
    uint64_t unkb58;
    uint64_t unkb60;
    uint64_t unkb68;
    uint64_t unkb70;
    uint64_t unkb78;
    uint64_t unkb80;
    uint64_t unkb88;
    uint64_t unkb90;
    uint64_t unkb98;
    uint64_t unkba0;
    uint64_t unkba8;
    uint64_t unkbb0;
    uint64_t unkbb8;
    uint64_t unkbc0;
    uint64_t unkbc8;
    uint64_t unkbd0;
    uint64_t unkbd8;
    uint64_t unkbe0;
    uint64_t unkbe8;
    uint64_t unkbf0;
    uint64_t unkbf8;
    uint64_t unkc00;
    uint64_t unkc08;
    uint64_t unkc10;
    uint64_t unkc18;
    uint64_t unkc20;
    uint64_t unkc28;
    uint64_t unkc30;
    uint64_t unkc38;
    uint64_t unkc40;
    uint64_t unkc48;
    uint64_t unkc50;
    uint64_t unkc58;
    uint64_t unkc60;
    uint64_t unkc68;
    uint64_t unkc70;
    uint64_t unkc78;
    uint64_t unkc80;
    uint64_t unkc88;
    uint64_t unkc90;
    uint64_t unkc98;
    uint64_t unkca0;
    uint64_t unkca8;
    uint64_t unkcb0;
    uint64_t unkcb8;
    uint64_t unkcc0;
    uint64_t unkcc8;
    uint64_t unkcd0;
    uint64_t unkcd8;
    uint64_t unkce0;
    uint32_t unkce8;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAssumedIdentity;
};

// The player is in a faction when the actor whose identity the player has assumed is in it; otherwise the player's own
// factions count.
// src: PC_PDB_2019 0x140eb7c50
bool PlayerCharacter::IsInFaction(const TESFaction* apFaction) const
{
    Actor* pIdentity = BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >(hAssumedIdentity);
    if (pIdentity) {
        return pIdentity->IsInFaction(apFaction);
    }
    return Actor::IsInFaction(apFaction);
}
}   // namespace f4m_140eb7c50
