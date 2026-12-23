// src/f4staging/f4blk_142450000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <cstddef>
#include <string.h>
#include <new>

// @f4 0x1424530b0
namespace f4m_1424530b0 {
// Adds one line of a shape outline to the anti-aliased cell rasterizer: walks
// the scanlines the line crosses and accumulates cover and area per cell.
// The algorithm is the cell rasterizer line() of Anti-Grain Geometry 2.x
// (Copyright (C) 2002-2005 Maxim Shemanarev, permissive licence: "Permission
// to copy, use, modify, sell and distribute this software is granted provided
// this copyright notice appears in all copies"); 24.8 fixed point coordinates.

struct RasterCell
{
    int32_t x;                   // +0x00
    int32_t y;                   // +0x04
    int32_t cover;               // +0x08
    int32_t area;                // +0x0c
};

struct CellStorage
{
    uint8_t unk00[0x58];
};

void FUN_1424524a0(CellStorage* storage, RasterCell* cell);

class CellRasterizer
{
public:
    void FUN_1424530b0(int32_t x1, int32_t y1, int32_t x2, int32_t y2);
    void FUN_142452de0(int32_t ey, int32_t x1, int32_t y1, int32_t x2, int32_t y2);

    uint8_t     unk000[0x240];
    CellStorage storage;         // +0x240
    RasterCell  current;         // +0x298
    int32_t     minX;            // +0x2a8
    int32_t     minY;            // +0x2ac
    int32_t     maxX;            // +0x2b0
    int32_t     maxY;            // +0x2b4
};

void CellRasterizer::FUN_1424530b0(int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    int32_t dx = x2 - x1;
    int32_t dy = y2 - y1;
    int32_t ex1 = x1 >> 8;
    int32_t ey1 = y1 >> 8;
    int32_t ex2 = x2 >> 8;
    int32_t ey2 = y2 >> 8;
    int32_t fy1 = y1 & 0xff;
    int32_t fy2 = y2 & 0xff;
    int32_t x_to;
    int32_t p, rem, mod, lift, delta, first, incr;

    if (ex1 < minX) minX = ex1;
    if (ex1 > maxX) maxX = ex1;
    if (ey1 < minY) minY = ey1;
    if (ey1 > maxY) maxY = ey1;
    if (ex2 < minX) minX = ex2;
    if (ex2 > maxX) maxX = ex2;
    if (ey2 < minY) minY = ey2;
    if (ey2 > maxY) maxY = ey2;

    if ((current.x - (ex1)) | (current.y - ey1)) {

        if (current.cover | current.area)

            FUN_1424524a0(&storage, &current);

        current.x = ex1;

        current.y = ey1;

        current.cover = 0;

        current.area = 0;

    }

    if (ey1 == ey2) {
        FUN_142452de0(ey1, x1, fy1, x2, fy2);
        return;
    }

    incr = 1;
    if (dx == 0) {
        int32_t ex = x1 >> 8;
        int32_t two_fx = (x1 - (ex << 8)) << 1;
        int32_t area;

        first = 0x100;
        if (dy < 0) {
            first = 0;
            incr = -1;
        }

        delta = first - fy1;
        current.cover += delta;
        current.area += two_fx * delta;

        ey1 += incr;
        if ((current.x - (ex)) | (current.y - ey1)) {
            if (current.cover | current.area)
                FUN_1424524a0(&storage, &current);
            current.x = ex;
            current.y = ey1;
            current.cover = 0;
            current.area = 0;
        }

        delta = first + first - 0x100;
        area = two_fx * delta;
        while (ey1 != ey2) {
            current.cover = delta;
            current.area = area;
            ey1 += incr;
            if ((current.x - (ex)) | (current.y - ey1)) {
                if (current.cover | current.area)
                    FUN_1424524a0(&storage, &current);
                current.x = ex;
                current.y = ey1;
                current.cover = 0;
                current.area = 0;
            }
        }
        delta = fy2 - 0x100 + first;
        current.cover += delta;
        current.area += two_fx * delta;
        return;
    }

    p = (0x100 - fy1) * dx;
    first = 0x100;

    if (dy < 0) {
        p = fy1 * dx;
        first = 0;
        incr = -1;
        dy = -dy;
    }

    delta = p / dy;
    mod = p % dy;

    if (mod < 0) {
        delta--;
        mod += dy;
    }

    int32_t x_from = x1 + delta;
    FUN_142452de0(ey1, x1, fy1, x_from, first);

    ey1 += incr;
    if ((current.x - (x_from >> 8)) | (current.y - ey1)) {
        if (current.cover | current.area)
            FUN_1424524a0(&storage, &current);
        current.x = x_from >> 8;
        current.y = ey1;
        current.cover = 0;
        current.area = 0;
    }

    if (ey1 != ey2) {
        p = 0x100 * dx;
        lift = p / dy;
        rem = p % dy;

        if (rem < 0) {
            lift--;
            rem += dy;
        }
        mod -= dy;

        while (ey1 != ey2) {
            delta = lift;
            mod += rem;
            if (mod >= 0) {
                mod -= dy;
                delta++;
            }

            x_to = x_from + delta;
            FUN_142452de0(ey1, x_from, 0x100 - first, x_to, first);
            x_from = x_to;

            ey1 += incr;
            if ((current.x - (x_from >> 8)) | (current.y - ey1)) {
                if (current.cover | current.area)
                    FUN_1424524a0(&storage, &current);
                current.x = x_from >> 8;
                current.y = ey1;
                current.cover = 0;
                current.area = 0;
            }
        }
    }
    FUN_142452de0(ey1, x_from, 0x100 - first, x2, fy2);
}
}   // namespace f4m_1424530b0

