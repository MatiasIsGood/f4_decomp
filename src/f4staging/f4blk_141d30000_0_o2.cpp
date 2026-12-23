// src/f4staging/f4blk_141d30000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141d30380
namespace f4m_141d30380 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_141d30380(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_141d30380

// @f4 0x141d30400
namespace f4m_141d30400 {
struct PoolBlock_141d30400
{
    void* items[32];
    PoolBlock_141d30400* next;
};

struct BlockPool_141d30400
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_141d30400** tailLink;
    PoolBlock_141d30400* current;
    PoolBlock_141d30400* freeList;
    void** cursor;
    PoolBlock_141d30400* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_141d30400* pool, size_t size);

void** FUN_141d30400(BlockPool_141d30400* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_141d30400* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_141d30400*)FUN_141b138a0(pool, sizeof(PoolBlock_141d30400));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_141d30400

// @f4 0x141d30490
namespace f4m_141d30490 {
struct _141d30490_StaticString {
    char buf[0xa];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_141d30490(const char* src, size_t maxLen);
};


bool _141d30490_StaticString::Set_141d30490(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0xa;
        if (maxLen > 0xa) {
            maxLen = 0xa;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_141d30490

// @f4 0x141d30590
namespace f4m_141d30590 {
// The engine's four-float vector, one rotation matrix row.  src: PDB 1.10.155
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};


class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiBound& operator=(const NiBound& src)
    {
        SetCenterAndRadius(src.m_kCenter, src.m_fRadius);
        return *this;
    }

    void SetCenterAndRadius(const NiPoint3& kCenter, float fRadius)
    {
        m_kCenter = kCenter;
        m_fRadius = fRadius;
    }

    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// src: PC_PDB_2019
class NiObject : public NiRefObject
{
};

namespace BSSkin
{
    // One bone's bounding sphere and world transform, 0x50 bytes.
    struct BoundTransform
    {
        NiBound Bound;
        NiTransform Transform;
    };

    // The element list of the bone data, in the layout of BSTArray's aligned allocator.
    class BoundTransformArray
    {
    public:
        BoundTransform& operator[](unsigned int auiIndex) { return data[auiIndex]; }

        BoundTransform* data;
        unsigned int capacity;
        unsigned int size;
    };

    class BoneData : public NiObject
    {
    public:
        void Set(unsigned int auiIndex, const NiBound& arBound, const NiTransform& arTrans);

        BoundTransformArray DataA;
    };
}

// src: PC_PDB_2019 0x141d30590
void BSSkin::BoneData::Set(unsigned int auiIndex, const NiBound& arBound, const NiTransform& arTrans)
{
    BoundTransform* pData = DataA.data;

    DataA[auiIndex].Bound = arBound;
    pData[auiIndex].Transform = arTrans;
}
}   // namespace f4m_141d30590

// @f4 0x141d30680
namespace f4m_141d30680 {
struct Object;

struct Object
{
	char pad00[0xa0];
	unsigned __int64 ua0;
	char pada8[0x10];
	unsigned int ub8;
};



void FUN_141d30680(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	apThis->ua0 = auiArg1;
	apThis->ub8 = (unsigned int)auiArg2;
}
}   // namespace f4m_141d30680

// @f4 0x141d30690
namespace f4m_141d30690 {
struct Object;

struct Object
{
	char pad00[0xb0];
	unsigned int ub0;
	unsigned int ub4;
};



void FUN_141d30690(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	apThis->ub0 = (unsigned int)auiArg1;
	apThis->ub4 = (unsigned int)auiArg2;
}
}   // namespace f4m_141d30690

// @f4 0x141d306a0
namespace f4m_141d306a0 {
struct Obj {
    char m_pad[0xbc];
    int m_value;
};

void FUN_141d306a0(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_141d306a0

// @f4 0x141d306b0
namespace f4m_141d306b0 {
struct Object_141d306b0 {
    char unk00[0x18];
    unsigned short width;   // 18
    unsigned short height;  // 1a
};

// src: reasoned; stores the width, capped at 0xffff. Name unknown.
void FUN_141d306b0(Object_141d306b0* object, unsigned long long width)
{
    object->width = (unsigned short)(width <= 0xffff ? width : 0xffff);
}
}   // namespace f4m_141d306b0

// @f4 0x141d306d0
namespace f4m_141d306d0 {
struct Object_141d306d0 {
    char unk00[0x18];
    unsigned short width;   // 18
    unsigned short height;  // 1a
};

// src: reasoned; stores the height, capped at 0xffff. Name unknown.
void FUN_141d306d0(Object_141d306d0* object, unsigned long long height)
{
    object->height = (unsigned short)(height <= 0xffff ? height : 0xffff);
}
}   // namespace f4m_141d306d0

// @f4 0x141d306f0
namespace f4m_141d306f0 {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void FUN_141d306f0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141d306f0

// @f4 0x141d30700
namespace f4m_141d30700 {
// An 8-byte value made of two 32-bit halves, copied in one piece.
struct Unk141d30700Pair {
    uint32_t first;
    uint32_t second;
};

struct Unk141d30700 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    Unk141d30700Pair unk24;

    void FUN_141d30700(const Unk141d30700Pair* value);
};

static_assert(offsetof(Unk141d30700, unk24) == 0x24, "pair sits at 0x24");

// Stores the pointed-to pair into the field at 0x24.
void Unk141d30700::FUN_141d30700(const Unk141d30700Pair* value) { unk24 = *value; }
}   // namespace f4m_141d30700

// @f4 0x141d30710
namespace f4m_141d30710 {
// Stand-in for the object whose 0x38 member this unit writes.
class F4_141d30710
{
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    uint16_t unk38;

    void FUN_141d30710(uint16_t value);
};

static_assert(offsetof(F4_141d30710, unk38) == 0x38, "");

// Stores a 16-bit value into the member at offset 0x38.
void F4_141d30710::FUN_141d30710(uint16_t value)
{
    unk38 = value;
}
}   // namespace f4m_141d30710

// @f4 0x141d30720
namespace f4m_141d30720 {
// Stores a 32-bit value at offset 0x20 and a 64-bit value at offset 0x18 of the object.
void FUN_141d30720(char *obj, int a, void *b)
{
    *(int *)(obj + 0x20) = a;
    *(void **)(obj + 0x18) = b;
}
}   // namespace f4m_141d30720

// @f4 0x141d30730
namespace f4m_141d30730 {
extern const __m128 DAT_142c49380;

// src: reasoned; the vector with the global lane mask applied (an absolute value). Name unknown.
__m128 FUN_141d30730(const __m128* value)
{
    return _mm_and_ps(*value, DAT_142c49380);
}
}   // namespace f4m_141d30730

// @f4 0x141d30740
namespace f4m_141d30740 {
float FUN_140261cc0(uint16_t half); // half to float

// Two packed halves.
struct Half2_141d30740
{
    uint16_t x;
    uint16_t y;
};

// Expands to a vector (x, y, 0, 0).
__m128 FUN_141d30740(const Half2_141d30740* value)
{
    union
    {
        __m128 m;
        struct
        {
            float    x;
            float    y;
            uint64_t zw;
        } f;
    } result;
    result.f.x = FUN_140261cc0(value->x);
    result.f.y = FUN_140261cc0(value->y);
    result.f.zw = 0;
    return result.m;
}
}   // namespace f4m_141d30740

// @f4 0x141d307f0
namespace f4m_141d307f0 {
extern __m128 DAT_142c4a520;
extern __m128 DAT_142c5af20;

namespace DirectX
{
    __m128 XMQuaternionRotationNormal(const __m128& NormalAxis, float Angle);
}

__m128 FUN_141d307f0(const __m128& axis, float angle)
{
    __m128 normalized = axis;
    __m128 squared = _mm_mul_ps(normalized, normalized);
    __m128 shuffled = _mm_shuffle_ps(squared, squared, 0x99);
    squared = _mm_add_ss(squared, shuffled);
    shuffled = _mm_shuffle_ps(shuffled, shuffled, 0x55);
    squared = _mm_add_ss(squared, shuffled);
    squared = _mm_shuffle_ps(squared, squared, 0x00);
    __m128 length = _mm_sqrt_ps(squared);
    __m128 mask = _mm_cmpneq_ps(DAT_142c4a520, squared);
    normalized = _mm_div_ps(normalized, length);
    normalized = _mm_and_ps(normalized, _mm_cmpneq_ps(length, _mm_setzero_ps()));
    normalized = _mm_and_ps(normalized, mask);
    normalized = _mm_or_ps(normalized, _mm_andnot_ps(mask, DAT_142c5af20));
    return DirectX::XMQuaternionRotationNormal(normalized, angle);
}
}   // namespace f4m_141d307f0

// @f4 0x141d30860
namespace f4m_141d30860 {
extern "C" {
    extern const __m128 DAT_142c48f50;
    extern const __m128 DAT_142c48f60;
    extern const __m128 DAT_142c49380;
    extern const __m128 DAT_142c49390;
    extern const __m128 DAT_142cebca0;
    extern const __m128 DAT_142cebc90;
    extern const __m128 DAT_1437342e0;
    extern const __m128 DAT_1437342f0;
    extern const __m128 DAT_1437342d0;
    extern const __m128 DAT_143734300;
    extern const __m128 DAT_142d39270;
    extern const __m128 DAT_142cebc70;
    extern const __m128 DAT_142d39290;
    extern const __m128 DAT_142cebc80;
    extern const __m128i DAT_142cebcc0;
    extern const __m128i DAT_142cebcb0;
}

namespace DirectX
{
    inline __m128 LoadConstF(const __m128& c) { return c; }
    inline __m128i LoadConstI(const __m128i& c) { return c; }

    inline __m128 XMVectorRound(const __m128& V)
    {
        __m128i vTest = _mm_and_si128(_mm_castps_si128(V), LoadConstI(DAT_142cebcb0));
        vTest = _mm_cmplt_epi32(vTest, LoadConstI(DAT_142cebcc0));
        __m128i vInt = _mm_cvtps_epi32(V);
        __m128 vResult = _mm_cvtepi32_ps(vInt);
        vResult = _mm_and_ps(vResult, reinterpret_cast<const __m128*>(&vTest)[0]);
        vTest = _mm_andnot_si128(vTest, _mm_castps_si128(V));
        vResult = _mm_or_ps(vResult, reinterpret_cast<const __m128*>(&vTest)[0]);
        return vResult;
    }

    inline __m128 XMVectorModAngles(const __m128& Angles)
    {
        __m128 vResult = _mm_mul_ps(Angles, LoadConstF(DAT_143734300));
        vResult = XMVectorRound(vResult);
        vResult = _mm_mul_ps(vResult, LoadConstF(DAT_1437342f0));
        vResult = _mm_sub_ps(Angles, vResult);
        return vResult;
    }

    inline void XMVectorSinCos(__m128* pSin, __m128* pCos, __m128 const& V)
    {
        __m128 x = XMVectorModAngles(V);

        __m128 sign = _mm_and_ps(x, LoadConstF(DAT_142cebc90));
        __m128 c = _mm_or_ps(LoadConstF(DAT_1437342e0), sign);
        __m128 absx = _mm_andnot_ps(sign, x);
        __m128 rflx = _mm_sub_ps(c, x);
        __m128 comp = _mm_cmple_ps(absx, LoadConstF(DAT_1437342d0));
        __m128 select0 = _mm_and_ps(comp, x);
        __m128 select1 = _mm_andnot_ps(comp, rflx);
        x = _mm_or_ps(select0, select1);
        select0 = _mm_and_ps(comp, LoadConstF(DAT_142c48f60));
        select1 = _mm_andnot_ps(comp, LoadConstF(DAT_142cebca0));
        sign = _mm_or_ps(select0, select1);

        __m128 x2 = _mm_mul_ps(x, x);

        const __m128 SC1 = LoadConstF(DAT_142cebc70);
        __m128 vConstants = _mm_shuffle_ps(SC1, SC1, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 Result = _mm_mul_ps(vConstants, x2);

        const __m128 SC0 = LoadConstF(DAT_142d39270);
        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(3, 3, 3, 3));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(2, 2, 2, 2));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(1, 1, 1, 1));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);
        Result = _mm_add_ps(Result, LoadConstF(DAT_142c48f60));
        Result = _mm_mul_ps(Result, x);
        *pSin = Result;

        const __m128 CC1 = LoadConstF(DAT_142cebc80);
        vConstants = _mm_shuffle_ps(CC1, CC1, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_mul_ps(vConstants, x2);

        const __m128 CC0 = LoadConstF(DAT_142d39290);
        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(3, 3, 3, 3));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(2, 2, 2, 2));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(1, 1, 1, 1));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);
        Result = _mm_add_ps(Result, LoadConstF(DAT_142c48f60));
        Result = _mm_mul_ps(Result, sign);
        *pCos = Result;
    }

    // src: PC_PDB_2019 0x141d30860
    __m128 XMQuaternionRotationNormal(__m128 const& NormalAxis, float Angle)
    {
        __m128 N = _mm_and_ps(NormalAxis, LoadConstF(DAT_142c49380));
        N = _mm_or_ps(N, LoadConstF(DAT_142c48f50));
        __m128 Scale = _mm_set_ps1(0.5f * Angle);
        __m128 vSine;
        __m128 vCosine;
        XMVectorSinCos(&vSine, &vCosine, Scale);
        Scale = _mm_and_ps(vSine, LoadConstF(DAT_142c49380));
        vCosine = _mm_and_ps(vCosine, LoadConstF(DAT_142c49390));
        Scale = _mm_or_ps(Scale, vCosine);
        N = _mm_mul_ps(N, Scale);
        return N;
    }
}
}   // namespace f4m_141d30860

