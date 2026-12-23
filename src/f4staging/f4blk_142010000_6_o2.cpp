// src/f4staging/f4blk_142010000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x142016290
namespace f4m_142016290 {
struct FloatData_142016290
{
    float f00;                               
    float f04;                               
    float f08;                               
    float f0c;                               
    uint64_t f10;                            
    float f18;                               
    float f1c;                               
};

FloatData_142016290* FUN_142016290(FloatData_142016290* data)
{
    data->f00 = 0.0001f;
    data->f04 = 0.0001f;
    data->f08 = 0.0001f;
    data->f0c = 0.0001f;
    *reinterpret_cast<uint64_t*>(&data->f10) = 0x38d1b717;
    data->f18 = 0.0001f;
    data->f1c = 0.0001f;
    return data;
}
}   // namespace f4m_142016290

// @f4 0x1420162d0
namespace f4m_1420162d0 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};
template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    __forceinline void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        new (m_data + m_size) T(t);
        m_size++;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkaPredictiveCompressedAnimation {
public:
    struct TrackCompressionParams {
        TrackCompressionParams();
        float m_staticTranslationTolerance;
        float m_staticRotationTolerance;
        float m_staticScaleTolerance;
        float m_staticFloatTolerance;
        float m_dynamicTranslationTolerance;
        float m_dynamicRotationTolerance;
        float m_dynamicScaleTolerance;
        float m_dynamicFloatTolerance;
    };
    struct CompressionParams {
        CompressionParams();
        hkArray<TrackCompressionParams> m_parameterPalette;     // 00
        hkArray<unsigned int> m_trackIndexToPaletteIndex;       // 10
        hkArray<unsigned int> m_floatTrackIndexToPaletteIndex;  // 20
    };
};

// src: PC_PDB_2019 0x1420162d0
hkaPredictiveCompressedAnimation::CompressionParams::CompressionParams() {
    m_parameterPalette.pushBack(TrackCompressionParams());
}
}   // namespace f4m_1420162d0

// @f4 0x142016990
namespace f4m_142016990 {
// Empty stub: returns immediately without touching any state.
void FUN_142016990() {
}
}   // namespace f4m_142016990

// @f4 0x1420169a0
namespace f4m_1420169a0 {
// Empty stub: returns immediately without touching any state.
void FUN_1420169a0() {
}
}   // namespace f4m_1420169a0

// @f4 0x1420169b0
namespace f4m_1420169b0 {
// hkaPredictiveCompressedAnimation::getNumOriginalFrames - returns the number
// of original frames stored in m_numFrames at offset 0xa4.
// src: PC_PDB_2019 0x1420169b0
struct hkaPredictiveCompressedAnimation {
    char m_padding[0xa4];
    int m_numFrames;
};

int FUN_1420169b0(const hkaPredictiveCompressedAnimation* anim)
{
    return anim->m_numFrames;
}
}   // namespace f4m_1420169b0

// @f4 0x1420169c0
namespace f4m_1420169c0 {
// Fixed result: always reports four.
int FUN_1420169c0()
{
    return 4;
}
}   // namespace f4m_1420169c0

// @f4 0x1420169d0
namespace f4m_1420169d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    void* m48; // +0x48
    int m50; // +0x50
    uint8_t pad54[0x2c];
    void* m80; // +0x80
    int m88; // +0x88
};

void FUN_142019980(void*, void*, void*, void*);

int FUN_1420169d0(Object2* apArg1, void* apArg2, void* apArg3, Object* apArg4)
{
    int tmp;
    int tmp2;
    apArg4->m0 = apArg1;
    apArg4->m8 = 0xc0;
    FUN_142019980(apArg1, apArg2, &tmp2, &tmp);
    apArg4->m10 = ((uint8_t*)apArg1->m38 + ((unsigned __int64)(unsigned int)tmp2));
    apArg4->m18 = tmp - tmp2;
    void* value = 0;
    if (apArg1->m50 != 0)
    {
        value = apArg1->m48;
    }
    int value2 = apArg1->m50;
    apArg4->m20 = value;
    apArg4->m28 = value2 + value2;
    void* value3 = 0;
    if (apArg1->m88 != 0)
    {
        value3 = apArg1->m80;
    }
    int value4 = apArg1->m88 * 4;
    apArg4->m30 = value3;
    apArg4->m38 = value4;
    return value4;
}
}   // namespace f4m_1420169d0

