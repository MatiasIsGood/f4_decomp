// src/f4staging/f4blk_1419a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1419ae160
namespace f4m_1419ae160 {
class hkQsTransformf;

class hkaAnimation
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void sampleTracks(float time, int numTransformTracks, hkQsTransformf* transformTracks, int numFloatTracks, float* floatTracks) const;
};

class hkaAnimationBinding
{
public:
    char pad[0x18];
    hkaAnimation* m_animation;
};

class hkbClipGenerator
{
public:
    char pad[0xe8];
    hkaAnimationBinding* m_binding;
};

class hkbClipGeneratorUtils
{
public:
    static void decompressAnimation(const hkbClipGenerator& clip, int echoIndex, float localTime, const hkQsTransformf* referencePose, const float* referenceFloats, int numTransformTracks, int numFloatTracks, hkQsTransformf* transformTracks, float* floatTracks);
};

// src: PC_PDB_2019 0x1419ae160
void hkbClipGeneratorUtils::decompressAnimation(const hkbClipGenerator& clip, int echoIndex, float localTime, const hkQsTransformf* referencePose, const float* referenceFloats, int numTransformTracks, int numFloatTracks, hkQsTransformf* transformTracks, float* floatTracks)
{
    clip.m_binding->m_animation->sampleTracks(localTime, numTransformTracks, transformTracks, numFloatTracks, floatTracks);
}
}   // namespace f4m_1419ae160

// @f4 0x1419ae1a0
namespace f4m_1419ae1a0 {

template <typename Storage>
class hkBitFieldBase {
public:
    static int countOnes(const unsigned int* words, int numBits);
};

template <typename ArrayType>
struct hkBitFieldStorage {
    ArrayType m_words;
    int m_numBits;
};

class hkbLodUtils {
public:
    static void fillWeights(int numWeights, float* weightsOut);
};

class hkaSkeleton : public hkReferencedObject {
public:
    struct Partition {
        hkStringPtr m_name;
        short m_startBoneIndex;
        short m_numBones;
        int m_pad;
    };

    hkStringPtr m_name;
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;
    hkArray<void*, hkContainerHeapAllocator> m_bones;
    hkArray<void*, hkContainerHeapAllocator> m_referencePose;
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;
    hkArray<void*, hkContainerHeapAllocator> m_localFrames;
    hkArray<Partition, hkContainerHeapAllocator> m_partitions;
};

struct hkbLodBoneInfo {
    unsigned int m_words[9];
    short m_pad24;
    short m_lodLevel;

    short mapBoneIndex(short boneIndex) const {
        if (boneIndex == 0) {
            return 0;
        }
        if (m_lodLevel > 0) {
            return static_cast<short>(
                hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >::countOnes(
                    m_words, boneIndex));
        }
        return boneIndex;
    }
};

class hkbClipGenerator {
public:
    uint8_t m_pad00[0x50];
    hkbLodBoneInfo m_lodInfo;
    uint8_t m_pad78[0x28];
    unsigned int m_userPartitionMask;
};

class hkbGeneratorOutput {
public:
    struct TrackHeader {
        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSizeBytes;
        float m_onFraction;
        uint8_t m_flags;
        uint8_t m_type;
        short m_pad0e;
    };

    struct Tracks {
        int m_capacity;
        int m_numTracks;
        uint8_t m_pad08[8];
        TrackHeader m_trackHeaders[3];
    };

    bool isValid(int id) const {
        return (m_tracks->m_numTracks > id) && ((m_tracks->m_trackHeaders[id].m_flags & 0x10) == 0);
    }

