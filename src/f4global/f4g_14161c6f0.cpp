#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbGeneratorOutput.h"
#include "MemoryManager.h"

// hkbGeneratorOutput::Tracks (Havok 2014.1 hkbGeneratorOutput.h): a master header, then one 0x10-byte header per track.
struct hkbGeneratorOutput::Tracks
{
    struct TrackMasterHeader
    {
        int m_numBytes;      // 0x0
        int m_numTracks;     // 0x4
        char m_unused[8];    // 0x8
    };
    struct TrackHeader
    {
        short m_capacity;          // 0x0
        short m_numData;           // 0x2
        short m_dataOffset;        // 0x4
        short m_elementSizeBytes;  // 0x6
        float m_onFraction;        // 0x8
        unsigned char m_flags;     // 0xC
        signed char m_type;        // 0xD
        char pad0E[2];
    };
    TrackMasterHeader m_masterHeader;  // 0x00
    TrackHeader m_trackHeaders[1];     // 0x10
};

enum
{
    TRACK_WORLD_FROM_MODEL = 0,
    TRACK_POSE = 2,
    TRACK_FLAG_INVALID = 0x10,
};

static inline bool IsTrackValid(const hkbGeneratorOutput& arOutput, int aiTrack)
{
    return arOutput.m_tracks->m_masterHeader.m_numTracks > aiTrack && (arOutput.m_tracks->m_trackHeaders[aiTrack].m_flags & TRACK_FLAG_INVALID) == 0;
}
static inline bool IsTrackOn(const hkbGeneratorOutput& arOutput, int aiTrack)
{
    if (!IsTrackValid(arOutput, aiTrack))
        return false;
    return !(arOutput.m_tracks->m_trackHeaders[aiTrack].m_onFraction <= 0.0f);
}
static inline int GetNumPoseLocal(const hkbGeneratorOutput& arOutput)
{
    if (IsTrackValid(arOutput, TRACK_POSE))
        return arOutput.m_tracks->m_trackHeaders[TRACK_POSE].m_numData;
    return 0;
}
static inline hkQsTransformf& AccessTrackTransform(const hkbGeneratorOutput& arOutput, int aiTrack)
{
    return *reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(arOutput.m_tracks) + arOutput.m_tracks->m_trackHeaders[aiTrack].m_dataOffset);
}

static inline hkQsTransformf GetTrackTransform(const hkbGeneratorOutput& arOutput, int aiTrack)
{
    return *reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(arOutput.m_tracks) + arOutput.m_tracks->m_trackHeaders[aiTrack].m_dataOffset);
}

class hkaSkeleton;
class hkbPhysicsInterface;
class hkbAttachmentManager;
struct hkbContext
{
    char data[0x60];
};
class hkbBehaviorGraph;

struct hkbCharacterSetup
{
    char pad00[0x20];
    hkaSkeleton* m_animationSkeleton;  // 0x20
};

class hkbRagdollDriver
{
public:
    char pad00[0x1E];
    bool m_flag1E;  // 0x1E
};

struct hkbCharacter
{
    char pad00[0x30];
    hkbGeneratorOutput* m_generatorOutput;  // 0x30
    char pad38[0x8];
    hkbRagdollDriver* m_ragdollDriver;      // 0x40
    char pad48[0x30];
    hkbCharacterSetup* m_setup;             // 0x78
};

struct bhkWorld
{
    char pad00[0x30];
    hkbPhysicsInterface* spBehaviorInterface;  // 0x30
};

class ScrapHeap
{
public:
    void Deallocate(void* apMemory);
};

// `anonymous namespace'::BShkbAutoScrapTracks: generator tracks from the working memory or the thread's scrap heap
struct BShkbAutoScrapTracks;
// The constructor (0x141632ef0) is defined in this source file, so the game's compiler could see that it never keeps
// `this`: the tracks pointer stays in a register until the scrap-heap free. noalias states that for a lone unit.
__declspec(noalias) void FUN_141632ef0(BShkbAutoScrapTracks* apThis, const hkbCharacter& arCharacter, const hkbBehaviorGraph& arGraph, void* apWorkingMemory);
struct BShkbAutoScrapTracks
{
    BShkbAutoScrapTracks(const hkbCharacter& arCharacter, const hkbBehaviorGraph& arGraph, void* apWorkingMemory) { FUN_141632ef0(this, arCharacter, arGraph, apWorkingMemory); }

    hkbGeneratorOutput::Tracks* pTracks;  // 0x0
    bool bInWorkingMemory;                // 0x8
};
void FUN_141627e00(hkbGeneratorOutput& arOutput, unsigned int auiNumData, const hkaSkeleton& arSkeleton);  // SetNumData
void FUN_14188b200(const hkbGeneratorOutput& arFrom, hkbGeneratorOutput& arTo);   // hkbGeneratorOutputUtils::copyGeneratorOutput
void FUN_14188b750(hkbGeneratorOutput::Tracks* apTracks);                          // hkbGeneratorOutputUtils::initOffsets
void FUN_141720530(hkbContext* apThis, hkbCharacter* apCharacter, hkbPhysicsInterface* apPhysics, hkbAttachmentManager* apAttachments);
void FUN_1417205b0(hkbContext* apThis);
void FUN_1416ff3a0(hkbRagdollDriver* apThis, const hkbContext& arContext, float afTimestep, hkbGeneratorOutput& arOutput);  // postPhysics
void FUN_1416550a0(void* apDest, const void* apSrc, int aiBytes);  // hkString
extern float DAT_146542c24;
extern char DAT_1438cc980[];            // MemoryManager::Instance()::cbuffer
extern unsigned int DAT_1438cce00;      // MemoryManager::Instance()::uiinitFence
void FUN_141b0f450(char* apBuffer, unsigned int* apInitFence);  // MemoryManager::UpdateInitState
static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

