// src/f4staging/f4blk_142470000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <new>

// @f4 0x142472210
namespace f4m_142472210 {
extern float DAT_142c4b1a0;

struct Params_142472210
{
    char pad00[0x7c];
    float x;                // 0x7c
    float y;                // 0x80
    char pad84[0x1c];
    float a0;               // 0xa0
    float a1;               // 0xa4
    char padA8[4];
    float a3;               // 0xac
    float b0;               // 0xb0
    float b1;               // 0xb4
    char padB8[4];
    float b3;               // 0xbc
    float c0;               // 0xc0
    float c1;               // 0xc4
    char padC8[4];
    float c3;               // 0xcc
};

float FUN_142472210(void* unused, Params_142472210* p)
{
    float x = p->x;
    float y = p->y;
    float f = floorf(y * p->a1 + x * p->a0 + p->a3 + DAT_142c4b1a0);
    float u = y * p->b1 + x * p->b0;
    return f * p->c0 + (u + p->b3) * p->c1 + p->c3;
}
}   // namespace f4m_142472210

// @f4 0x1424722b0
namespace f4m_1424722b0 {
// src: PC_PDB_2019 0x1424722b0
namespace Scaleform { namespace Render {

struct Matrix2F { float M[2][4]; };

struct GlyphRunData
{
    char pad[0x7c];
    float NewLineX;          // +0x7c
    float NewLineY;          // +0x80
    char pad84[0x1c];
    Matrix2F DirMtx;         // +0xa0
    Matrix2F InvMtx;         // +0xc0
};

class TextMeshProvider
{
    float snapY(const GlyphRunData& data) const;
};

float TextMeshProvider::snapY(const GlyphRunData& data) const
{
    float x = data.NewLineX;
    float y = data.NewLineY;
    float ty = floorf(data.DirMtx.M[1][1] * y + data.DirMtx.M[1][0] * x + data.DirMtx.M[1][3] + 0.5f);
    float tx = data.DirMtx.M[0][1] * y + data.DirMtx.M[0][0] * x + data.DirMtx.M[0][3];
    return data.InvMtx.M[1][1] * ty + data.InvMtx.M[1][0] * tx + data.InvMtx.M[1][3];
}

} }
}   // namespace f4m_1424722b0

// @f4 0x1424728b0
namespace f4m_1424728b0 {
struct Object;
struct Arg1;
struct Type2_0;
struct Type3_0;

struct Object
{
	Type3_0* p0;
};

struct Arg1
{
	Type2_0* p0;
};

struct Type2_0
{
	unsigned __int64 u0;
	unsigned short u8;
	unsigned short ua;
	unsigned short uc;
	unsigned short ue;
	unsigned short u10;
	unsigned short u12;
};

struct Type3_0
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x10];
};

unsigned __int64 FUN_142472dd0(Object*, Arg1*, unsigned __int64, Type2_0*);

unsigned int FUN_1424728b0(Object* apThis, Arg1* apArg1)
{
	Type3_0* v0 = apThis->p0;
	if (v0)
	{
	unsigned __int64 r0 = FUN_142472dd0(apThis, apArg1, (((((((((unsigned __int64)apArg1->p0->u10 + (unsigned __int64)apArg1->p0->u10) ^ (unsigned __int64)apArg1->p0->u12) ^ (unsigned __int64)apArg1->p0->ue) ^ (unsigned __int64)apArg1->p0->uc) ^ (unsigned __int64)apArg1->p0->ua) ^ (unsigned __int64)apArg1->p0->u8) ^ (apArg1->p0->u0 >> 6)) ^ apArg1->p0->u0) & v0->u8, apArg1->p0);
	if ((__int64)r0 >= 0)
	{
	return (unsigned int)&v0[r0 + 1];
	}
	}
	return 0;
}
}   // namespace f4m_1424728b0

