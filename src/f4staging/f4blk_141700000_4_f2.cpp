// src/f4staging/f4blk_141700000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"

// @f4 0x141704fc0
namespace f4m_141704fc0 {
class BSFixedString {
    const char* data;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

template <class First, class Second> struct BSTTuple;
struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, unsigned int PageSize> class BSTObjectArena {
public:
    template <class First, class Second> unsigned int Add(First first, Second second);
};

class hkbGeneratorSyncInfo {
public:
    struct SyncPoint {
        int m_id;
        float m_time;
    };

    struct ActiveInterval {
        SyncPoint m_start;
        SyncPoint m_end;
        float m_fraction;
    };

    SyncPoint m_syncPoints[16];
    float m_duration;
    float m_localTime;
    float m_playbackSpeed;
    char m_numSyncPoints;
    hkBool m_isCyclic;
    hkBool m_isMirrored;
    hkBool m_isAdditive;
    ActiveInterval m_activeInterval;
    float m_nativePlaybackSpeed;
};

class hkbVariableBindingSet;
struct hkbNodeInfo;

class hkbBindable : public hkReferencedObject {
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo {
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode {
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbStateMachine;
class hkPseudoRandomGenerator;

class hkbBehaviorGraph : public hkbGenerator {
public:
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    hkPointerMap<short, hkbStateMachine*>* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
};

class hkbGeneratorOutput;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacterSetup;

class hkbCharacter : public hkReferencedObject {
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

namespace BShkbUtils {
// src: PC_PDB_2019 0x141704fc0
bool GetActiveSyncInfo(const hkbCharacter& arCharacter, const BSTArray<BSFixedString, BSTArrayHeapAllocator>& arEventNamesAC,
                       float& arfCurrentTime, float& arfTimeMultiplier, float& arfDuration,
                       BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>& arSyncPointA)
{
    const hkbBehaviorGraph* graph = arCharacter.m_behaviorGraph;
    if (graph) {
        const hkbGenerator* generator = static_cast<hkbGenerator*>(graph->getNodeClone(graph->m_rootGenerator));
        if (generator) {
            const hkbGeneratorSyncInfo& sync = *generator->m_syncInfo;
            if (sync.m_duration != 0.0f) {
                arfCurrentTime = sync.m_localTime;
                arfDuration = sync.m_duration;
                arfTimeMultiplier = sync.m_nativePlaybackSpeed;
                for (int i = 0; i < sync.m_numSyncPoints; ++i) {
                    const hkbGeneratorSyncInfo::SyncPoint& point = sync.m_syncPoints[i];
                    if (point.m_id >= 0 && static_cast<unsigned int>(point.m_id) < arEventNamesAC.size)
                        arSyncPointA.Add<const BSFixedString&, float>(arEventNamesAC[point.m_id], point.m_time);
                }
                return true;
            }
            return false;
        }
    }
    return false;
}
}
}   // namespace f4m_141704fc0
