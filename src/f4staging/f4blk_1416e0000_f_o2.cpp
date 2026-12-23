// src/f4staging/f4blk_1416e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1416ef3f0
namespace f4m_1416ef3f0 {
extern char DAT_145b03550;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1416ef3f0() const;
};

const void* BGSProcedureRangeExecState::FUN_1416ef3f0() const
{
    return &DAT_145b03550;
}
}   // namespace f4m_1416ef3f0

// @f4 0x1416ef400
namespace f4m_1416ef400 {
// A stream of bytes the engine loads from.  src: modding community (NiBinaryStream)
class NiBinaryStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual size_t DoRead(void* buffer, size_t bytes);

    void Read(void* buffer, size_t bytes) { position += DoRead(buffer, bytes); }

    uint64_t position;
};

void FUN_1416ebde0(NiBinaryStream* stream, void* value);

// A speed contour for one animation clip.  src: RTTI
class IndividualClipAnimationSpeedContour {
public:
    void FUN_1416ef400(NiBinaryStream* stream);

    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    float unk58;
    float unk5C;
    float unk60;
    uint64_t unk68;
    float unk70;
};

// Loads the contour's three values, its curve and its last value from stream.
void IndividualClipAnimationSpeedContour::FUN_1416ef400(NiBinaryStream* stream) {
    stream->Read(&unk58, 4);
    stream->Read(&unk5C, 4);
    stream->Read(&unk60, 4);
    FUN_1416ebde0(stream, &unk68);
    stream->Read(&unk70, 4);
}
}   // namespace f4m_1416ef400

// @f4 0x1416ef490
namespace f4m_1416ef490 {
// The speed-contour base.  src: PC_PDB_2019
class AnimationSpeedContour
{
public:
    AnimationSpeedContour();
    virtual void Unknown00();
    char pad008[0x50];
};

// The stored speed-sample state.  src: PC_PDB_2019
class BSSpeedSampleStateData
{
public:
    BSSpeedSampleStateData();
    char pad000[0x30];
};

extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* self);
extern "C" void FUN_141b10d00(BSTArrayBase* self);

// The optimal-direction array.  src: PC_PDB_2019
struct SpeedArray
{
    BSTArrayHeapAllocator m_alloc;   // 0x00
    BSTArrayBase m_base;             // 0x10
    char pad014[4];                  // 0x14

    SpeedArray()
    {
        FUN_141b10fd0(&m_alloc);
        FUN_141b10d00(&m_base);
    }
};

// The sampled animation speed contour.  src: PC_PDB_2019
class SpeedSampledAnimationSpeedContour : public AnimationSpeedContour
{
public:
    BSSpeedSampleStateData StoredSpeedData;   // 0x58
    SpeedArray OptimalDirectionAndSpeedA;     // 0x88
    bool DataZeroCentered;                    // 0xa0

    SpeedSampledAnimationSpeedContour();
};

// src: PC_PDB_2019 0x1416ef490
SpeedSampledAnimationSpeedContour::SpeedSampledAnimationSpeedContour()
{
    DataZeroCentered = true;
}
}   // namespace f4m_1416ef490

// @f4 0x1416ef4f0
namespace f4m_1416ef4f0 {
// The array base and allocator teardown routines.  src: traced callees
extern "C" void FUN_141b10fc0(BSTArrayBase* base);
extern "C" void FUN_141b11250(BSTArrayHeapAllocator* alloc);
// Tears down the array of arrays at +0x58.  src: traced callee
extern "C" void FUN_1416f1cc0(void* array);
// Runs the base class destructor.  src: traced callee
extern "C" void FUN_1416eb590(void* self);

// The derived contour's vtable.  src: RTTI
extern "C" uint8_t DAT_142dc14c8[];

// The base part of the contour, destroyed last; it defers to the engine's base
// destructor.  src: reasoned name
struct AnimationSpeedContourBase {
    uint8_t m_pad00[0x58];

    ~AnimationSpeedContourBase() throw()
    {
        FUN_1416eb590(this);
    }
};

// The array of element arrays at +0x58.  src: reasoned name
struct Array58 {
    uint8_t m_data[0x14];

    ~Array58() throw()
    {
        FUN_1416f1cc0(this);
    }
};

// The flat array at +0x88: the heap allocator followed by the element count.
// src: reasoned name (layout from the teardown code)
struct Array88 {
    BSTArrayHeapAllocator alloc;  // +0x00
    BSTArrayBase base;            // +0x10

    ~Array88() throw()
    {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&alloc);
    }
};

// The contour object; the base part is the first member so its address is the
// object address.  src: reasoned name
class SpeedSampledAnimationSpeedContour {
public:
    ~SpeedSampledAnimationSpeedContour();

    AnimationSpeedContourBase m_base;  // +0x00
    Array58 m_array58;                 // +0x58
    uint8_t m_pad6c[0x1c];
    Array88 m_array88;                 // +0x88
};

// Installs the derived vtable and releases the members in reverse order.
// src: reasoned name
SpeedSampledAnimationSpeedContour::~SpeedSampledAnimationSpeedContour()
{
    *(void**)this = DAT_142dc14c8;
}
}   // namespace f4m_1416ef4f0

// @f4 0x1416efc20
namespace f4m_1416efc20 {
extern char DAT_145b03558;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1416efc20() const;
};

const void* BGSProcedureRangeExecState::FUN_1416efc20() const
{
    return &DAT_145b03558;
}
}   // namespace f4m_1416efc20

// @f4 0x1416efc30
namespace f4m_1416efc30 {
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    uint64_t m_uiAbsoluteCurrentPos;
};

class Stream_1416efc30
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual uint64_t Read(void* buffer, uint32_t size);
    uint64_t m_uiAbsoluteCurrentPos;
};

