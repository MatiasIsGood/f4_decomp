// src/f4staging/f4blk_142310000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423163b0
namespace f4m_1423163b0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg {
    // src: Scaleform SDK (Kernel/SF_Alg.h)
    template <class Array, class Value, class Less>
    UPInt UpperBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
    {
        SPInt first = (SPInt)start;
        SPInt len = (SPInt)(end - start);
        SPInt half;
        SPInt middle;

        while (len > 0) {
            half = len >> 1;
            middle = first + half;
            if (less(val, arr[middle])) {
                len = half;
            } else {
                first = middle + 1;
                len = len - half - 1;
            }
        }
        return (UPInt)first;
    }

    template <class Array, class Value, class Less>
    UPInt UpperBound(const Array& arr, const Value& val, Less less)
    {
        return UpperBoundSliced(arr, 0, arr.GetSize(), val, less);
    }
}

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

// src: Scaleform SDK (class shape): a POD array on a dynamic heap.  Reasoned layout.
template <class T, int SID, class SizePolicy>
class ArrayDH_POD {
public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }
    T& operator[](UPInt index) { return Data[index]; }

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
    const void* pHeap;  // 18
};

namespace GFx {

    class TimelineSnapshot {
    public:
        // src: PC_PDB_2019 (class and member names, layout)
        struct SnapshotElement {
            char pad00[0x10];
            unsigned int CreateFrame;  // 10
            int Depth;                 // 14
        };

        static bool DepthLess(int depth, const SnapshotElement* pe) { return depth < pe->Depth; }

        SnapshotElement* FindDepth(int depth, UPInt* pidx);

        char SnapshotHeap[0x28];                                                // 00
        ArrayDH_POD<SnapshotElement*, 2, ArrayDefaultPolicy> SnapshotSortedArray;  // 28
    };

    // src: PC_PDB_2019 0x1423163b0
    TimelineSnapshot::SnapshotElement* TimelineSnapshot::FindDepth(int depth, UPInt* pidx)
    {
        UPInt i = Alg::UpperBound(SnapshotSortedArray, depth, DepthLess);
        if (i > 0 && SnapshotSortedArray[--i]->Depth == depth) {
            if (pidx)
                *pidx = i;
            return SnapshotSortedArray[i];
        }
        return 0;
    }

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423163b0

// @f4 0x1423164e0
namespace f4m_1423164e0 {
struct Object;
struct Type1_20;
struct Type2_40;

struct Object
{
	char pad00[0x20];
	Type1_20* p20;
};

struct Type1_20
{
	char pad00[0x40];
	Type2_40* p40;
};

struct Type2_40
{
	char pad00[0x50];
	unsigned int u50;
};



unsigned int FUN_1423164e0(Object* apThis)
{

	return apThis->p20->p40->u50;
}
}   // namespace f4m_1423164e0

// @f4 0x1423164f0
namespace f4m_1423164f0 {
struct Object;
struct Type1_38;

struct Object
{
	char pad00[0x38];
	Type1_38* p38;
};

struct Type1_38
{
	char pad00[0x48];
	unsigned __int64 u48;
};



unsigned __int64 FUN_1423164f0(Object* apThis)
{

	return (apThis->p38->u48 & 0xfffffffffffffffc) + 0xc;
}
}   // namespace f4m_1423164f0

// @f4 0x142316510
namespace f4m_142316510 {
// Record reached through a tagged pointer (low two bits are flags).
struct TaggedRecord
{
    uint8_t pad00[0xc];
    uint32_t value;  // 0x0c
};

struct RecordHolder
{
    uint8_t pad00[0x48];
    uintptr_t taggedRecord;  // 0x48
};

struct RecordLink
{
    uint8_t pad00[0x40];
    RecordHolder* holder;  // 0x40
};

struct RecordOwner
{
    uint8_t pad00[0x20];
    RecordLink* link;  // 0x20