    int getTrackNumData(int id) const {
        return m_tracks->m_trackHeaders[id].m_numData;
    }

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbClipGeneratorUtils {
public:
    static void applyUserPartitions(
        const hkbClipGenerator& clip,
        const hkaSkeleton* animationSkeleton,
        hkbGeneratorOutput& output);
};


// src: reasoned name (the pose track view of hkbGeneratorOutput: header + data, bone weights after the pose)
struct PoseTrack {
    PoseTrack(hkbGeneratorOutput::TrackHeader* h, float* d) : m_header(h), m_data(d) {}
    int getNumData() const { return m_header->m_numData; }
    hkQsTransformf* getDataQsTransform() const { return reinterpret_cast<hkQsTransformf*>(m_data); }
    float* getBoneWeights() const { return reinterpret_cast<float*>(getDataQsTransform() + m_header->m_numData); }
    hkbGeneratorOutput::TrackHeader* m_header;
    float* m_data;
};
inline PoseTrack getPoseTrack(hkbGeneratorOutput& o) { return PoseTrack(&o.m_tracks->m_trackHeaders[2], reinterpret_cast<float*>(reinterpret_cast<char*>(o.m_tracks) + o.m_tracks->m_trackHeaders[2].m_dataOffset)); }

// src: PC_PDB_2019 0x1419ae1a0
void hkbClipGeneratorUtils::applyUserPartitions(const hkbClipGenerator& clip, const hkaSkeleton* animationSkeleton, hkbGeneratorOutput& output)
{
    if (output.isValid(2)) {
        PoseTrack track = getPoseTrack(output);
        float* weights = track.getBoneWeights();
        const int numPose = track.getNumData();
        const hkbLodBoneInfo& lodInfo = clip.m_lodInfo;
        // Q14: the pose count plus the trailing weight, bound to a reference so the loop bound is not folded
        const int& numWeights = numPose + 1;
        hkString::memSet4(weights, 0, numWeights);

        short numBonesFilled = 0;
        unsigned int userPartitionMask = clip.m_userPartitionMask;
        short partitionIdx = 0;
        for (; partitionIdx < animationSkeleton->m_partitions.getSize() && numBonesFilled < numPose; ++partitionIdx) {
            if ((userPartitionMask & 1) != 0) {
                const hkaSkeleton::Partition& partition = animationSkeleton->m_partitions[partitionIdx];
                short remaining = static_cast<short>(numPose - numBonesFilled);
                short numBones = (remaining < partition.m_numBones) ? remaining : partition.m_numBones;
                short startBoneIndex = lodInfo.mapBoneIndex(partition.m_startBoneIndex);
                hkbLodUtils::fillWeights(numBones, weights + startBoneIndex);
                numBonesFilled = static_cast<short>(numBonesFilled + numBones);
            }
            userPartitionMask >>= 1;
        }
        weights[numPose] = (numBonesFilled == numPose) ? 1.0f : 0.0f;
    }
}

}   // namespace f4m_1419ae1a0

// @f4 0x1419ae390
namespace f4m_1419ae390 {
class hkaAnimation {
public:
  void *m_vtable;
  int m_pad0[2];
  float m_pad1;
  float m_duration;
};

class hkaAnimationBinding {
public:
  char m_pad[0x18];
  hkaAnimation *m_animation;
};

class hkaDefaultAnimationControl {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void getFutureTime(float time, float &localTimeOut, int &loopsOut) const;
  char m_pad[0x38 - 8];
  hkaAnimationBinding *m_binding;
  char m_pad2[0x5c - 0x40];
  float m_playbackSpeed;
  char m_pad3[0x9c - 0x60];
  float m_cropStartAmountLocalTime;
};

class hkbClipGenerator {
public:
  float offsetLocalTime(float localTimeOffset) const;
  char m_pad[0xbe];
  char m_mode;
  char m_pad2[0xd0 - 0xbf];
  hkaDefaultAnimationControl *m_animationControl;
};

// src: PC_PDB_2019 0x1419ae390
float hkbClipGenerator::offsetLocalTime(float localTimeOffset) const {
  float localTime;
  int loops;
  {
    float oldPlaybackSpeed = m_animationControl->m_playbackSpeed;
    m_animationControl->m_playbackSpeed = 1.0f;
    m_animationControl->getFutureTime(localTimeOffset, localTime, loops);
    m_animationControl->m_playbackSpeed = oldPlaybackSpeed;
  }
  if ((m_mode == 0) && loops) {
    localTime = m_animationControl->m_binding->m_animation->m_duration +
                m_animationControl->m_cropStartAmountLocalTime;
  }
  return localTime;
}
}   // namespace f4m_1419ae390

// @f4 0x1419ae590
namespace f4m_1419ae590 {
class hkaReferencePoseAnimation
{
public:
    virtual void FUN_1419ae590(float time, void* transformTracksOut, float* floatTracksOut) const;
    virtual void vfunc1() = 0;
    virtual void vfunc2() = 0;
    virtual void vfunc3() = 0;
    virtual void vfunc4() = 0;
    virtual void sampleTracks(float time, int numTransformTracks, void* transformTracksOut, int numFloatTracks, float* floatTracksOut) const = 0;