// @f4 0x142453580
namespace f4m_142453580 {
struct Sub_142453580 { char pad[1]; };

struct Obj_142453580
{
    char pad0[0x240];
    Sub_142453580 sub;      // 0x240
    char pad1[0x298 - 0x241];
    uint32_t a;             // 0x298
    uint32_t b;             // 0x29c
    uint32_t c0;            // 0x2a0
    uint32_t c1;            // 0x2a4

    void FUN_142453580(uint32_t newA, uint32_t newB);
};

void FUN_1424524a0(Sub_142453580* sub, uint32_t* key);

void Obj_142453580::FUN_142453580(uint32_t newA, uint32_t newB)
{
    if ((a - newA) | (b - newB))
    {
        if (c0 | c1)
            FUN_1424524a0(&sub, &a);
        a = newA;
        b = newB;
        c0 = 0;
        c1 = 0;
    }
}
}   // namespace f4m_142453580

// @f4 0x142453600
namespace f4m_142453600 {
// src: PC_PDB_2019 0x142453600

namespace Scaleform
{
namespace Render
{

class Rasterizer
{
public:
    unsigned char m_unk00[0x3c];      // 0x00

private:
    void setGamma(int idx, float g);

public:
    unsigned char GammaLut[2][256];   // 0x3c
};

void Rasterizer::setGamma(int idx, float g)
{
    for (int i = 0; i < 256; ++i)
        GammaLut[idx][i] = (unsigned char)(powf(i / 255.0f, g) * 255.0f + 0.5f);
}

}
}
}   // namespace f4m_142453600

// @f4 0x142453750
namespace f4m_142453750 {
extern "C" int64_t FUN_142453d40(void* self, void* key, uint64_t mask);

struct FUN_142453750_Struct {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" void* FUN_142453750(FUN_142453750_Struct* self, void* key)
{
    uint64_t* table = reinterpret_cast<uint64_t*>(self->unk00);
    if (table != nullptr) {
        uint64_t mask = table[1] & *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(key) + 0x10);
        int64_t index = FUN_142453d40(self, key, mask);
        if (index >= 0) {
            uint64_t offset = static_cast<uint64_t>(index) * 5 + 3;
            return reinterpret_cast<uint8_t*>(table) + offset * 8;
        }
    }
    return nullptr;
}
}   // namespace f4m_142453750

