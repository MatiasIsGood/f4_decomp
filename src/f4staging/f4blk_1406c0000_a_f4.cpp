// src/f4staging/f4blk_1406c0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSPointerHandle.h"

// @f4 0x1406ca0c0
namespace f4m_1406ca0c0 {
class Actor;
class BGSProcedureDialogueExecState;

// src: PC_PDB_2019 (BSFixedString, 8 bytes: pData); constructor and destructor are out of line
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* pData;
};

// src: PC_PDB_2019 (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiStart);
}

// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiEndianSize);
    template <class T, class H> bool LoadFormID(BSPointerHandle<T, H>& arHandle);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {};

// BGSLoadGameBuffer::LoadStringA (pdb name); not bound in the symbol map
void FUN_140d06d40(BGSLoadGameBuffer* apBuffer, BSFixedString& arString);

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData;

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void UnknownVirtual01();
    virtual void UnknownVirtual02();
    virtual void UnknownVirtual03();
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void UnknownVirtual06();
    virtual void UnknownVirtual07();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual09();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    virtual void UnknownVirtual13();
    virtual void UnknownVirtual14();
    virtual void UnknownVirtual15();
    virtual void UnknownVirtual16();
    virtual void UnknownVirtual17();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual19();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual21();
    virtual void UnknownVirtual22();
    virtual void UnknownVirtual23();
    virtual void UnknownVirtual24();
    // src: reasoned (slot 25, between SaveGame (24) and InitLoadGame (26) in BGSAIWorldLocationPrimitive; unnamed in the symbol map)
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

// src: RTTI (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void UnknownVirtual01();
    virtual void UnknownVirtual02();
    virtual void UnknownVirtual03();
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void UnknownVirtual06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);
};

// src: PC_PDB_2019 (BGSTypedItem<T, Base>)
template <class T, class Base>
class BGSTypedItem : public Base
{
};

// type name of BGSProcedureDialogueExecState (the factory key it registers under); not bound in the symbol map
extern BSFixedString DAT_145a030c8;

// src: PC_PDB_2019 (BGSProcedureDialogueExecState)
class BGSProcedureDialogueExecState : public BGSTypedItem<BGSProcedureDialogueExecState, IProcedureTreeExecState>
{
};

template <class T> struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Fixed-capacity hash map of creators keyed by type name.
template <class K, class V, unsigned int N>
class BSTStaticHashMapBase
{
public:
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    const Entry* Find(const K& akKey) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, (unsigned __int64)akKey.pData, 0);
        const Entry* found = 0;
        if (pTable) {
            const Entry* entry = &pTable[(uiSize - 1) & crc];
            if (entry && entry->pNext) {
                do {
                    if (entry->key.pData == akKey.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }

    bool GetAt(const K& akKey, V& arValue) const
    {
        const Entry* entry = Find(akKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }

    uint32_t uiUnknown00;   // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    Entry entries[N];       // fixed-capacity table storage
    Entry* pTable;
};

template <class K, class C, int N, template <class> class S>
class BSTFactoryManager : public S<BSTFactoryManager<K, C, N, S> >
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    BSTStaticHashMapBase<K, const C*, N> creators;
};

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long uiRefCount;   // 08
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class R> class BSTSmartPointer;

// src: PC_PDB_2019 (BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>)
template <>
class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        BSPathingRequest* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& aOther)
    {
        BSPathingRequest* pNew = aOther.pPtr;
        BSPathingRequest* pOld = pPtr;
        if (pNew != pOld) {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }

    BSPathingRequest* pPtr;
};

// src: PC_PDB_2019 (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void UnknownVirtual01();
    virtual void UnknownVirtual02();
    virtual void UnknownVirtual03();
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void UnknownVirtual06();
    virtual void UnknownVirtual07();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual09();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    // src: reasoned (slot 13, the target of Trait<BSTSmartPointer<BSPathingRequest> >::Read)
    virtual bool DoReadPathingRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest);
};

// src: PC_PDB_2019 (PathingStreamLoadGame)
class PathingStreamLoadGame : public BSPathingStreamRead
{
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apBuffer);
    virtual ~PathingStreamLoadGame();

    BGSLoadGameBuffer* pBuffer;
};

// src: PC_PDB_2019 (BSPathingStream::Trait<T>)
namespace BSPathingStream
{
    template <class T> struct Trait;

    template <>
    struct Trait<BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> >
    {
        // @f4-second-body 0x140024db0
        static bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arValue)
        {
            return arStream.DoReadPathingRequest(arValue);
        }
    };
}

// src: PC_PDB_2019 (BGSTopicSubtypeUnion)
class BGSTopicSubtypeUnion
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint64_t uiValue;   // meaning unknown
};

