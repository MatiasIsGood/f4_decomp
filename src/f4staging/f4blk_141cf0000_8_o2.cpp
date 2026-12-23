// src/f4staging/f4blk_141cf0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"

// @f4 0x141cf8980
namespace f4m_141cf8980 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141cf8980: construct the array allocator and base, then return it.
void* FUN_141cf8980(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141cf8980

// @f4 0x141cf8a00
namespace f4m_141cf8a00 {
// A point in 3D space.  src: modding community (Buffout 4 PDB)
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// The zero point.  src: reasoned (.data, copied into new samples)
extern NiPoint3 DAT_145c08da0;

// BSBezierCurve::Sample  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct BezierSample {
    BezierSample() : point(DAT_145c08da0), t(0) {}

    NiPoint3 point;  // src: reasoned (starts at the zero point)
    uint32_t t;  // src: reasoned (0)
};

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>
struct BezierSampleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t BezierSampleArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BezierSample));
    if (index != (uint32_t)-1) {
        new (&static_cast<BezierSample*>(data)[index]) BezierSample;
    }
    return index;
}
}   // namespace f4m_141cf8a00

// @f4 0x141cf8a80
namespace f4m_141cf8a80 {
struct BSBezierCurve_Sample;  // BSBezierCurve::Sample

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>
struct BSBezierCurve_SampleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSBezierCurve_SampleArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSBezierCurve::Sample) */);
}
}   // namespace f4m_141cf8a80

// @f4 0x141cf8ac0
namespace f4m_141cf8ac0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// A point in space.  src: PDB 1.10.155
struct NiPoint3 {
    float x;
    float y;
    float z;

    void SetToZero()
    {
        x = DAT_145c08da0;
        y = DAT_145c08da4;
        z = DAT_145c08da8;
    }
};

// One key sample of a spline: its position and its approximate distance.  src: PDB 1.10.155
struct BSBezierCurveSample {
    NiPoint3 Position;
    float fApproximateDistance;
};

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::ConstructDefaultItems  // src: PDB 1.10.155
// Fills the given range of the array with default samples.
void FUN_141cf8ac0(BSTArrayHeapAllocator* pArray, uint32_t aiStartIndex, uint32_t aiCount)
{
    BSBezierCurveSample* pItem = (BSBezierCurveSample*)pArray->data + aiStartIndex;

    if (aiCount != 0) {
        for (uint64_t i = aiCount; i != 0; --i) {
            if (pItem != nullptr) {
                pItem->Position.SetToZero();
                pItem->fApproximateDistance = 0.0f;
            }
            ++pItem;
        }
    }
}
}   // namespace f4m_141cf8ac0

// @f4 0x141cf8b10
namespace f4m_141cf8b10 {
// movss dword ptr [rcx + 0xc], xmm1. // src: reasoned name

void FUN_141cf8b10(void* self, float a1)
{
    *(float*)((char*)self + 0xc) = a1;
}
}   // namespace f4m_141cf8b10

// @f4 0x141cf8b20
namespace f4m_141cf8b20 {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4And8To8_141cf8b20(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}
}   // namespace f4m_141cf8b20

