// src/f4staging/f4blk_141fa0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fa8040
namespace f4m_141fa8040 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};


Object* FUN_141fa8040(Object* apArg1)
{
    apArg1->mc = 0x38d1b717;
    apArg1->m8 = 0x38d1b717;
    apArg1->m4 = 0x38d1b717;
    apArg1->m0 = 0x38d1b717;
    return apArg1;
}
}   // namespace f4m_141fa8040

// @f4 0x141fa8650
namespace f4m_141fa8650 {
extern "C" {
extern const unsigned char DAT_142e999f8[];
extern void FUN_1419aec80(void* object);
}

// The container allocator's vtable: slot 4 frees a block.
struct AllocatorVtable {
    void (*slot0)(void*);
    void (*slot1)(void*);
    void (*slot2)(void*);
    void (*slot3)(void*);
    void (*freeBlock)(void* allocator, void* block, unsigned int byteCount);
};

struct AllocatorObject {
    AllocatorVtable* vtable;
};

extern "C" AllocatorObject DAT_14382a4d0;

union CapacityAndFlags {
    int volatile read;
    int write;
};

struct hkArray {
    void* data;
    unsigned int size;
    CapacityAndFlags capacityAndFlags;
};

struct QuantizedAnimation {
    const unsigned char* volatile vftable;
    unsigned char reserved[0x30];
    hkArray m_data;
    unsigned int m_endian;
    const void* m_skeleton;
};

void FUN_141fa8650(QuantizedAnimation* object)
{
    object->vftable = DAT_142e999f8;
    int capacityAndFlags = object->m_data.capacityAndFlags.read;
    object->m_data.size = 0;
    if (capacityAndFlags >= 0)
    {
        unsigned int byteCount = (unsigned int)(capacityAndFlags & 0x3FFFFFFF);
        DAT_14382a4d0.vtable->freeBlock(&DAT_14382a4d0, object->m_data.data, byteCount);
    }
    object->m_data.data = nullptr;
    object->m_data.capacityAndFlags.write = (int)0x80000000u;
    FUN_1419aec80(object);
}
}   // namespace f4m_141fa8650

// @f4 0x141fa86c0
namespace f4m_141fa86c0 {
class hkaSkeleton;

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
};

class hkaAnimation
{
public:
    virtual ~hkaAnimation();
    virtual int getSizeInBytes() const;

    unsigned int m_memSizeAndRefCount;
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    void* m_extractedMotion;
    hkArray<void*> m_annotationTracks;
};

class hkaQuantizedAnimation : public hkaAnimation
{
public:
    virtual int getSizeInBytes() const;

    hkArray<unsigned char> m_data;
    unsigned int m_endian;
    const hkaSkeleton* m_skeleton;
};

// Size of the object plus its quantized data block.
// src: PC_PDB_2019 0x141fa86c0
int hkaQuantizedAnimation::getSizeInBytes() const
{
    return (int)(sizeof(hkaQuantizedAnimation) + (unsigned int)m_data.getSize());
}
}   // namespace f4m_141fa86c0

// @f4 0x141fa86d0
namespace f4m_141fa86d0 {
// src: PC_PDB_2019 0x141fa86d0

class hkaQuantizedAnimation
{
public:
    struct QuantizedAnimationHeader
    {
        unsigned short m_numTransformTracks;      // 0x00
        unsigned short m_numFloatTracks;          // 0x02
        unsigned short m_numRotationTracks;       // 0x04
        unsigned short m_numTranslationTracks;    // 0x06
        unsigned int   m_version;                 // 0x08
        unsigned short m_staticRotationCount;     // 0x0c
        unsigned short m_staticTranslationCount;  // 0x0e
        unsigned short m_staticScaleCount;        // 0x10
        unsigned short m_staticFloatCount;        // 0x12
        unsigned short m_rotationOffset;          // 0x14
        unsigned short m_translationOffset;       // 0x16
        unsigned short m_scaleOffset;             // 0x18
        unsigned short m_floatOffset;             // 0x1a
        unsigned short m_sampleTimesOffset;       // 0x1c
        unsigned short m_staticRotationOffset;    // 0x1e
        unsigned short m_staticTranslationOffset; // 0x20
        unsigned short m_staticScaleOffset;       // 0x22
        unsigned short m_staticFloatOffset;       // 0x24
        unsigned short m_dynamicOffset;           // 0x26

        void swizzleEndian();
    };

private:
    static void swizzleEndian16(void* data, int count);
    static void swizzleEndian32(void* data, int count);

    char m_base[0x38];
    unsigned char* m_data;
    unsigned int m_size;
    unsigned int m_capacity;
    unsigned int m_endian;
    void* m_skeleton;