    uint32_t* FUN_142316510();
};

// Returns the address of the value in the holder's record, with the pointer's tag bits cleared.
uint32_t* RecordOwner::FUN_142316510()
{
    TaggedRecord* record = (TaggedRecord*)(link->holder->taggedRecord & ~(uintptr_t)3);
    return &record->value;
}
}   // namespace f4m_142316510

// @f4 0x142316530
namespace f4m_142316530 {
uint64_t FUN_142316530(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
    *reinterpret_cast<uint16_t*>(arg2) = static_cast<uint16_t>(static_cast<uint32_t>((static_cast<uint8_t>(static_cast<uint32_t>(value1)) & 0x5f)));
    return arg2;
}
}   // namespace f4m_142316530

// @f4 0x142316540
namespace f4m_142316540 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, PlaceObject3Tag::GetFlags
// src: PC_PDB_2019 0x142316540
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

namespace Scaleform {
namespace GFx {

struct CharPosInfoFlags
{
    UInt16 Flags;
    CharPosInfoFlags() : Flags(0) {}
    CharPosInfoFlags(UInt16 flags) : Flags(flags) {}
};

struct PlaceObject2Tag
{
    enum PlaceObject2Flags
    {
        PO2_HasActions      = 0x80,
    };
};

struct PlaceObject3Flags
{
    enum
    {
        PO3_HasBlendMode    = 0x02,
        PO3_HasFilters      = 0x01,
    };
};

class GFxPlaceObjectBase
{
public:
    virtual ~GFxPlaceObjectBase() {}
};

struct StreamContext
{
    const UByte* pData;
    UPInt        DataSize;
    UPInt        CurByteIndex;
    unsigned     CurBitIndex;

    StreamContext(const UByte* pdata, UPInt sz = (UPInt)-1) :
        pData(pdata), DataSize(sz), CurByteIndex(0), CurBitIndex(0) {}

    UInt8 ReadU8()
    {
        Align();
        return pData[CurByteIndex++];
    }
    void Skip(UInt32 d)
    {
        Align();
        CurByteIndex += d;
    }
    void Align()
    {
        if (CurBitIndex != 0)
            ++CurByteIndex;
        CurBitIndex = 0;
    }
};

class PlaceObject3Tag : public GFxPlaceObjectBase
{
public:
    virtual CharPosInfoFlags GetFlags() const;
private:
    UByte pData[1];
};

CharPosInfoFlags PlaceObject3Tag::GetFlags() const
{
    StreamContext    sc(pData);
    UByte po2Flags = sc.ReadU8();
    if (po2Flags & PlaceObject2Tag::PO2_HasActions)
        sc.Skip(sizeof(void*));
    UByte po3Flags = sc.ReadU8();
    return (UInt8)((po2Flags & 0x5f) | ((po3Flags & PlaceObject3Flags::PO3_HasFilters) << 5) | ((po3Flags & PlaceObject3Flags::PO3_HasBlendMode) << 6));
}

}}
}   // namespace f4m_142316540

// @f4 0x142316580
namespace f4m_142316580 {
struct Settings {
    uint8_t pad0[0x8];
    uint8_t enabled;
};

uint16_t* FUN_142316580(Settings* settings, uint16_t* result)
{
    uint8_t mask = settings->enabled != 0 ? 0xFF : 0x00;
    *result = (uint16_t)((mask & 8) | 7);
    return result;
}
}   // namespace f4m_142316580

// @f4 0x1423165a0
namespace f4m_1423165a0 {
struct Record_1423165a0
{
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
};
int FUN_1423165a0(const Record_1423165a0* record)
{
    return record->unk30;
}
}   // namespace f4m_1423165a0

// @f4 0x1423165b0
namespace f4m_1423165b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void FUN_1421fe670(void*);

void FUN_1423165b0(Object* apArg1)
{
    FUN_1421fe670(&apArg1->m28);
}
}   // namespace f4m_1423165b0

