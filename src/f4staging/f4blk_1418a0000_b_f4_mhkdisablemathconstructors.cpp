// src/f4staging/f4blk_1418a0000_b_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418ab6f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418ab6f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaMirroredSkeleton;
class hkaSkeleton;

class hkaAnimation : public hkReferencedObject {
public:
    unsigned char pad10[0x08];
    int m_numberOfTransformTracks; // +0x18
    int m_numberOfFloatTracks;     // +0x1c
};

class hkaAnimationBinding : public hkReferencedObject {
public:
    enum BlendHint {
        NORMAL = 0,
        ADDITIVE = 1,
    };
    unsigned char pad10[0x08];
    hkRefPtr<hkaAnimation> m_animation; // +0x18
    hkArray<hkInt16> m_transformTrackToBoneIndices; // +0x20
    unsigned char pad30[0x20];
    hkEnum<BlendHint, hkInt8> m_blendHint; // +0x50
};

class hkaAnimationControl : public hkReferencedObject {
public:
    float m_localTime;             // +0x10
    unsigned char pad14[0x24];
    hkRefPtr<hkaAnimationBinding> m_binding; // +0x38
};

struct hkaSampleAndCombineUtils {
    static int __cdecl getMaxTrackIndex(const hkInt16* trackToBoneIndices, const hkUint8* boneToTrackIndices, unsigned int maxBoneIndex, unsigned int numTracks, hkBool useMask);
};

class hkbCharacterData {
public:
    unsigned char pad00[0xe0];
    float m_scale; // +0xe0
};

class hkbCharacterSetup {
public:
    unsigned char pad00[0x20];
    const hkaSkeleton* m_animationSkeleton; // +0x20
    unsigned char pad28[0x18];
    const hkbCharacterData* m_data;         // +0x40
    const hkaMirroredSkeleton* getMirroredSkeleton() const;
};

struct hkbGeneratorOutputTrackHeader {
    hkInt16 m_capacity;     // +0x00
    hkInt16 m_numData;      // +0x02
    hkInt16 m_dataOffset;   // +0x04
    hkInt16 m_elementSizeBytes; // +0x06
    float m_onFraction;     // +0x08
    hkUint8 m_flags;        // +0x0c
    hkUint8 m_type;         // +0x0d
    hkInt16 m_pad;          // +0x0e
};

class hkbGeneratorOutput {
public:
    struct Tracks {
        int m_masterHeader;
        int m_numTracks;
        int m_pad08[2];
        hkbGeneratorOutputTrackHeader m_trackHeaders[1];
    };
    Tracks* m_tracks;

    __forceinline int getTrackCapacity(int trackId) const {
        if (m_tracks->m_numTracks > trackId && !(m_tracks->m_trackHeaders[trackId].m_flags & 0x10)) {
            return m_tracks->m_trackHeaders[trackId].m_numData;
        }
        return 0;
    }

    __forceinline const hkQsTransformf& getWorldFromModel() const {
        const char* base = reinterpret_cast<const char*>(m_tracks);
        return *reinterpret_cast<const hkQsTransformf*>(base + m_tracks->m_trackHeaders[0].m_dataOffset);
    }
};

class hkbCharacter {
public:
    unsigned char pad00[0x2a];
    hkInt16 m_numPoseLocal;          // +0x2a
    unsigned char pad2c[0x04];
    hkbGeneratorOutput* m_worldFromModelOutput; // +0x30
    unsigned char pad38[0x40];
    const hkbCharacterSetup* m_setup; // +0x78
};

class hkbContext {
public:
    hkbCharacter* m_character; // +0x00
};

class hkbClipGenerator;

struct hkbClipGeneratorUtils {
    static void __cdecl generateInternal(
        const hkbClipGenerator& gen,
        const hkaAnimationBinding& binding,
        float outputTimeOffset,
        const hkQsTransformf& worldFromModel,
        const hkaMirroredSkeleton* mirroredSkeleton,
        float characterScale,
        const hkaSkeleton* skeleton,
        int maxNumBones,
        int maxNumFloats,
        hkaAnimationBinding::BlendHint blendHint,
        hkbGeneratorOutput& output);
};

class hkbClipGenerator {
public:
    virtual ~hkbClipGenerator();
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const;

    unsigned char pad08[0xb7];
    hkUint8 m_flags;                  // +0xbf
    unsigned char padc0[0x10];
    hkaAnimationControl* m_animationControl; // +0xd0
    unsigned char padd8[0x08];
    void* m_mapperData;               // +0xe0
    unsigned char pade8[0x58];
    float m_localTime;                // +0x140
};

void hkbClipGenerator::generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const {
    bool ok = true;
    ok = ok && (m_animationControl != 0);
    ok = ok && (m_animationControl->m_binding != 0);
    if (!ok) {
        return;
    }

    m_animationControl->m_localTime = m_localTime;
    const hkaAnimationBinding* binding = m_animationControl->m_binding;
    const hkaAnimation* anim = (binding ? binding->m_animation : hkRefPtr<hkaAnimation>(0)).val();
    if (anim == 0) {
        return;
    }

    int maxNumBones;
    if (m_mapperData != 0) {
        maxNumBones = anim->m_numberOfTransformTracks;
    } else {
        maxNumBones = hkaSampleAndCombineUtils::getMaxTrackIndex(
            binding->m_transformTrackToBoneIndices.begin(),
            0,
            output.getTrackCapacity(2),
            anim->m_numberOfTransformTracks,
            false) + 1;
    }

    hkbCharacter* character = context.m_character;
    if (character->m_numPoseLocal > -1) {
        int lim = character->m_numPoseLocal;
        if (lim < maxNumBones) {
            maxNumBones = lim;
        }
    }

    const hkbCharacterSetup* setup = character->m_setup;
    int maxNumFloats = (output.getTrackCapacity(5) > 0) ? anim->m_numberOfFloatTracks : 0;
    const hkaSkeleton* skeleton = setup->m_animationSkeleton;
    const hkaMirroredSkeleton* mirroredSkeleton = (m_flags & 4) ? setup->getMirroredSkeleton() : 0;

    hkbClipGeneratorUtils::generateInternal(
        *this,
        *binding,
        timeOffset,
        context.m_character->m_worldFromModelOutput->getWorldFromModel(),
        mirroredSkeleton,
        setup->m_data->m_scale,
        skeleton,
        maxNumBones,
        maxNumFloats,
        binding->m_blendHint,
        output);
}
}   // namespace f4m_1418ab6f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
