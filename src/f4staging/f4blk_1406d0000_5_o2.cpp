// src/f4staging/f4blk_1406d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x1406d5360
namespace f4m_1406d5360 {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void FUN_141b41ca0();       // constructor (empty string)
    void FUN_141b41e60();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class TESObjectREFR;

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    // src: reasoned name (slot 1, the save version being loaded)
    virtual uint8_t GetVersion() const;

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
    void FUN_140d06d40(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};

// src: RTTI (IPackageDataAIWorldLocationHandle)
class IPackageDataAIWorldLocationHandle : public IPackageDataAIWorldLocationHandleBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    IPackageData* GetByUID(uint8_t uid) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer() : m_pointer(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* pointer = other.m_pointer;
        T* old = m_pointer;
        if (pointer != old) {
            if (pointer)
                _InterlockedIncrement(&pointer->m_refCount);
            m_pointer = pointer;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void FUN_140f3fa20(BGSLoadGameBuffer* buffer);                // constructor
    void FUN_140f3fa40();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void LoadGame(BGSLoadGameBuffer* buffer);

    float m_time;
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ProcedureTreeExecStateFactory;

extern const BSFixedString DAT_1458ceba8;      // type name of the travel exec state

// src: RTTI (BGSProcedureTravelExecState)
class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
};

// src: PC_PDB_2019 (BGSProcedureFleeExecState)
class BGSProcedureFleeExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pLocation;                                                  // 08
    BGSProcedureTravelExecState* pTravelExecState;                                      // 10
    BSTSmartPointer<BSPathingRequest> spRequest;                                        // 18
    NiPoint3 pFleePoint;                                                                // 20
    float fFleeDist;                                                                    // 2c
    float fFleeDestinationRadius;                                                       // 30
    float fAvoidNodeRadius;                                                             // 34
    float fDialogueTimer;                                                               // 38
    float fMaxDistRemaining;                                                            // 3c
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> AvoidRefsA;         // 40
    BSPointerHandle<TESObjectREFR> hTeleportDoor;                                       // 58
    BSPointerHandle<TESObjectREFR> hRefFleeTo;                                          // 5c
    bool bFleeSucceeded;                                                                // 60
    bool bUseDynamicGoalLocation;                                                       // 61
    bool bForgetDeadThreats;                                                            // 62
    bool bQuiet;                                                                        // 63
    bool bFaceFleeTarget;                                                               // 64
};

// src: PC_PDB_2019 0x1406d5360
void BGSProcedureFleeExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, sizeof(bhasLocation), sizeof(bhasLocation));
    if (bhasLocation) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pLocation = location;
        string.FUN_141b41e60();
    }
    bool btravelExecState;
    apLoadGameBuffer->LoadDataEndian(&btravelExecState, sizeof(btravelExecState), sizeof(btravelExecState));
    if (btravelExecState) {
        IProcedureTreeExecState* state = 0;
        IBSTCreator<IProcedureTreeExecState>* creator = BSTSingletonImplicit<ProcedureTreeExecStateFactory>::QInstance().GetCreator(DAT_1458ceba8);
        if (creator)
            state = creator->Create();
        pTravelExecState = static_cast<BGSProcedureTravelExecState*>(state);
        pTravelExecState->LoadGame(apLoadGameBuffer, apCustomData);
    }
    apLoadGameBuffer->LoadDataEndian(&pFleePoint, sizeof(pFleePoint), sizeof(pFleePoint.x));
    apLoadGameBuffer->LoadDataEndian(&fFleeDist, sizeof(fFleeDist), sizeof(fFleeDist));
    apLoadGameBuffer->LoadDataEndian(&fFleeDestinationRadius, sizeof(fFleeDestinationRadius), sizeof(fFleeDestinationRadius));
    apLoadGameBuffer->LoadDataEndian(&fAvoidNodeRadius, sizeof(fAvoidNodeRadius), sizeof(fAvoidNodeRadius));
    apLoadGameBuffer->LoadDataEndian(&fDialogueTimer, sizeof(fDialogueTimer), sizeof(fDialogueTimer));
    apLoadGameBuffer->LoadDataEndian(&fMaxDistRemaining, sizeof(fMaxDistRemaining), sizeof(fMaxDistRemaining));
    const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    AvoidRefsA.SetSize(count);
    for (uint32_t i = 0; i < count; ++i)
        apLoadGameBuffer->LoadFormID(AvoidRefsA[i]);
    apLoadGameBuffer->LoadFormID(hTeleportDoor);
    apLoadGameBuffer->LoadFormID(hRefFleeTo);
    apLoadGameBuffer->LoadDataEndian(&bFleeSucceeded, sizeof(bFleeSucceeded), sizeof(bFleeSucceeded));
    apLoadGameBuffer->LoadDataEndian(&bUseDynamicGoalLocation, sizeof(bUseDynamicGoalLocation), sizeof(bUseDynamicGoalLocation));
    PathingStreamLoadGame stream;
    stream.FUN_140f3fa20(apLoadGameBuffer);
    stream.Stream().ReadRequest(spRequest);
    stream.FUN_140f3fa40();
}
}   // namespace f4m_1406d5360

