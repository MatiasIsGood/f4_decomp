// src/f4staging/f4blk_142380000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14238e130
namespace f4m_14238e130 {
// src: PC_PDB_2019 0x14238e130 (function name, class names)
// src: PDB 1.10.155 (members, WidthsType with its members, layouts, base classes)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, WidthsType, calcWidths)
        class StrokerAA : public TessBase
        {
        public:
            struct WidthsType
            {
                float solidWidthL;
                float solidWidthR;
                float solidWidth;
                float totalWidthL;
                float totalWidthR;
                float totalWidth;
                float widthCoeff;
                float solidCoeffL;
                float solidCoeffR;
                float solidLimitL;
                float solidLimitR;
                float totalLimitL;
                float totalLimitR;
                bool solidFlagL;
                bool solidFlagR;
                bool aaFlagL;
                bool aaFlagR;
                bool solidFlag;
                bool rightSideCalc;
            };

            uint8_t unknown008[0xc];
            float MiterLimit;
            unsigned int StyleLeft;
            unsigned int StyleRight;
            float WidthLeft;
            float WidthRight;
            float AaWidthLeft;
            float AaWidthRight;

        private:
            void calcWidths(WidthsType& w) const;
        };

        void StrokerAA::calcWidths(WidthsType& w) const
        {
            // the solid part of each side, never negative
            w.solidWidthL = WidthLeft;
            w.solidWidthR = WidthRight;

            if (w.solidWidthL < 0)
            {
                w.solidWidthL = 0;
            }
            if (w.solidWidthR < 0)
            {
                w.solidWidthR = 0;
            }

            // plus the anti-aliased fringe
            w.totalWidthL = w.solidWidthL + AaWidthLeft;
            w.totalWidthR = w.solidWidthR + AaWidthRight;

            w.solidCoeffL = (w.totalWidthL == 0) ? 1 : w.solidWidthL / w.totalWidthL;
            w.solidCoeffR = (w.totalWidthR == 0) ? 1 : w.solidWidthR / w.totalWidthR;

            w.solidLimitL = MiterLimit * w.solidWidthL;
            w.solidLimitR = MiterLimit * w.solidWidthR;
            w.totalLimitL = MiterLimit * w.totalWidthL;
            w.totalLimitR = MiterLimit * w.totalWidthR;

            w.totalWidth = (w.totalWidthL + w.totalWidthR) / 2;
            w.solidWidth = (w.solidWidthL + w.solidWidthR) / 2;

            w.solidFlagL = w.solidWidthL > 0;
            w.solidFlagR = w.solidWidthR > 0;
            w.aaFlagL = AaWidthLeft > 0;
            w.aaFlagR = AaWidthRight > 0;

            w.solidFlag = w.solidFlagL || w.solidFlagR || (StyleLeft != StyleRight);

            // the wider side's ratio
            w.rightSideCalc = w.totalWidthR > w.totalWidthL;
            w.widthCoeff = w.rightSideCalc ? w.totalWidthL / w.totalWidthR : w.totalWidthR / w.totalWidthL;
        }
    }
}
}   // namespace f4m_14238e130

// @f4 0x14238e2a0
namespace f4m_14238e2a0 {
struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_14238b0c0(Object* object, uint64_t blockIndex);

Element* FUN_14238e2a0(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        FUN_14238b0c0(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14238e2a0

// @f4 0x14238e2f0
namespace f4m_14238e2f0 {
struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_14238b160(Object* object, uint64_t blockIndex);

Element* FUN_14238e2f0(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        FUN_14238b160(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14238e2f0

// @f4 0x14238e370
namespace f4m_14238e370 {
void FUN_14238e390(void* apThis, int aiA, void* apB, void* apC, void* apD);

void FUN_14238e370(void** apThis, void* apA, void* apB)
{
	FUN_14238e390(apThis, 0, apThis[1], apA, apB);
}
}   // namespace f4m_14238e370

// @f4 0x14238e390
namespace f4m_14238e390 {
// A 12-byte element.
struct Element_14238e390
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

// A deque-style container: blocks of 16 elements reached through a block map.
struct Deque_14238e390
{
    uint8_t             unk00[0x20];
    Element_14238e390** map; // 0x20
};

typedef bool (*Less_14238e390)(const Element_14238e390* element, uint32_t key);

// lower_bound: the first position in [first, last) whose element is not less than the key.
int64_t FUN_14238e390(Deque_14238e390* deque, int64_t first, int64_t last, const uint32_t* key, Less_14238e390 less)
{
    int64_t count = last - first;
    while (count > 0)
    {
        int64_t half = count >> 1;
        int64_t middle = first + half;
        if (less(&deque->map[static_cast<uint64_t>(middle) >> 4][middle & 0xF], *key))
        {
            first = middle + 1;
            count -= half + 1;
        }
        else
        {
            count = half;
        }
    }
    return first;
}
}   // namespace f4m_14238e390

// @f4 0x14238e440
namespace f4m_14238e440 {
struct Object
{
    uint8_t pad0[0x8];
    void* ptr;
};

struct ByVal
{
    ~ByVal() {}
    uint64_t val;
};

uint64_t FUN_14238e490(Object* obj, int a, void* b, void* c);

uint64_t FUN_14238e440(Object* obj, void* arg, ByVal v)
{
    return FUN_14238e490(obj, 0, obj->ptr, arg);
}
}   // namespace f4m_14238e440
