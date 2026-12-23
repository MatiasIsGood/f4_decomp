// src/f4staging/f4blk_141fa0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>

// @f4 0x141fa7040
namespace f4m_141fa7040 {
// src: PC_PDB_2019 0x141fa7040
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			A& alloc = DAT_14382a4c8;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};


template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141fa7040
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

// src: PC_PDB_2019 0x141fa7040
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArrayBase<hkArray<short, hkContainerTempAllocator>>::clear();
}   // namespace f4m_141fa7040

// @f4 0x141fa7100
namespace f4m_141fa7100 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fa7100)

struct hkMemoryAllocator_141fa7100 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fa7100 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141fa7100 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fa7100*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fa7100<Elem_141fa7100>;
}   // namespace f4m_141fa7100

// @f4 0x141fa7160
namespace f4m_141fa7160 {
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};


// src: PC_PDB_2019 0x141fa7160
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = DAT_14382a4c8;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141fa7160
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = DAT_14382a4c8;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkArray<short, hkContainerTempAllocator>, hkContainerTempAllocator>::clearAndDeallocate();
}   // namespace f4m_141fa7160

// @f4 0x141fa7220
namespace f4m_141fa7220 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fa7220)

struct hkMemoryAllocator_141fa7220 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fa7220 {
    uint32_t f;
};

template <typename T>
struct hkArray_141fa7220 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fa7220*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fa7220<Elem_141fa7220>;
}   // namespace f4m_141fa7220

// @f4 0x141fa7280
namespace f4m_141fa7280 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141fa7280)

struct hkMemoryAllocator_141fa7280 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fa7280 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141fa7280 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141fa7280() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fa7280*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fa7280<Elem_141fa7280>;
}   // namespace f4m_141fa7280

// @f4 0x141fa7330
namespace f4m_141fa7330 {
extern unsigned char DAT_14382a4d0[];

struct hkContainerHeapAllocator;

template <class T, class Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern "C" void FUN_1414d7200(void*, void*, int);

struct BitmapIterator {
    hkArray<unsigned short, hkContainerHeapAllocator>& m_data;
    unsigned short m_cache;
    int m_bitsCached;

    void flush(unsigned short fill);
};

// src: PC_PDB_2019 0x141fa7330
void FUN_141fa7330(BitmapIterator* self, unsigned short fill)
{
    int bits = self->m_bitsCached;
    if (bits > 0)
    {
        fill = (unsigned short)(fill & 1);
        do
        {
            self->m_cache = (unsigned short)(self->m_cache | (unsigned short)((unsigned int)fill << bits));
            self->m_bitsCached = bits + 1;
            bits = self->m_bitsCached;
            if (bits == 16)
            {
                hkArray<unsigned short, hkContainerHeapAllocator>* data = &self->m_data;
                if (data->m_size == (data->m_capacityAndFlags & 0x3fffffff))
                {
                    FUN_1414d7200(DAT_14382a4d0, data, 2);
                }
                unsigned short* slot = data->m_data + (int64_t)data->m_size;
                self->m_cache = (unsigned short)self->m_cache;
                *slot = self->m_cache;
                ++data->m_size;
                self->m_cache = 0;
                self->m_bitsCached = 0;
                return;
            }
        } while (bits > 0);
    }
}
}   // namespace f4m_141fa7330

// @f4 0x141fa73d0
namespace f4m_141fa73d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    volatile uint16_t m8; // +0x8
    uint8_t pada[0x2];
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object3
{
    unsigned short m0; // +0x0
};

extern unsigned char DAT_14382a4d0[];
void FUN_1414d7200(void*, void*, uint32_t);

static __forceinline void Help_1(Object2* value3, Object* apArg1)
{
    ++value3->m8;
    apArg1->m8 = 0;
    apArg1->mc = 0;
}

void FUN_141fa73d0(Object* apArg1)
{
    if (apArg1->mc > 0)
    {
        Object2* value3 = apArg1->m0;
        if (apArg1->m0->m8 == (apArg1->m0->mc & 0x3fffffff))
        {
            void* value = apArg1->m0;
            FUN_1414d7200(DAT_14382a4d0, apArg1->m0, 2);
            value3 = (Object2*)value;
        }
        auto t1 = value3->m8;
        auto t2 = (char*)value3->m0;
        __declspec(align(16)) Object3* sub = (Object3*)(t2 + (__int64)t1 * 2);
        (&sub->m0)[0] = apArg1->m8;
        Help_1(value3, apArg1);
    }
}
}   // namespace f4m_141fa73d0