    uint64_t unk8;
    uint64_t unk10;
    int m_numTransformTracks;
    int m_numFloatTracks;
};

void hkaReferencePoseAnimation::FUN_1419ae590(float time, void* transformTracksOut, float* floatTracksOut) const
{
    sampleTracks(time, m_numTransformTracks, transformTracksOut, m_numFloatTracks, floatTracksOut);
}
}   // namespace f4m_1419ae590

// @f4 0x1419ae5c0
namespace f4m_1419ae5c0 {
struct SubObject_1419ae5c0 {
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    void* unk18;                      
    void* unk20;                      
    void* unk28;                      
    void* unk30;                      
    void* unk38;                      
    void* unk40;                      
    void* unk48;                      
};

struct MainObject_1419ae5c0 {
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    void* unk18;                      
    void* unk20;                      
    void* unk28;                      
    void* unk30;                      
    SubObject_1419ae5c0* unk38;       
};

struct Context_1419ae5c0 {
    MainObject_1419ae5c0* object;     
    uint32_t size;                    
};

void FUN_1419ae820(uint32_t arg1, uint32_t arg2, void* arg3, void* arg4,
                   Context_1419ae5c0* context, uint32_t arg6, void* arg7, void* arg8);

void FUN_1419ae5c0(MainObject_1419ae5c0* object, void* arg2, uint32_t arg3,
                   void* arg4, uint32_t arg5, void* arg6)
{
    SubObject_1419ae5c0* __restrict sub = object->unk38;
    Context_1419ae5c0 context;
    context.object = object;
    context.size = 0x40;
    FUN_1419ae820(arg3, arg5, sub->unk38, sub->unk48, &context, 1, arg4, arg6);
}
}   // namespace f4m_1419ae5c0

// @f4 0x1419ae620
namespace f4m_1419ae620 {
// src: PC_PDB_2019 0x1419ae620
class hkVector4f { public: __m128 m_quad; };
class hkQuaternionf { public: __m128 m_vec; };
class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkaSkeleton
{
public:
    char pad[0x38];
    hkQsTransformf* m_referencePose; // hkArray data, 0x38
};

class hkaReferencePoseAnimation
{
public:
    virtual void sampleIndividualTransformTracks(float time, const short* tracks, unsigned int numTracks, hkQsTransformf* transformOut) const;
    char pad[0x10];
    int m_numberOfTransformTracks; // 0x18
    char pad1c[0x1c];
    const hkaSkeleton* m_skeleton; // hkRefPtr, 0x38
};

void hkaReferencePoseAnimation::sampleIndividualTransformTracks(float time, const short* tracks, unsigned int numTracks, hkQsTransformf* transformOut) const
{
    for (unsigned int i = 0; i < numTracks; i++)
    {
        const short track = tracks[i];
        if (track >= 0 && track < m_numberOfTransformTracks)
        {
            const hkQsTransformf& src = m_skeleton->m_referencePose[track];
            transformOut[i].m_translation.m_quad = src.m_translation.m_quad;
            transformOut[i].m_rotation.m_vec = src.m_rotation.m_vec;
            transformOut[i].m_scale.m_quad = src.m_scale.m_quad;
        }
    }
}
}   // namespace f4m_1419ae620

// @f4 0x1419ae690
namespace f4m_1419ae690 {
// Havok: samples the float tracks of a reference-pose animation, which are the skeleton's reference floats.

// src: Havok (class name)
template <class T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// src: Havok (class name)
class hkReferencedObject : public hkBaseObject {
public:
    long m_memSizeAndRefCount;  // src: Havok
};

struct hkaBone;              // src: Havok
struct hkQsTransform;        // src: Havok
struct hkaAnnotationTrack;   // src: Havok

// src: Havok (class name)
class hkaSkeleton : public hkReferencedObject {
public:
    const char* m_name;               // src: Havok (hkStringPtr)
    hkArray<int16_t> m_parentIndices; // src: Havok
    hkArray<hkaBone> m_bones;         // src: Havok
    hkArray<hkQsTransform> m_referencePose;  // src: Havok
    hkArray<float> m_referenceFloats; // src: Havok
};

// src: Havok (class name)
class hkaAnimation : public hkReferencedObject {
public:
    int m_type;                     // src: Havok
    float m_duration;               // src: Havok
    int m_numberOfTransformTracks;  // src: Havok
    int m_numberOfFloatTracks;      // src: Havok
    void* m_extractedMotion;        // src: Havok
    hkArray<hkaAnnotationTrack> m_annotationTracks;  // src: Havok
};

// src: Havok (class name)
class hkaReferencePoseAnimation : public hkaAnimation {
public:
    virtual void sampleIndividualFloatTracks(float time, const int16_t* tracks, uint32_t numTracks, float* out) const;