// src: PC_PDB_2019 (BGSProcedureDialogueActivateExecState)
class BGSProcedureDialogueActivateExecState : public BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pWaitLocation;                                          // 08
    const IAIWorldLocation* pTargetTriggerLocation;                                 // 10
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;  // 18
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorToSpeakTo;          // 20
    float fEventWaitTimer;                                                          // 24
    BGSTopicSubtypeUnion TopicSelection;                                            // 28
    BGSProcedureDialogueExecState* pDialogueExecState;                              // 30
    bool bHeadTrackTarget;                                                          // 38
    bool bSceneRequested;                                                           // 39
    bool bScenePlaying;                                                             // 3a
};

// src: PC_PDB_2019 0x1406ca0c0
void BGSProcedureDialogueActivateExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> LocationFactory;
    typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ExecStateFactory;

    bool bhasWaitLocation = false;
    bool bhasTargetTriggerLocation = false;
    bool bhasDialogueExecState = false;

    apLoadGameBuffer->LoadDataEndian(&bhasWaitLocation, 1, 1);
    if (bhasWaitLocation) {
        BSFixedString string;
        FUN_140d06d40(apLoadGameBuffer, string);
        IAIWorldLocation* pLocation = 0;
        const IBSTCreator<IAIWorldLocation>* pCreator;
        if (LocationFactory::QInstance().creators.GetAt(string, pCreator) && pCreator)
            pLocation = pCreator->Create();
        pLocation->LoadGame(apLoadGameBuffer);
        pWaitLocation = pLocation;
    }

    apLoadGameBuffer->LoadDataEndian(&bhasTargetTriggerLocation, 1, 1);
    if (bhasTargetTriggerLocation) {
        BSFixedString string;
        FUN_140d06d40(apLoadGameBuffer, string);
        IAIWorldLocation* pLocation = 0;
        const IBSTCreator<IAIWorldLocation>* pCreator;
        if (LocationFactory::QInstance().creators.GetAt(string, pCreator) && pCreator)
            pLocation = pCreator->Create();
        pLocation->LoadGame(apLoadGameBuffer);
        pTargetTriggerLocation = pLocation;
    }

    apLoadGameBuffer->LoadFormID(hActorToSpeakTo);
    TopicSelection.LoadGame(apLoadGameBuffer);
    pDialogueExecState = 0;

    apLoadGameBuffer->LoadDataEndian(&bhasDialogueExecState, 1, 1);
    if (bhasDialogueExecState) {
        IProcedureTreeExecState* pExecState = 0;
        const IBSTCreator<IProcedureTreeExecState>* pCreator;
        if (ExecStateFactory::QInstance().creators.GetAt(DAT_145a030c8, pCreator) && pCreator)
            pExecState = pCreator->Create();
        pDialogueExecState = static_cast<BGSProcedureDialogueExecState*>(pExecState);
        pDialogueExecState->LoadGame(apLoadGameBuffer, apCustomData);
    }

    apLoadGameBuffer->LoadDataEndian(&bHeadTrackTarget, 1, 1);

    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> sprequest;
    BSPathingStream::Trait<BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> >::Read(stream, sprequest);
    spPathRequest = sprequest;
}
}   // namespace f4m_1406ca0c0

// @f4 0x1406cadd0
namespace f4m_1406cadd0 {
// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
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

class TESFile;

// The base of every form; the virtual functions before +0x7b0 are not named here.  src: PC_PDB_2019 (TESForm layout)
class TESForm {
public:
    virtual ~TESForm();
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
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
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
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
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
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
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
    virtual void Unk3A0();
    virtual void Unk3A8();
    virtual void Unk3B0();
    virtual void Unk3B8();
    virtual void Unk3C0();
    virtual void Unk3C8();
    virtual void Unk3D0();
    virtual void Unk3D8();
    virtual void Unk3E0();
    virtual void Unk3E8();
    virtual void Unk3F0();
    virtual void Unk3F8();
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
    virtual void Unk4A0();
    virtual void Unk4A8();
    virtual void Unk4B0();
    virtual void Unk4B8();
    virtual void Unk4C0();
    virtual void Unk4C8();
    virtual void Unk4D0();
    virtual void Unk4D8();
    virtual void Unk4E0();
    virtual void Unk4E8();
    virtual void Unk4F0();
    virtual void Unk4F8();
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
    virtual void Unk5A0();
    virtual void Unk5A8();
    virtual void Unk5B0();
    virtual void Unk5B8();
    virtual void Unk5C0();
    virtual void Unk5C8();
    virtual void Unk5D0();
    virtual void Unk5D8();
    virtual void Unk5E0();
    virtual void Unk5E8();
    virtual void Unk5F0();
    virtual void Unk5F8();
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
    virtual void Unk6A0();
    virtual void Unk6A8();
    virtual void Unk6B0();
    virtual void Unk6B8();
    virtual void Unk6C0();
    virtual void Unk6C8();
    virtual void Unk6D0();
    virtual void Unk6D8();
    virtual void Unk6E0();
    virtual void Unk6E8();
    virtual void Unk6F0();
    virtual void Unk6F8();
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
    virtual void Unk7A0();
    virtual void Unk7A8();
    // Actor override at vtable +0x7b0.
    virtual void Unk7B0();