// @f4 0x141d30a10
namespace f4m_141d30a10 {
extern const __m128 DAT_142c5af40;
extern const __m128 DAT_142e36c50;
extern const __m128 DAT_142e36c60;
extern const __m128 DAT_142e36c70;
extern const __m128 DAT_142e36c80;

// src: PC_PDB_2019 0x141d30a10
namespace DirectX
{
__m128 XMVector3Rotate(__m128 const& V, __m128 const& RotationQuaternion)
{
    __m128 control = DAT_142c5af40;
    __m128 A = _mm_or_ps(_mm_andnot_ps(control, control), _mm_and_ps(_mm_load_ps((const float*)&V), control));
    __m128 Q = _mm_mul_ps(RotationQuaternion, DAT_142e36c80);

    __m128 Q2X = A;
    __m128 Q2Y = A;
    __m128 Q2Z = A;
    __m128 vResult = A;
    vResult = _mm_shuffle_ps(vResult, vResult, 0xff);
    Q2X = _mm_shuffle_ps(Q2X, Q2X, 0x00);
    Q2Y = _mm_shuffle_ps(Q2Y, Q2Y, 0x55);
    Q2Z = _mm_shuffle_ps(Q2Z, Q2Z, 0xaa);
    vResult = _mm_mul_ps(vResult, Q);
    __m128 Q1Shuffle = Q;
    Q1Shuffle = _mm_shuffle_ps(Q1Shuffle, Q1Shuffle, 0x1b);
    Q2X = _mm_mul_ps(Q2X, Q1Shuffle);
    Q1Shuffle = _mm_shuffle_ps(Q1Shuffle, Q1Shuffle, 0xb1);
    Q2X = _mm_mul_ps(Q2X, DAT_142e36c50);
    vResult = _mm_add_ps(Q2X, vResult);
    Q2Y = _mm_mul_ps(Q2Y, Q1Shuffle);
    Q1Shuffle = _mm_shuffle_ps(Q1Shuffle, Q1Shuffle, 0x1b);
    Q2Y = _mm_mul_ps(Q2Y, DAT_142e36c60);
    Q2Z = _mm_mul_ps(Q2Z, Q1Shuffle);
    Q2Z = _mm_mul_ps(Q2Z, DAT_142e36c70);
    Q2Y = _mm_add_ps(Q2Z, Q2Y);
    vResult = _mm_add_ps(vResult, Q2Y);

    __m128 Q2Xa = RotationQuaternion;
    __m128 Q2Ya = RotationQuaternion;
    __m128 Q2Za = RotationQuaternion;
    __m128 vResultA = RotationQuaternion;
    vResultA = _mm_shuffle_ps(vResultA, vResultA, 0xff);
    Q2Xa = _mm_shuffle_ps(Q2Xa, Q2Xa, 0x00);
    Q2Ya = _mm_shuffle_ps(Q2Ya, Q2Ya, 0x55);
    Q2Za = _mm_shuffle_ps(Q2Za, Q2Za, 0xaa);
    vResultA = _mm_mul_ps(vResultA, vResult);
    __m128 Q1ShuffleA = vResult;
    Q1ShuffleA = _mm_shuffle_ps(Q1ShuffleA, Q1ShuffleA, 0x1b);
    Q2Xa = _mm_mul_ps(Q2Xa, Q1ShuffleA);
    Q1ShuffleA = _mm_shuffle_ps(Q1ShuffleA, Q1ShuffleA, 0xb1);
    Q2Xa = _mm_mul_ps(Q2Xa, DAT_142e36c50);
    vResultA = _mm_add_ps(Q2Xa, vResultA);
    Q2Ya = _mm_mul_ps(Q2Ya, Q1ShuffleA);
    Q1ShuffleA = _mm_shuffle_ps(Q1ShuffleA, Q1ShuffleA, 0x1b);
    Q2Ya = _mm_mul_ps(Q2Ya, DAT_142e36c60);
    Q2Za = _mm_mul_ps(Q2Za, Q1ShuffleA);
    Q2Za = _mm_mul_ps(Q2Za, DAT_142e36c70);
    Q2Ya = _mm_add_ps(Q2Za, Q2Ya);
    return _mm_add_ps(vResultA, Q2Ya);
}
}
}   // namespace f4m_141d30a10