    const hkaSkeleton* m_skeleton;  // src: Havok
};

// src: PC_PDB_2019 0x1419ae690
void hkaReferencePoseAnimation::sampleIndividualFloatTracks(float time, const int16_t* tracks, uint32_t numTracks, float* out) const
{
    for (uint32_t i = 0; i < numTracks; i++) {
        int16_t track = tracks[i];
        if (track >= 0 && track < m_numberOfFloatTracks) {
            out[i] = m_skeleton->m_referenceFloats.m_data[track];
        }
    }
}
}   // namespace f4m_1419ae690

// @f4 0x1419ae7e0
namespace f4m_1419ae7e0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1419ae7e0()
{
    return 1;
}
}   // namespace f4m_1419ae7e0

// @f4 0x1419ae7f0
namespace f4m_1419ae7f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
};


void FUN_1419ae7f0(void* apArg1, void* apArg2, void* apArg3, Object* apArg4)
{
    apArg4->m0 = apArg1;
    apArg4->m8 = 0x40;
}
}   // namespace f4m_1419ae7f0

// @f4 0x1419ae810
namespace f4m_1419ae810 {
struct Obj_1419ae810
{
    int FUN_1419ae810();
};

int Obj_1419ae810::FUN_1419ae810()
{
    return 0x40;
}
}   // namespace f4m_1419ae810

// @f4 0x1419ae820
namespace f4m_1419ae820 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

struct hkaAnimation
{
    struct DataChunk
    {
        const uint8_t* m_data;
        uint32_t m_size;
    };

    void* m_vtable;
    uint32_t m_memSizeAndFlags;
    int32_t m_referenceCount;
    int32_t m_type;
    float m_duration;
    int32_t m_numberOfTransformTracks;
    int32_t m_numberOfFloatTracks;
};

struct hkMonitorStreamTimerCommand
{
    const char* m_commandAndMonitor;
    uint32_t m_time0;
    uint32_t m_time1;
};

