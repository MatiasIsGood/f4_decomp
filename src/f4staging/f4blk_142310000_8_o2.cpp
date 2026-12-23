// src/f4staging/f4blk_142310000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x1423181e0
namespace f4m_1423181e0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, PlaceObject2Tag::UnpackBase
// src: PC_PDB_2019 0x1423181e0

namespace Scaleform { namespace Render {
struct Matrix2F { float M[2][4]; };
struct Cxform { float M[2][4]; };
}}

namespace Scaleform { namespace GFx {

typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef size_t UPInt;

struct StreamContext
{
    const UByte*    pData;
    UPInt           DataSize;
    UPInt           CurByteIndex;
    unsigned        CurBitIndex;

    StreamContext(const UByte* pdata, UPInt sz = (UPInt)-1) :
        pData(pdata), DataSize(sz), CurByteIndex(0), CurBitIndex(0) {}

    UInt16      ReadU16()
    {
        Align();
        UInt16 v = (UInt16((pData[CurByteIndex]) | (UInt32(pData[CurByteIndex + 1]) << 8)));
        CurByteIndex += sizeof(UInt16);
        return v;
    }
    UInt8       ReadU8()
    {
        Align();
        return pData[CurByteIndex++];
    }
    void        FUN_1422fb110(Render::Matrix2F* pm);
    void        FUN_1422fac90(Render::Cxform* pcxform);
    void        ReadMatrix(Render::Matrix2F* pm) { FUN_1422fb110(pm); }
    void        ReadCxformRgba(Render::Cxform* pcxform) { FUN_1422fac90(pcxform); }
    void        Align()
    {
        if(CurBitIndex != 0)
            ++CurByteIndex;
        CurBitIndex = 0;
    }
    void        Skip(UInt32 d)
    {
        Align();
        CurByteIndex += d;
    }
};

struct CharPosInfo
{
    enum
    {
        Flag_CharacterId = 0x02,
        Flag_Matrix      = 0x04,
        Flag_CxForm      = 0x08,
        Flag_Ratio       = 0x10,
        Flag_ClipDepth   = 0x40
    };
    Render::Cxform  ColorTransform;
    Render::Matrix2F Matrix_1;
    char            pad0[8];
    float           Ratio;
    unsigned        Depth;
    unsigned        CharacterId;
    char            pad1[12];
    UInt16          ClipDepth;
    UInt16          Flags;
    char            pad2[12];

    void SetCharacterIdFlag() { Flags |= Flag_CharacterId; }
    void SetMatrixFlag()      { Flags |= Flag_Matrix; }
    void SetCxFormFlag()      { Flags |= Flag_CxForm; }
    void SetRatioFlag()       { Flags |= Flag_Ratio; }
    void SetClipDepthFlag()   { Flags |= Flag_ClipDepth; }
};

struct UnpackedData
{
    enum PlaceActionType { Place_Add = 0, Place_Move = 1, Place_Replace = 2 };
    CharPosInfo     Pos;
    void*           pEventHandlers;
    const char*     Name;
    int             PlaceType;
    char            pad[12];
};

class PlaceObject2Tag
{
public:
    enum
    {
        PO2_FlagMove     = 0x01,
        PO2_HasChar      = 0x02,
        PO2_HasMatrix    = 0x04,
        PO2_HasCxform    = 0x08,
        PO2_HasRatio     = 0x10,
        PO2_HasName      = 0x20,
        PO2_HasClipBracket = 0x40,
        PO2_HasActions   = 0x80
    };

    virtual ~PlaceObject2Tag();
    virtual void FUN_s1();
    virtual void FUN_s2();
    virtual void FUN_s3();
    virtual void FUN_s4();
    virtual void FUN_s5();
    virtual void FUN_s6();
    virtual void FUN_s7();
    virtual void FUN_s8();
    virtual void FUN_s9();
    virtual void FUN_s10();
    virtual void ProcessEventHandlers(UnpackedData& data, StreamContext& sc, const UByte* pdata, UInt8 version);