// @f4 0x141fa7440
namespace f4m_141fa7440 {
namespace hkaPredictiveCompressedAnimationUtil {
class Remapper;
}
namespace hkaPredictiveCompressedAnimationUtil {
class Remapper {
public:
    float frameValue(int frame, int channel);
};
}

float FUN_141fa7a20(uint8_t *, int);

// src: PC_PDB_2019 0x141fa7440
float hkaPredictiveCompressedAnimationUtil::Remapper::frameValue(int frame, int channel)
{
    uint8_t *self = (uint8_t *)this;
    float v1;

    if (channel < *(int *)(*(int64_t *)self + 0x30) * 9) {
        v1 = FUN_141fa7a20((uint8_t *)((int64_t) (*(int *)(*(int64_t *)(self + 0x20) + (int64_t)(channel / 9) * 4) + *(int *)(*(int64_t *)(self + 0x10) + 0x18) * frame) * 0x30 + *(int64_t *)(*(int64_t *)(self + 0x10) + 0x38)),channel % 9);
        return v1;
    }
    return *(float *)(*(int64_t *)(*(int64_t *)(self + 0x10) + 0x48) + ((int64_t) *(int *)(*(int64_t *)(self + 0x30) + ((int64_t)channel + (int64_t)*(int *)(*(int64_t *)self + 0x30) * -9) * 4) + (int64_t)*(int *)(*(int64_t *)(self + 0x10) + 0x1c) * (int64_t)frame) * 4);
}
}   // namespace f4m_141fa7440

// @f4 0x141fa7620
namespace f4m_141fa7620 {
struct hkaBone;
class hkaAnimationBinding;
class hkaInterleavedUncompressedAnimation;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPredictiveCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
        float m_staticTranslationTolerance;
        float m_staticRotationTolerance;
        float m_staticScaleTolerance;
        float m_staticFloatTolerance;
        float m_dynamicTranslationTolerance;
        float m_dynamicRotationTolerance;
        float m_dynamicScaleTolerance;
        float m_dynamicFloatTolerance;
    };

    class CompressionParams
    {
    public:
        float getDynamicTranslationTolerance(int track) const
        {
            const int paletteIndex = m_transformTrackToPaletteIndex.getSize() > track
                ? m_transformTrackToPaletteIndex[track] : 0;
            return m_palette[paletteIndex].m_dynamicTranslationTolerance;
        }

        float getDynamicRotationTolerance(int track) const
        {
            const int paletteIndex = m_transformTrackToPaletteIndex.getSize() > track
                ? m_transformTrackToPaletteIndex[track] : 0;
            return m_palette[paletteIndex].m_dynamicRotationTolerance;
        }

        float getDynamicScaleTolerance(int track) const
        {
            const int paletteIndex = m_transformTrackToPaletteIndex.getSize() > track
                ? m_transformTrackToPaletteIndex[track] : 0;
            return m_palette[paletteIndex].m_dynamicScaleTolerance;
        }

        float getDynamicFloatTolerance(int track) const
        {
            const int paletteIndex = m_floatTrackToPaletteIndex.getSize() > track
                ? m_floatTrackToPaletteIndex[track] : 0;
            return m_palette[paletteIndex].m_dynamicFloatTolerance;
        }

    private:
        hkArray<TrackCompressionParams> m_palette;
        hkArray<int> m_transformTrackToPaletteIndex;
        hkArray<int> m_floatTrackToPaletteIndex;
    };
};

class hkaPredictiveCompressedAnimationUtil
{
public:
    class Remapper
    {
    public:
        float getDynamicTolerance(int channel);

    private:
        const hkaSkeleton& m_skel;
        const hkaAnimationBinding& m_binding;
        const hkaInterleavedUncompressedAnimation& m_anim;
        const hkaPredictiveCompressedAnimation::CompressionParams& m_params;
        hkArray<int> m_transformTrackFromBone;
        hkArray<int> m_floatTrackFromSlot;
    };
};

