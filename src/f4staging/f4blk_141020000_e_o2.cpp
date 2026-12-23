// src/f4staging/f4blk_141020000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14102e560
namespace f4m_14102e560 {
typedef uint64_t code_t(...);

void* FUN_140023740(void*, void*);
uint8_t FUN_140e2a4d0(void*);

uint8_t FUN_14102e560(int64_t a1)
{
  int i2;
  int64_t l3;
  uint8_t u4;
  uint32_t h8[2];
  int64_t s18[2];

  u4 = 0;
  if (*(uint32_t*)(a1 + 0x30) > 0) {
    h8[0] = **(uint32_t**)(a1 + 0x20);
    s18[0] = 0;
    FUN_140023740(h8, s18);
    l3 = s18[0];
    if (s18[0] != 0) {
      int64_t* pProcess = *(int64_t**)(l3 + 0x300);
      if (pProcess != 0) {
        u4 = FUN_140e2a4d0(pProcess);
      }
      int64_t* sub90 = (int64_t*)(l3 + 0x20);
      i2 = _InterlockedExchangeAdd((long*)(sub90 + 1), -1);
      if ((i2 - 1 & 0x3ff) == 0) {
        (**(code_t**)(*sub90 + 8))(sub90);
      }
    }
  }
  return u4;
}
}   // namespace f4m_14102e560

// @f4 0x14102ef00
namespace f4m_14102ef00 {
void FUN_1410302a0(void* a_object, void* a_target);

// A callback of four arguments: runs FUN_1410302a0 on the first two only when the fourth is zero.
void FUN_14102ef00(void* a_object, void* a_target, void* a_extra, int a_code)
{
	if (a_code == 0)
		FUN_1410302a0(a_object, a_target);
}
}   // namespace f4m_14102ef00

// @f4 0x14102ef20
namespace f4m_14102ef20 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool FUN_140023740(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    FUN_140023740(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ab60(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    FUN_14000ab60(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;

// src: symbol map (NiPointer<T>)
template <class T>
struct NiPointer
{
    T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount;

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pointer;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

class CombatGroup;

// src: PC_PDB_2019 (AITimer)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fTime;
};

// src: PC_PDB_2019 (BGSWorldLocation)
class BGSWorldLocation
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatTarget)
class CombatTarget
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, const CombatGroup* apGroup) const;

    uint8_t pad00[0xd0];
};

// src: PC_PDB_2019 (CombatActor)
class CombatActor
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, const CombatGroup* apGroup) const;

    uint8_t pad00[0x10];
};

class CombatController : public CombatObjectSaved
{
};

// src: PC_PDB_2019 (CombatMember)
class CombatMember : public CombatActor
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, const CombatGroup* apGroup) const
    {
        CombatActor::SaveGame(apSaveGameBuffer, apGroup);
        CombatObjectSaved::Save(apSaveGameBuffer, spCombatController.m_pObject);
    }

    NiPointer<CombatController> spCombatController;     // 10 src: reasoned name
};

class CombatCluster : public CombatObjectSaved
{
};

class CombatGroupDetectionListener;

// src: PC_PDB_2019 (CombatSearchLocation)
class CombatSearchLocation
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x30];
};

// src: reasoned name (saves the form ID of the reference behind a handle)
inline void SaveRef(BGSSaveGameBuffer* buffer, const ObjectRefHandle& handle)
{
    RefPointer ref = LookupRef(handle);
    buffer->SaveFormID(ref.m_pointer, 0);
    if (ref.m_pointer)
        ref.m_pointer->DecRefHandle();
}

// src: PC_PDB_2019 (CombatSearchDoor)
class CombatSearchDoor
{
public:
    __forceinline void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
    {
        SaveRef(apSaveGameBuffer, hDoor);
        SaveRef(apSaveGameBuffer, hLinkedDoor);
        apSaveGameBuffer->Write(bSearched);
        apSaveGameBuffer->Write(bLinkedSearched);
        apSaveGameBuffer->Write(bLocked);
    }

    ObjectRefHandle hDoor;          // 00 src: reasoned name
    ObjectRefHandle hLinkedDoor;    // 04 src: reasoned name
    bool bSearched;                 // 08 src: reasoned name
    bool bLinkedSearched;           // 09 src: reasoned name
    bool bLocked;                   // 0a src: reasoned name
};

// src: PC_PDB_2019 (BSPathingStreamWrite)
class BSPathingStreamWrite
{
};

// src: PC_PDB_2019 (PathingStreamSaveGame); storage with its out-of-line constructor and destructor
struct PathingStreamSaveGame : public BSPathingStreamWrite
{
    // src: symbol map (PathingStreamSaveGame::PathingStreamSaveGame)
    PathingStreamSaveGame* FUN_140f3fe10(BGSSaveGameBuffer* apSaveGameBuffer);
    // src: symbol map (PathingStreamSaveGame::~PathingStreamSaveGame)
    void FUN_140f3fe30();

    void* m_vtable;
    BGSSaveGameBuffer* m_buffer;
};

// src: PC_PDB_2019 (BSPathingLOSGridMap)
class BSPathingLOSGridMap
{
public:
    virtual ~BSPathingLOSGridMap();
    virtual void vf01();
    // src: reasoned name (slot 2, writes the map to a pathing stream)
    virtual void SaveGame(BSPathingStreamWrite& arStream) const;
};