struct hkMonitorStream
{
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct hkaReferencePoseAnimation : hkaAnimation
{
    static void samplePartialWithDataChunks(
        int maxNumTransformTracks,
        int maxNumFloatTracks,
        hkQsTransformf const* referenceBones,
        float const* referenceFloats,
        hkaAnimation::DataChunk const* dataChunks,
        int numDataChunks,
        hkQsTransformf* transformTracksOut,
        float* floatTracksOut);
};

static inline void hkMemCpy16(void* dst, const void* src, uint32_t numQuadWords)
{
    const __m128* s = static_cast<const __m128*>(src);
    __m128* d = static_cast<__m128*>(dst);
    if (numQuadWords)
    {
        do
        {
            *d++ = *s++;
        } while (--numQuadWords);
    }
}

static inline void hkMemCpy4(void* dst, const void* src, int numWords)
{
    const uint32_t* s = static_cast<const uint32_t*>(src);
    uint32_t* d = static_cast<uint32_t*>(dst);
    for (int i = 0; i < numWords; ++i)
    {
        *d++ = *s++;
    }
}

// src: PC_PDB_2019 0x1419ae820
void hkaReferencePoseAnimation::samplePartialWithDataChunks(
    int maxNumTransformTracks,
    int maxNumFloatTracks,
    hkQsTransformf const* referenceBones,
    float const* referenceFloats,
    hkaAnimation::DataChunk const* dataChunks,
    int numDataChunks,
    hkQsTransformf* transformTracksOut,
    float* floatTracksOut)
{
    (void)numDataChunks;
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    if (stream->m_end < stream->m_capacityMinus16)
    {
        hkMonitorStreamTimerCommand* timer = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        timer->m_commandAndMonitor = "TtSampleRefPoseChunk";
        timer->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(timer + 1);
    }

    const hkaAnimation* anim = reinterpret_cast<const hkaAnimation*>(dataChunks->m_data);
    if (anim->m_numberOfTransformTracks > 0)
    {
        hkMemCpy16(transformTracksOut, referenceBones, static_cast<uint32_t>(static_cast<int64_t>(maxNumTransformTracks) * 3));
    }

    if (anim->m_numberOfFloatTracks > 0)
    {
        if (maxNumFloatTracks > 0)
            hkMemCpy4(floatTracksOut, referenceFloats, maxNumFloatTracks);
    }

    char* end2 = stream->m_end;
    if (end2 < stream->m_capacityMinus16)
    {
        hkMonitorStreamTimerCommand* timer = reinterpret_cast<hkMonitorStreamTimerCommand*>(end2);
        timer->m_commandAndMonitor = DAT_142c630d0;
        timer->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(timer + 1);
    }
}
}   // namespace f4m_1419ae820

// @f4 0x1419ae940
namespace f4m_1419ae940 {
void FUN_1414b01c0(void* entry);

struct Entry_1419ae940 {
    char unk00[0x10];
};

struct Table_1419ae940 {
    uint64_t unk00;
    Entry_1419ae940 entries[1];
};

void FUN_1419ae940(Table_1419ae940* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        FUN_1414b01c0(&table->entries[index]);
    }
}
}   // namespace f4m_1419ae940

// @f4 0x1419ae980
namespace f4m_1419ae980 {
void FUN_1419aed50(void* entry);

struct Entry_1419ae980 {
    char unk00[0x18];
};

struct Table_1419ae980 {
    Entry_1419ae980 entries[1];
};

void FUN_1419ae980(Table_1419ae980* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        FUN_1419aed50(&table->entries[index]);
    }
}
}   // namespace f4m_1419ae980

// @f4 0x1419aea40
namespace f4m_1419aea40 {
// src: PC_PDB_2019 0x1419aea40
class __declspec(novtable) hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() { m_countAndSize = (long)0xFFFF0001; }
    virtual void V1();
    virtual void V2();
    virtual void deleteThisReferencedObject() const; // slot 3
    void addReference() const;
    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long updated;
            for (;;)
            {
                long old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }
    union
    {
        mutable long m_countAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

template <class T> class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}
    void operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* m_pntr;
};

template <class T> class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaAnimatedReferenceFrame : public hkReferencedObject {};
struct hkaAnnotationTrack;