    void UnpackBase(UnpackedData& data, UInt8 version);

    UByte pData[1];
};

void PlaceObject2Tag::UnpackBase(UnpackedData& data, UInt8 version)
{
    StreamContext sc(pData);
    UByte po2Flags = sc.ReadU8();
    if(po2Flags & PO2_HasActions)
        sc.Skip(sizeof(void*));
    data.Pos.Depth = sc.ReadU16();
    if(po2Flags & PO2_HasChar)
    {
        data.Pos.SetCharacterIdFlag();
        data.Pos.CharacterId = sc.ReadU16();
    }
    if(po2Flags & PO2_HasMatrix)
    {
        data.Pos.SetMatrixFlag();
        sc.ReadMatrix(&data.Pos.Matrix_1);
    }
    if(po2Flags & PO2_HasCxform)
    {
        data.Pos.SetCxFormFlag();
        sc.ReadCxformRgba(&data.Pos.ColorTransform);
    }
    if(po2Flags & PO2_HasRatio)
    {
        data.Pos.SetRatioFlag();
        data.Pos.Ratio = (float)sc.ReadU16() / (float)65535;
    }
    if(po2Flags & PO2_HasName)
    {
        sc.Align();
        data.Name = (const char*)pData + sc.CurByteIndex;
        char c;
        while((c = sc.ReadU8()) != 0) {}
    }
    else
        data.Name = 0;
    if(po2Flags & PO2_HasClipBracket)
    {
        data.Pos.SetClipDepthFlag();
        data.Pos.ClipDepth = sc.ReadU16();
    }
    if(po2Flags & PO2_HasActions)
    {
        ProcessEventHandlers(data, sc, pData, version);
    }
    else
        data.pEventHandlers = 0;

    bool hasChar = (po2Flags & PO2_HasChar) != 0;
    bool flagMove = (po2Flags & PO2_FlagMove) != 0;
    data.PlaceType = UnpackedData::Place_Add;
    if(hasChar && flagMove)
    {
        data.PlaceType = UnpackedData::Place_Replace;
    }
    else if(!hasChar && flagMove)
    {
        data.PlaceType = UnpackedData::Place_Move;
    }
}

}}
}   // namespace f4m_1423181e0

// @f4 0x1423185f0
namespace f4m_1423185f0 {
struct AllocInfo
{
	AllocInfo(uint32_t a_statId) : statId(a_statId) {}

	uint32_t statId;  // 00
};

class MemoryHeap
{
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
	virtual void Unk09();
	virtual void* Alloc(size_t a_size, const AllocInfo* a_info);  // 50

	void* AllocWithInfo(size_t a_size, uint32_t a_statId) { AllocInfo info(a_statId); return Alloc(a_size, &info); }
};

struct PoolElement
{
	uint8_t data[0x70];
};

struct PoolPage
{
	PoolElement elements[50];  // 0000
	PoolPage*   next;          // 15E0
};

struct PagedPool
{
	PoolElement* FUN_1423185f0();

	PoolPage*    firstPage;          // 00
	PoolPage*    lastPage;           // 08
	uint32_t     numElementsInPage;  // 10
	uint32_t     pad14;              // 14
	PoolElement* freeList;           // 18
	MemoryHeap*  heap;               // 20
};

PoolElement* PagedPool::FUN_1423185f0()
{
	PoolElement* element = freeList;
	if (element) {
		freeList = *reinterpret_cast<PoolElement**>(element);
		return element;
	}
	if (numElementsInPage < 50)
		return &lastPage->elements[numElementsInPage++];

	PoolPage* page = static_cast<PoolPage*>(heap->AllocWithInfo(sizeof(PoolPage), 2));
	page->next = 0;
	if (lastPage)
		lastPage->next = page;
	else
		firstPage = page;
	lastPage = page;
	numElementsInPage = 1;
	return page->elements;
}
}   // namespace f4m_1423185f0

