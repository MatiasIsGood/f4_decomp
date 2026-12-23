// src/f4staging/f4blk_141870000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141879390
namespace f4m_141879390 {
// src: PC_PDB_2019 0x141879390

class hkaSkeleton;
class hkaMirroredSkeleton;
class hkbCharacterData;
class hkbMirroredSkeletonInfo;
class hkCriticalSection;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(hkCriticalSection* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(hkCriticalSection* section);

extern float DAT_142c5442c;

class hkaMirroredSkeleton : public hkReferencedObject
{
public:
    hkaMirroredSkeleton(const hkaSkeleton* skeleton);

    void setPartitionPairMap(const short* map, int size);
    void setBonePairMap(const short* map, int size);
    void setAllBoneInvariantsFromReferencePose(const hkQuaternionf& axis, float tolerance);

    short* m_bonePairMap;                              // 0x10
    short* m_partitionPairMap;                         // 0x18
    const hkaSkeleton* m_skeleton;                     // 0x20
    const short* m_parentIndices;                      // 0x28
    int m_numBones;                                    // 0x30
    int m_reserved0;                                   // 0x34
    hkQuaternionf* m_boneInvariants;                   // 0x38
    char m_annotationNameMap[24];                      // 0x40
    const void* m_partitions;                          // 0x58
    short m_numPartitions;                             // 0x60
    short m_reserved1;                                 // 0x62
    int m_reserved2;                                   // 0x64
};

class hkbMirroredSkeletonInfo : public hkReferencedObject
{
public:
    hkQuaternionf m_axisOfMirror;                                    // 0x10
    hkArray<short, hkContainerHeapAllocator> m_bonePairMap;          // 0x20
    hkArray<short, hkContainerHeapAllocator> m_partitionPairMap;     // 0x30
};

class hkbCharacterData : public hkReferencedObject
{
public:
    char m_reserved[0xa8];                             // 0x10 .. 0xb8
    hkbMirroredSkeletonInfo* m_mirroredSkeletonInfo;   // 0xb8
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkaMirroredSkeleton const* getMirroredSkeleton() const; // src: PC_PDB_2019 0x141879390

    char m_retargetingSkeletonMappers[16];              // 0x10
    const hkaSkeleton* m_animationSkeleton;             // 0x20
    const void* m_ragdollToAnimationSkeletonMapper;     // 0x28
    const void* m_animationToRagdollSkeletonMapper;     // 0x30
    void* m_animationBindingSet;                        // 0x38
    hkbCharacterData* m_data;                           // 0x40
    const hkaSkeleton* m_unscaledAnimationSkeleton;     // 0x48
    mutable hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton; // 0x50
    void* m_characterPropertyIdMap;                     // 0x58
    hkCriticalSection* m_criticalSection;               // 0x60
};

hkaMirroredSkeleton const* hkbCharacterSetup::getMirroredSkeleton() const
{
    EnterCriticalSection(m_criticalSection);
    if (!m_mirroredSkeleton)
    {
        if (m_data)
        {
            hkbMirroredSkeletonInfo* info = m_data->m_mirroredSkeletonInfo;
            if (info)
            {
                hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
                void* memory = router->heap().blockAlloc(sizeof(hkaMirroredSkeleton));
                hkaMirroredSkeleton* q = new (memory) hkaMirroredSkeleton(m_animationSkeleton);
                m_mirroredSkeleton.setAndDontIncrementRefCount(q);

                q->setPartitionPairMap(info->m_partitionPairMap.begin(), info->m_partitionPairMap.getSize());
                m_mirroredSkeleton->setBonePairMap(info->m_bonePairMap.begin(), info->m_bonePairMap.getSize());

                const hkQuaternionf axis = info->m_axisOfMirror;
                m_mirroredSkeleton->setAllBoneInvariantsFromReferencePose(axis, DAT_142c5442c);
            }
        }
    }
    LeaveCriticalSection(m_criticalSection);
    return m_mirroredSkeleton;
}
}   // namespace f4m_141879390
