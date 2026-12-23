// src/f4staging/f4blk_141080000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>

// @f4 0x14108c560
namespace f4m_14108c560 {
// src: PC_PDB_2019 0x14108c560 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

class TESObjectREFR;
class Actor;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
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

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the object the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overload used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for float 0x1400088c0; SaveSimpleData<float> 0x1400086d0; SaveFormID<Actor,
// BSUntypedPointerHandle<21,5> > 0x14001e1d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (SaveGame; the size, 0x18, 8-byte aligned as its pointer member makes it)
class BGSWorldLocation
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint64_t unknown000[0x3];
};

// src: PDB 1.10.155 (SaveGame; the size, 0x4)
class AITimeStamp
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x4];
};

// src: PDB 1.10.155 (members, SaveGame; the size, 0x28)
class CombatUnreachableTarget
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BGSWorldLocation TargetLocation;
    float fDistance;
    AITimeStamp fTimeStamp;
};

// Saves the target the handle names (none when the handle is stale), where it was, how far away and when. The
// metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatUnreachableTarget::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(hTarget, 0);
    TargetLocation.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fDistance, sizeof(fDistance), 0);
    fTimeStamp.SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_14108c560

// @f4 0x14108c920
namespace f4m_14108c920 {
class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class Actor
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    BSHandleRefObject refObj;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    ActorValueOwner avOwner;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern const ActorHandle DAT_1438cce04;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(apCached ? DAT_1438cce04 : arHandle)
    {}
};

template <class T>
struct CombatHandlePair
{
    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePair<T> m_pair;

    static CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, pair.spObject);
            pair.pObject = pair.spObject.m_pObject;
        }
        else
        {
            pair.pObject = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    T* operator->() const { return m_pair.pObject; }
};

struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

class ActorValue
{
public:
    Block64 blk00;
    Block64 blk40;
    unsigned long long unk80;
    unsigned long long unk88;
    unsigned long long unk90;
    ActorValueInfo* pConfidence;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class CombatController
{
public:
    Block64 blk00;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    ActorHandle hAttacker;
    unsigned int unk6c;
    Block64 blk70;
    Block64 blkb0;
    Block64 blkf0;
    Block64 blk130;
    unsigned long long unk170;
    NiPointer<Actor> spCachedAttacker;

    ActorHandle GetAttackerHandle() const { return hAttacker; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle());
    }
};

class CombatState
{
public:
    void DoInitialUpdate();
    void Update();

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    CombatController* pCombatController;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned int unk68;
    bool bInitializing;
    bool bFleeing;
    unsigned char cStartingConfidence;
    unsigned char cCurrentConfidence;
};

// src: PC_PDB_2019 0x14108c920
void CombatState::DoInitialUpdate()
{
    CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
    Update();
    ActorValue& av = BSTSingletonImplicit<ActorValue>::QInstance();
    float fConfidence = spattacker->avOwner.GetActorValue(*av.pConfidence);
    bInitializing = false;
    unsigned char cConfidence = static_cast<unsigned char>(static_cast<unsigned int>(fConfidence));
    cStartingConfidence = cConfidence;
    cCurrentConfidence = cConfidence;
}
}   // namespace f4m_14108c920

// @f4 0x14108c9f0
namespace f4m_14108c9f0 {
// A reference-counted object.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// An object that handles can point at; the low 10 bits of its count are references.
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFile;

class TESForm : public BaseFormComponent {
public:
    TESFile** pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
};

// A placed reference; the virtual functions are not named here.
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual bool Unk04E();
};

class MagicItem;

// The second word of the actor's state flags; only the fields read here are listed.
struct ActorStateFlags {
    uint32_t unk00 : 11;
    uint32_t unk0b : 3;
    uint32_t unk0e : 4;
};

class Actor : public TESObjectREFR {
public:
    bool IsMeleeAttacking() const;
    bool IsCasting(MagicItem* apItem);
    bool IsIgnoringCombat() const;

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
    uint32_t unk130;
    ActorStateFlags stateFlags; // +0x134
};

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

    T* m_pObject;
};

template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    // Handles are copied member by member.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& aHandle) : Handle(aHandle) {}
};

extern const BSPointerHandle<Actor> DAT_1438cce04;

// The table of objects that handles point at.
template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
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

// A cached object pointer, with the handle to look it up by when there is none.
template <class T>
struct CombatHandlePtrProxy {
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject)
        , hObject(apObject ? DAT_1438cce04 : ahObject) {}
};

template <class T>
class CombatHandlePtr {
public:
    NiPointer<T> spObject;
    T* pObject;

