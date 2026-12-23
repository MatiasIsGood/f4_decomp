// src/f4staging/f4blk_141ec0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ec6620
namespace f4m_141ec6620 {
class hkaSignedQuaternion {
public:
    static void unpackSignedQuaternion40(const hkUint8* __restrict in, hkQuaternionf* __restrict out);
};

class hkaSplineCompressedAnimation {
private:
    static int readKnots(const hkUint8* __restrict& dataInOut, int* __restrict nOut, int* __restrict pOut, hkUint8 mask, float u, float* __restrict U);
    template <int N>
    void readPackedQuaternions(const hkUint8* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
    static void evaluateSimple1(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple2(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple3(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);

public:
    void FUN_141ec6620(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const;
};

void hkaSplineCompressedAnimation::FUN_141ec6620(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const {
    if (flags & 0xf0) {
        int n;
        int p;
        __declspec(align(16)) float U[6];
        hkQuaternionf P[4];
        int span = readKnots(dataInOut, &n, &p, mask, u, U);
        int deg = p;
        readPackedQuaternions<1>(dataInOut, n, deg, span, P);
        switch (deg) {
        case 1:
            evaluateSimple1(u2, 1, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u2, 2, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u2, 3, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    } else if (flags & 0x0f) {
        hkaSignedQuaternion::unpackSignedQuaternion40(dataInOut, &out);
        dataInOut += 5;
    } else {
        out.setIdentity();
    }
}
}   // namespace f4m_141ec6620

// @f4 0x141ec6790
namespace f4m_141ec6790 {
class hkaSignedQuaternion {
public:
    static void unpackSignedQuaternion48(const hkUint8* in, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation {
private:
    static int readKnots(const hkUint8* __restrict& dataInOut, int* __restrict nOut, int* __restrict pOut, hkUint8 mask, float u, float* __restrict U);
    template <int N>
    void readPackedQuaternions(const hkUint8* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
    static void evaluateSimple1(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple2(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple3(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);

public:
    void sampleRotation(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const;
};

void hkaSplineCompressedAnimation::sampleRotation(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const {
    if (flags & 0xf0) {
        int n;
        int p;
        __declspec(align(16)) float U[6];
        hkQuaternionf P[4];
        int span = readKnots(dataInOut, &n, &p, mask, u, U);
        int deg = p;
        readPackedQuaternions<2>(dataInOut, n, deg, span, P);
        switch (deg) {
        case 1:
            evaluateSimple1(u2, 1, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u2, 2, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u2, 3, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    } else if (flags & 0x0f) {
        dataInOut = reinterpret_cast<const hkUint8*>((reinterpret_cast<hkUlong>(dataInOut) + 1) & ~(hkUlong)1);
        hkaSignedQuaternion::unpackSignedQuaternion48(dataInOut, &out);
        dataInOut += 6;
    } else {
        out.setIdentity();
    }
}
}   // namespace f4m_141ec6790

// @f4 0x141ec6900
namespace f4m_141ec6900 {
class hkaSignedQuaternion {
public:
    static void unpackSignedQuaternion24(const hkUint8* in, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation {
private:
    static int readKnots(const hkUint8* __restrict& dataInOut, int* __restrict nOut, int* __restrict pOut, hkUint8 mask, float u, float* __restrict U);
    template <int N>
    void readPackedQuaternions(const hkUint8* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
    static void evaluateSimple1(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple2(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple3(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);

public:
    void FUN_141ec6900(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const;
};

void hkaSplineCompressedAnimation::FUN_141ec6900(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const {
    if (flags & 0xf0) {
        int n;
        int p;
        __declspec(align(16)) float U[6];
        hkQuaternionf P[4];
        int span = readKnots(dataInOut, &n, &p, mask, u, U);
        int deg = p;
        readPackedQuaternions<3>(dataInOut, n, deg, span, P);
        switch (deg) {
        case 1:
            evaluateSimple1(u2, 1, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u2, 2, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u2, 3, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    } else if (flags & 0x0f) {
        hkaSignedQuaternion::unpackSignedQuaternion24(dataInOut, &out);
        dataInOut += 3;
    } else {
        out.setIdentity();
    }
}
}   // namespace f4m_141ec6900

// @f4 0x141ec6a70
namespace f4m_141ec6a70 {
class hkaSignedQuaternion {
public:
    static void unpackSignedQuaternion16(const hkUint8* in, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation {
private:
    static int readKnots(const hkUint8* __restrict& dataInOut, int* __restrict nOut, int* __restrict pOut, hkUint8 mask, float u, float* __restrict U);
    template <int N>
    void readPackedQuaternions(const hkUint8* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
    static void evaluateSimple1(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple2(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple3(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);

public:
    void FUN_141ec6a70(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const;
};

void hkaSplineCompressedAnimation::FUN_141ec6a70(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const {
    if (flags & 0xf0) {
        int n;
        int p;
        __declspec(align(16)) float U[6];
        hkQuaternionf P[4];
        int span = readKnots(dataInOut, &n, &p, mask, u, U);
        int deg = p;
        readPackedQuaternions<4>(dataInOut, n, deg, span, P);
        switch (deg) {
        case 1:
            evaluateSimple1(u2, 1, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u2, 2, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u2, 3, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    } else if (flags & 0x0f) {
        dataInOut = reinterpret_cast<const hkUint8*>((reinterpret_cast<hkUlong>(dataInOut) + 1) & ~(hkUlong)1);
        hkaSignedQuaternion::unpackSignedQuaternion16(dataInOut, &out);
        dataInOut += 2;
    } else {
        out.setIdentity();
    }
}
}   // namespace f4m_141ec6a70

// @f4 0x141ec6be0
namespace f4m_141ec6be0 {
// src: PC_PDB_2019 0x141ec6be0

extern "C" const __m128 DAT_143828650;   // identity quaternion {0,0,0,1}

class hkaSignedQuaternion
{
public:
    static void __cdecl unpackSignedQuaternion128(const unsigned char* data, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation
{
private:
    template <int N>
    void __cdecl readNURBSQuaternion(const unsigned char* __restrict& dataInOut,
        unsigned char quantizedTime, float frameDuration, float u,
        unsigned char mask, hkQuaternionf& out) const;

    static int __cdecl readKnots(const unsigned char* __restrict& dataInOut,
        int* __restrict n, int* __restrict numKnots, unsigned char quantizedTime,
        float frameDuration, float* __restrict U);

    template <int N>
    void __cdecl readPackedQuaternions(const unsigned char* __restrict& dataInOut,
        int n, int numKnots, int packed, hkQuaternionf* __restrict P) const;

    static void __cdecl evaluateSimple1(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void __cdecl evaluateSimple2(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void __cdecl evaluateSimple3(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
};

template <>
void hkaSplineCompressedAnimation::readNURBSQuaternion<5>(const unsigned char* __restrict& dataInOut,
    unsigned char quantizedTime, float frameDuration, float u,
    unsigned char mask, hkQuaternionf& out) const
{
    if ((mask & 0xf0) != 0)
    {
        hkVector4f U[2];
        int n;
        int numKnots;
        hkQuaternionf P[3 + 1];

        int packed = readKnots(dataInOut, &n, &numKnots, quantizedTime, frameDuration, reinterpret_cast<float*>(U));
        int k = numKnots;
        readPackedQuaternions<5>(dataInOut, n, numKnots, packed, P);

        switch (k)
        {
        case 1:
            evaluateSimple1(u, k, reinterpret_cast<const float*>(U), reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u, k, reinterpret_cast<const float*>(U), reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u, k, reinterpret_cast<const float*>(U), reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    }
    else if ((mask & 0x0f) != 0)
    {
        dataInOut = reinterpret_cast<const unsigned char*>((reinterpret_cast<unsigned long long>(dataInOut) + 3) & ~3ULL);
        hkaSignedQuaternion::unpackSignedQuaternion128(dataInOut, &out);
        dataInOut += 16;
    }
    else
    {
        out.m_vec.m_quad = DAT_143828650;
    }
}
}   // namespace f4m_141ec6be0

// @f4 0x141ec6ec0
namespace f4m_141ec6ec0 {
struct SourceElement_141ec6ec0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
};

struct BufferState_141ec6ec0
{
    uint8_t* data;                   
};

void FUN_141fbfa10(uint8_t* destination, SourceElement_141ec6ec0* source);

void FUN_141ec6ec0(void* unused, BufferState_141ec6ec0* state, int32_t index, int32_t count, int32_t offset, SourceElement_141ec6ec0* source)
{
    if (count >= 0)
    {
        SourceElement_141ec6ec0* current = source;
        int64_t byteOffset = (offset - count) * 5;
        uint64_t remaining = (uint32_t)count + 1;
        do
        {
            FUN_141fbfa10(state->data + byteOffset, current);
            byteOffset += 5;
            ++current;
        } while (--remaining != 0);
    }
    ++index;
    state->data += index * 5;
}
}   // namespace f4m_141ec6ec0

// @f4 0x141ec6f50
namespace f4m_141ec6f50 {
class hkQuaternionf
{
public:
    float m_vec[4];
};

class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion48(const unsigned char* in, hkQuaternionf* out);
};

class hkaAnimation
{
public:
    char pad[56];
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    template <int N>
    void readPackedQuaternions(const unsigned char*& dataInOut, int n, int p, int span, hkQuaternionf* P) const;
};

// src: PC_PDB_2019 0x141ec6f50
template <>
void hkaSplineCompressedAnimation::readPackedQuaternions<2>(const unsigned char*& dataInOut, int n, int p, int span, hkQuaternionf* P) const
{
    dataInOut = (const unsigned char*)(((uintptr_t)dataInOut + 1) & ~(uintptr_t)1);
    if (p >= 0)
    {
        for (int i = 0; i <= p; i++)
            hkaSignedQuaternion::unpackSignedQuaternion48(dataInOut + (span - p + i) * 6, &P[i]);
    }
    dataInOut += (n + 1) * 6;
}
}   // namespace f4m_141ec6f50

// @f4 0x141ec6ff0
namespace f4m_141ec6ff0 {
class hkQuaternionf
{
public:
    float m_vec[4];
};

class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion24(const unsigned char* in, hkQuaternionf* out);
};

class hkaAnimation
{
public:
    char pad[56];
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    template <int N>
    void readPackedQuaternions(const unsigned char*& dataInOut, int n, int p, int span, hkQuaternionf* P) const;
};

// src: PC_PDB_2019 0x141ec6ff0
template <>
void hkaSplineCompressedAnimation::readPackedQuaternions<3>(const unsigned char*& dataInOut, int n, int p, int span, hkQuaternionf* P) const
{
    if (p >= 0)
    {
        for (int i = 0; i <= p; i++)
            hkaSignedQuaternion::unpackSignedQuaternion24(dataInOut + (span - p + i) * 3, &P[i]);
    }
    dataInOut += (n + 1) * 3;
}
}   // namespace f4m_141ec6ff0