// @f4 0x142453790
namespace f4m_142453790 {
extern "C" int64_t FUN_142453d40(void* self, void* key, uint64_t mask);

struct FUN_142453750_Struct {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" void* FUN_142453790(FUN_142453750_Struct* self, void* key)
{
    uint64_t* table = reinterpret_cast<uint64_t*>(self->unk00);
    if (table != nullptr) {
        uint64_t mask = table[1] & *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(key) + 0x10);
        int64_t index = FUN_142453d40(self, key, mask);
        if (index >= 0) {
            uint64_t offset = static_cast<uint64_t>(index) * 5 + 3;
            return reinterpret_cast<uint8_t*>(table) + offset * 8;
        }
    }
    return nullptr;
}
}   // namespace f4m_142453790

// @f4 0x1424537d0
namespace f4m_1424537d0 {
// A vtable block; the callback, its base and the allocator all use one.
struct VTable {
    void* entries[16];
};
extern const VTable DAT_143029ea0;
extern const VTable DAT_143029e80;

// The allocator singleton.  Its vtable slot at +0x60 releases a heap block.
struct Allocator {
    VTable* vtable;
};
extern Allocator* DAT_146577eb0;

// One lexer token of the parsing context.
struct ParseToken {
    int32_t id;
    int32_t pad;
    const void* text;
    int64_t value;
};

// The collected list of 24-byte entries.
struct ParseList {
    void* data;
    int64_t count;
    int64_t capacity;
    bool started;
    bool closed;
    int32_t pad;
    void* firstKey;
    void* secondKey;
};

// The context the tokenizer fills in.
struct ParseContext {
    ParseToken current;
    ParseToken pending;
    ParseList items;
};

// The callback the tokenizer reports through.
struct ParseCallback {
    const VTable* vtable;
    void* owner;
    void* sink;
    void* extra0;
    void* extra1;
    void* extra2;
};

bool FUN_142456600(ParseContext* context, const uint16_t* text, uint32_t length, ParseCallback* callback, void** sink);

bool FUN_1424537d0(void* owner, const uint16_t* text, uint32_t length)
{
    ParseContext context;
    ParseCallback callback;

    context.current.id = 11;
    callback.owner = owner;
    callback.sink = 0;
    context.current.text = 0;
    context.current.value = 0;
    context.pending.id = 11;
    callback.extra0 = 0;
    callback.extra1 = 0;
    memset(&context.pending.text, 0,
        offsetof(ParseContext, items.started) - offsetof(ParseContext, pending.text));
    context.items.started = false;
    context.items.closed = false;
    callback.vtable = &DAT_143029ea0;

    bool ok = FUN_142456600(&context, text, length, &callback, &callback.sink);

    callback.vtable = &DAT_143029e80;
    if (callback.sink) {
        VTable* vtable = DAT_146577eb0->vtable;
        ((void (*)(Allocator*, void*))vtable->entries[12])(DAT_146577eb0, callback.sink);
    }
    if (context.items.data) {
        VTable* vtable = DAT_146577eb0->vtable;
        ((void (*)(Allocator*, void*))vtable->entries[12])(DAT_146577eb0, context.items.data);
    }
    return ok;
}
}   // namespace f4m_1424537d0