class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType { HK_UNKNOWN_ANIMATION = 0 };
    hkaAnimation();
    virtual ~hkaAnimation();

    AnimationType m_type;                                // +0x10
    float m_duration;                                    // +0x14
    int m_numberOfTransformTracks;                       // +0x18
    int m_numberOfFloatTracks;                           // +0x1c
    hkRefPtr<hkaAnimatedReferenceFrame> m_extractedMotion; // +0x20
    hkArray<hkaAnnotationTrack> m_annotationTracks;      // +0x28
};

hkaAnimation::hkaAnimation() : m_type(HK_UNKNOWN_ANIMATION), m_duration(0.0f)
{
    m_numberOfTransformTracks = 0;
    m_numberOfFloatTracks = 0;
    m_extractedMotion = 0;
}
}   // namespace f4m_1419aea40

// @f4 0x1419aeae0
namespace f4m_1419aeae0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

class hkStringPtr {
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

struct hkaAnnotationTrack {
    struct Annotation {
        float m_time;
        hkStringPtr m_text;
    };
};

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get(const void*) {
        return DAT_14382a4d0;
    }
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x1419aeae0
template <>
hkArray<hkaAnnotationTrack::Annotation, hkContainerHeapAllocator>::~hkArray() {
    hkaAnnotationTrack::Annotation* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].m_text.~hkStringPtr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & static_cast<int>(DONT_DEALLOCATE_FLAG)) == 0) {
        int capacity = m_capacityAndFlags & CAPACITY_MASK;
        hkContainerHeapAllocator::get(this).bufFree(
            m_data, capacity * static_cast<int>(sizeof(hkaAnnotationTrack::Annotation)));
    }
    m_data = nullptr;
    m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
}
}   // namespace f4m_1419aeae0

// @f4 0x1419aeb70
namespace f4m_1419aeb70 {
// src: PC_PDB_2019 0x1419aeb70
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

class hkaAnnotationTrack
{
public:
	~hkaAnnotationTrack();

	char m_pad[24];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1419aeb70
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkaAnnotationTrack, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1419aeb70

// @f4 0x1419aec10
namespace f4m_1419aec10 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1419aec10 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1419aec10();
};

hkRefPtr_1419aec10::~hkRefPtr_1419aec10() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1419aec10

// @f4 0x1419aed50
namespace f4m_1419aed50 {
struct Item_1419aed50 {
    uint64_t unk00;                 
    uint64_t unk08;                 
};

struct Object_1419aed50 {
    uint64_t unk00;                 
    Item_1419aed50* data;           
    uint32_t size;                  
    uint32_t capacity;              
};

class Allocator_1419aed50 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

extern uint32_t DAT_14382a4d0;

static inline Allocator_1419aed50* GlobalAllocator_1419aed50()
{
    return reinterpret_cast<Allocator_1419aed50*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
}

void FUN_1414b01c0(void* arg);

void FUN_1419aed50(Object_1419aed50* array)
{
    Item_1419aed50* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index)
        FUN_1414b01c0(&items[index].unk08);

    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        GlobalAllocator_1419aed50()->unk20(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;

    FUN_1414b01c0(array);
}
}   // namespace f4m_1419aed50

// @f4 0x1419aede0
namespace f4m_1419aede0 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void FUN_1419aec80(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_1419aede0(Object* apArg1)
{
    if (apArg1->m38 != 0)
    {
        HkRemoveReference(apArg1->m38);
    }
    apArg1->m38 = 0;
    FUN_1419aec80(apArg1);
}
}   // namespace f4m_1419aede0

// @f4 0x1419aee40
namespace f4m_1419aee40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_1419aee40(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1419aee40

// @f4 0x1419aee80
namespace f4m_1419aee80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419aee80(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419aee80

// @f4 0x1419aeed0
namespace f4m_1419aeed0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void FUN_1419aeed0(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1419aeed0

// @f4 0x1419aef10
namespace f4m_1419aef10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419aef10(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419aef10

// @f4 0x1419aef70
namespace f4m_1419aef70 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1419aef70 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1419aef70
template <>
void hkRefPtr<Obj_1419aef70>::operator=(Obj_1419aef70* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1419aef70