// src: PC_PDB_2019 0x141fa7620
float hkaPredictiveCompressedAnimationUtil::Remapper::getDynamicTolerance(int channel)
{
    const int boneCount = m_skel.m_bones.getSize();
    if (channel < boneCount * 9) {
        const int component = channel % 9;
        const int track = m_transformTrackFromBone[channel / 9];
        if (component < 3)
            return m_params.getDynamicTranslationTolerance(track);
        if (component < 6)
            return m_params.getDynamicRotationTolerance(track);
        return m_params.getDynamicScaleTolerance(track);
    }

    const int track = m_floatTrackFromSlot.begin()[channel - static_cast<hkLong>(boneCount) * 9];
    return m_params.getDynamicFloatTolerance(track);
}
}   // namespace f4m_141fa7620

// @f4 0x141fa7720
namespace f4m_141fa7720 {
struct DynamicTolerance
{
    uint8_t unknown000[0x10];
    float tolerance;
    uint8_t unknown014[0xC];
};

struct Params
{
    DynamicTolerance* entries;
    uint8_t unknown008[0x8];
    int32_t* indices;
    int32_t count;
};

float FUN_141fa7720(const Params* params, int index)
{
    return params->entries[params->count > index ? params->indices[index] : 0].tolerance;
}
}   // namespace f4m_141fa7720

// @f4 0x141fa7760
namespace f4m_141fa7760 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkaPredictiveCompressedAnimation
{
public:
    class CompressionParams
    {
    public:
        unsigned int FUN_141fa7760(int index) const;

        uint8_t unknown000[0x20];
        uint32_t* floatTrackPalette;
        int floatTrackPaletteSize;
    };
};

unsigned int hkaPredictiveCompressedAnimation::CompressionParams::FUN_141fa7760(int index) const
{
    if (floatTrackPaletteSize > index)
        return floatTrackPalette[index];
    return 0;
}
}   // namespace f4m_141fa7760

// @f4 0x141fa7780
namespace f4m_141fa7780 {
// addr: 0x141fa7780
// src: reasoned from disassembly

int32_t FUN_141fa7780(int32_t unused, int32_t value)
{
    int32_t q = value / 9;
    int32_t r = value % 9;
    return q * 12 + r / 3 + r;
}
}   // namespace f4m_141fa7780

// @f4 0x141fa77c0
namespace f4m_141fa77c0 {
// One entry of the table the lookup reads; only the value at +0xC is known.
struct LookupEntry {
    int iUnknown00;
    int iUnknown04;
    int iUnknown08;
    float fValue;
    int iUnknown10;
    int iUnknown14;
    int iUnknown18;
    int iUnknown1C;
};

template <class T>
struct SimpleArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class IndexedValueTable {
public:
    float FUN_141fa77c0(int aiIndex) const;

    SimpleArray<LookupEntry> m_entries;
    SimpleArray<LookupEntry> m_unknown10;
    SimpleArray<int> m_indices;
};

// Returns the value of the entry the index maps to, or of the first entry when the index is out of range.
float IndexedValueTable::FUN_141fa77c0(int aiIndex) const {
    int iEntry = m_indices.m_size > aiIndex ? m_indices.m_data[aiIndex] : 0;
    return m_entries.m_data[iEntry].fValue;
}
}   // namespace f4m_141fa77c0

// @f4 0x141fa7800
namespace f4m_141fa7800 {
struct Element_141fa7800
{
    uint8_t unk00[4];
    float value04;
    uint8_t unk08[0x20 - 0x08];
};

struct Container_141fa7800
{
    Element_141fa7800* elements;
    uint8_t unk08[0x10 - 0x08];
    int32_t* indices;
    int32_t count;
};

float FUN_141fa7800(Container_141fa7800* container, int32_t index)
{
    int32_t elementIndex;
    if (container->count > index)
        elementIndex = container->indices[index];
    else
        elementIndex = 0;

    return container->elements[elementIndex].value04;
}
}   // namespace f4m_141fa7800