// @f4 0x1406d5640
namespace f4m_1406d5640 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Handle(Arg* arg) = 0;  // vtable +0xd0
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_1406d5640(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_1406d5640(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_1406d5640

// @f4 0x1406d5d20
namespace f4m_1406d5d20 {
// src: PC_PDB_2019 0x1406d5d20 (Shared/AI/BGSProcedureFlee.cpp)

// The value of a handle that refers to nothing.
extern uint32_t DAT_1438cce04;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
    BSPointerHandle& operator=(const BSPointerHandle& aRhs)
    {
        this->uiHandle = aRhs.uiHandle;
        return *this;
    }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t QRefCount() const { return uiRefCount & 0x3ff; }
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;   // 08
};

class TESObjectCELL;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t unk030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;   // b8
    uint8_t unk0c0[0xd0 - 0xc0];
    NiPoint3 Location;            // d0 (OBJ_REFR::location)
    uint8_t unk0dc[0x110 - 0xdc];
};

class Actor : public TESObjectREFR {
};

// A smart pointer to a reference-counted handle object.
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apObject)
    {
        T* old = m_pObject;
        if (old != apObject) {
            m_pObject = apObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && apObject->QRefCount() == 0)
            return BSPointerHandle<T>();
        return CreateHandle(apObject);
    }
};

class TESDataHandler {
public:
    void EnumReferencesCloseToPoint(TESObjectCELL* apCell, const NiPoint3& arPoint, float afRadius, const NiPoint3& arCenter,
                                    float afCenterRadius, bool (*apCallback)(TESObjectREFR*, __int64), __int64 aiUserData);
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler singleton
extern float DAT_142cf41fc;             // search radius for teleport doors

// TESObjectREFR::GetPersistFlagValue in the symbol map.
bool FUN_1403f4da0(TESObjectREFR* apRef);

// TrySetReferenceTarget: keeps the nearest teleport door away from the threat.
bool FUN_1406d6460(TESObjectREFR* apRef, TESObjectREFR* apActor);

// The threat being fled from and the door found, shared with the search callback.
extern TESObjectREFR* DAT_145a052a0;
extern NiPointer<TESObjectREFR> DAT_145a052d0;

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureFleeExecState : public IProcedureTreeExecState {
protected:
    bool FindTeleportDoor(Actor* apActor, TESObjectREFR* apThreat);

    uint8_t unk08[0x58 - 0x08];
    BSPointerHandle<TESObjectREFR> hTeleportDoor;   // 58
    BSPointerHandle<TESObjectREFR> hRefFleeTo;      // 5c
    bool bFleeSucceeded;                            // 60
    bool bUseDynamicGoalLocation;                   // 61
    bool bForgetDeadThreats;                        // 62
    bool bQuiet;                                    // 63
    bool bFaceFleeTarget;                           // 64
};

bool BGSProcedureFleeExecState::FindTeleportDoor(Actor* apActor, TESObjectREFR* apThreat)
{
    if (!bUseDynamicGoalLocation)
        return false;
    if (!apThreat)
        return false;

    DAT_145a052a0 = apThreat;
    if (FUN_1403f4da0(apActor)) {
        DAT_1458cf080->EnumReferencesCloseToPoint(apActor->pParentCell, apActor->Location, DAT_142cf41fc, apActor->Location,
                                                  DAT_142cf41fc, (bool (*)(TESObjectREFR*, __int64))FUN_1406d6460, (__int64)apActor);
    }

    hTeleportDoor = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(DAT_145a052d0);
    bool found = DAT_145a052d0 != 0;
    DAT_145a052a0 = 0;
    DAT_145a052d0 = 0;
    return found;
}
}   // namespace f4m_1406d5d20

// @f4 0x1406d5e20
namespace f4m_1406d5e20 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

struct Owner {
    char unknown000[0x40];
    Member member;

    void FUN_1406d5e20();
};

void FUN_1406d7ae0(Member* member, Owner** owner, int flags);

// Registers this object with its member.
void Owner::FUN_1406d5e20()
{
    Owner* self = this;
    FUN_1406d7ae0(&member, &self, 0);
}
}   // namespace f4m_1406d5e20