// @f4 0x142016a60
namespace f4m_142016a60 {
// Havok's dynamic array: a block, its element count and its capacity.
template <class T>
struct hkArray
{
    T* m_pData;                      // 0x00
    int m_iSize;                     // 0x08
    int m_iCapacity;                 // 0x0c
};

// src: PC_PDB_2019 0x142016a60 (Havok/Animation/Animation/Animation/Compressed/hkaPredictiveCompressedAnimation.cpp)
class hkaPredictiveCompressedAnimation
{
public:
    virtual int getMaxSizeOfCombinedDataChunks() const;

    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    uint64_t unk20;                  // 0x20
    uint64_t unk28;                  // 0x28
    uint64_t unk30;                  // 0x30
    hkArray<uint8_t> m_compressedData;   // 0x38
    hkArray<uint16_t> m_intData;         // 0x48
    int m_intArrayOffsets[9];            // 0x58
    int unk7C;                           // 0x7c
    hkArray<float> m_floatData;          // 0x80
    int m_floatArrayOffsets[3];          // 0x90
    int m_numBones;                      // 0x9c
    int m_numFloatSlots;                 // 0xa0
    int m_numFrames;                     // 0xa4
    int m_firstFloatBlockScaleAndOffsetIndex;   // 0xa8
    int unkAC;                           // 0xac
    const void* m_pSkeleton;             // 0xb0
    int m_maxCompressedBytesPerFrame;    // 0xb8
};

// Every block of the combined chunk data is padded to sixteen bytes; the fixed
// header comes on top.
int hkaPredictiveCompressedAnimation::getMaxSizeOfCombinedDataChunks() const
{
    size_t uiSize = (m_maxCompressedBytesPerFrame + 0x1F) & ~(size_t)0xF;
    uiSize += (m_floatData.m_iSize * sizeof(float) + 0xF) & ~(size_t)0xF;
    uiSize += (m_intData.m_iSize * sizeof(uint16_t) + 0xF) & ~(size_t)0xF;
    return (int)(uiSize + 0xC0);
}
}   // namespace f4m_142016a60

// @f4 0x142016ab0
namespace f4m_142016ab0 {
struct hkaSkeleton {
    char m_padding0[0x30];
    int m_boneCount;
    char m_padding1[0x2c];
    int m_floatSlotCount;
};

struct hkQsTransform {
    float m_translation[4];
    float m_rotation[4];
    float m_scale[4];
};

class hkaPredictiveCompressedAnimation {
public:
    virtual int getMaxDecompressionTempBytes() const;

    char m_padding[0xa8];
    const hkaSkeleton* m_skeleton;
    int m_maxCompressedBytesPerFrame;
};

// src: PC_PDB_2019 0x142016ab0
int hkaPredictiveCompressedAnimation::getMaxDecompressionTempBytes() const
{
    const int boneCount = (m_skeleton->m_boneCount + 3) & ~3;
    const int floatSlotCount = (m_skeleton->m_floatSlotCount + 3) & ~3;

    const int scales = boneCount + (boneCount + 8) * 2;
    const int transforms = floatSlotCount + scales * 4;
    const int tempBytes = ((floatSlotCount + 15) & ~15) + transforms * 4 + ((boneCount + 15) & ~15);
    return static_cast<int>(tempBytes + 2 * boneCount * sizeof(hkQsTransform));
}
}   // namespace f4m_142016ab0