// @f4 0x141fa7840
namespace f4m_141fa7840 {
struct Element_141fa7840
{
    uint8_t unk00[8];
    float value;         
    uint8_t unk0C[0x20 - 0x0C];
};

struct Container_141fa7840
{
    Element_141fa7840* elements;   
    uint8_t unk08[0x10 - 0x08];
    int32_t* indices;              
    int32_t count;                 
};

float FUN_141fa7840(Container_141fa7840* container, int32_t index)
{
    int32_t elementIndex;
    if (container->count > index)
        elementIndex = container->indices[index];
    else
        elementIndex = 0;
    return container->elements[elementIndex].value;
}
}   // namespace f4m_141fa7840

// @f4 0x141fa7880
namespace f4m_141fa7880 {
// src: PC_PDB_2019 0x141fa7880

struct Anim_141fa7880 {
    uint8_t unk00[0x30];
    int32_t m_numBones;
};

struct Entry_141fa7880 {
    float t;
    float r;
    float s;
    float f;
    uint8_t unk10[0x10];
};

struct Palette_141fa7880 {
    Entry_141fa7880* entries;
    uint8_t unk08[8];
    int32_t* boneIndices;
    int32_t numBones;
    uint8_t unk1C[4];
    int32_t* floatIndices;
    int32_t numFloats;
};

struct Remapper_141fa7880 {
    const Anim_141fa7880* anim;
    uint8_t unk08[0x10];
    const Palette_141fa7880* palettes;
    const int32_t* boneMap;
    uint8_t unk28[8];
    const int32_t* floatMap;
};

float target_141fa7880(const Remapper_141fa7880* self, int32_t trackIdx) {
    int32_t numBones = self->anim->m_numBones;
    if (trackIdx < numBones * 9) {
        int32_t boneIdx = trackIdx / 9;
        int32_t sub = trackIdx % 9;
        int32_t bone = self->boneMap[boneIdx];
        if (sub < 3) {
            const Palette_141fa7880* pal = self->palettes;
            int32_t idx = (pal->numBones > bone) ? pal->boneIndices[bone] : 0;
            return pal->entries[idx].t;
        }
        if (sub < 6) {
            const Palette_141fa7880* pal = self->palettes;
            int32_t idx = (pal->numBones > bone) ? pal->boneIndices[bone] : 0;
            return pal->entries[idx].r;
        }
        const Palette_141fa7880* pal = self->palettes;
        int32_t idx = (pal->numBones > bone) ? pal->boneIndices[bone] : 0;
        return pal->entries[idx].s;
    } else {
        int32_t f = self->floatMap[trackIdx - numBones * 9];
        const Palette_141fa7880* pal = self->palettes;
        int32_t idx = (pal->numFloats > f) ? pal->floatIndices[f] : 0;
        return pal->entries[idx].f;
    }
}
}   // namespace f4m_141fa7880

// @f4 0x141fa7990
namespace f4m_141fa7990 {
// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/PredictiveCompressed/hkaPredictiveCompressedAnimation.h and
// hkaPredictiveCompressedAnimation.inl, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/hkContainerAllocators.h, Common/Base/Types/hkBaseTypes.h,
// Common/Base/Math/Header/hkMathHeaderAliases1.h

typedef float hkFloat32;
typedef hkFloat32 hkReal;
typedef unsigned int hkUint32;

struct hkContainerHeapAllocator;

template <typename T>
class hkArrayBase
{
public:
    const T& operator[](int i) const;
    int getSize() const;

protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
inline const T& hkArrayBase<T>::operator[](int i) const
{
    return m_data[i];
}

template <typename T>
inline int hkArrayBase<T>::getSize() const
{
    return m_size;
}

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
};

class hkaPredictiveCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
        hkReal m_staticTranslationTolerance;
        hkReal m_staticRotationTolerance;
        hkReal m_staticScaleTolerance;
        hkReal m_staticFloatTolerance;
        hkReal m_dynamicTranslationTolerance;
        hkReal m_dynamicRotationTolerance;
        hkReal m_dynamicScaleTolerance;
        hkReal m_dynamicFloatTolerance;
    };

    struct CompressionParams
    {
        // src: PC_PDB_2019 0x141fa7990
        hkReal getStaticTranslationTolerance(int track) const;

        hkArray<hkaPredictiveCompressedAnimation::TrackCompressionParams> m_parameterPalette;
        hkArray<hkUint32> m_trackIndexToPaletteIndex;

    private:
        hkUint32 getTransformTrackPaletteIndex(int track) const;
    };
};