// @f4 0x141cf8b40
namespace f4m_141cf8b40 {
struct BSBezierCurve_Sample;  // BSBezierCurve::Sample
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>
struct BSBezierCurve_SampleArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_141cf8ac0(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BSBezierCurve_SampleArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 16  /* sizeof(BSBezierCurve::Sample) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 16  /* sizeof(BSBezierCurve::Sample) */);
        }
        if (result) {
            FUN_141cf8ac0(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_141cf8ac0(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_141cf8b40

// @f4 0x141cf8c00
namespace f4m_141cf8c00 {
struct Result
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

struct Accumulator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(Result* result, int count);

    uint64_t total;
};

struct Source
{
    uint8_t unknown000[0x3a0];
    Accumulator* unknown3a0;
};

void FUN_141bb9af0(Source* source, uint8_t* data);

void FUN_141cf8c00(Result* result, Source* source)
{
    Accumulator* accumulator = source->unknown3a0;
    uint64_t added = accumulator->unknown030(result, 4);
    accumulator->total += added;
    FUN_141bb9af0(source, &result->unknown008);
}
}   // namespace f4m_141cf8c00

// @f4 0x141cf8c60
namespace f4m_141cf8c60 {
struct BinaryInput;
typedef size_t (*ReadBytes)(BinaryInput*, void*, uint32_t);

struct BinaryInput
{
    const char* dispatch;
    size_t bytesRead;

    size_t Read(void* data, uint32_t size)
    {
        return (*reinterpret_cast<const ReadBytes*>(dispatch + 0x28))(this, data, size);
    }
};

struct ObjectReader
{
    BinaryInput* Input()
    {
        return *reinterpret_cast<BinaryInput**>(reinterpret_cast<char*>(this) + 0x398);
    }
};

struct InternedName
{
    const char* text;
};

struct NamedRecord
{
    uint32_t index;
    InternedName name;
};

void FUN_141bb9a50(ObjectReader* reader, InternedName* name);

void FUN_141cf8c60(NamedRecord* record, ObjectReader* reader)
{
    BinaryInput* input = reader->Input();
    input->bytesRead += input->Read(&record->index, sizeof(record->index));
    FUN_141bb9a50(reader, &record->name);
}
}   // namespace f4m_141cf8c60

// @f4 0x141cf8cc0
namespace f4m_141cf8cc0 {
class BSBoneLODExtraData;

BSBoneLODExtraData* FUN_141cf8cc0(BSBoneLODExtraData* self)
{
    return self;
}
}   // namespace f4m_141cf8cc0

// @f4 0x141cf8cd0
namespace f4m_141cf8cd0 {
struct BSFixedString;
extern void FUN_141b41d70(BSFixedString* name, const BSFixedString* other);
extern void FUN_141b41e60(BSFixedString* name);

struct BSFixedString {
    const char* data;

    BSFixedString(const BSFixedString& other) { FUN_141b41d70(this, &other); }
    ~BSFixedString() { FUN_141b41e60(this); }
};

struct Entry141cf8cd0 {
    uint32_t id;
    BSFixedString name;
};

struct EntryList141cf8cd0 {
    char header[0x18];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void FUN_141b963c0(EntryList141cf8cd0* list, EntryList141cf8cd0* target);
extern void FUN_141cf9110(EntryList141cf8cd0* target, uint32_t id, BSFixedString* name) throw();

// src: reasoned name (copies the base data, then adds every entry to the target)
void EntryList141cf8cd0_CopyTo(EntryList141cf8cd0* list, EntryList141cf8cd0* target)
{
    FUN_141b963c0(list, target);
    for (uint32_t i = 0; i < list->base.size; ++i) {
        Entry141cf8cd0 entry = static_cast<Entry141cf8cd0*>(list->allocator.data)[i];
        FUN_141cf9110(target, entry.id, &entry.name);
    }
}
}   // namespace f4m_141cf8cd0

// @f4 0x141cf8e40
namespace f4m_141cf8e40 {
void FUN_141b96440();

void FUN_141cf8e40(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141cf8e40

// @f4 0x141cf8e50
namespace f4m_141cf8e50 {
// src: modding community (Gamebryo NiStream: RegisterFixedString is vtable slot 7)
class NiStream {
public:
    virtual ~NiStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual bool RegisterFixedString(const BSFixedString& string);
};

// src: reasoned layout. One bone LOD entry (16 bytes): its bone name at +0x08.
struct BoneLODEntry {
    uint32_t distance;       // 00
    uint32_t unk04;
    BSFixedString boneName;  // 08
};

// src: RTTI (.?AVBSBoneLODExtraData@@); fields from this function
class BSBoneLODExtraData {
public:
    virtual ~BSBoneLODExtraData();

    void* unk08;
    void* unk10;
    BoneLODEntry* entries;   // 18 (array storage)
    uint32_t entryCapacity;  // 20
    uint32_t unk24;
    uint32_t entryCount;     // 28
};

bool FUN_141b96450(BSBoneLODExtraData* data, NiStream& stream);  // NiExtraData::RegisterStreamables

// src: modding community (NiObject::RegisterStreamables, slot 29, overridden by BSBoneLODExtraData) and RTTI.
// Registers the base extra data, then each bone name, stopping at the first that fails.
bool RegisterStreamables(BSBoneLODExtraData* data, NiStream& stream)
{
    bool result = FUN_141b96450(data, stream);
    if (result) {
        BoneLODEntry* it = data->entryCount == 0 ? 0 : data->entries;
        BoneLODEntry* end = data->entryCount == 0 ? 0 : data->entries + data->entryCount;
        for (; it != end; ++it) {
            result = stream.RegisterFixedString(it->boneName);
            if (!result) {
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_141cf8e50

// @f4 0x141cf8ed0
namespace f4m_141cf8ed0 {
// NiBinaryStream // src: PDB 1.10.155
struct NiBinaryStream
{
    void *vtbl;
    uint64_t m_uiAbsoluteCurrentPos; // offset 0x8
};

// NiStream // src: PDB 1.10.155
struct NiStream
{
    char pad[0x3a0];
    NiBinaryStream *m_pkOstr; // offset 0x3a0
};

// BSBoneLODTuple // src: PDB 1.10.155
struct BSBoneLODTuple
{
    unsigned int uiDistance;
    BSFixedString BoneName;
};

// The game's dynamic array; the two bases are the shared header's types. // src: PDB 1.10.155
template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase
{
};

// BSBoneLODExtraData // src: PDB 1.10.155
struct BSBoneLODExtraData
{
    char pad[0x18]; // NiExtraData base
    BSTArray<BSBoneLODTuple, BSTArrayHeapAllocator> BoneLODA;
};

// NiExtraData::SaveBinary // src: PDB 1.10.155
extern "C" void FUN_141b964a0(BSBoneLODExtraData *self, NiStream *stream);

// NiStream::SaveFixedString // src: PDB 1.10.155
extern "C" void FUN_141bb9af0(NiStream *stream, BSFixedString *string);

// BSBoneLODExtraData::SaveBinary // src: PDB 1.10.155
extern "C" void __fastcall FUN_141cf8ed0(BSBoneLODExtraData *self, NiStream *stream)
{
    FUN_141b964a0(self, stream);
    unsigned int boneLODCount = self->BoneLODA.size;
    NiBinaryStream *ostr = stream->m_pkOstr;
    ostr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)ostr->vtbl)[0x30 / 8])(ostr, &boneLODCount, 4u);

    for (unsigned int i = 0; i < boneLODCount; ++i)
    {
        ostr = stream->m_pkOstr;
        BSFixedString *entry = (BSFixedString *)((char *)self->BoneLODA.data + (uint64_t)i * 16);
        ostr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)ostr->vtbl)[0x30 / 8])(ostr, entry, 4u);
        FUN_141bb9af0(stream, entry + 1);
    }
}
}   // namespace f4m_141cf8ed0

// @f4 0x141cf8f80
namespace f4m_141cf8f80 {
void FUN_141b964e0();

void FUN_141cf8f80(void)
{
    FUN_141b964e0();
    return;
}
}   // namespace f4m_141cf8f80