// @f4 0x1424539e0
namespace f4m_1424539e0 {
extern "C" {
void __fastcall FUN_142454740(void* self, void* pmemAddr);
void* __fastcall FUN_142124880(void* dst, const void* src);
void* __fastcall FUN_142123730(void* dst, const void* src);
void* __fastcall FUN_142454120(void* dst, const void* src);
}

namespace Scaleform {

struct Str_1424539e0 {
    void* pNode;
};

struct Key_1424539e0 {
    uint32_t Kind;
    Str_1424539e0 Str;
    size_t Hash;
    void Construct(const Key_1424539e0& o) {
        Kind = o.Kind;
        FUN_142124880(&Str, &o.Str);
        Hash = o.Hash;
    }
    void operator=(const Key_1424539e0& o) {
        Kind = o.Kind;
        FUN_142123730(&Str, &o.Str);
        Hash = o.Hash;
    }
};

struct HashNode_1424539e0 {
    Key_1424539e0 First;
    void* Second;
    void Construct(const HashNode_1424539e0& k) {
        First.Construct(k.First);
        Second = k.Second;
    }
    void operator=(const HashNode_1424539e0& k) {
        First = k.First;
        Second = k.Second;
    }
};

struct Entry_1424539e0 {
    intptr_t NextInChain;
    HashNode_1424539e0 Value;
    Entry_1424539e0(const Entry_1424539e0& o) {
        FUN_142454120(this, &o);
    }
    void SetValue(const HashNode_1424539e0& k) { Value = k; }
};

struct TableType_1424539e0 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_1424539e0 Entries[1];
};

struct HashSetBase_1424539e0 {
    TableType_1424539e0* pTable;
    Entry_1424539e0& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode_1424539e0& key, size_t hashValue);
};

// Inserts a string-keyed entry into the coalesced hash set.
// src: PC_PDB_2019 0x1424539e0
void HashSetBase_1424539e0::add(void* pmemAddr, const HashNode_1424539e0& key, size_t hashValue) {
    FUN_142454740(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_1424539e0* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.Construct(key);
        return;
    }
    size_t blankIndex = hashValue;
    do {
        blankIndex = (blankIndex + 1) & pTable->SizeMask;
    } while (E(blankIndex).NextInChain != -2);
    Entry_1424539e0* pblank = &E(blankIndex);
    size_t naturalIndex = pe->Value.First.Hash & pTable->SizeMask;
    if (naturalIndex == hashValue) {
        new (pblank) Entry_1424539e0(*pe);
        pe->SetValue(key);
        pe->NextInChain = (intptr_t)blankIndex;
    } else {
        Entry_1424539e0* pprev = &E(naturalIndex);
        while (pprev->NextInChain != (intptr_t)hashValue) {
            pprev = &E(pprev->NextInChain);
        }
        new (pblank) Entry_1424539e0(*pe);
        pprev->NextInChain = (intptr_t)blankIndex;
        pe->SetValue(key);
        pe->NextInChain = -1;
    }
}

} // namespace Scaleform
}   // namespace f4m_1424539e0

// @f4 0x142453b60
namespace f4m_142453b60 {
extern "C" {
void __fastcall FUN_1424571f0(void* self, void* pmemAddr, size_t newSize);
void* __fastcall FUN_142124880(void* dst, const void* src);
void* __fastcall FUN_142123730(void* dst, const void* src);
void* __fastcall FUN_142454120(void* dst, const void* src);
}

namespace Scaleform {

struct Str_142453b60 {
    void* pNode;
};

struct Key_142453b60 {
    uint32_t Kind;
    Str_142453b60 Str;
    size_t Hash;
    void Construct(const Key_142453b60& o) {
        Kind = o.Kind;
        FUN_142124880(&Str, &o.Str);
        Hash = o.Hash;
    }
    void operator=(const Key_142453b60& o) {
        Kind = o.Kind;
        FUN_142123730(&Str, &o.Str);
        Hash = o.Hash;
    }
};

struct NodeRef_142453b60 {
    const Key_142453b60* pFirst;
    void* const* pSecond;
};
struct HashNode_142453b60 {
    Key_142453b60 First;
    void* Second;
    void Construct(const NodeRef_142453b60& k) {
        First.Construct(*k.pFirst);
        Second = *k.pSecond;
    }
    void operator=(const NodeRef_142453b60& k) {
        First = *k.pFirst;
        Second = *k.pSecond;
    }
};

struct Entry_142453b60 {
    intptr_t NextInChain;
    HashNode_142453b60 Value;
    Entry_142453b60(const Entry_142453b60& o) {
        FUN_142454120(this, &o);
    }
    void SetValue(const NodeRef_142453b60& k) { Value = k; }
};

struct TableType_142453b60 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_142453b60 Entries[1];
};

struct HashSetBase_142453b60 {
    TableType_142453b60* pTable;
    Entry_142453b60& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef_142453b60& key, size_t hashValue);
};