inline hkUint32 hkaPredictiveCompressedAnimation::CompressionParams::getTransformTrackPaletteIndex(int track) const
{
    if (m_trackIndexToPaletteIndex.getSize() > track)
    {
        return m_trackIndexToPaletteIndex[track];
    }
    else
    {
        return 0;
    }
}

// src: PC_PDB_2019 0x141fa7990 (function name)
// src: PDB 1.10.155 (parameter names)
hkReal hkaPredictiveCompressedAnimation::CompressionParams::getStaticTranslationTolerance(int track) const
{
    return m_parameterPalette[getTransformTrackPaletteIndex(track)].m_staticTranslationTolerance;
}
}   // namespace f4m_141fa7990

// @f4 0x141fa79d0
namespace f4m_141fa79d0 {
// src: PC_PDB_2019 0x141fa79d0

namespace hkaPredictiveCompressedAnimation
{
    // Sample width a residual track is stored with.
    enum StorageClass
    {
        STORAGE_CLASS_8BIT,
        STORAGE_CLASS_16BIT,
        STORAGE_CLASS_32BIT
    };
}

class hkSimdFloat32
{
public:
    __m128 m_real;
};

namespace hkaPredictiveCompressedAnimationUtil
{
    class Range
    {
    public:
        hkaPredictiveCompressedAnimation::StorageClass getStorageClass(hkSimdFloat32 const& refValue);

        hkSimdFloat32 m_min;
        hkSimdFloat32 m_max;
        hkSimdFloat32 m_tolerance;
    };
}

__forceinline __m128 magnitude(__m128 const value)
{
    __m128i bits = _mm_castps_si128(value);
    bits = _mm_slli_epi32(bits, 1);
    return _mm_castsi128_ps(_mm_srli_epi32(bits, 1));
}

hkaPredictiveCompressedAnimation::StorageClass
hkaPredictiveCompressedAnimationUtil::Range::getStorageClass(hkSimdFloat32 const& refValue)
{
    __m128 const tol = m_tolerance.m_real;
    __m128 const span = _mm_sub_ps(m_max.m_real, m_min.m_real);
    __m128 const spanned = _mm_add_ps(tol, tol);

    if (_mm_ucomilt_ss(span, spanned))
    {
        __m128 const fromMax = _mm_sub_ps(m_max.m_real, refValue.m_real);
        __m128 const fromMin = _mm_sub_ps(m_min.m_real, refValue.m_real);
        __m128 const dist = _mm_max_ps(magnitude(fromMax), magnitude(fromMin));

        return _mm_ucomilt_ss(dist, tol)
            ? hkaPredictiveCompressedAnimation::STORAGE_CLASS_16BIT
            : hkaPredictiveCompressedAnimation::STORAGE_CLASS_8BIT;
    }

    return hkaPredictiveCompressedAnimation::STORAGE_CLASS_32BIT;
}
}   // namespace f4m_141fa79d0