// @f4 0x142318690
namespace f4m_142318690 {
extern void FUN_1423187b0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_142318690(uint64_t argument1,int64_t argument2)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 4;
  value3 = 0x1505;
  do {
    value1 = value2 + -1;
    value2 = value2 + -1;
    value3 = value3 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument2);
  } while (value2 != 0);
  FUN_1423187b0((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value3));
  return;
}
}   // namespace f4m_142318690

// @f4 0x1423186d0
namespace f4m_1423186d0 {
void FUN_1423187b0(const void* object, const void* key, const uint8_t* source, uint64_t hash);

void FUN_1423186d0(const void* object, const void* key, const uint8_t* source)
{
    uint64_t count = 4;
    uint64_t hash = 0x1505;
    do {
        uint8_t value = source[--count];
        hash = hash * 0x1003f + value;
    } while (count != 0);
    FUN_1423187b0(object, key, source, hash);
}
}   // namespace f4m_1423186d0

// @f4 0x142318700
namespace f4m_142318700 {
uint64_t FUN_1421d22a0(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_142318700(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint32_t*>(arg1) = 0x7149f2ca;
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0x7149f2ca;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0xf149f2cau;
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = 0xf149f2cau;
    FUN_1421d22a0(arg2, arg3, arg1, arg4);
    return arg1;
}
}   // namespace f4m_142318700

// @f4 0x142318750
namespace f4m_142318750 {
uint64_t FUN_14210ebf0(uint64_t);

uint64_t FUN_142318750(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == 0)) {
        const uint32_t value211 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(arg1) = value211;
        const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        if (!(value251 == 0)) {
            FUN_14210ebf0(value251);
        }
        const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value391;
        return arg1;
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_142318750

// @f4 0x1423187b0
namespace f4m_1423187b0 {
// Open-addressing hash set with cached hashes (Scaleform GFx HashSetBase layout).
struct HashEntry
{
    int64_t nextInChain;  // -2 empty, -1 end of chain
    uint64_t hashValue;
    uint32_t value;

    HashEntry(const uint32_t& key, int64_t next) : nextInChain(next), value(key) {}
    HashEntry(const HashEntry& other) : nextInChain(other.nextInChain), hashValue(other.hashValue), value(other.value) {}

    bool IsEmpty() const { return nextInChain == -2; }
};

struct HashTable
{
    uint64_t entryCount;
    uint64_t sizeMask;
    // entries follow

    HashEntry& E(uint64_t index) { return reinterpret_cast<HashEntry*>(this + 1)[index]; }
};

struct HashSetUInt32
{
    HashTable* table;

    void SetRawCapacity(void* heapAddr, uint64_t newSize);
    void Add(void* heapAddr, const uint32_t& key, uint64_t hashValue);
};

void FUN_14231df80(HashSetUInt32* set, void* heapAddr, uint64_t newSize);

// src: reasoned name (Scaleform HashSetBase::add with CheckExpand inlined)
void HashSetUInt32::Add(void* heapAddr, const uint32_t& key, uint64_t hashValue)
{
    if (table == nullptr) {
        FUN_14231df80(this, heapAddr, 8);
    } else if (table->entryCount * 5 > (table->sizeMask + 1) * 4) {
        FUN_14231df80(this, heapAddr, (table->sizeMask + 1) * 2);
    }

    hashValue &= table->sizeMask;
    table->entryCount++;

    int64_t index = hashValue;
    HashEntry* naturalEntry = &table->E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) HashEntry(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & table->sizeMask;
        } while (!table->E(blankIndex).IsEmpty());

        HashEntry* blankEntry = &table->E(blankIndex);

        if (naturalEntry->hashValue == (uint64_t)index) {
            new (blankEntry) HashEntry(*naturalEntry);
            naturalEntry->value = key;
            naturalEntry->nextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->hashValue;
            HashEntry* prev = &table->E(collidedIndex);
            while (prev->nextInChain != index) {
                prev = &table->E(prev->nextInChain);
            }
            new (blankEntry) HashEntry(*naturalEntry);
            prev->nextInChain = blankIndex;
            naturalEntry->value = key;
            naturalEntry->nextInChain = -1;
        }
    }

    naturalEntry->hashValue = hashValue;
}
}   // namespace f4m_1423187b0