// @f4 0x142316710
namespace f4m_142316710 {
struct Object;
struct Type1_20;
struct Type2_40;

struct Object
{
	char pad00[0x20];
	Type1_20* p20;
};

struct Type1_20
{
	char pad00[0x40];
	Type2_40* p40;
};

struct Type2_40
{
	char pad00[0x70];
	float f70;
};



float FUN_142316710(Object* apThis)
{

	return apThis->p20->p40->f70;
}
}   // namespace f4m_142316710

// @f4 0x142316720
namespace f4m_142316720 {
struct Point2_142316720 {
    void* unk00;
    float x;
    float y;
};

Point2_142316720* FUN_142316720(Point2_142316720* point, Point2_142316720* result)
{
    uint32_t zero = 0;
    result->x = 1.0f;
    result->y = 1.0f;
    *(uint32_t*)&result->unk00 = zero;
    ((uint32_t*)&result->unk00)[1] = zero;
    return result;
}
}   // namespace f4m_142316720

// @f4 0x142316740
namespace f4m_142316740 {
float FUN_142316740()
{
    return 1.0f;
}
}   // namespace f4m_142316740

// @f4 0x142316750
namespace f4m_142316750 {
// Always false (a trivial override).
bool FUN_142316750()
{
    return false;
}
}   // namespace f4m_142316750

// @f4 0x142316760
namespace f4m_142316760 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void FUN_1421fe560(void*);

void FUN_142316760(Object* apArg1)
{
    FUN_1421fe560(&apArg1->m28);
}
}   // namespace f4m_142316760

// @f4 0x142316770
namespace f4m_142316770 {
struct Record_142316770
{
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
};
int FUN_142316770(const Record_142316770* record)
{
    return record->unk34;
}
}   // namespace f4m_142316770

// @f4 0x142316780
namespace f4m_142316780 {
// FUN_142316780: getter at offset 0x8 (src: reasoned from mov rax,[rcx+0x8]; ret).
struct Self142316780 {
    long long unk00;
    long long value;
};

long long FUN_142316780(Self142316780* self)
{
    return self->value;
}
}   // namespace f4m_142316780

// @f4 0x142316790
namespace f4m_142316790 {
// src: PC_PDB_2019 0x142316790

namespace Scaleform
{
namespace GFx
{

class GFxPlaceObjectBase
{
public:
    enum PlaceActionType
    {
        PlaceActionType_Place = 0,
        PlaceActionType_Move = 1,
        PlaceActionType_Replace = 2
    };

    char m_base[8];
};

class PlaceObject3Tag : public GFxPlaceObjectBase
{
public:
    PlaceActionType GetPlaceType() const;

