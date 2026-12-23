// src/f4staging/f4blk_141620000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"

// @f4 0x141627080
#pragma push_macro("VSLOT")
namespace f4m_141627080 {
// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

#define VSLOT(n) virtual void VirtualSlot##n();

// stand-in: only the virtual slots used here
class hkbRagdollInterface
{
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03)
    virtual bool isInWorld() const;     // slot 4 (+0x20)
    VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14)
    virtual void removeFromWorld();     // slot 15 (+0x78)
};

class hkbnpRagdollInterface : public hkbRagdollInterface
{
};

namespace BSRagdollUtils
{
    hkbnpRagdollInterface* GetNPRagdollInterface(hkbRagdollInterface* apRagdollInterface);
}

// stand-in for hkbCharacter (only the members used here)
class hkbCharacter
{
public:
    uint8_t pad00[0x48];
    hkbRagdollInterface* m_ragdollInterface;   // 48
};

class BShkbAnimationGraph
{
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03)
    virtual bool RemoveRagdollFromPhysicsWorldImpl();   // slot 4 (+0x20)
    VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09)
    VSLOT(10) VSLOT(11)
    virtual void VirtualSlot12(bool abEnable);          // slot 12 (+0x60)

    uint8_t pad008[0x1c8 - 0x8];
    hkbCharacter CharacterInstance;                     // 1C8
    uint8_t pad218[0x3b8 - 0x218];
    bhkWorld* pPhysicsWorld;                            // 3B8
};

// src: PC_PDB_2019 0x141627080
bool BShkbAnimationGraph::RemoveRagdollFromPhysicsWorldImpl()
{
    hkbnpRagdollInterface* pRagdoll = BSRagdollUtils::GetNPRagdollInterface(CharacterInstance.m_ragdollInterface);
    if (pPhysicsWorld && pRagdoll)
    {
        bhkWorldLock lock(pPhysicsWorld, bhkWorldLock::kWrite);
        if (CharacterInstance.m_ragdollInterface->isInWorld())
            CharacterInstance.m_ragdollInterface->removeFromWorld();
        VirtualSlot12(false);
    }
    return pRagdoll && !pRagdoll->isInWorld();
}
}   // namespace f4m_141627080
#pragma pop_macro("VSLOT")

// @f4 0x1416271b0
namespace f4m_1416271b0 {
// MemoryManager singleton storage (cbuffer, initialized data) and its init fence (uiinitFence, bss).
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class ScrapHeap {
public:
    void Deallocate(void* apMemory);
};

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// hkString::memCpy: the symbol map names this address hkString::memSet, but its body forwards to memcpy.
void FUN_1416550a0(void* dst, const void* src, int n);

class hkbGeneratorOutput {
public:
    enum StandardTracks {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    struct TrackHeader {
        short m_capacity;          // 00
        short m_numData;           // 02
        short m_dataOffset;        // 04: byte offset of the track's data from the start of the Tracks block
        short m_elementSizeBytes;  // 06
        float m_onFraction;        // 08
        char m_flags;              // 0C
        char m_type;               // 0D
    };

    struct TrackMasterHeader {
        int m_numBytes;    // 00
        int m_numTracks;   // 04
        int m_unused08;    // 08
        int m_unused0C;    // 0C
    };

    struct Tracks {
        TrackMasterHeader m_masterHeader;   // 00
        TrackHeader m_trackHeaders[1];      // 10
    };

    hkbGeneratorOutput(Tracks* tracks) : m_tracks(tracks), m_deleteTracks(false) {}
    ~hkbGeneratorOutput() {
        if (m_deleteTracks) {
            hkDeallocate(m_tracks);
        }
    }

    bool isValid(int track) const {
        // a track counts as valid only while its header's flag bit 0x10 is clear
        return m_tracks->m_masterHeader.m_numTracks > track && !(m_tracks->m_trackHeaders[track].m_flags & 0x10);
    }
    void* getTrackData(int track) const {
        return reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[track].m_dataOffset;
    }

    // An hkQsTransformf is three vectors: translation, rotation, scale.
    const hkVector4f* getWorldFromModel() const { return static_cast<const hkVector4f*>(getTrackData(TRACK_WORLD_FROM_MODEL)); }
    hkVector4f* accessWorldFromModel() { return static_cast<hkVector4f*>(getTrackData(TRACK_WORLD_FROM_MODEL)); }
    int getNumPoseLocal() const { return isValid(TRACK_POSE) ? m_tracks->m_trackHeaders[TRACK_POSE].m_numData : 0; }
    const hkQsTransformf* getPoseLocal() const { return static_cast<const hkQsTransformf*>(getTrackData(TRACK_POSE)); }
    hkQsTransformf* accessPoseLocal() { return static_cast<hkQsTransformf*>(getTrackData(TRACK_POSE)); }