// @f4 0x141fa7a20
#pragma push_macro("g_vectorfConstants")
namespace f4m_141fa7a20 {
#define g_vectorfConstants DAT_143828450

class hkaPredictiveCompressedAnimationUtil {
public:
    class Remapper {
    public:
        static float getTransformChannel(const hkQsTransformf& transform, int channel);
    };
};

// src: PC_PDB_2019 0x141fa7a20
float hkaPredictiveCompressedAnimationUtil::Remapper::getTransformChannel(const hkQsTransformf& transform, int channel)
{
    switch (channel) {
    case 0:
    case 1:
    case 2:
        return transform.getTranslation()(channel);
    case 3:
    case 4:
    case 5: {
        const hkVector4f& rotation = transform.getRotation().getImag();
        hkVector4f hemisphere;
        hemisphere.setFlipSign(rotation, rotation.getComponent<3>().lessZero());
        hkVector4f absoluteRotation;
        absoluteRotation.setAbs(rotation);
        hkSimdFloat32 inverseLength;
        inverseLength.setReciprocal<HK_ACC_FULL, HK_DIV_SET_HIGH>(absoluteRotation.horizontalAdd<4>());
        hemisphere.mul(inverseLength);
        return hemisphere(channel - 3);
    }
    case 6:
    case 7:
    case 8:
        return transform.getScale()(channel - 6);
    default:
        return 0.0f;
    }
}
}   // namespace f4m_141fa7a20
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141fa7c00
namespace f4m_141fa7c00 {
extern void* DAT_14382a4d0;

void FUN_1414d72a0(void* lock, void* array, uint32_t itemSize, uint32_t unused, uint32_t minCount);

struct GrowableArray_141fa7c00
{
    void* data;                      
    uint32_t size;                   
    uint32_t capacityBits;           
};

void FUN_141fa7c00(GrowableArray_141fa7c00* array, uint32_t extra, uint32_t exact)
{
    uint32_t required;
    if (exact != 0)
    {
        required = extra + array->size;
    }
    else
    {
        uint32_t v = extra - 1 + array->size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        required = v + 1;
    }

    uint32_t capacity = array->capacityBits & 0x3fffffff;
    if ((int32_t)required < (int32_t)capacity)
    {
        FUN_1414d72a0(&DAT_14382a4d0, array, 4, 0, required);
    }
}
}   // namespace f4m_141fa7c00

// @f4 0x141fa7c70
namespace f4m_141fa7c70 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerTempAllocator::s_alloc
extern hkContainerTempAllocator::Allocator DAT_14382a4c8;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return DAT_14382a4c8;
}


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141fa7c70
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<short, hkContainerTempAllocator>::pushBack(short const& e);
}   // namespace f4m_141fa7c70

// @f4 0x141fa7f10
namespace f4m_141fa7f10 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
    template <typename T>
    static void constructWithCopy(T* p, int n, const T& t)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
};

template <typename T, typename Allocator>
struct hkArray
{
    void pushBack(const T& t)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        pushBackUnchecked(t);
    }
    void pushBackUnchecked(const T& t)
    {
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkaPredictiveCompressedAnimationUtil
{
    template <int N, typename T>
    class BitmapWriteIterator
    {
    private:
        void store();

        hkArray<T, hkContainerHeapAllocator>& m_data;   // 0x00
        T m_cache;                                      // 0x08
        int m_bitsCached;                               // 0x0c
    };
};

// src: PC_PDB_2019 0x141fa7f10
template <>
void hkaPredictiveCompressedAnimationUtil::BitmapWriteIterator<1, unsigned short>::store()
{
    m_data.pushBack(m_cache);
    m_cache = 0;
    m_bitsCached = 0;
}
}   // namespace f4m_141fa7f10

// @f4 0x141fa7f70
namespace f4m_141fa7f70 {
// src: PC_PDB_2019 0x141fa7f70
// hkaPredictiveCompressedAnimationUtil::BitmapWriteIterator<1,unsigned short>::write

class hkMemoryAllocator;

// hkArray<unsigned short, hkContainerHeapAllocator> layout
struct hkArrayUShort {
    unsigned short* m_data;      // +0
    int m_size;                  // +8
    int m_capacityAndFlags;      // +12
};

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator&, void*, int);
};

extern hkMemoryAllocator DAT_14382a4d0;

// hkaPredictiveCompressedAnimationUtil::BitmapWriteIterator<1,unsigned short>
struct BitmapWriteIterator {
    hkArrayUShort& m_data;       // +0
    unsigned short m_cache;      // +8
    int m_bitsCached;            // +12
};

void FUN_141fa7f70(BitmapWriteIterator* self, unsigned short v)
{
    int bits = self->m_bitsCached;
    self->m_cache = (unsigned short)(self->m_cache | ((v & 1) << bits));
    self->m_bitsCached = bits + 1;
    if (self->m_bitsCached == 16) {
        hkArrayUShort& data = self->m_data;
        if (data.m_size == (data.m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil::_reserveMore(DAT_14382a4d0, &data, 2);
        }
        unsigned short* dst = data.m_data + data.m_size;
        __assume(dst != 0);
        *dst = self->m_cache;
        ++data.m_size;
        self->m_cache = 0;
        self->m_bitsCached = 0;
    }
}
}   // namespace f4m_141fa7f70