    unsigned char pData[1];
};

} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;

Scaleform::GFx::GFxPlaceObjectBase::PlaceActionType
Scaleform::GFx::PlaceObject3Tag::GetPlaceType() const
{
    const unsigned char po2Flags = pData[0];
    const bool hasChar = (po2Flags & 2) != 0;
    const bool flagMove = (po2Flags & 1) != 0;

    if (hasChar && flagMove)
        return PlaceActionType_Replace;
    else if (!hasChar && flagMove)
        return PlaceActionType_Move;
    return PlaceActionType_Place;
}
}   // namespace f4m_142316790

// @f4 0x1423167c0
namespace f4m_1423167c0 {
// src: PC_PDB_2019 0x1423167c0
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace Scaleform
{
namespace GFx
{

class GFxPlaceObjectBase
{
public:
    enum PlaceActionType
    {
        PlaceActionType_Place = 0,
        PlaceActionType_Move = 1,
        PlaceActionType_Replace = 2
    };

    char m_base[8];
};

class PlaceObject3Tag : public GFxPlaceObjectBase
{
public:
    PlaceActionType GetPlaceType_1423167c0() const;

    unsigned char pData[1];
};

} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;

Scaleform::GFx::GFxPlaceObjectBase::PlaceActionType
Scaleform::GFx::PlaceObject3Tag::GetPlaceType_1423167c0() const
{
    const unsigned char po2Flags = pData[0];
    const bool hasChar = (po2Flags & 2) != 0;
    const bool flagMove = (po2Flags & 1) != 0;

    if (hasChar && flagMove)
        return PlaceActionType_Replace;
    else if (!hasChar && flagMove)
        return PlaceActionType_Move;
    return PlaceActionType_Place;
}
}   // namespace f4m_1423167c0

// @f4 0x1423167f0
namespace f4m_1423167f0 {
struct Entry
{
    uint64_t value;
    uint32_t tag;
};

struct Object
{
    uint8_t unknown000[0x38];
    Entry* entries;
};

Entry* FUN_1423167f0(Object* object, Entry* result, int32_t index)
{
    Entry* entry = &object->entries[index];
    result->value = entry->value;
    result->tag = entry->tag;
    return result;
}
}   // namespace f4m_1423167f0

// @f4 0x142316810
namespace f4m_142316810 {
int FUN_142316810(void* self) { return 33792; }
}   // namespace f4m_142316810

// @f4 0x142316820
namespace f4m_142316820 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void target();
};
struct Obj {
    char m_pad[0x20];
    Base* m_obj;
};

void FUN_142316820(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_142316820

// @f4 0x142316830
namespace f4m_142316830 {
// FUN_142316830: getter at offset 0x8 (src: reasoned from mov rax,[rcx+0x8]; ret).
struct Self142316830 {
    long long unk00;
    long long value;
};

long long FUN_142316830(Self142316830* self)
{
    return self->value;
}
}   // namespace f4m_142316830

// @f4 0x142316840
namespace f4m_142316840 {
// FUN_142316840: getter at offset 0x8 (src: reasoned from mov rax,[rcx+0x8]; ret).
struct Self142316840 {
    long long unk00;
    long long value;
};

long long FUN_142316840(Self142316840* self)
{
    return self->value;
}
}   // namespace f4m_142316840

// @f4 0x142316850
namespace f4m_142316850 {
// Returns zero.
int FUN_142316850() { return 0; }
}   // namespace f4m_142316850

// @f4 0x142316860
namespace f4m_142316860 {
int FUN_142316860(void* self) { return 3; }
}   // namespace f4m_142316860

// @f4 0x142316870
namespace f4m_142316870 {
// FUN_142316870: calls virtual function 9 of the object held at +0x20.
// src: reasoned (name unknown)
class Inner_142316870 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();  // 48
};

struct Object_142316870 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_142316870* inner;  // 20

    void FUN_142316870();
};

void Object_142316870::FUN_142316870()
{
    inner->Unk09();
}
}   // namespace f4m_142316870

// @f4 0x142316880
namespace f4m_142316880 {
float FUN_142316880()
{
    return 1.0f;
}
}   // namespace f4m_142316880

// @f4 0x142316890
namespace f4m_142316890 {
// src: reasoned - extracts bit one from a 16-bit flag value.
unsigned int GetWordSecondFlag(const unsigned short* flags)
{
    return (*flags >> 1) & 1;
}
}   // namespace f4m_142316890

// @f4 0x1423168a0
namespace f4m_1423168a0 {
struct Object;

struct Object
{
	unsigned short u0;
};



unsigned int FUN_1423168a0(Object* apThis)
{

	return (apThis->u0 >> 6) & 1;
}
}   // namespace f4m_1423168a0

// @f4 0x1423168b0
namespace f4m_1423168b0 {
unsigned int FUN_1423168b0(const unsigned short* value)
{
    return static_cast<unsigned int>(*value) & 0x1u;
}
}   // namespace f4m_1423168b0