// @f4 0x142472930
namespace f4m_142472930 {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

namespace Render
{
struct FontCacheHandle;   // src: PDB 1.10.155
struct GlyphNode;         // src: PDB 1.10.155

struct GlyphParam   // src: PDB 1.10.155
{
    FontCacheHandle* pFont;         // 0x00
    unsigned short GlyphIndex;      // 0x08
    unsigned short FontSize;        // 0x0a
    unsigned short Flags;           // 0x0c
    unsigned short BlurX;           // 0x0e
    unsigned short BlurY;           // 0x10
    unsigned short BlurStrength;    // 0x12
};

struct GlyphParamHash   // src: PC_PDB_2019 0x142472930
{
    const GlyphParam* Param;
};

// src: PC_PDB_2019 0x142472930
struct GlyphParamHashF
{
    static Scaleform::UPInt GetHashCode(const GlyphParam* param)
    {
        Scaleform::UPInt hash = (Scaleform::UPInt)param->BlurY * 2;
        hash ^= (Scaleform::UPInt)param->pFont >> 6;
        hash ^= param->GlyphIndex;
        hash ^= param->FontSize;
        hash ^= param->Flags;
        hash ^= param->BlurX;
        hash ^= param->BlurStrength;
        hash ^= (Scaleform::UPInt)param->pFont;
        return hash;
    }
};
} // namespace Render

struct GlyphHashEntry   // src: PC_PDB_2019 0x142472930
{
    __int64 NextInChain;                    // 0x00
    Scaleform::UPInt HashCode;              // 0x08
    const Render::GlyphParam* Param;        // 0x10
    Render::GlyphNode* Value;               // 0x18
};

struct GlyphHashTable   // src: PC_PDB_2019 0x142472930
{
    Scaleform::UPInt EntryCount;            // 0x00
    Scaleform::UPInt SizeMask;              // 0x08
    GlyphHashEntry Entries[1];              // 0x10
};

struct GlyphHashSet   // src: PC_PDB_2019 0x142472930
{
    GlyphHashTable* pTable;
};
} // namespace Scaleform

// src: PC_PDB_2019 0x142472930
void FUN_142472930(Scaleform::GlyphHashSet* self, const Scaleform::Render::GlyphParamHash& key)
{
    if (self->pTable == nullptr)
        return;

    const Scaleform::Render::GlyphParam* param = key.Param;
    Scaleform::UPInt index = Scaleform::Render::GlyphParamHashF::GetHashCode(param) & self->pTable->SizeMask;
    Scaleform::GlyphHashEntry* entry = &self->pTable->Entries[index];
    if (entry->NextInChain == -2 || entry->HashCode != index)
        return;

    const Scaleform::UPInt home = index;
    __int64 prev = -1;
    for (;;)
    {
        if (entry->HashCode == home
            && entry->Param->pFont == param->pFont
            && entry->Param->GlyphIndex == param->GlyphIndex
            && entry->Param->FontSize == param->FontSize
            && entry->Param->Flags == param->Flags
            && entry->Param->BlurX == param->BlurX
            && entry->Param->BlurY == param->BlurY
            && entry->Param->BlurStrength == param->BlurStrength)
        {
            break;
        }
        prev = index;
        index = entry->NextInChain;
        if (index == -1)
            return;
        entry = &self->pTable->Entries[index];
    }

    __int64 next = entry->NextInChain;
    if (home == index)
    {
        if (next != -1)
        {
            Scaleform::GlyphHashEntry* pnext = &self->pTable->Entries[next];
            entry->NextInChain = -2;
            *entry = *pnext;
            entry = pnext;
        }
    }
    else
        self->pTable->Entries[prev].NextInChain = next;

    entry->NextInChain = -2;
    --self->pTable->EntryCount;
}
}   // namespace f4m_142472930

