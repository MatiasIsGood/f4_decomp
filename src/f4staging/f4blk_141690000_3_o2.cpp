// src/f4staging/f4blk_141690000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1416933e0
namespace f4m_1416933e0 {
struct Key_1416933e0
{
    uint16_t unk00;
    uint32_t unk04;
    uint64_t unk08;

    Key_1416933e0() : unk00(0xffff), unk04(0), unk08(0) {}

    Key_1416933e0& operator=(const Key_1416933e0& other)
    {
        unk00 = other.unk00;
        unk04 = other.unk04;
        unk08 = other.unk08;
        return *this;
    }
};

struct Body_1416933e0
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;

    Body_1416933e0& operator=(const Body_1416933e0& other)
    {
        unk00 = other.unk00;
        unk08 = other.unk08;
        unk10 = other.unk10;
        unk18 = other.unk18;
        return *this;
    }
};

struct Context_1416933e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    int unk1c;
};

struct HitInfo_1416933e0
{
    Key_1416933e0 key;
    Body_1416933e0 body;
    uint64_t unk30;

    HitInfo_1416933e0() {}

    HitInfo_1416933e0(const Key_1416933e0& hitKey, const Context_1416933e0* context, void* shape, uint32_t shapeKey)
    {
        key = hitKey;
        body.unk00 = context->unk00;
        body.unk08 = context->unk08;
        body.unk10 = shape;
        body.unk18 = shapeKey;
        unk30 = 0;
    }
};

struct Filter_1416933e0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual bool Accept(int type, bool flag, const HitInfo_1416933e0* first, const HitInfo_1416933e0* second);
};

struct FilterRef_1416933e0
{
    Filter_1416933e0* object;
    Key_1416933e0 key;
};

struct Listener_1416933e0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void AddHit(uint16_t material, int type, uint64_t context0, uint64_t context8, void* shape, uint32_t key,
                        void* extra, const Key_1416933e0* hitKey);
};

struct MaterialSource_1416933e0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint16_t GetMaterial(uint32_t index);
};

struct Shape_1416933e0
{
    void* unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint8_t unk13;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    MaterialSource_1416933e0* unk60;
};

struct Collector_1416933e0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct KeyArray_1416933e0
{
    uint32_t* data;
    int size;
    int capacityAndFlags;
};

struct Captures_1416933e0
{
    Shape_1416933e0* shape;
    Collector_1416933e0* collector;
    FilterRef_1416933e0* filter;
    Body_1416933e0* body;
    Context_1416933e0* context;
    Listener_1416933e0* listener;
    Key_1416933e0* hitKey;
    KeyArray_1416933e0* keys;
};

extern const uint32_t DAT_142dbe8c0[];
extern uint8_t DAT_14382a4d0[];
void FUN_1414d7200(void* allocator, KeyArray_1416933e0* array, int elementSize);

static __forceinline void AddKey_1416933e0(Captures_1416933e0* captures, uint32_t index)
{
    Context_1416933e0* context = captures->context;
    Shape_1416933e0* shape = captures->shape;
    const int contextBits = context->unk1c;
    const int keyBits = shape->unk12 + contextBits;
    uint32_t key = (((index + 1) << (sizeof(uint32_t) * 8 - keyBits)) - 1) | (DAT_142dbe8c0[contextBits] & context->unk18);
    if (captures->collector->unk08)
    {
        Key_1416933e0 hitKey = *captures->hitKey;
        uint16_t material = captures->shape->unk60->GetMaterial(index);
        captures->listener->AddHit(material, 5, captures->context->unk00, captures->context->unk08, captures->shape, key, 0,
                                   &hitKey);
        FilterRef_1416933e0* filter = captures->filter;
        if (filter->object)
        {
            HitInfo_1416933e0 first;
            first.key = captures->filter->key;
            first.body = *captures->body;
            first.unk30 = 0;
            HitInfo_1416933e0 second(hitKey, captures->context, captures->shape, key);
            if (!filter->object->Accept(5, true, &first, &second))
                return;
        }
    }
    KeyArray_1416933e0* keys = captures->keys;
    if (keys->size == (keys->capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, keys, 4);
    keys->data[keys->size] = key;
    keys->size++;
}

// Adds the keys of up to four hits, given as the lanes of an index vector, highest lane first.
void FUN_1416933e0(Captures_1416933e0* captures, const __m128i* indices, int count)
{
    switch (count)
    {
    case 4:
        AddKey_1416933e0(captures, _mm_cvtsi128_si32(_mm_shuffle_epi32(*indices, 0xff)));
    case 3:
        AddKey_1416933e0(captures, _mm_cvtsi128_si32(_mm_shuffle_epi32(*indices, 0xaa)));
    case 2:
        AddKey_1416933e0(captures, _mm_cvtsi128_si32(_mm_shuffle_epi32(*indices, 0x55)));
    case 1:
        AddKey_1416933e0(captures, _mm_cvtsi128_si32(*indices));
    }
}
}   // namespace f4m_1416933e0