// @f4 0x1423168c0
namespace f4m_1423168c0 {
struct ByteStreamReader {
    char pad0[0x29];
    bool pendingBits;
    char pad2a[0x22];
    uint32_t position;
    uint32_t bufferEnd;
    uint32_t streamEnd;
    char pad58[8];
    uint8_t* buffer;
};

void FUN_1422fa580(ByteStreamReader* reader);
void FUN_1422fc120(ByteStreamReader* reader, uint32_t offset);

// Reads one byte and returns its top bit
// src: reasoned name
uint32_t FUN_1423168c0(ByteStreamReader* reader)
{
    reader->pendingBits = false;
    if (static_cast<int>(reader->bufferEnd - reader->position) < 1) {
        FUN_1422fa580(reader);
    }
    uint8_t value = reader->buffer[reader->position];
    reader->position++;
    FUN_1422fc120(reader, reader->position + (reader->streamEnd - reader->bufferEnd - 1));
    return value >> 7;
}
}   // namespace f4m_1423168c0

// @f4 0x142316950
namespace f4m_142316950 {
struct Object;

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
};

void FUN_142317340(void*, unsigned int);

void FUN_142316950(Object* apThis)
{
	apThis->u30 = 1;
	FUN_142317340(&apThis->k38, 1);
}
}   // namespace f4m_142316950

// @f4 0x142316970
namespace f4m_142316970 {
// The executable's own statically linked memmove (not the DLL import).
void* FUN_142936d6e(void* destination, const void* source, size_t size);

struct PointerVector;
void FUN_1423173d0(PointerVector* vector, size_t size);

struct PointerVector {
    void** data;
    size_t size;
};

// Inserts item at index, shifting the tail up by one.
void FUN_142316970(PointerVector* vector, size_t index, void* const& item) {
    FUN_1423173d0(vector, vector->size + 1);
    size_t size = vector->size;
    if (index < size - 1) {
        FUN_142936d6e(&vector->data[index + 1], &vector->data[index], (size - index - 1) * sizeof(void*));
    }
    vector->data[index] = item;
}
}   // namespace f4m_142316970

// @f4 0x142316a30
namespace f4m_142316a30 {
struct Element_142316a30 {
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk30(void* arg, uint32_t index);
};

struct ElementArray_142316a30 {
    Element_142316a30** data;
    uint32_t size;
    uint32_t unk0c;
};

struct Source_142316a30 {
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0a();
    virtual void unk58(ElementArray_142316a30* out, uint32_t index);
};

void FUN_142316a30(void* arg, Source_142316a30* source, uint32_t startIndex, uint32_t endIndex)
{
    if (startIndex > endIndex)
        return;

    for (uint32_t index = startIndex; index <= endIndex; ++index) {
        ElementArray_142316a30 elements;
        source->unk58(&elements, index);
        for (uint32_t i = 0; i < elements.size; ++i) {
            elements.data[i]->unk30(arg, index);
        }
    }
}
}   // namespace f4m_142316a30

// @f4 0x142316ae0
namespace f4m_142316ae0 {
// src: PC_PDB_2019 0x142316ae0

namespace Scaleform {
namespace GFx {

class Stream {
private:
    bool PopulateBuffer(int size);

public:
    virtual ~Stream();

    char pad08[0x20];
    unsigned char CurrentByte; // 0x28
    unsigned char UnusedBits;   // 0x29
    char pad2A[0x22];
    unsigned int Pos;          // 0x4C
    int DataSize;              // 0x50
    char pad54[0x0C];
    unsigned char* pBuffer;    // 0x60

    inline unsigned short ReadU16() {
        UnusedBits = 0;
        if (DataSize - (int)Pos < 2) {
            PopulateBuffer(2);
        }
        unsigned short v = (unsigned short)(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
        Pos += 2;
        return v;
    }
};

class LoadProcess {
public:
    char pad00[0x50];
    Stream ProcessInfo;        // 0x50
    char padProcessInfo[0x418 - (0x50 + sizeof(Stream))];
    Stream* pAltStream;        // 0x418

    inline Stream* GetStream() {
        return pAltStream ? pAltStream : &ProcessInfo;
    }

    inline unsigned short ReadU16() {
        return GetStream()->ReadU16();
    }
};

class ExecuteTag {
public:
    virtual ~ExecuteTag();
};

class RemoveObject2Tag : public ExecuteTag {
public:
    unsigned short Depth; // offset 0x08