    void handleEndian();
};

void hkaQuantizedAnimation::handleEndian()
{
    if ( m_endian )
    {
        reinterpret_cast<QuantizedAnimationHeader*>( m_data )->swizzleEndian();
        unsigned char* data = m_data;

        swizzleEndian16( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticRotationOffset,
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticRotationCount +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticTranslationCount +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleCount +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticFloatCount );

        swizzleEndian16( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticTranslationOffset,
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_translationOffset +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_floatOffset );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleOffset,
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticRotationCount +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleCount );

        swizzleEndian16( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleOffset +
            4 * reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticRotationCount +
            4 * reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleCount,
            3 * reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticTranslationCount );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleOffset +
            ( ( (intptr_t)( 6 * reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticTranslationCount +
                  4 * ( reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticRotationCount +
                        reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleCount ) ) + 15 ) & ~15 ),
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticFloatCount );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticFloatOffset,
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticFloatOffset +
            ( ( (intptr_t)( 4 * ( reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset +
                      reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset ) ) + 15 ) & ~15 ),
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_floatOffset );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_dynamicOffset,
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_dynamicOffset +
            ( ( (intptr_t)( 4 * ( reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset +
                      reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset ) ) + 15 ) & ~15 ),
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_floatOffset );

        for ( int i = 0; i < reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_numTranslationTracks; i++ )
        {
            swizzleEndian16( m_data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_numTransformTracks +
                reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_sampleTimesOffset * i,
                3 * reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_translationOffset +
                reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_floatOffset +
                reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset +
                reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset );
        }

        m_endian = 0;
    }
}
}   // namespace f4m_141fa86d0

// @f4 0x141fa88f0
namespace f4m_141fa88f0 {
struct hkaQuantizedAnimation
{
    static void swizzleEndian16(void* valInOut, int n);
};

// src: PC_PDB_2019 0x141fa88f0
template <class T> inline void swapValues(T& a, T& b) { T t = b; b = a; a = t; }
void hkaQuantizedAnimation::swizzleEndian16(void* valInOut, int n)
{
    uint8_t* p = (uint8_t*)valInOut;
    for (int i = 0; i < n; ++i)
        swapValues(p[i * 2 + 1], p[i * 2]);
}
}   // namespace f4m_141fa88f0

// @f4 0x141fa8930
namespace f4m_141fa8930 {
class hkaQuantizedAnimation
{
    static void swizzleEndian32(void* data, int numWords);
};

// src: PC_PDB_2019 0x141fa8930
void hkaQuantizedAnimation::swizzleEndian32(void* data, int numWords)
{
    unsigned char* bytes = static_cast<unsigned char*>(data);
    ptrdiff_t remaining = numWords;
    if (remaining > 0)
    {
        do
        {
            hkMath::swap(bytes[0], bytes[3]);
            hkMath::swap(bytes[1], bytes[2]);
            bytes += sizeof(unsigned int);
        } while (--remaining != 0);
    }
}
}   // namespace f4m_141fa8930

// @f4 0x141fa8970
#pragma push_macro("class_hk")
namespace f4m_141fa8970 {
// addr: 0x141fa8970
// src: public Havok Physics names (callee symbol hkaQuantizedAnimation::swizzleEndian16)

#define class_hk class

class_hk hkaQuantizedAnimation
{
private:
    static void __cdecl swizzleEndian16(void* valInOut, int n);
    friend void FUN_141fa8970(void* self);
};

void FUN_141fa8970(void* self)
{
    hkaQuantizedAnimation::swizzleEndian16(self, 0x14);

    uint8_t* rbx = static_cast<uint8_t*>(self);
    uint8_t& x10 = rbx[0xa];
    uint8_t& x8 = rbx[8];
    uint8_t a = x10;
    uint8_t d = x8;
    x8 = a;
    x10 = d;

    uint8_t& x11 = rbx[0xb];
    uint8_t& x9 = rbx[9];
    a = x11;
    d = x9;
    x9 = a;
    x11 = d;
}
}   // namespace f4m_141fa8970
#pragma pop_macro("class_hk")

// @f4 0x141fa89b0
namespace f4m_141fa89b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    unsigned char m38; // +0x38
    uint8_t pad39[0xf];
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    unsigned char m50; // +0x50
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};


Object2* FUN_141fa89b0(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = &apArg2->m38;
    apArg1->m8 = &apArg2->m48;
    apArg1->m10 = &apArg2->m50;
    apArg1->m18 = &apArg2->m10;
    return apArg1;
}
}   // namespace f4m_141fa89b0