// Inserts a string-keyed entry into the coalesced hash set.
// src: PC_PDB_2019 0x142453b60
void HashSetBase_142453b60::add(void* pmemAddr, const NodeRef_142453b60& key, size_t hashValue) {
    if (pTable == 0) {
        FUN_1424571f0(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_1424571f0(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_142453b60* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.Construct(key);
        return;
    }
    size_t blankIndex = hashValue;
    do {
        blankIndex = (blankIndex + 1) & pTable->SizeMask;
    } while (E(blankIndex).NextInChain != -2);
    Entry_142453b60* pblank = &E(blankIndex);
    size_t naturalIndex = pe->Value.First.Hash & pTable->SizeMask;
    if (naturalIndex == hashValue) {
        new (pblank) Entry_142453b60(*pe);
        pe->SetValue(key);
        pe->NextInChain = (intptr_t)blankIndex;
    } else {
        Entry_142453b60* pprev = &E(naturalIndex);
        while (pprev->NextInChain != (intptr_t)hashValue) {
            pprev = &E(pprev->NextInChain);
        }
        new (pblank) Entry_142453b60(*pe);
        pprev->NextInChain = (intptr_t)blankIndex;
        pe->SetValue(key);
        pe->NextInChain = -1;
    }
}

} // namespace Scaleform
}   // namespace f4m_142453b60

// @f4 0x142453d40
namespace f4m_142453d40 {
namespace Scaleform
{

class String
{
public:
    struct DataDesc
    {
        size_t Size;
        long RefCount;
        char Data[1];
    };

    const DataDesc* GetData() const
    {
        return reinterpret_cast<const DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

    const char* ToCStr() const { return GetData()->Data; }

    bool operator==(const String& other) const
    {
        return strcmp(ToCStr(), other.ToCStr()) == 0;
    }

private:
    uintptr_t HeapTypeBits;
};

class StringLH : public String
{
};

namespace Render
{
namespace Text
{
class Style;
}
}

namespace GFx
{
namespace Text
{
class StyleKey
{
public:
    bool operator==(const StyleKey& other) const
    {
        return Type == other.Type && Value == other.Value;
    }

    unsigned int Type;
    StringLH Value;
    unsigned __int64 HashValue;
};

template <class Key>
struct StyleHashFunc
{
    size_t operator()(const Key& key) const { return key.HashValue; }
};
}
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    size_t GetCachedHash(size_t mask) const { return Hash()(Value) & mask; }

    intptr_t NextInChain;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef HashNode<GFx::Text::StyleKey, Render::Text::Style*, GFx::Text::StyleHashFunc<GFx::Text::StyleKey> > StyleNode;
typedef HashsetNodeEntry<StyleNode, StyleNode::NodeHashF> StyleEntry;
typedef HashSetBase<StyleNode, StyleNode::NodeHashF, StyleNode::NodeAltHashF,
                    AllocatorLH<GFx::Text::StyleKey, 325>, StyleEntry> StyleHashSet;

// src: PC_PDB_2019 0x142453d40
template <>
template <>
intptr_t StyleHashSet::findIndexCore<GFx::Text::StyleKey>(const GFx::Text::StyleKey& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const StyleEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != StyleEntry::Empty && entry->GetCachedHash(table->SizeMask) == hashValue)
    {
        for (;;)
        {
            if (entry->GetCachedHash(table->SizeMask) == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == StyleEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return StyleEntry::EndOfChain;
}
}
}   // namespace f4m_142453d40

// @f4 0x142453fe0
namespace f4m_142453fe0 {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Arg1 k8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};

void FUN_142124880(void*, void*);

Object* FUN_142453fe0(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	FUN_142124880(&apThis->k8, &apArg1->k8);
	apThis->u10 = apArg1->u10;
	apThis->u18 = apArg1->u18;
	return apThis;
}
}   // namespace f4m_142453fe0