    Tracks* m_tracks;      // 00
    bool m_deleteTracks;   // 08
};

class hkbBehaviorGraph;
class hkbCharacterSetup;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbContext;

class hkbRagdollDriver {
public:
    void driveToPose(float deltaTime, const hkbContext& context, hkbGeneratorOutput& inOut);
};

// Only the members this unit touches are named; the rest are listed by offset.
class hkbCharacter : public hkReferencedObject {
public:
    void* pUnknown10;                            // 10
    void* pUnknown18;                            // 18
    void* pUnknown20;                            // 20
    void* pUnknown28;                            // 28
    hkbGeneratorOutput* m_generatorOutput;       // 30
    void* pUnknown38;                            // 38
    hkbRagdollDriver* m_ragdollDriver;           // 40
    void* pUnknown48;                            // 48
    void* pUnknown50;                            // 50
    void* pUnknown58;                            // 58
    void* pUnknown60;                            // 60
    void* pUnknown68;                            // 68
    void* pUnknown70;                            // 70
    hkbCharacterSetup* m_setup;                  // 78
    void* pUnknown80;                            // 80
    void* pUnknown88;                            // 88
    void* pUnknown90;                            // 90
    void* pUnknown98;                            // 98
    void* pUnknownA0;                            // A0
    void* pUnknownA8;                            // A8
    void* pUnknownB0;                            // B0
    void* pUnknownB8;                            // B8
    void* pUnknownC0;                            // C0
    void* pUnknownC8;                            // C8
    void* pUnknownD0;                            // D0
};

class hkbContext {
public:
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface, hkbAttachmentManager* attachmentManager);
    ~hkbContext();

    void* pUnknown00;   // 00
    void* pUnknown08;   // 08
    void* pUnknown10;   // 10
    void* pUnknown18;   // 18
    void* pUnknown20;   // 20
    void* pUnknown28;   // 28
    void* pUnknown30;   // 30
    void* pUnknown38;   // 38
    void* pUnknown40;   // 40
    void* pUnknown48;   // 48
    void* pUnknown50;   // 50
    void* pUnknown58;   // 58
};

class bhkWorld {
public:
    void* pUnknown00;                         // 00
    void* pUnknown08;                         // 08
    void* pUnknown10;                         // 10
    void* pUnknown18;                         // 18
    void* pUnknown20;                         // 20
    void* pUnknown28;                         // 28
    hkbPhysicsInterface* pPhysicsInterface;   // 30
};

class BShkbAutoScrapTracks;
class hkbBehaviorGraph;

// `anonymous namespace'::BShkbAutoScrapTracks::BShkbAutoScrapTracks. Declared noalias: it writes only the object it
// builds (and heap memory it allocates), so the caller keeps the built track pointer in a register.
__declspec(noalias) void FUN_141632ef0(BShkbAutoScrapTracks* tracks, hkbCharacter* character, hkbBehaviorGraph* behaviorGraph,
                   hkbGeneratorOutput::Tracks* externalBuffer);

// A track buffer on the scrap heap for the character's graph (or an external buffer, which it does not free).
class BShkbAutoScrapTracks {
public:
    // The out-of-line constructor (anonymous namespace, so called by placeholder).
    BShkbAutoScrapTracks(hkbCharacter* character, hkbBehaviorGraph* behaviorGraph, hkbGeneratorOutput::Tracks* externalBuffer) {
        FUN_141632ef0(this, character, behaviorGraph, externalBuffer);
    }
    ~BShkbAutoScrapTracks() {
        if (!bExternalBuffer) {
            MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(pTracks);
        }
    }