    virtual void Read(LoadProcess* p);
};

void RemoveObject2Tag::Read(LoadProcess* p) {
    Depth = p->ReadU16();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142316ae0

// @f4 0x142316b50
namespace f4m_142316b50 {
namespace Scaleform {
namespace GFx {

class Stream {
public:
    uint8_t pad00[0x29];
    bool ResyncFile;        // +0x29
    uint8_t pad2a[0x22];
    unsigned int Pos;       // +0x4c
    unsigned int DataSize;  // +0x50
    uint8_t pad54[0x0c];
    uint8_t* pBuffer;       // +0x60

private:
    bool PopulateBuffer(int size);

public:

    uint16_t ReadU16() {
        ResyncFile = false;
        if (static_cast<int>(DataSize - Pos) < 2) {
            PopulateBuffer(2);
        }
        uint16_t val = static_cast<uint16_t>((static_cast<uint16_t>(pBuffer[Pos + 1]) << 8) | pBuffer[Pos]);
        Pos += 2;
        return val;
    }
};

class LoadProcess {
public:
    uint8_t pad00[0x50];
    Stream ProcessStream;   // +0x50
    uint8_t padb8[0x418 - 0xb8];
    Stream* pAltStream;     // +0x418

    Stream* GetStream() {
        return pAltStream ? pAltStream : &ProcessStream;
    }

    uint16_t ReadU16() {
        return GetStream()->ReadU16();
    }
};

class RemoveObject2Tag {
public:
    virtual ~RemoveObject2Tag();
    virtual void Read(LoadProcess* p);
    uint16_t Depth;         // +0x08
};

class RemoveObjectTag : public RemoveObject2Tag {
public:
    uint16_t Id;            // +0x10
    virtual void Read(LoadProcess* p);
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142316b50
void Scaleform::GFx::RemoveObjectTag::Read(LoadProcess* p) {
    Id = p->ReadU16();
    Depth = p->ReadU16();
}
}   // namespace f4m_142316b50

// @f4 0x142316c30
namespace f4m_142316c30 {
// Three one-byte colour components, stored blue-first; the trace below names them
// red-first.
struct ColorBgr
{
    uint8_t blue;  // +0x00
    uint8_t green; // +0x01
    uint8_t red;   // +0x02
};

// The pending operation: a small vtable object carrying one colour at +0x08.
struct ColorOperation
{
    void* vtable;   // +0x00
    ColorBgr color; // +0x08
};

// The object the operation is applied to. It owns a trace stream at +0x20, an embedded
// change sink at +0x50 and, at +0x418, the sink actually in use when there is one.
struct StateOwner
{
    uint64_t field00;     // +0x00
    uint64_t field08;     // +0x08
    uint64_t field10;     // +0x10
    uint64_t field18;     // +0x18
    uint64_t traceStream; // +0x20
    uint8_t gap28[0x28];  // +0x28
    uint64_t defaultSink; // +0x50
    uint8_t gap58[0x3c0]; // +0x58
    uint64_t* sink;       // +0x418
};

void FUN_1422fb440(uint64_t* sink, const ColorBgr* color);
void FUN_1421363f0(void* stream, const char* format, int first, int second, int third);

// Hands the operation's colour to the owner's change sink and notes it on the owner's
// trace stream.
// src: STRING "  SetBackgroundColor: (%d %d %d)\n"
void TraceSetBackgroundColor(ColorOperation* operation, StateOwner* owner)
{
    uint64_t* sink = owner->sink;
    if (sink == 0) {
        sink = &owner->defaultSink;
    }

    FUN_1422fb440(sink, &operation->color);

    FUN_1421363f0(&owner->traceStream, "  SetBackgroundColor: (%d %d %d)\n",
                  operation->color.red, operation->color.green, operation->color.blue);
}
}   // namespace f4m_142316c30