// @f4 0x141d30ba0
namespace f4m_141d30ba0 {
extern "C" {
    extern const __m128 DAT_142c48f60;
    extern const __m128 DAT_142cebca0;
    extern const __m128 DAT_142cebc90;
    extern const __m128 DAT_1437342e0;
    extern const __m128 DAT_1437342f0;
    extern const __m128 DAT_1437342d0;
    extern const __m128 DAT_143734300;
    extern const __m128 DAT_142d39270;
    extern const __m128 DAT_142cebc70;
    extern const __m128 DAT_142d39290;
    extern const __m128 DAT_142cebc80;
    extern const __m128i DAT_142cebcc0;
    extern const __m128i DAT_142cebcb0;
}

namespace DirectX
{
    inline __m128 LoadXMOne() { return DAT_142c48f60; }
    inline __m128 LoadXMNegativeOne() { return DAT_142cebca0; }

    inline __m128 XMVectorRound(const __m128& V)
    {
        __m128i vTest = _mm_and_si128(_mm_castps_si128(V), DAT_142cebcb0);
        vTest = _mm_cmplt_epi32(vTest, DAT_142cebcc0);
        __m128i vInt = _mm_cvtps_epi32(V);
        __m128 vResult = _mm_cvtepi32_ps(vInt);
        vResult = _mm_and_ps(vResult, reinterpret_cast<const __m128*>(&vTest)[0]);
        vTest = _mm_andnot_si128(vTest, _mm_castps_si128(V));
        vResult = _mm_or_ps(vResult, reinterpret_cast<const __m128*>(&vTest)[0]);
        return vResult;
    }