// @f4 0x142472aa0
namespace f4m_142472aa0 {
extern "C" {
void __fastcall FUN_1424738a0(void* self, void* pmemAddr);
}

namespace Scaleform {

struct HashNode_142472aa0 {
    uint64_t First;
    uint64_t Second;
};

struct Entry_142472aa0 {
    int64_t NextInChain;
    uint64_t HashValue;
    HashNode_142472aa0 Value;
    Entry_142472aa0(const Entry_142472aa0& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType_142472aa0 {
    uint64_t EntryCount;
    uint64_t SizeMask;
    Entry_142472aa0 Entries[1];
};

struct HashSetBase_142472aa0 {
    TableType_142472aa0* pTable;
    Entry_142472aa0& E(int64_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode_142472aa0& key, uint64_t hashValue);
};

// Inserts a cached-hash key-value node into the coalesced hash set.
// src: PC_PDB_2019 0x142472aa0
void HashSetBase_142472aa0::add(void* pmemAddr, const HashNode_142472aa0& key, uint64_t hashValue) {
    FUN_1424738a0(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    int64_t index = (int64_t)hashValue;
    Entry_142472aa0* naturalEntry = &E(index);
    if (naturalEntry->IsEmpty()) {
        naturalEntry->NextInChain = -1;
        naturalEntry->Value = key;
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());
        Entry_142472aa0* blankEntry = &E(blankIndex);
        uint64_t naturalHashValue = naturalEntry->HashValue;
        if (naturalHashValue == (uint64_t)index) {
            new (blankEntry) Entry_142472aa0(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            Entry_142472aa0* e = &E((int64_t)naturalHashValue);
            while (e->NextInChain != index) {
                e = &E(e->NextInChain);
            }
            new (blankEntry) Entry_142472aa0(*naturalEntry);
            e->NextInChain = blankIndex;
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
    naturalEntry->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace f4m_142472aa0

// @f4 0x142472be0
namespace f4m_142472be0 {
extern void FUN_142476140(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {

struct NodeRef_142472be0 {
    void* const* pFirst;
    void* const* pSecond;
};

struct HashNode_142472be0 {
    void* First;
    void* Second;
    HashNode_142472be0(const HashNode_142472be0& o) : First(o.First), Second(o.Second) {}
    void operator=(const NodeRef_142472be0& o) { First = *o.pFirst; Second = *o.pSecond; }
};

struct Entry_142472be0 {
    intptr_t NextInChain;
    size_t HashValue;
    HashNode_142472be0 Value;
    Entry_142472be0(const Entry_142472be0& o) : NextInChain(o.NextInChain), HashValue(o.HashValue), Value(o.Value) {}
    void SetValue(const NodeRef_142472be0& key) { Value = key; }
};

struct TableType_142472be0 {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase_142472be0 {
    TableType_142472be0* pTable;
    Entry_142472be0& E(size_t index) { return ((Entry_142472be0*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const NodeRef_142472be0& key, size_t hashValue);
};

// Inserts a cached-hash key-value entry into the coalesced hash set, expanding when over 80% full.
// src: PC_PDB_2019 0x142472be0
void HashSetBase_142472be0::add(void* pmemAddr, const NodeRef_142472be0& key, size_t hashValue) {
    if (pTable == 0) {
        FUN_142476140(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_142476140(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_142472be0* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_142472be0* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_142472be0(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_142472be0* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_142472be0(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace f4m_142472be0

// @f4 0x142472dd0
namespace f4m_142472dd0 {
struct Key {
    uint64_t first;
    uint16_t w0;
    uint16_t w1;
    uint16_t w2;
    uint16_t w3;
    uint16_t w4;
    uint16_t w5;

    bool operator==(const Key& other) const
    {
        return first == other.first && w0 == other.w0 && w1 == other.w1 && w2 == other.w2 &&
               w3 == other.w3 && w4 == other.w4 && w5 == other.w5;
    }
};

struct Entry {
    int64_t next;
    uint64_t hash;
    Key* key;
    uint64_t value;
};

struct Storage {
    char pad[0x10];
    Entry entries[1];
};

struct KeyTable {
    Storage* storage;
};

int64_t FUN_142472dd0(KeyTable* table, Key** keyPtr, uint64_t index)
{
    Storage* storage = table->storage;
    Entry* entry = &storage->entries[index];
    int64_t current = index;
    if (entry->next == -2 || entry->hash != index) {
        return -1;
    }
    for (;;) {
        if (entry->hash == index) {
            if (*entry->key == **keyPtr) {
                return current;
            }
        }
        current = entry->next;
        if (current == -1) {
            return -1;
        }
        entry = &storage->entries[current];
    }
}
}   // namespace f4m_142472dd0
