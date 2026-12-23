// src/f4staging/f4blk_141fb0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <algorithm>
#include <utility>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x141fbf4d0
namespace f4m_141fbf4d0 {
// Copies a 16-byte value from an aligned source to a possibly unaligned destination.
void FUN_141fbf4d0(const float* src, float* dst)
{
    _mm_storeu_ps(dst, _mm_load_ps(src));
}
}   // namespace f4m_141fbf4d0

// @f4 0x141fbf4e0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141fbf4e0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

extern const hkVector4f DAT_1438284e0;
extern const hkVector4f DAT_1438285c0;

// src: PC_PDB_2019 0x141fbf4e0
class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion16(unsigned char const* in, hkQuaternionf* out);
};

void hkaSignedQuaternion::unpackSignedQuaternion16(unsigned char const* in, hkQuaternionf* out)
{
    hkIntVector iv;
    iv.set(in[0] & 0x0f, in[0] >> 4, in[1] & 0x0f, in[1] >> 4);
    hkVector4f v;
    iv.convertS32ToF32(v);
    v.sub(DAT_1438284e0);
    v.mul(DAT_1438285c0);
    out->m_vec = v;
    out->normalize();
}
}   // namespace f4m_141fbf4e0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141fbfda0
namespace f4m_141fbfda0 {
// Four packed floats with no alignment guarantee.
struct Float4
{
    float x;
    float y;
    float z;
    float w;
};

// Loads the unaligned values into an aligned vector.
void FUN_141fbfda0(const Float4* source, __m128* destination)
{
    *destination = _mm_loadu_ps(&source->x);
}
}   // namespace f4m_141fbfda0

// @f4 0x141fbfdb0
namespace f4m_141fbfdb0 {
// Does nothing (an empty override or callback).
void FUN_141fbfdb0()
{
}
}   // namespace f4m_141fbfdb0

// @f4 0x141fbfdc0
namespace f4m_141fbfdc0 {
// Does nothing (an empty override or callback).
void FUN_141fbfdc0()
{
}
}   // namespace f4m_141fbfdc0

// @f4 0x141fbfdd0
namespace f4m_141fbfdd0 {
inline void swapByte(char& a,char& b){char hi=b;char lo=a;a=hi;b=lo;} void FUN_141fbfdd0(char* p){swapByte(p[0],p[3]);swapByte(p[1],p[2]);}
}   // namespace f4m_141fbfdd0

// @f4 0x141fbfe00
namespace f4m_141fbfe00 {
// Does nothing (an empty override or callback).
void FUN_141fbfe00()
{
}
}   // namespace f4m_141fbfe00

// @f4 0x141fbfe10
namespace f4m_141fbfe10 {
// src: PC_PDB_2019 0x141fbfe10

struct Data { uint8_t bytes[6]; };

void FUN_141fbfe10(Data* p) {
    uint8_t* q = (uint8_t*)p;
    std::swap(q[0], q[1]);
    std::swap(q[2], q[3]);
    std::swap(q[4], q[5]);
}
}   // namespace f4m_141fbfe10

// @f4 0x141fbfe50
namespace f4m_141fbfe50 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf4Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
}
}   // namespace f4m_141fbfe50

// @f4 0x141fbfee0
namespace f4m_141fbfee0 {
extern float DAT_142c5fdb0;

float FUN_141fbfee0()
{
    return DAT_142c5fdb0;
}
}   // namespace f4m_141fbfee0

// @f4 0x141fbfef0
namespace f4m_141fbfef0 {
extern float DAT_142d02434;

float FUN_141fbfef0()
{
    return DAT_142d02434;
}
}   // namespace f4m_141fbfef0

// @f4 0x141fbff00
namespace f4m_141fbff00 {
extern float DAT_142c865c4;

float FUN_141fbff00()
{
    return DAT_142c865c4;
}
}   // namespace f4m_141fbff00

// @f4 0x141fbff10
namespace f4m_141fbff10 {
extern float DAT_142d02fd0;

float FUN_141fbff10()
{
    return DAT_142d02fd0;
}
}   // namespace f4m_141fbff10

// @f4 0x141fbff20
namespace f4m_141fbff20 {
extern float DAT_142eab318;

float FUN_141fbff20()
{
    return DAT_142eab318;
}
}   // namespace f4m_141fbff20

// @f4 0x141fbff30
namespace f4m_141fbff30 {
extern float DAT_142eab310;

float FUN_141fbff30()
{
    return DAT_142eab310;
}
}   // namespace f4m_141fbff30

// @f4 0x141fbff40
namespace f4m_141fbff40 {
// Answers whether the sign bits of both the first and the second lane of the vector are set.
int FUN_141fbff40(const __m128* value)
{
    return (_mm_movemask_ps(*value) & 3) == 3;
}
}   // namespace f4m_141fbff40

// @f4 0x141fbff60
namespace f4m_141fbff60 {
extern const __m128 DAT_1438284e0;  // a constant vector

// Stores the constant vector DAT_1438284e0 into the output and returns it.
__m128* FUN_141fbff60(__m128* out)
{
    *out = DAT_1438284e0;
    return out;
}
}   // namespace f4m_141fbff60

// @f4 0x141fbff70
namespace f4m_141fbff70 {
extern char DAT_1438284e0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141fbff70() const;
};

const void* BGSProcedureRangeExecState::FUN_141fbff70() const
{
    return &DAT_1438284e0;
}
}   // namespace f4m_141fbff70

// @f4 0x141fbff80
namespace f4m_141fbff80 {
extern "C" uint8_t DAT_142dcab90[];

extern "C" uint32_t FUN_141fbff80(const float* values)
{
    __m128i iv = _mm_load_si128(reinterpret_cast<const __m128i*>(values));
    __m128 v = _mm_castsi128_ps(iv);
    __m128 masked = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
    __m128 a = _mm_shuffle_ps(masked, masked, 0x4E);
    __m128 m1 = _mm_max_ps(a, masked);
    __m128 b = _mm_shuffle_ps(m1, m1, 0xB1);
    __m128 m2 = _mm_max_ps(m1, b);
    __m128 splat = _mm_shuffle_ps(m2, m2, 0);
    __m128 cmp = _mm_cmple_ps(splat, masked);
    int32_t mask = _mm_movemask_ps(cmp);
    return DAT_142dcab90[static_cast<int64_t>(mask)];
}
}   // namespace f4m_141fbff80

// @f4 0x141fbffc0
namespace f4m_141fbffc0 {
// Stores the vector with its components permuted (shuffle 0xB4: x, y, w, z) into the output.
void FUN_141fbffc0(__m128* out, const __m128* value)
{
    *out = _mm_shuffle_ps(*value, *value, 0xB4);
}
}   // namespace f4m_141fbffc0

// @f4 0x141fbffd0
namespace f4m_141fbffd0 {
// Stores the vector with its components permuted (shuffle 0x9C: x, w, y, z) into the output.
void FUN_141fbffd0(__m128* out, const __m128* value)
{
    *out = _mm_shuffle_ps(*value, *value, 0x9C);
}
}   // namespace f4m_141fbffd0
