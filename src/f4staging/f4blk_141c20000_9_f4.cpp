// src/f4staging/f4blk_141c20000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <float.h>

// @f4 0x141c29a90
namespace f4m_141c29a90 {
struct BinaryInput {
    struct Methods {
        void* unknown[5];
        size_t (*read)(BinaryInput*, void*, size_t);
    };

    const Methods* methods;
    size_t position;

    template<class T>
    void Read(T& value) {
        position += methods->read(this, &value, sizeof(value));
    }
};

struct NiStream {
    uint8_t unknown00[8];
    uint32_t version;
    uint8_t unknown0C[0x38c];
    BinaryInput* input;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*);

struct NiInterpolator {
    uint8_t objectState[0x18];
};
void FUN_141c2bcd0(NiInterpolator* object, NiStream& stream);

struct InterpArrayItem {
    NiInterpolator* interpolator;
    float weight, normalizedWeight;
    uint8_t priority;
    float easeSpinner, updateTime;

    InterpArrayItem() : interpolator(0), weight(0), normalizedWeight(0),
        priority(0), easeSpinner(0), updateTime(-FLT_MAX) {}
    ~InterpArrayItem();
    static void* operator new[](size_t bytes) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(bytes, 0, false);
    }
};
void FUN_141c2aef0(InterpArrayItem*, NiStream&);
NiInterpolator* FUN_141bba130(NiStream*);

struct NiBlendInterpolator : NiInterpolator {
    uint8_t flags, arraySize, interpCount, singleIndex;
    int8_t highPriority, nextHighPriority;
    InterpArrayItem* items;
    NiInterpolator* singleInterpolator;
    float weightThreshold, singleTime, highWeightsSum, nextHighWeightsSum, highEaseSpinner;

    void LoadBinary(NiStream& stream);
};

// src: NiBlendInterpolator RTTI, serializer slot and niftools' blend field names.
void NiBlendInterpolator::LoadBinary(NiStream& stream)
{
    FUN_141c2bcd0(this, stream);
    stream.input->Read(flags);
    flags &= ~4;
    stream.input->Read(arraySize);
    items = new InterpArrayItem[arraySize];
    stream.input->Read(weightThreshold);
    if (!(flags & 1)) {
        stream.input->Read(interpCount);
        stream.input->Read(singleIndex);
        stream.input->Read(highPriority);
        stream.input->Read(nextHighPriority);
        stream.input->Read(singleTime);
        stream.input->Read(highWeightsSum);
        stream.input->Read(nextHighWeightsSum);
        stream.input->Read(highEaseSpinner);
        for (uint8_t i = 0; i < arraySize; ++i)
            FUN_141c2aef0(&items[i], stream);
        singleInterpolator = FUN_141bba130(&stream);
    }
}
}   // namespace f4m_141c29a90