    inline __m128 XMVectorModAngles(const __m128& Angles)
    {
        __m128 vResult = _mm_mul_ps(Angles, DAT_143734300);
        vResult = XMVectorRound(vResult);
        vResult = _mm_mul_ps(vResult, DAT_1437342f0);
        vResult = _mm_sub_ps(Angles, vResult);
        return vResult;
    }

    // src: PC_PDB_2019 0x141d30ba0
    void XMVectorSinCos(__m128* pSin, __m128* pCos, __m128 const& V)
    {
        __m128 x = XMVectorModAngles(V);

        __m128 sign = _mm_and_ps(x, DAT_142cebc90);
        __m128 c = _mm_or_ps(DAT_1437342e0, sign);
        __m128 absx = _mm_andnot_ps(sign, x);
        __m128 rflx = _mm_sub_ps(c, x);
        __m128 comp = _mm_cmple_ps(absx, DAT_1437342d0);
        __m128 select0 = _mm_and_ps(comp, x);
        __m128 select1 = _mm_andnot_ps(comp, rflx);
        x = _mm_or_ps(select0, select1);
        select0 = _mm_and_ps(comp, LoadXMOne());
        select1 = _mm_andnot_ps(comp, LoadXMNegativeOne());
        sign = _mm_or_ps(select0, select1);

        __m128 x2 = _mm_mul_ps(x, x);

        const __m128 SC1 = DAT_142cebc70;
        __m128 vConstants = _mm_shuffle_ps(SC1, SC1, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 Result = _mm_mul_ps(vConstants, x2);

        const __m128 SC0 = DAT_142d39270;
        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(3, 3, 3, 3));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(2, 2, 2, 2));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(1, 1, 1, 1));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);
        Result = _mm_add_ps(Result, LoadXMOne());
        Result = _mm_mul_ps(Result, x);
        *pSin = Result;

        const __m128 CC1 = DAT_142cebc80;
        vConstants = _mm_shuffle_ps(CC1, CC1, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_mul_ps(vConstants, x2);

        const __m128 CC0 = DAT_142d39290;
        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(3, 3, 3, 3));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(2, 2, 2, 2));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(1, 1, 1, 1));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);
        Result = _mm_add_ps(Result, LoadXMOne());
        Result = _mm_mul_ps(Result, sign);
        *pCos = Result;
    }
}
}   // namespace f4m_141d30ba0

