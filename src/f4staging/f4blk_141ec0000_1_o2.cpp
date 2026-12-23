// src/f4staging/f4blk_141ec0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141ec1020
namespace f4m_141ec1020 {
class hclOutputConvertOperator;

unsigned int FUN_141ec1020(const hclOutputConvertOperator*)
{
    return 1u;
}
}   // namespace f4m_141ec1020

// @f4 0x141ec1030
namespace f4m_141ec1030 {
// Conversion entry: type code and two buffer indices.
struct ConvertEntry {
    uint8_t type;
    uint8_t unk01;
    uint8_t unk02;
};

// Cloth operator converting input buffers.  src: RTTI
class hclInputConvertOperator {
public:
    hkBool FUN_141ec1030() const;

    uint8_t EntryCount() const { return *reinterpret_cast<const uint8_t*>(reinterpret_cast<uintptr_t>(this) + 0x51); }
    const ConvertEntry* Entries() const { return reinterpret_cast<const ConvertEntry*>(reinterpret_cast<uintptr_t>(this) + 0x46); }
};

// True when every entry uses a known conversion type (0 to 4).
hkBool hclInputConvertOperator::FUN_141ec1030() const {
    int count = EntryCount();
    for (int i = 0; i < count; ++i) {
        switch (Entries()[i].type) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            break;
        default:
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141ec1030

// @f4 0x141ec1080
namespace f4m_141ec1080 {
class hclOutputConvertOperator;

// src: RTTI (slot 7 of hclOutputConvertOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141ec1080(hclOutputConvertOperator* object)
{
}
}   // namespace f4m_141ec1080

// @f4 0x141ec1090
namespace f4m_141ec1090 {
class hclOutputConvertOperator;

// src: RTTI (slot 8 of hclOutputConvertOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141ec1090(hclOutputConvertOperator* object)
{
}
}   // namespace f4m_141ec1090

// @f4 0x141ec10a0
namespace f4m_141ec10a0 {
// src: PC_PDB_2019, hclBuffer layout and the vertex accessors.
struct hclVectorBuffer
{
    unsigned char* m_data;
    unsigned int m_numVectors;
    unsigned char m_stride;
    unsigned char* m_localData;
};

struct hclTriangleBuffer
{
    const unsigned short* m_indices;
    unsigned int m_numTriangles;
    unsigned int m_indexStride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

// src: RTTI and the operator's buffer index layout.
class hclOperator : public hkReferencedObject
{
public:
    const char* m_name;
    unsigned int m_operatorId;
    unsigned int m_operatorType;
};

// src: Reasoned names for the input and output vertex format mappings.
struct hclRuntimeConversionInfo
{
    enum OutputFormat
    {
        FLOAT4,
        FLOAT3,
        PACKED_UINT8_4,
        PACKED_SNORM16_3,
        FLOAT16_3
    };

    struct InputConversion
    {
        unsigned char m_element;
        unsigned char m_slot;
        unsigned char m_format;
        unsigned char m_offset;
        unsigned char m_stride;
        unsigned char m_numComponents;
        unsigned char m_shadowElement;
    };

    struct OutputConversion
    {
        unsigned char m_element;
        unsigned char m_slot;
        hkEnum<OutputFormat, unsigned char> m_format;
    };

    InputConversion m_inputConversions[4];
    OutputConversion m_outputConversions[4];
    unsigned char m_numInputConversions;
    unsigned char m_numOutputConversions;
};

class hclOutputConvertOperator : public hclOperator
{
public:
    void executeCpu(const hclBuffer& shadowBuffer, const hclBuffer& userBuffer) const;

    unsigned int m_userBufferIndex;
    unsigned int m_shadowBufferIndex;
    hclRuntimeConversionInfo m_conversionInfo;
};

// src: Reasoned names for the monitor stream and its timer records.
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_command;
        unsigned int m_time0;
        unsigned int m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
extern const hkVector4f DAT_143828480;
extern const hkVector4f DAT_143865b20;
extern const hkQuadFloat32 DAT_142dbc420;

// src: PC_PDB_2019 0x141ec10a0
void hclOutputConvertOperator::executeCpu(const hclBuffer& shadowBuffer, const hclBuffer& userBuffer) const
{
    const hclVectorBuffer* userVBuffers[] = {
        &userBuffer.m_positions, &userBuffer.m_normals, &userBuffer.m_tangents, &userBuffer.m_biTangents};
    const hclVectorBuffer* shadowVBuffers[] = {
        &shadowBuffer.m_positions, &shadowBuffer.m_normals, &shadowBuffer.m_tangents, &shadowBuffer.m_biTangents};

    {
        hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
        if (stream.m_end < stream.m_capacityMinus16) {
            hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
            command->m_command = "TtOutput Conversion";
            command->m_time0 = static_cast<unsigned int>(__rdtsc());
            stream.m_end = reinterpret_cast<char*>(command + 1);
        }
    }

    for (int i = 0; i < m_conversionInfo.m_numOutputConversions; ++i) {
        const hclRuntimeConversionInfo::OutputConversion& conversion = m_conversionInfo.m_outputConversions[i];
        const hclVectorBuffer& userVectors = *userVBuffers[conversion.m_element];
        unsigned char* destination = userVectors.m_data;
        unsigned char destinationStride = userVectors.m_stride;
        const hclVectorBuffer& shadowVectors = *shadowVBuffers[conversion.m_element];
        unsigned int numVertices = userVectors.m_numVectors;
        const unsigned char* source = shadowVectors.m_data;
        unsigned char sourceStride = shadowVectors.m_stride;

        switch (conversion.m_format) {
        case hclRuntimeConversionInfo::FLOAT4:
            for (unsigned int vertex = 0; vertex < numVertices; ++vertex) {
                const hkVector4f& value = *reinterpret_cast<const hkVector4f*>(source);
                value.store<4>(reinterpret_cast<float*>(destination));
                source += sourceStride;
                destination += destinationStride;
            }
            break;
        case hclRuntimeConversionInfo::FLOAT3:
            for (unsigned int vertex = 0; vertex < numVertices; ++vertex) {
                const hkVector4f& value = *reinterpret_cast<const hkVector4f*>(source);
                value.store<3>(reinterpret_cast<float*>(destination));
                source += sourceStride;
                destination += destinationStride;
            }
            break;
        case hclRuntimeConversionInfo::PACKED_UINT8_4:
            for (unsigned int vertex = 0; vertex < numVertices; ++vertex) {
                const hkQuadFloat32 scale = _mm_load_ps(&DAT_143865b20.m_quad.m128_f32[0]);
                const hkQuadFloat32& value = *reinterpret_cast<const hkQuadFloat32*>(source);
                hkVector4f scaled;
                scaled.m_quad = _mm_mul_ps(scale, value);
                scaled.m_quad = _mm_add_ps(scaled.m_quad, DAT_143865b20.m_quad);
                const hkQuadFloat32 two31 = DAT_142dbc420;
                const hkQuadFloat32 two32 = _mm_add_ps(two31, two31);
                const hkQuadFloat32 overflow = _mm_cmpge_ps(scaled.m_quad, two31);
                const hkQuadFloat32 saturated = _mm_cmpge_ps(scaled.m_quad, two32);
                const hkQuadFloat32 bias = _mm_and_ps(overflow, two31);
                const hkQuadUint highBit = _mm_slli_epi32(_mm_castps_si128(overflow), 31);
                const hkQuadFloat32 adjusted = _mm_max_ps(_mm_sub_ps(scaled.m_quad, bias), _mm_setzero_ps());
                hkIntVector packed;
                packed.m_quad = _mm_or_si128(_mm_add_epi32(_mm_cvttps_epi32(adjusted), highBit),
                                             _mm_castps_si128(saturated));
                destination[0] = static_cast<unsigned char>(packed.m_quad.m128i_u32[0]);
                destination[1] = static_cast<unsigned char>(packed.m_quad.m128i_u32[1]);
                destination[2] = static_cast<unsigned char>(packed.m_quad.m128i_u32[2]);
                destination[3] = static_cast<unsigned char>(packed.m_quad.m128i_u32[3]);
                source += sourceStride;
                destination += destinationStride;
            }
            break;
        case hclRuntimeConversionInfo::PACKED_SNORM16_3:
            for (unsigned int vertex = 0; vertex < numVertices; ++vertex) {
                const hkVector4f& value = *reinterpret_cast<const hkVector4f*>(source);
                hkVector4f clamped;
                clamped.setMin(value, DAT_143828480);
                short* components = reinterpret_cast<short*>(destination);
                components[0] = static_cast<short>(clamped.getComponent<0>().getReal() * 32767.0f);
                components[1] = static_cast<short>(clamped.getComponent<1>().getReal() * 32767.0f);
                components[2] = static_cast<short>(clamped.getComponent<2>().getReal() * 32767.0f);
                source += sourceStride;
                destination += destinationStride;
            }
            break;
        case hclRuntimeConversionInfo::FLOAT16_3:
            for (unsigned int vertex = 0; vertex < numVertices; ++vertex) {
                const unsigned int* components = reinterpret_cast<const unsigned int*>(source);
                unsigned short* halves = reinterpret_cast<unsigned short*>(destination);
                for (int component = 0; component < 3; ++component) {
                    const unsigned int bits = components[component];
                    const int sign = (bits >> 16) & 0x8000;
                    const int exponent = static_cast<unsigned char>(bits >> 23) - (127 - 15);
                    int mantissa = bits & 0x7fffff;
                    if (exponent <= 0) {
                        if (exponent < -10) {
                            halves[component] = 0;
                            continue;
                        }
                        mantissa = (mantissa | 0x800000) >> (1 - exponent);
                        halves[component] = static_cast<unsigned short>(sign | (mantissa >> 13));
                    } else {
                        halves[component] = static_cast<unsigned short>(sign | (exponent << 10) | (mantissa >> 13));
                    }
                }
                source += sourceStride;
                destination += destinationStride;
            }
            break;
        }
    }

    {
        hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
        if (stream.m_end < stream.m_capacityMinus16) {
            hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
            command->m_command = DAT_142c630d0;
            command->m_time0 = static_cast<unsigned int>(__rdtsc());
            stream.m_end = reinterpret_cast<char*>(command + 1);
        }
    }
}
}   // namespace f4m_141ec10a0

// @f4 0x141ec14f0
namespace f4m_141ec14f0 {
// Four 127.5f lanes: (n * 0.5 + 0.5) * 255 maps a unit vector's components from [-1, 1] to [0, 255].
extern const hkVector4f DAT_143865b20;

struct hclConverterByte4
{
    static inline void write(const hkVector4f& src, void* dst)
    {
        const hkVector4f scale = DAT_143865b20;
        hkVector4f v;
        v.setMul(src, scale);
        v.add(scale);
        hkIntVector packed;
        packed.setConvertF32toU32(v);
        hkUint8* bytes = static_cast<hkUint8*>(dst);
        bytes[0] = static_cast<hkUint8>(packed.getU32(0));
        bytes[1] = static_cast<hkUint8>(packed.getU32(1));
        bytes[2] = static_cast<hkUint8>(packed.getU32(2));
        bytes[3] = static_cast<hkUint8>(packed.getU32(3));
    }
};

template <class Converter>
void _convertVerts(const void* shadowPointer, hkUint8 shadowStride, void* userPointer, hkUint8 userStride, hkUint32 numVerts);

// src: PC_PDB_2019 0x141ec14f0
template <>
void _convertVerts<hclConverterByte4>(const void* shadowPointer, hkUint8 shadowStride, void* userPointer, hkUint8 userStride, hkUint32 numVerts)
{
    for (hkUint32 i = 0; i < numVerts; i++)
    {
        hclConverterByte4::write(*reinterpret_cast<const hkVector4f*>(shadowPointer), userPointer);
        shadowPointer = reinterpret_cast<const char*>(shadowPointer) + shadowStride;
        userPointer = reinterpret_cast<char*>(userPointer) + userStride;
    }
}
}   // namespace f4m_141ec14f0

// @f4 0x141ec1630
namespace f4m_141ec1630 {
static inline void FloatToHalf(uint32_t aBits, uint16_t& aOut)
{
    int32_t sign = (aBits >> 16) & 0x8000;
    int32_t exponent = ((aBits >> 23) & 0xff) - 0x70;
    int32_t mantissa = aBits & 0x7fffff;

    if (exponent <= 0)
    {
        if (exponent < -10)
        {
            aOut = 0;
            return;
        }
        mantissa = (mantissa | 0x800000) >> (1 - exponent);
        aOut = (uint16_t)(sign | (mantissa >> 13));
        return;
    }
    aOut = (uint16_t)(sign | (exponent << 10) | (mantissa >> 13));
}

struct hclConverterHalfFloat3
{
    static void convert(const void* shadowPointer, void* userPointer)
    {
        const uint32_t* src = static_cast<const uint32_t*>(shadowPointer);
        uint16_t* dst = static_cast<uint16_t*>(userPointer);
        for (int i = 0; i < 3; ++i)
        {
            FloatToHalf(src[i], dst[i]);
        }
    }
};

void FUN_141ec1630(const void* shadowPointer, uint8_t shadowStride, void* userPointer, uint8_t userStride, uint32_t numVerts)
{
    const uint8_t* src = static_cast<const uint8_t*>(shadowPointer);
    uint8_t* dst = static_cast<uint8_t*>(userPointer);
    for (uint32_t i = 0; i < numVerts; ++i)
    {
        hclConverterHalfFloat3::convert(src, dst);
        src += shadowStride;
        dst += userStride;
    }
}
}   // namespace f4m_141ec1630

// @f4 0x141ec17b0
namespace f4m_141ec17b0 {
struct hkVector4f
{
    __m128 m_quad;
};

struct hclConverterHalfFloat3
{
    static void write(hkVector4f const& input, void* output);
};

// src: PC_PDB_2019 0x141ec17b0
void hclConverterHalfFloat3::write(hkVector4f const& input, void* output)
{
    const unsigned int* in = reinterpret_cast<const unsigned int*>(&input);
    unsigned short* out = static_cast<unsigned short*>(output);

    for (int i = 0; i < 3; ++i)
    {
        unsigned int value = in[i];
        unsigned int sign = (value >> 16) & 0x8000;
        int exponent = static_cast<int>((value >> 23) & 0xff) - 112;
        int mantissa = static_cast<int>(value & 0x7fffff);

        unsigned short result;
        if (exponent <= 0)
        {
            if (exponent < -10)
            {
                out[i] = 0;
                continue;
            }
            mantissa |= 0x800000;
            int shift = 1 - exponent;
            result = static_cast<unsigned short>(((mantissa >> shift) >> 13) | static_cast<int>(sign));
            goto store_result;
        }
        result = static_cast<unsigned short>((mantissa >> 13) | (static_cast<unsigned int>(exponent) << 10) | sign);

    store_result:
        out[i] = result;
    }
}
}   // namespace f4m_141ec17b0
