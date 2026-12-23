// src/f4staging/f4blk_141fa0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fac3f0
namespace f4m_141fac3f0 {
// Empty stub: returns immediately without touching any state.
void FUN_141fac3f0() {
}
}   // namespace f4m_141fac3f0

// @f4 0x141fac400
namespace f4m_141fac400 {
// Empty stub: returns immediately without touching any state.
void FUN_141fac400() {
}
}   // namespace f4m_141fac400

// @f4 0x141fac410
namespace f4m_141fac410 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x6];
    unsigned short m6; // +0x6
};


int FUN_141fac410(Object* apArg1)
{
    return apArg1->m38->m6;
}
}   // namespace f4m_141fac410

// @f4 0x141facf70
namespace f4m_141facf70 {
// Fixed result: always reports four.
int FUN_141facf70()
{
    return 4;
}
}   // namespace f4m_141facf70

// @f4 0x141facf80
namespace f4m_141facf80 {
class hkaAnimationReferenceFrame;
class hkaAnnotationTrack;
class hkaSkeleton;

// The animation and skeleton members follow the executable's class reflection.
class hkaAnimation : public hkReferencedObject
{
public:
    struct DataChunk
    {
        void set(const void* data, int size)
        {
            m_data = data;
            m_size = size;
        }

        const void* m_data;
        int m_size;
    };

    virtual void sampleTracks(float, hkQsTransformf*, float*) const = 0;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf*, unsigned int, float*) const;
    virtual void sampleIndividualTransformTracks(float, const short*, unsigned int, hkQsTransformf*) const = 0;
    virtual void sampleIndividualFloatTracks(float, const short*, unsigned int, float*) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    virtual int getNumDataChunks(unsigned int, float) const;
    virtual void getDataChunks(unsigned int, float, DataChunk*, int) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    virtual int getMaxDecompressionTempBytes() const;

protected:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<hkaAnimationReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack> m_annotationTracks;
};

class hkaQuantizedAnimation : public hkaAnimation
{
public:
    virtual void getDataChunks(unsigned int frame, float delta, DataChunk* chunks, int numChunks) const;

private:
    // The builder emits twenty 16-bit header words before the static payload.
    struct QuantizedAnimationHeader
    {
        unsigned short m_staticBytes;
        unsigned short m_numBones;
        unsigned short m_numFloats;
        unsigned short m_numFrames;
        unsigned short m_staticHeaderWords[10];
        unsigned short m_frameBytes;
        unsigned short m_frameHeaderWords[5];
    };

    static_assert(sizeof(QuantizedAnimationHeader) == 0x28, "Quantized data header size");
    static_assert(offsetof(QuantizedAnimationHeader, m_frameBytes) == 0x1c, "Quantized frame byte count");

    hkArray<unsigned char> m_data;
    unsigned int m_endian;
    const hkaSkeleton* m_skeleton;
};

static_assert(sizeof(hkaAnimation::DataChunk) == 0x10, "Animation data chunk size");
static_assert(sizeof(hkaAnimation) == 0x38, "Animation base size");
static_assert(sizeof(hkaQuantizedAnimation) == 0x58, "Quantized animation size");

// src: PC_PDB_2019 0x141facf80
void hkaQuantizedAnimation::getDataChunks(unsigned int frame, float, DataChunk* chunks, int) const
{
    const unsigned char* const data = m_data.begin();
    const QuantizedAnimationHeader& header = *reinterpret_cast<const QuantizedAnimationHeader*>(data);
    const unsigned char* const frames = data + header.m_staticBytes;
    const unsigned int frameBytes = header.m_frameBytes;

    chunks[0].set(this, sizeof(*this));
    chunks[1].set(data, header.m_staticBytes);
    chunks[2].set(frames + frame * frameBytes, frameBytes);
    chunks[3].set(frames + (frame + 1) * frameBytes, frameBytes);
}
}   // namespace f4m_141facf80

// @f4 0x141facfe0
namespace f4m_141facfe0 {
// src: PC_PDB_2019 0x141facfe0
// hkaQuantizedAnimation::getMaxSizeOfCombinedDataChunks

class hkaQuantizedAnimation
{
public:
    virtual void reservedSlot();
    virtual int getMaxSizeOfCombinedDataChunks() const;

private:
    unsigned char m_state[0x30];    // 0x08
    unsigned char* m_data;          // 0x38
};

int hkaQuantizedAnimation::getMaxSizeOfCombinedDataChunks() const
{
    const unsigned int chunkCount = *reinterpret_cast<const unsigned short*>(m_data);
    const unsigned int chunkSize = *reinterpret_cast<const unsigned short*>(m_data + 0x1C);
    return static_cast<int>(((chunkCount + 0x0F) & ~static_cast<unsigned __int64>(0x0F)) + 0x60 + ((chunkSize + 0x0F) & ~0x0F) * 2);
}
}   // namespace f4m_141facfe0