struct SpeedTuple_1416efc30
{
    float first;
    float second;
};

struct SpeedArray_1416efc30
{
    SpeedTuple_1416efc30* data;
    uint64_t unk08;
    uint64_t unk10;
};

struct SpeedSampleData_1416efc30
{
    uint8_t data[0x30];
};

class AnimationSpeedContour
{
public:
    uint8_t base[0x50];
};

class SpeedSampledAnimationSpeedContour : public AnimationSpeedContour
{
public:
    SpeedSampleData_1416efc30 StoredSpeedData;
    SpeedArray_1416efc30 OptimalDirectionAndSpeedA;
    bool DataZeroCentered;
    virtual void LoadBinaryImpl(NiBinaryStream& arStream, unsigned int auiStreamVersionC);
};

extern "C" void FUN_141897b20(SpeedSampleData_1416efc30* state);
extern "C" void FUN_1416f2f80(SpeedArray_1416efc30* array, uint32_t count);

static inline uint64_t ReadBytes(Stream_1416efc30* stream, void* buffer, uint32_t size)
{
    uint64_t result = stream->Read(buffer, size);
    stream->m_uiAbsoluteCurrentPos += result;
    return result;
}

// src: PC_PDB_2019 0x1416efc30
void SpeedSampledAnimationSpeedContour::LoadBinaryImpl(NiBinaryStream& arStream, unsigned int auiStreamVersionC)
{
    Stream_1416efc30* stream = (Stream_1416efc30*)&arStream;

    FUN_141897b20(&StoredSpeedData);

    if (auiStreamVersionC >= 3)
    {
        uint32_t uinumOptimalArray = 0;
        ReadBytes(stream, &uinumOptimalArray, 4);
        FUN_1416f2f80(&OptimalDirectionAndSpeedA, uinumOptimalArray);
        for (uint32_t index = 0; index < uinumOptimalArray; index++)
        {
            ReadBytes(stream, &OptimalDirectionAndSpeedA.data[index].first, 4);
            Stream_1416efc30* stream2 = stream;
            uint64_t result = stream2->Read(&OptimalDirectionAndSpeedA.data[index].second, 4);
            stream2->m_uiAbsoluteCurrentPos += result;
        }
    }

    if (auiStreamVersionC >= 6)
    {
        ReadBytes(stream, &DataZeroCentered, 1);
    }
}
}   // namespace f4m_1416efc30

// @f4 0x1416efd30
namespace f4m_1416efd30 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1416efd30 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1416efd30() throw() {}
};

class AnimationSpeedContour_FUN_1416eb510
{
public:
    AnimationSpeedContour_FUN_1416eb510() throw();
    virtual void Dummy0();

    char pad08[0x58 - 8];
};

// src: RTTI (class name)
class CollectionAnimationSpeedContour : public AnimationSpeedContour_FUN_1416eb510
{
public:
    CollectionAnimationSpeedContour() throw();

    virtual void Dummy0();

    BSTArray_1416efd30<void*> contours;     // 0x58
    char flag;                      // 0x70
};

CollectionAnimationSpeedContour::CollectionAnimationSpeedContour() throw()
    : flag(0)
{
}
}   // namespace f4m_1416efd30

// @f4 0x1416efd80
namespace f4m_1416efd80 {
struct Member58
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x50];
	Member58 k58;
};
extern void* DAT_142dc1500[];
void FUN_1416f1d50(void* apThis);
void FUN_1416eb590(Object* apThis);

void FUN_1416efd80(Object* apThis)
{
	apThis->pVtable = DAT_142dc1500;
	FUN_1416f1d50(&apThis->k58);
	FUN_1416eb590(apThis);
}
}   // namespace f4m_1416efd80

// @f4 0x1416efdc0
namespace f4m_1416efdc0 {
struct SpeedContour {
    char base[0x70];
    bool useAlternateContour;
};

extern void* FUN_1416f04c0(SpeedContour*, void*, void*, void*, void*, void*);
extern void* FUN_1416f0340(SpeedContour*, void*, void*, void*, void*, void*);

void* FUN_1416efdc0(SpeedContour* contour, void* context, void* input,
                    void* output, void* state, void* extraData)
{
    if (contour->useAlternateContour)
        return FUN_1416f04c0(contour, context, input, output, state, extraData);

    return FUN_1416f0340(contour, context, input, output, state, extraData);
}
}   // namespace f4m_1416efdc0

// @f4 0x1416efe00
namespace f4m_1416efe00 {
// src: reasoned. A child animation-speed contour (vtable slot 2 evaluates it).
class AnimationSpeedContour {
public:
    virtual ~AnimationSpeedContour();
    virtual void Unk01();
    virtual bool Evaluate(float time, void* context);
};

// src: RTTI (.?AVCollectionAnimationSpeedContour@@); fields from this function
class CollectionAnimationSpeedContour {
public:
    virtual ~CollectionAnimationSpeedContour();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    AnimationSpeedContour** contours;  // 58 (array storage)
    void* unk60;
    uint32_t contourCount;             // 68
    uint32_t unk6C;
    bool stopAtFirstSuccess;           // 70
};

// src: RTTI (slot 2 of CollectionAnimationSpeedContour's vtable) and a reasoned name. Evaluates the child contours in
// order (stopping after the first success when asked to) and reports whether any succeeded.
bool Evaluate(CollectionAnimationSpeedContour* collection, float time, void* context)
{
    bool result = false;
    for (uint32_t i = 0; i < collection->contourCount; ++i) {
        if (collection->stopAtFirstSuccess && result) {
            break;
        }
        AnimationSpeedContour* contour = collection->contours[i];
        if (contour) {
            if (contour->Evaluate(time, context) || result) {
                result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_1416efe00