    hkbGeneratorOutput::Tracks* pTracks;   // 00
    bool bExternalBuffer;                  // 08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class T, unsigned int N>
class BSTSmallArray {
public:
    unsigned int uiCapacity;   // 00: the high bit marks the inline storage
    union {
        T* pHeap;                                     // 08
        __declspec(align(8)) char LocalBuffer[sizeof(T) * N];   // 08: inline storage for N elements
    };
    unsigned int uiSize;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> Sinks;                // 00
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> PendingRegisters;     // 18
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> PendingUnregisters;   // 30
    BSSpinLock Lock;                                                            // 48
    bool bNotifying;                                                            // 50
};

class BSIntrusiveRefCounted {
public:
    volatile unsigned int uiRefCount;
};

class BSIRagdollDriver {
public:
    virtual ~BSIRagdollDriver();                       // 00
    virtual void VirtualSlot01();                      // 01
    virtual void VirtualSlot02();                      // 02
    virtual bool AddRagdollToPhysicsWorldImpl() = 0;   // 03
    virtual bool RemoveRagdollFromPhysicsWorldImpl() = 0;   // 04
    virtual void VirtualSlot05();                      // 05
    virtual void VirtualSlot06() = 0;                  // 06: unnamed; the graph's override resets the ragdoll driver
    virtual void InitRagdollImpl() = 0;                // 07
};

class hkbEventPayload;
class BSFlattenedBoneRef;
class BShkNonTransformController;
class BSBoneLODSetting;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
class BSMovementDataChangedEvent;
class BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class NiAVObject;
class BShkbAnimationGraphSwapData;
namespace BShkbHkxDB {
class ProjectDBData;
}

// src: PC_PDB_2019 (layout)
class BShkbAnimationGraph : public BSIRagdollDriver,
                            public BSIntrusiveRefCounted,
                            public BSTEventSource<BSActiveGraphIfInactiveEvent>,
                            public BSTEventSource<BSAnimationGraphEvent>,
                            public BSTEventSource<BSMovementDataChangedEvent>,
                            public BSTEventSource<BSSubGraphActivationUpdate>,
                            public BSTEventSource<BSTransformDeltaEvent> {
public:
    struct PushediStateInfo {
        int iUnknown00;
        int iUnknown04;
        void* pUnknown08;
    };
    struct PushedSpeedContourInfo {
        void* pUnknown00;
        void* pUnknown08;
        void* pUnknown10;
    };

private:
    virtual bool AddRagdollToPhysicsWorldImpl();
    virtual bool RemoveRagdollFromPhysicsWorldImpl();
    virtual void VirtualSlot06();
    virtual void InitRagdollImpl();

public:
    hkbCharacter CharacterInstance;                                                         // 1C8
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA;                       // 2A0
    BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator> NonTransControllerA;       // 2B8
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> BoneLODA;                             // 2D0
    BSTSmallArray<hkRefPtr<hkbEventPayload>, 1> LoadedEventPayloadA;                        // 2E8
    BSTSmallArray<BSTTuple<int, PushediStateInfo>, 1> iStateQueueA;                         // 300
    BSTSmallArray<PushedSpeedContourInfo, 1> SpeedContourQueueA;                            // 328
    float fInterpolationTimeOffsetA[2];                                                     // 350
    BSSpinLock SwapDataLock;                                                                // 358
    BSFixedString ProjectName;                                                              // 360
    void* ProjectHandle;                                                                    // 368
    BShkbHkxDB::ProjectDBData* pProjectDBData;                                              // 370
    hkbBehaviorGraph* sphkbBehaviorGraph;                                                   // 378
    unsigned __int64 uiHolderID;                                                            // 380
    NiAVObject* spSkeletonRoot;                                                             // 388
    hkbGeneratorOutput* pOutput;                                                            // 390
    hkbGeneratorOutput* pLastOutput;                                                        // 398
    BShkbAnimationGraphSwapData* pSwapData;                                                 // 3A0
    float fTimestep;                                                                        // 3A8
    float fCurrentOutputWeight;                                                             // 3AC
    float fPreviousOutputWeight;                                                            // 3B0
    bhkWorld* pPhysicsWorld;                                                                // 3B8
    unsigned short usNumBones;                                                              // 3C0
    bool bDirtyNonTransTargets;                                                             // 3C2
    bool bIsInLoad;                                                                         // 3C3
    bool bIsInActivate;                                                                     // 3C4
    bool bUpdate;                                                                           // 3C5
    bool bGenerate;                                                                         // 3C6
    bool bUseBoneLOD;                                                                       // 3C7
    bool bControlsGamebryoAnimation;                                                        // 3C8
};

// src: PC_PDB_2019 0x1416271b0
void BShkbAnimationGraph::InitRagdollImpl() {
    if (CharacterInstance.m_ragdollDriver && CharacterInstance.m_setup) {
        VirtualSlot06();
        BShkbAutoScrapTracks tracks(&CharacterInstance, sphkbBehaviorGraph, 0);
        hkbGeneratorOutput temp(tracks.pTracks);
        const hkVector4f* sourceWorldFromModel = CharacterInstance.m_generatorOutput->getWorldFromModel();
        hkVector4f* worldFromModel = temp.accessWorldFromModel();
        worldFromModel[0] = sourceWorldFromModel[0];
        worldFromModel[1] = sourceWorldFromModel[1];
        worldFromModel[2] = sourceWorldFromModel[2];
        FUN_1416550a0(temp.accessPoseLocal(), CharacterInstance.m_generatorOutput->getPoseLocal(),
                      temp.getNumPoseLocal() * 3 * sizeof(hkVector4f));
        hkbContext context(&CharacterInstance, pPhysicsWorld ? pPhysicsWorld->pPhysicsInterface : 0, 0);
        CharacterInstance.m_ragdollDriver->driveToPose(0.0f, context, temp);
    }
}
}   // namespace f4m_1416271b0