// @f4 0x141d30d00
namespace f4m_141d30d00 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_141d30d00(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141d30d00

// @f4 0x141d30db0
namespace f4m_141d30db0 {
struct Object;

struct Object
{
    uint8_t pad0[0xf88];
    int mf88; // +0xf88
    int mf8c; // +0xf8c
    int mf90; // +0xf90
    int mf94; // +0xf94
    int mf98; // +0xf98
    int mf9c; // +0xf9c
    int mfa0; // +0xfa0
    int mfa4; // +0xfa4
    unsigned char mfa8; // +0xfa8
    uint8_t padfa9[0x3];
    int mfac; // +0xfac
    uint8_t padfb0[0x4];
    int mfb4; // +0xfb4
    void* mfb8; // +0xfb8
};

void FUN_141d33170(Object*);

Object* FUN_141d30db0(Object* apArg1)
{
    apArg1->mf88 = 0x3f800000;
    apArg1->mf8c = 0x3f800000;
    apArg1->mf90 = 0x3f555555;
    apArg1->mf94 = 0x3f800000;
    apArg1->mf98 = 0x3ceeeeef;
    apArg1->mf9c = 0x3d911111;
    apArg1->mfa0 = 0x3e4ccccd;
    apArg1->mfa4 = 0x1010001;
    apArg1->mfa8 = 0;
    apArg1->mfac = 0x1e;
    (&apArg1->mfb4)[0] = 0;
    apArg1->mfb8 = 0;
    FUN_141d33170(apArg1);
    return apArg1;
}
}   // namespace f4m_141d30db0

// @f4 0x141d30e50
namespace f4m_141d30e50 {
struct Block_141d30e50
{
    uint32_t v[8];
};

void FUN_141d30e50(Block_141d30e50* dst, const Block_141d30e50* src)
{
    dst->v[0] = src->v[0];
    dst->v[1] = src->v[1];
    dst->v[2] = src->v[2];
    dst->v[3] = src->v[3];
    dst->v[4] = src->v[4];
    dst->v[5] = src->v[5];
    dst->v[6] = src->v[6];
    dst->v[7] = src->v[7];
}
}   // namespace f4m_141d30e50