    bool IsDeleted() const { return (uint8_t)(iFormFlags >> 5) & 1; }
    bool IsDisabled() const { return (uint8_t)(iFormFlags >> 11) & 1; }

    TESFile** pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
};

class BGSLocation;
class AIProcess;
class BSPathingAvoidNodeArray;

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: PC_PDB_2019 0x1403f8a30
    BGSLocation* GetCurrentLocation() const;
};

// src: PC_PDB_2019 Actor (only the members used here)
class Actor : public TESObjectREFR {
public:
    uint8_t unk030[0x2d0];
    AIProcess* currentProcess;  // +0x300

    // Actor::IsPathingComplete.  src: PC_PDB_2019 0x140daf7c0
    bool FUN_140daf7c0();
    // src: PC_PDB_2019 0x140dae490
    bool SetPathfindingGoal(TESObjectREFR* apTarget, float afGoalRadius, BSPathingAvoidNodeArray* apAvoidNodes);
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 NiPointer<T>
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
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 BSPointerHandle<T,Handle>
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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<T,Manager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// The body of this header template is written out here because the caller's code depends on seeing it.
// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x140023740 (Actor)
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

// A place an actor can be at.  src: PC_PDB_2019 IAIWorldLocation
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    // Whether the reference is at this location.
    virtual bool Unk028(const TESObjectREFR* apRef) const;
};

// src: PC_PDB_2019 BGSProcessParams
class BGSProcessParams {
public:
    Actor* pActor;
};

class IProcedureTreeExecState;

// src: PC_PDB_2019 BGSProcessContext
class BGSProcessContext {
public:
    // src: PC_PDB_2019 0x1407170e0
    void SetNodeSucceeded();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

// src: PC_PDB_2019 IProcedureTreeExecState
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

// src: PC_PDB_2019 BGSTypedItem<T,Base>
template <class T, class Base>
class BGSTypedItem : public Base {
};

// A story manager event for an actor talking to another.  src: PC_PDB_2019 BGSDialogueEvent
class BGSDialogueEvent {
public:
    // src: PC_PDB_2019 0x1407e72e0
    BGSDialogueEvent(BGSLocation* apLocation, TESObjectREFR* apActor1, TESObjectREFR* apActor2);

    uint32_t iLocation;
    uint32_t iActor1;
    uint32_t iActor2;
};

// BGSDialogueEvent's registered story event index (static member).
extern uint32_t DAT_14374ab74;

// src: PC_PDB_2019 BGSStoryEventManager
class BGSStoryEventManager {
public:
    template <class T>
    uint32_t AddEvent(const T& arEvent) { return AddEvent(DAT_14374ab74, &arEvent); }

protected:
    // src: PC_PDB_2019 0x1407ed840
    uint32_t AddEvent(uint32_t auiEventIndex, const void* apEvent);
};

// src: PC_PDB_2019 BSTSingletonImplicit<T>
template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

// The player.
extern Actor* DAT_145aa4388;

class BGSProcedureDialogueExecState;
class BGSTopicSubtypeUnion {
public:
    uint64_t uiValue;
};
class BSPathingRequest;

// src: PC_PDB_2019 BGSProcedureDialogueActivateExecState
class BGSProcedureDialogueActivateExecState : public BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState> {
public:
    const IAIWorldLocation* pWaitLocation;
    const IAIWorldLocation* pTargetTriggerLocation;
    BSPathingRequest* spPathRequest;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorToSpeakTo;
    float fEventWaitTimer;
    BGSTopicSubtypeUnion TopicSelection;
    BGSProcedureDialogueExecState* pDialogueExecState;
    bool bHeadTrackTarget;
    bool bSceneRequested;
    bool bScenePlaying;

protected:
    void ProcessLow(BGSProcessContext& arContext);
};

// src: PC_PDB_2019 0x1406cadd0
void BGSProcedureDialogueActivateExecState::ProcessLow(BGSProcessContext& arContext)
{
    Actor* pActor = arContext.rParams.pActor;
    NiPointer<Actor> sptargetActor;
    if (pActor->currentProcess) {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActorToSpeakTo, sptargetActor);
        if (sptargetActor) {
            if (!sptargetActor->IsDeleted() && !sptargetActor->IsDisabled()) {
                if (pWaitLocation && pWaitLocation->Unk028(pActor)) {
                    if (sptargetActor != DAT_145aa4388) {
                        BGSDialogueEvent actordialogueevent(pActor->GetCurrentLocation(), pActor, sptargetActor);
                        BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(actordialogueevent);
                    }
                } else if (pActor->FUN_140daf7c0()) {
                    pActor->SetPathfindingGoal(sptargetActor, -1.0f, nullptr);
                }
            }
            sptargetActor->Unk7B0();
        }
    }
    arContext.SetNodeSucceeded();
}
}   // namespace f4m_1406cadd0