// @f4 0x142318a30
namespace f4m_142318a30 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142318a30(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_142318a30

// @f4 0x142318a80
namespace f4m_142318a80 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142318a80(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_142318a80

// @f4 0x142318ad0
namespace f4m_142318ad0 {
// src: PC_PDB_2019 0x142318ad0

extern "C" char DAT_142eafd50[]; // ComplexFill vftable
extern "C" char DAT_142d274a0[]; // ??_7RefCountImplCore@Scaleform@@6B@
extern "C" void FUN_14210ebf0(void*);

struct ImageVTable { void* pad0; void (*addRef)(void*); };

namespace Scaleform {
namespace Render {

struct ComplexFill {
    void* vptr;                 // +0x00
    volatile int RefCount;      // +0x08
    int padC;                   // +0x0c
    void* pImage;               // +0x10
    void* pGradient;            // +0x18
    int data[8];                // +0x20 .. +0x3f
    unsigned char FillMode;     // +0x40
    unsigned char pad41[3];
    int BindIndex;              // +0x44
    int pad48[2];

    ComplexFill(ComplexFill const& o);
};

ComplexFill::ComplexFill(ComplexFill const& o)
{
    this->vptr = DAT_142d274a0;
    this->RefCount = 1;
    this->vptr = DAT_142eafd50;

    void* img = o.pImage;
    if (img) {
        ImageVTable* vt = *(ImageVTable**)img;
        vt->addRef(img);
    }
    this->pImage = o.pImage;

    void* grad = o.pGradient;
    if (grad) FUN_14210ebf0(grad);
    this->pGradient = o.pGradient;

    for (int i = 0; i < 8; ++i) this->data[i] = o.data[i];
    this->FillMode = o.FillMode;
    this->BindIndex = o.BindIndex;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142318ad0

// @f4 0x142318bc0
namespace f4m_142318bc0 {
// src: PC_PDB_2019 0x142318bc0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142eba650[];
extern uint8_t DAT_142eba6e0[];
void FUN_14231dd60(uint8_t*, uint32_t, uint8_t*, uint32_t, uint8_t*);

struct Vol142318bc0_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

uint8_t* FUN_142318bc0(uint8_t* a0, uint8_t* a1)
{
    uint8_t t0;
    *(uint64_t*)(a0) = (uint64_t)DAT_142d274a0;
    ((Vol142318bc0_8_uint32_t*)(a0))->f = 1;
    *(uint64_t*)(a0) = (uint64_t)DAT_142eba650;
    *(uint64_t*)(a0 + 0x10) = *(uint64_t*)(a1 + 0x10);
    t0 = *(uint8_t*)(a1 + 0x18);
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    *(uint8_t*)(a0 + 0x18) = (uint8_t)t0;
    *(uint64_t*)(a0) = (uint64_t)DAT_142eba6e0;
    ((uint64_t*)(a0 + 0x30))[0] = (uint64_t)0;
    *(uint64_t*)(a0 + 0x38) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x40) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x48) = (uint64_t)0;
    FUN_14231dd60(a0, *(uint32_t*)(a1 + 0x28), (uint8_t*)*(uint64_t*)(a1 + 0x20), *(uint32_t*)(a1 + 0x2c), (uint8_t*)(((uint64_t)*(uint32_t*)(a1 + 0x28) << (uint8_t)0x4) + *(uint64_t*)(a1 + 0x20)));
    *(uint64_t*)(a0 + 0x40) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x48) = (uint64_t)0;
    ((uint64_t*)(a0 + 0x30))[0] = (uint64_t)0;
    ((uint64_t*)(a0 + 0x38))[0] = (uint64_t)0;
    return a0;
}
}   // namespace f4m_142318bc0
