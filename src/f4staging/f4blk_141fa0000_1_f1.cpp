// src/f4staging/f4blk_141fa0000_1_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141fa1d90
namespace f4m_141fa1d90 {
class hkMonitorStream {
public:
    struct TimerCommand {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

class hkaAnimation : public hkReferencedObject {
public:
    struct DataChunk {
        const unsigned char* m_data;
        unsigned int m_size;
    };

    int m_type;          // src: reasoned (hkEnum<AnimationType>)
    float m_duration;    // src: reasoned
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
};

class hkaInterleavedUncompressedAnimation : public hkaAnimation {
public:
    static void samplePartialWithDataChunks(unsigned int frameIndex, float deltaR,
        unsigned int maxNumTransformTracks, hkQsTransformf* transformTracksOut,
        unsigned int maxNumFloatTracks, float* floatTracksOut,
        const DataChunk* dataChunks, int numDataChunks);
};

extern unsigned long DAT_145b02f18;   // hkMonitorStream TLS slot
extern const char DAT_142c630d0[];    // timer end marker

// src: PC_PDB_2019 0x141fa1d90
void hkaInterleavedUncompressedAnimation::samplePartialWithDataChunks(
    unsigned int frameIndex, float deltaR, unsigned int maxNumTransformTracks,
    hkQsTransformf* transformTracksOut, unsigned int maxNumFloatTracks,
    float* floatTracksOut, const DataChunk* dataChunks, int numDataChunks)
{
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream->m_end);
        command->m_commandAndMonitor = "TtSampleInterleavedChunk";
        command->m_time0 = hkUint32(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(command + 1);
    }

    hkSimdFloat32 delta;
    delta.setFromFloat(deltaR);
    int chunkIndex = 1;
    const hkaAnimation* animation = reinterpret_cast<const hkaAnimation*>(dataChunks[0].m_data);
    const int numTransforms = animation->m_numberOfTransformTracks;
    if (numTransforms > 0) {
        const hkQsTransformf* __restrict poseA = reinterpret_cast<const hkQsTransformf*>(dataChunks[chunkIndex].m_data);
        const hkQsTransformf* poseB = poseA + numTransforms;
        hkQsTransformf* output = transformTracksOut;
        for (unsigned int i = 0; i < maxNumTransformTracks; i++) {
            output->setInterpolate4(poseA[0], poseB[0], delta);
            poseA++;
            poseB++;
            output++;
        }
        chunkIndex++;
    }

    const int numFloats = animation->m_numberOfFloatTracks;
    if (numFloats > 0) {
        const float* first = reinterpret_cast<const float*>(dataChunks[chunkIndex].m_data);
        const float* second = first + numFloats;
        if (maxNumFloatTracks != 0) {
            float* output = floatTracksOut;
            size_t remaining = maxNumFloatTracks;
            do {
                hkSimdFloat32 a;
                hkSimdFloat32 b;
                a.load<1>(first++);
                b.load<1>(second++);
                hkSimdFloat32 interpolated;
                interpolated.setInterpolate(a, b, delta);
                interpolated.store<1>(output++);
            } while (--remaining != 0);
        }
    }

    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream->m_end);
        command->m_commandAndMonitor = DAT_142c630d0;
        command->m_time0 = hkUint32(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(command + 1);
    }
}
}   // namespace f4m_141fa1d90