// src: PC_PDB_2019 (CombatBlackboard)
class CombatBlackboard
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 (CombatGroup)
class CombatGroup
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    uint32_t uiGroupID;                                         // 00
    uint32_t uiGroupNum;                                        // 04
    BSTArray<CombatTarget> TargetArray;                         // 08
    BSTArray<CombatMember> MemberArray;                         // 20
    NiPointer<CombatGroupDetectionListener> spDetectionListener; // 38
    BSTArray<NiPointer<CombatCluster> > ClusterArray;           // 40
    AITimer CombatStrengthTimer;                                // 58
    AITimer UpdateTimer;                                        // 60
    AITimer CombatMusicUpdateTimer;                             // 68
    AITimer StealthPointUpdateTimer;                            // 70
    CombatBlackboard* pCombatBlackboard;                        // 78
    float fMemberTotalHealth;                                   // 80
    float fMemberWeightedDPS;                                   // 84
    float fMemberCombatStrength;                                // 88
    float fTargetTotalHealth;                                   // 8c
    float fTargetWeightedDPS;                                   // 90
    float fTargetCombatStrength;                                // 94
    uint32_t uiSearchCount;                                     // 98
    BSTSmartPointer<BSPathingLOSGridMap> spPathingLOSGridMap;   // a0
    AITimer SearchUpdateTimer;                                  // a8
    AITimer SearchAreaUpdateTimer;                              // b0
    AITimeStamp fSearchStartedTimeStamp;                        // b8
    ActorHandle hSearchingMember;                               // bc
    BGSWorldLocation SearchCenter;                              // c0
    float fSearchRadius;                                        // d8
    BSTArray<CombatSearchLocation> SearchLocations;             // e0
    BSTArray<CombatSearchDoor> SearchTeleportDoors;             // f8
    uint32_t uiInitializedMemberCount;                          // 110
    uint32_t uiFleeingMemberCount;                              // 114
    uint32_t uiNonFleeingMemberCount;                           // 118
    char cCombatMusicState;                                     // 11c
    uint8_t Lock[0x128 - 0x120];                                // 120
};

// src: PC_PDB_2019 0x14102ef20
void CombatGroup::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    const BSTArray<CombatTarget>* targets = &TargetArray;
    const uint32_t targetCount = targets ? TargetArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(targetCount);
    for (uint32_t i = 0; i < targetCount; ++i)
        (*targets)[i].SaveGame(apSaveGameBuffer, this);

    const BSTArray<CombatMember>* members = &MemberArray;
    const uint32_t memberCount = members ? MemberArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(memberCount);
    for (uint32_t i = 0; i < memberCount; ++i)
        (*members)[i].SaveGame(apSaveGameBuffer, this);

    const BSTArray<NiPointer<CombatCluster> >* clusters = &ClusterArray;
    const uint32_t clusterCount = clusters ? ClusterArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(clusterCount);
    for (uint32_t i = 0; i < clusterCount; ++i)
        CombatObjectSaved::Save(apSaveGameBuffer, (*clusters)[i].m_pObject);

    UpdateTimer.SaveGame(apSaveGameBuffer);
    StealthPointUpdateTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(uiSearchCount);
    if (uiSearchCount > 0) {
        SaveActor(apSaveGameBuffer, hSearchingMember);
        SearchUpdateTimer.SaveGame(apSaveGameBuffer);
        SearchAreaUpdateTimer.SaveGame(apSaveGameBuffer);
        fSearchStartedTimeStamp.SaveGame(apSaveGameBuffer);
        SearchCenter.SaveGame(apSaveGameBuffer);
        apSaveGameBuffer->Write(fSearchRadius);

        const BSTArray<CombatSearchLocation>* locations = &SearchLocations;
        const uint32_t locationCount = locations ? SearchLocations.size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(locationCount);
        for (uint32_t i = 0; i < locationCount; ++i)
            (*locations)[i].SaveGame(apSaveGameBuffer);

        const BSTArray<CombatSearchDoor>* doors = &SearchTeleportDoors;
        const uint32_t doorCount = doors ? SearchTeleportDoors.size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(doorCount);
        for (uint32_t i = 0; i < doorCount; ++i)
            (*doors)[i].SaveGame(apSaveGameBuffer);

        const bool hasGridMap = spPathingLOSGridMap.m_pointer != 0;
        apSaveGameBuffer->Write(hasGridMap);
        if (hasGridMap) {
            PathingStreamSaveGame stream;
            stream.FUN_140f3fe10(apSaveGameBuffer);
            spPathingLOSGridMap.m_pointer->SaveGame(stream);
            stream.FUN_140f3fe30();
        }
    }
    CombatStrengthTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fMemberTotalHealth);
    apSaveGameBuffer->Write(fMemberWeightedDPS);
    apSaveGameBuffer->Write(fMemberCombatStrength);
    apSaveGameBuffer->Write(fTargetTotalHealth);
    apSaveGameBuffer->Write(fTargetWeightedDPS);
    apSaveGameBuffer->Write(fTargetCombatStrength);
    CombatMusicUpdateTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(cCombatMusicState);
    pCombatBlackboard->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_14102ef20