struct DeferredMove
{
    hkQsTransformf kWorldFromModel;
};

class BShkbAnimationGraph;
void FUN_14161d9a0(BShkbAnimationGraph* apThis, unsigned short ausNumBones, DeferredMove* apDeferredMove);   // InterpPose
unsigned short FUN_14161e410(const BShkbAnimationGraph* apThis, float afWeight, hkbGeneratorOutput& arOutput, unsigned short ausMax);  // BlendPoses
void FUN_14161cd70(BShkbAnimationGraph* apThis, const hkQsTransformf& arWorldFromModel);  // MoveCharacter
unsigned short FUN_14161d350(BShkbAnimationGraph* apThis, unsigned short ausNumBones, const hkQsTransformf* apWorldFromModel);  // OutputToGamebryo

class BShkbAnimationGraph
{
public:
    char pad000[0x1C8];
    hkbCharacter CharacterInstance;             // 0x1C8
    char pad248[0x378 - 0x1C8 - sizeof(hkbCharacter)];
    hkbBehaviorGraph* sphkbBehaviorGraph;       // 0x378
    char pad380[0x390 - 0x380];
    hkbGeneratorOutput* pGeneratorOutput;       // 0x390
    hkbGeneratorOutput* pLastGeneratorOutput;   // 0x398
    char pad3A0[0x3AC - 0x3A0];
    float fBlendWeight;                         // 0x3AC
    char pad3B0[0x3B8 - 0x3B0];
    bhkWorld* pPhysicsWorld;                    // 0x3B8

    void AfterWholePhysicsUpdate(void* apWorkingMemory, DeferredMove* apDeferredMove);
};

// src: PC_PDB_2019 0x14161c6f0
void BShkbAnimationGraph::AfterWholePhysicsUpdate(void* apWorkingMemory, DeferredMove* apDeferredMove)
{
    const hkQsTransformf* pWorldFromModel = 0;
    if (pGeneratorOutput && IsTrackOn(*pGeneratorOutput, TRACK_POSE) && CharacterInstance.m_setup && CharacterInstance.m_setup->m_animationSkeleton)
    {
        unsigned short usNumBones = GetNumPoseLocal(*pGeneratorOutput);
        if (pPhysicsWorld)
        {
            const BShkbAutoScrapTracks kTracks(CharacterInstance, *sphkbBehaviorGraph, apWorkingMemory);
            hkbGeneratorOutput kOutput;
            kOutput.m_tracks = kTracks.pTracks;
            kOutput.m_deleteTracks = false;
            FUN_141627e00(kOutput, usNumBones, *CharacterInstance.m_setup->m_animationSkeleton);

            if (pLastGeneratorOutput && IsTrackOn(*pLastGeneratorOutput, TRACK_POSE))
            {
                usNumBones = FUN_14161e410(this, fBlendWeight, kOutput, 0xFFFF);
            }
            else if (usNumBones)
            {
                FUN_14188b200(*pGeneratorOutput, kOutput);
            }
            else
            {
                AccessTrackTransform(kOutput, TRACK_WORLD_FROM_MODEL) = AccessTrackTransform(*CharacterInstance.m_generatorOutput, TRACK_WORLD_FROM_MODEL);
                kOutput.m_tracks->m_trackHeaders[TRACK_POSE].m_numData = 0;
                FUN_14188b750(kOutput.m_tracks);
            }

            hkbContext kContext;
            FUN_141720530(&kContext, &CharacterInstance, pPhysicsWorld->spBehaviorInterface, 0);
            AccessTrackTransform(kOutput, TRACK_WORLD_FROM_MODEL).m_scale = AccessTrackTransform(*CharacterInstance.m_generatorOutput, TRACK_WORLD_FROM_MODEL).m_scale;
            FUN_1416ff3a0(CharacterInstance.m_ragdollDriver, kContext, DAT_146542c24, kOutput);
            FUN_1416550a0(&AccessTrackTransform(*CharacterInstance.m_generatorOutput, TRACK_POSE), &AccessTrackTransform(kOutput, TRACK_POSE), usNumBones * sizeof(hkQsTransformf));

            hkQsTransformf kWorldFromModel;
            kWorldFromModel = GetTrackTransform(kOutput, TRACK_WORLD_FROM_MODEL);
            pWorldFromModel = &kWorldFromModel;
            if (apDeferredMove)
            {
                apDeferredMove->kWorldFromModel = kWorldFromModel;
            }
            else
            {
                FUN_14161cd70(this, kWorldFromModel);
                CharacterInstance.m_ragdollDriver->m_flag1E = false;
            }
            FUN_1417205b0(&kContext);

            if (kOutput.m_deleteTracks)
                hkDeallocate<char>(reinterpret_cast<char*>(kOutput.m_tracks));
            if (!kTracks.bInWorkingMemory)
                GetMemoryManager().GetThreadScrapHeap()->Deallocate(kTracks.pTracks);
        }
        else
        {
            FUN_14161d9a0(this, usNumBones, apDeferredMove);
        }
        FUN_14161d350(this, usNumBones, pWorldFromModel);
    }
}
