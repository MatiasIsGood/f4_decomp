// src/f4staging/f4blk_141ef0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ef4bc0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141ef4bc0 {
#define g_vectorfConstants DAT_143828450

class hkbCharacter;

class hkLocalFrameCollector
{
public:
    virtual void v0();
};

class hkLocalFrame : public hkReferencedObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void getNearbyFrames(const hkVector4f& target, float maxDistance, hkLocalFrameCollector& collector) const;
};

class hkbClosestLocalFrameCollector : public hkLocalFrameCollector
{
public:
    void setCharacterAndBone(hkbCharacter* character, short animationBoneIndex);
};

struct hkaLocalFrameOnBone
{
    hkLocalFrame* m_localFrame;
    short m_boneIndex;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    char m_pad0[0x18 - 0x10];
    hkArray<short> m_parentIndices;
    char m_pad1[0x68 - 0x28];
    hkArray<hkaLocalFrameOnBone> m_localFrames;
};

class hkaSkeletonUtils
{
public:
    static void transformLocalBoneToModelBone(int boneIndex, const short* parentIndices, const hkQsTransformf* poseLocal, hkQsTransformf& boneModelOut);
};

struct hkbTrackHeader
{
    short m_capacity;
    short m_numData;
    short m_dataOffset;
    short m_elementSizeBytes;
    float m_onFraction;
    char m_flags;
    char m_type;
    char m_pad[2];
};

struct hkbTracks
{
    int m_numBytes;
    int m_numTracks;
    char m_unused[8];
    hkbTrackHeader m_trackHeaders[1];
};

class hkbGeneratorOutput
{
public:
    hkbTracks* m_tracks;
};

class hkbCharacterSetup
{
public:
    char m_pad[0x20];
    const hkaSkeleton* m_animationSkeleton;
};

class hkbCharacter
{
public:
    char m_pad0[0x30];
    hkbGeneratorOutput* m_generatorOutput;
    char m_pad1[0x78 - 0x38];
    hkbCharacterSetup* m_setup;
};

class hkbSenseHandleModifier
{
private:
    void senseInSkeleton(const hkVector4f& sensorPosWS, float maxDistance, hkbCharacter& c, hkbClosestLocalFrameCollector& collector);
};

// src: PC_PDB_2019 0x141ef4bc0
void hkbSenseHandleModifier::senseInSkeleton(const hkVector4f& sensorPosWS, float maxDistance, hkbCharacter& c, hkbClosestLocalFrameCollector& collector)
{
    const hkaSkeleton* skeleton = c.m_setup->m_animationSkeleton;
    if (skeleton && c.m_generatorOutput->m_tracks->m_numTracks > 2 && !(c.m_generatorOutput->m_tracks->m_trackHeaders[2].m_flags & 0x10))
    {
        for (int i = 0; i < skeleton->m_localFrames.getSize(); ++i)
        {
            hkQsTransformf boneModel;
            const hkbTracks* tracks = c.m_generatorOutput->m_tracks;
            const hkQsTransformf* poseLocal = reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(tracks) + tracks->m_trackHeaders[2].m_dataOffset);
            hkaSkeletonUtils::transformLocalBoneToModelBone(skeleton->m_localFrames[i].m_boneIndex, skeleton->m_parentIndices.begin(), poseLocal, boneModel);

            tracks = c.m_generatorOutput->m_tracks;
            const hkQsTransformf* worldFromModel = reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(tracks) + tracks->m_trackHeaders[0].m_dataOffset);
            hkQsTransformf boneWorld;
            boneWorld.setMul(*worldFromModel, boneModel);

            hkVector4f localPos;
            localPos.setTransformedInversePos(boneWorld, sensorPosWS);
            collector.setCharacterAndBone(&c, skeleton->m_localFrames[i].m_boneIndex);
            skeleton->m_localFrames[i].m_localFrame->getNearbyFrames(localPos, maxDistance, collector);
        }
    }
}
}   // namespace f4m_141ef4bc0
#pragma pop_macro("g_vectorfConstants")