// @f4 0x142016b10
namespace f4m_142016b10 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_142016b10()
{
    return true;
}
}   // namespace f4m_142016b10

// @f4 0x142016b20
namespace f4m_142016b20 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    void* mb0; // +0xb0
};


void* FUN_142016b20(Object* apArg1)
{
    return apArg1->mb0;
}
}   // namespace f4m_142016b20

// @f4 0x142016b30
namespace f4m_142016b30 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    void* mb0; // +0xb0
};


void FUN_142016b30(Object* apArg1, void* apArg2)
{
    apArg1->mb0 = apArg2;
}
}   // namespace f4m_142016b30

// @f4 0x142016b40
namespace f4m_142016b40 {
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;

// Havok 2014.1 hkaAnimation.h
class hkaAnimation : public hkReferencedObject
{
	public:
		enum AnimationType
		{
			HK_UNKNOWN_ANIMATION = 0,
			HK_INTERLEAVED_ANIMATION,
			HK_MIRRORED_ANIMATION,
			HK_SPLINE_COMPRESSED_ANIMATION,
			HK_QUANTIZED_COMPRESSED_ANIMATION,
			HK_PREDICTIVE_COMPRESSED_ANIMATION,
			HK_REFERENCE_POSE_ANIMATION,
		};

		struct DataChunk
		{
			template <class T>
			inline void getArray(hkArray<T>& a) const
			{
				a.setDataUserFree((T*)(m_data), m_size / sizeof(T), m_size / sizeof(T));
			}

			const hkUint8* m_data;
			hkUint32 m_size;
		};

		hkEnum<hkaAnimation::AnimationType, hkInt32> m_type;
		hkReal m_duration;
		int m_numberOfTransformTracks;
		int m_numberOfFloatTracks;
		hkRefPtr< const class hkaAnimatedReferenceFrame > m_extractedMotion;
		hkArray< class hkaAnnotationTrack > m_annotationTracks;
};

// Havok 2014.1 hkaPredictiveCompressedAnimation.h
class hkaPredictiveCompressedAnimation : public hkaAnimation
{
	public:
		void recoverChunkData(const DataChunk* chunks, int numChunks);

	private:
		enum IntArrayID
		{
			BLOCK_OFFSETS,
			FIRST_FLOAT_BLOCK_OFFSETS,
			IS_ANIMATED_BITMAP,
			IS_FIXED_RANGE_BITMAP,
			DYNAMIC_BONE_TRACK_INDEX,
			DYNAMIC_FLOAT_TRACK_INDEX,
			STATIC_BONE_TRACK_INDEX,
			STATIC_FLOAT_TRACK_INDEX,
			RENORM_QUATERNION_INDEX,

			NUM_INT_ARRAYS
		};

		enum FloatArrayID
		{
			STATIC_VALUES,
			DYNAMIC_SCALES,
			DYNAMIC_OFFSETS,

			NUM_FLOAT_ARRAYS
		};

		hkArray<hkUint8> m_compressedData;
		hkArray<hkUint16> m_intData;
		hkInt32 m_intArrayOffsets[NUM_INT_ARRAYS];
		hkArray<hkReal> m_floatData;
		hkInt32 m_floatArrayOffsets[NUM_FLOAT_ARRAYS];
		hkInt32 m_numBones;
		hkInt32 m_numFloatSlots;
		hkInt32 m_numFrames;
		hkInt32 m_firstFloatBlockScaleAndOffsetIndex;
		const class hkaSkeleton* m_skeleton;
		hkInt32 m_maxCompressedBytesPerFrame;
};

// src: PC_PDB_2019 0x142016b40
void hkaPredictiveCompressedAnimation::recoverChunkData(const DataChunk* chunks, int numChunks)
{
	chunks[1].getArray(m_compressedData);
	chunks[2].getArray(m_intData);
	chunks[3].getArray(m_floatData);
}
}   // namespace f4m_142016b40