    CombatHandlePtr(const CombatHandlePtrProxy<T>& aProxy)
    {
        if (aProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = aProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

class CombatController {
public:
    bool IsSearching() const;

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    BSPointerHandle<Actor> hAttacker;   // +0x68
    uint32_t unk6c;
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
    Actor* pAttacker;                   // +0x178

    CombatHandlePtrProxy<Actor> GetAttackerProxy() const { return CombatHandlePtrProxy<Actor>(pAttacker, hAttacker); }
};

class CombatDialogueManager {
public:
    bool CheckDialogueTimer(CombatController* apController, int aeType, int aeSubtype, float afTime) const;
    bool StartDialogue(CombatController* apController, int aeType, int aeSubtype, bool abForce, float afTime) const;
    void SetDialogueTimer(CombatController* apController, int aeType, int aeSubtype, bool abForce, float afTime) const;
};
extern CombatDialogueManager* DAT_145a5c978;

struct AITimeStamp {
    float fTimeStamp;
};

class CombatThreatMap {
public:
    AITimeStamp GetLastUpdateTimeStamp() const { return LastUpdateTimeStamp; }

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    AITimeStamp LastUpdateTimeStamp; // +0x40
};
extern CombatThreatMap* DAT_1458d3478;

class CombatUtilities {
public:
    static bool IsTargetIncapacitated(Actor* apTarget);
};

namespace BSRandom {
    float Float(float afMin, float afMax);
}

extern float DAT_145ac7a08;
extern float DAT_145ac7a0c;

extern SettingT<GameSettingCollection> fCombatTargetVisibilityGrowthRate;
extern SettingT<GameSettingCollection> fCombatTargetVisibilityDecayRate;
extern SettingT<GameSettingCollection> fCombatThreatRatioUpdateTime;
extern SettingT<GameSettingCollection> fCombatThreatUpdateTimeMin;
extern SettingT<GameSettingCollection> fCombatThreatUpdateTimeMax;
extern SettingT<GameSettingCollection> fCombatDialogueTauntMinRetryTime;
extern SettingT<GameSettingCollection> fCombatDialogueTauntMaxRetryTime;

struct AITimer {
    float fStartTime;
    float fTimer;

    void Start(float afTimer)
    {
        fStartTime = DAT_145ac7a08;
        fTimer = afTimer;
    }
    float GetElapsed() const { return DAT_145ac7a08 - fStartTime; }
    bool IsExpired() const { return GetElapsed() >= fTimer; }
};

// The storage of a BSTArray (allocator, then count).
struct CombatStateArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class CombatState {
public:
    void Update();
    void UpdateThreatRatio();
    void UpdateAnticipatedThreats();
    void UpdateMissedThreats();

    CombatStateArray UnreachableTargetArray; // +0x00
    CombatController* pCombatController;  // +0x18
    bool bTargetDetected;  // +0x20
    bool bTargetLost;  // +0x21
    bool bTargetKnown;  // +0x22
    bool bTargetSuspected;  // +0x23
    bool bTargetInvestigated;  // +0x24
    bool bTargetConfirmed;  // +0x25
    bool bTargetLOS;  // +0x26
    bool bTarget360LOS;  // +0x27
    bool bTargetObstructed;  // +0x28
    int eTargetLOSLocation; // +0x2c
    float TargetLastSeenLocation[3]; // +0x30
    float TargetLastVisibleLocation[3]; // +0x3c
    AITimeStamp fTargetLastSeenTimeStamp; // +0x48
    AITimeStamp fTargetLastDetectedTimeStamp; // +0x4c
    AITimeStamp fTargetLastObstructedTimeStamp; // +0x50
    float fTargetVisibility;  // +0x54
    AITimeStamp fLastAttackTimeStamp; // +0x58
    AITimeStamp fLastAttackedTimeStamp; // +0x5c
    AITimeStamp fLastDamagedTimeStamp; // +0x60
    AITimeStamp fLastIncapacitatedTimeStamp; // +0x64
    AITimeStamp fPathStartedTimeStamp; // +0x68
    bool bInitializing;  // +0x6c
    bool bFleeing;  // +0x6d
    uint8_t cStartingConfidence;  // +0x6e
    uint8_t cCurrentConfidence;  // +0x6f
    float fThreatRatio;  // +0x70
    float fConfidenceModifier;  // +0x74
    float fContinuousDamageTaken;  // +0x78
    float fThreatScore;  // +0x7c
    CombatStateArray AnticipatedThreatArray; // +0x80
    CombatStateArray UnreachableLocations; // +0x98
    AITimer ThreatRatioUpdateTimer; // +0xb0
    AITimer ThreatUpdateTimer; // +0xb8
};

// src: PC_PDB_2019 0x14108c9f0
void CombatState::Update()
{
    CombatHandlePtr<Actor> spattacker(pCombatController->GetAttackerProxy());

    if (spattacker->stateFlags.unk0b - 2 > 3 || ((spattacker->stateFlags.unk0e - 6) & ~2) == 0) {
        float fRate = bTarget360LOS ? fCombatTargetVisibilityGrowthRate.uValue.f : -fCombatTargetVisibilityDecayRate.uValue.f;
        float fVisibility = fTargetVisibility + (DAT_145ac7a08 - DAT_145ac7a0c) * fRate;
        fTargetVisibility = fVisibility > 1.0f ? 1.0f : (fVisibility >= 0.0f ? fVisibility : 0.0f);
    }

    if (CombatUtilities::IsTargetIncapacitated(spattacker)) {
        fLastIncapacitatedTimeStamp.fTimeStamp = DAT_145ac7a08;
    }

    if (ThreatRatioUpdateTimer.IsExpired()) {
        UpdateThreatRatio();
        ThreatRatioUpdateTimer.Start(fCombatThreatRatioUpdateTime.uValue.f);
    }

    if (ThreatUpdateTimer.IsExpired()
        || (ThreatUpdateTimer.GetElapsed() >= fCombatThreatUpdateTimeMin.uValue.f
            && DAT_1458d3478->GetLastUpdateTimeStamp().fTimeStamp > ThreatUpdateTimer.fStartTime)) {
        UpdateAnticipatedThreats();
        UpdateMissedThreats();
        ThreatUpdateTimer.Start(fCombatThreatUpdateTimeMax.uValue.f);
    }

    if (DAT_145a5c978->CheckDialogueTimer(pCombatController, 3, 0x22, -1.0f)) {
        if (!pCombatController->IsSearching() && !bFleeing && !spattacker->Unk04E()
            && !CombatUtilities::IsTargetIncapacitated(spattacker) && !spattacker->IsMeleeAttacking()
            && !spattacker->IsCasting(nullptr) && !spattacker->IsIgnoringCombat()) {
            DAT_145a5c978->StartDialogue(pCombatController, 3, 0x22, false, -1.0f);
        } else {
            DAT_145a5c978->SetDialogueTimer(pCombatController, 3, 0x22, false,
                BSRandom::Float(fCombatDialogueTauntMinRetryTime.uValue.f, fCombatDialogueTauntMaxRetryTime.uValue.f));
        }
    }
}
}   // namespace f4m_14108c9f0

// @f4 0x14108cf70
namespace f4m_14108cf70 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class DetectionState;
extern DetectionState *FUN_140daa340(Actor *self, Actor *apTarget, int aePriority);
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
};
extern NiPoint3 DAT_145c08da0;
class AITimeStamp {
public:
  float fTimeStamp;
  AITimeStamp() : fTimeStamp(-FLT_MAX) {}
};
class CombatController {
public:
  char controllerState[0x68];
  unsigned hAttacker, hTarget;
  char behaviorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatState {
public:
  void TargetChanged();
  void UpdateDetection(Actor *apTarget, const DetectionState *apDetectionState);
  char UnreachableTargetArray[0x18];
  CombatController *pCombatController;
  bool bTargetDetected;
  bool bTargetLost;
  bool bTargetKnown;
  bool bTargetSuspected;
  bool bTargetInvestigated;
  bool bTargetConfirmed;
  bool bTargetLOS;
  bool bTarget360LOS;
  bool bTargetObstructed;
  int eTargetLOSLocation;
  NiPoint3 TargetLastSeenLocation;
  NiPoint3 TargetLastVisibleLocation;
  AITimeStamp fTargetLastSeenTimeStamp;
  AITimeStamp fTargetLastDetectedTimeStamp;
  AITimeStamp fTargetLastObstructedTimeStamp;
  float fTargetVisibility;
};

// src: PC_PDB_2019 0x14108cf70
void CombatState::TargetChanged() {
  bTargetDetected = false;
  bTargetLost = false;
  bTargetKnown = false;
  bTargetSuspected = false;
  bTargetInvestigated = false;
  bTargetConfirmed = false;
  bTargetLOS = false;
  bTarget360LOS = false;
  bTargetObstructed = true;
  TargetLastSeenLocation = DAT_145c08da0;
  TargetLastVisibleLocation = DAT_145c08da0;
  fTargetLastSeenTimeStamp = AITimeStamp();
  eTargetLOSLocation = 0;
  fTargetLastDetectedTimeStamp = AITimeStamp();
  fTargetVisibility = 1.0f;
  fTargetLastObstructedTimeStamp = AITimeStamp();
  ActorRef sptarget(ActorSource(pCombatController->spCachedTarget, ActorHandle(pCombatController->hTarget)));
  if (sptarget.actor) {
    ActorRef spattacker(ActorSource(pCombatController->spCachedAttacker, ActorHandle(pCombatController->hAttacker)));
    DetectionState *pDetectionState = FUN_140daa340(spattacker.actor, sptarget.actor, 3);
    if (pDetectionState)
      UpdateDetection(sptarget.actor, pDetectionState);
  }
}
}   // namespace f4m_14108cf70
