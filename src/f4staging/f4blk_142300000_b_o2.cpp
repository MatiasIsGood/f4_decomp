// src/f4staging/f4blk_142300000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <stdlib.h>

// @f4 0x14230b020
namespace f4m_14230b020 {
extern const float DAT_142c57bbc;  // 1024.0f

// Glyph table reader embedded in the font at +0x60.
struct GlyphTable {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t glyphCount;  // +0x18
    uint32_t unk1C;
    float FUN_14230ae10(uint32_t glyphIndex);
};

// Font with an embedded glyph table and a units-per-em value at +0xa4.
class GlyphFont {
public:
    virtual ~GlyphFont();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual float GetDefaultAdvance(uint32_t glyphIndex);  // slot 22

    GlyphTable& GetGlyphTable() { return *reinterpret_cast<GlyphTable*>(reinterpret_cast<uint8_t*>(this) + 0x60); }
    uint32_t GetUnitsPerEm() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0xa4); }

    float FUN_14230b020(uint32_t glyphIndex);
};

// Advance of a glyph scaled to 1024 units per em; falls back to the default for unknown glyphs.
float GlyphFont::FUN_14230b020(uint32_t glyphIndex) {
    if ((glyphIndex & 0xFFFF) != 0xFFFF && glyphIndex < GetGlyphTable().glyphCount) {
        uint32_t unitsPerEm = GetUnitsPerEm();
        return GetGlyphTable().FUN_14230ae10(glyphIndex) * DAT_142c57bbc / static_cast<float>(unitsPerEm);
    }
    return GetDefaultAdvance(glyphIndex);
}
}   // namespace f4m_14230b020

// @f4 0x14230b070
namespace f4m_14230b070 {
namespace Scaleform { namespace GFx {
struct PagedBytes { char unk00[0x20]; unsigned char** ppPages; };
struct PathDataDecoder { PagedBytes* pData; };
struct CompactedFont
{
    char unk00[0x10];
    PathDataDecoder Decoder;
    unsigned int NumGlyphs;
    unsigned int GlyphInfoTablePos;
    int FUN_14230b070(unsigned short code) const;
};
// src: PC_PDB_2019 0x14230b070
int CompactedFont::FUN_14230b070(unsigned short code) const
{
    int hi = NumGlyphs - 1;
    int lo = 0;
    while (lo <= hi)
    {
        int mid = (lo + hi) / 2;
        unsigned char** pages = Decoder.pData->ppPages;
        unsigned int base = GlyphInfoTablePos;
        unsigned long long idx = base + mid * 8;
        unsigned long long idx1 = (unsigned int)(idx + 1);
        unsigned int c = (pages[idx1 >> 12][idx1 & 0xfff] << 8) | pages[idx >> 12][idx & 0xfff];
        if (c == code)
            return mid;
        if (code < c)
            hi = mid - 1;
        else
            lo = mid + 1;
    }
    return -1;
}
}}
}   // namespace f4m_14230b070

// @f4 0x14230b130
namespace f4m_14230b130 {
// The bytes a table lives in.
struct ByteBlob {
    const uint8_t* bytes;
};

// A sorted table of eight-byte entries inside a blob; each entry starts with a 16-bit key.
struct SortedTable {
    uint32_t ReadKey(uint32_t position) const throw()
    {
        return blob->bytes[position] | (blob->bytes[position + 1] << 8);
    }

    int32_t FUN_14230b130(uint16_t key) const throw();

    uint64_t unk00;
    uint64_t unk08;
    ByteBlob* blob;
    int32_t count;
    uint32_t offset;
};

// Binary search for the entry with the given key; returns its index, or -1 when there is none.
int32_t SortedTable::FUN_14230b130(uint16_t key) const throw()
{
    int32_t high = count - 1;
    int32_t low = 0;
    while (low <= high) {
        int32_t middle = (high + low) / 2;
        uint32_t found = ReadKey(offset + middle * 8);
        if (found == key) {
            return middle;
        }
        if (key < found) {
            high = middle - 1;
        } else {
            low = middle + 1;
        }
    }
    return -1;
}
}   // namespace f4m_14230b130

// @f4 0x14230b1b0
namespace f4m_14230b1b0 {
// Scaleform::GFx::FontData::GetGlyphIndex: looks a character code up in the code-to-glyph table (-1 if absent).
// src: symbol map (?GetGlyphIndex@FontData@GFx@Scaleform@@UEAAHG@Z)

namespace Scaleform
{
namespace GFx
{

// Identity hash set of UInt16 -> UInt16 pairs (Scaleform HashSetBase layout).
struct CodeHashNode14230b1b0
{
    bool operator==(const unsigned short& key) const { return First == key; }
    size_t GetHash() const { return First; }

    unsigned short First;
    unsigned short Second;
};

struct CodeHashEntry14230b1b0
{
    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t maskValue) const { return Value.GetHash() & maskValue; }

    intptr_t NextInChain;
    CodeHashNode14230b1b0 Value;
    uint32_t pad0c;
};

struct CodeHashTable14230b1b0
{
    size_t EntryCount;
    size_t SizeMask;
};

struct CodeHash14230b1b0
{
    const CodeHashEntry14230b1b0& E(size_t index) const
    {
        return ((const CodeHashEntry14230b1b0*)(pTable + 1))[index];
    }

    template <class K>
    intptr_t findIndexCore(const K& key, size_t hashValue) const
    {
        size_t index = hashValue;
        const CodeHashEntry14230b1b0* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        for (;;)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                return index;

            index = e->NextInChain;
            if (index == (size_t)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

    template <class K>
    intptr_t findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        size_t hashValue = (size_t)key & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    const CodeHashNode14230b1b0* Get(const K& key) const
    {
        intptr_t index = findIndex(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

    CodeHashTable14230b1b0* pTable;
};

class FontData
{
public:
    virtual int GetGlyphIndex(unsigned short code);

    uint8_t unk08[0x60 - 0x08];
    CodeHash14230b1b0 CodeTable;
};

int FontData::GetGlyphIndex(unsigned short code)
{
    const CodeHashNode14230b1b0* pnode = CodeTable.Get(code);
    if (pnode)
        return pnode->Second;
    return -1;
}

}
}
}   // namespace f4m_14230b1b0

// @f4 0x14230b240
namespace f4m_14230b240 {
// FUN_14230b240: calls virtual function 2 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230b240 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object_14230b240 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230b240* inner;  // 38

    void FUN_14230b240();
};

void Object_14230b240::FUN_14230b240()
{
    inner->Unk02();
}
}   // namespace f4m_14230b240

// @f4 0x14230b250
namespace f4m_14230b250 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void FUN_14230b130(void*);

void FUN_14230b250(Object* apArg1)
{
    FUN_14230b130(&apArg1->m50);
}
}   // namespace f4m_14230b250

// @f4 0x14230b260
namespace f4m_14230b260 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

void FUN_14230b070(void*);

void FUN_14230b260(Object* apArg1)
{
    FUN_14230b070(&apArg1->m60);
}
}   // namespace f4m_14230b260

// @f4 0x14230b270
namespace f4m_14230b270 {
// Always false (a trivial override).
bool FUN_14230b270()
{
    return false;
}
}   // namespace f4m_14230b270

// @f4 0x14230b280
namespace f4m_14230b280 {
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
    virtual void target();
};
struct Obj {
    char m_pad[0x38];
    Base* m_obj;
};

void FUN_14230b280(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14230b280

// @f4 0x14230b3f0
namespace f4m_14230b3f0 {
// Reports that no special handling is requested.
int FUN_14230b3f0()
{
    return 0;
}
}   // namespace f4m_14230b3f0

// @f4 0x14230b400
namespace f4m_14230b400 {
struct Object_14230b400
{
    uint8_t unk00[0x50];
    uint32_t value; // 0x50
};

// Returns the 32-bit field at offset 0x50.
uint32_t FUN_14230b400(const Object_14230b400* object)
{
    return object->value;
}
}   // namespace f4m_14230b400

// @f4 0x14230b410
namespace f4m_14230b410 {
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
    virtual void a17();
    virtual void target();
};
struct Obj {
    char m_pad[0x38];
    Base* m_obj;
};

void FUN_14230b410(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14230b410

// @f4 0x14230b420
namespace f4m_14230b420 {
struct Record_14230b420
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
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
};
int FUN_14230b420(const Record_14230b420* record)
{
    return record->unk68;
}
}   // namespace f4m_14230b420

// @f4 0x14230b430
namespace f4m_14230b430 {
struct Obj {
    char m_pad[0xb8];
    int m_value;
};

int FUN_14230b430(Obj* self) { return self->m_value; }
}   // namespace f4m_14230b430

// @f4 0x14230b610
namespace f4m_14230b610 {
// One 12-byte array entry.
// src: reasoned name
struct ValueEntry
{
    int m_iField0;            // +0x00
    int m_iField4;            // +0x04
    unsigned short m_usField8; // +0x08
    char padA[0x02];
};

struct ValueObject;

// The virtual slots this function uses.
// src: reasoned name
struct ValueVtable
{
    char pad0[0x18];
    float (*m_pGetDefault)(ValueObject* aSelf);  // +0x18
    char pad20[0xa8 - 0x20];
    float (*m_pGetSpecial)(ValueObject* aSelf);  // +0xA8
};

// The object the value is read from.
// src: reasoned name
struct ValueObject
{
    ValueVtable* m_pVtable;     // +0x00
    char pad8[0x60];
    ValueEntry* m_pEntries;     // +0x68
    unsigned long long m_uiCount; // +0x70
};

// The divisor applied to the raw value.
// src: data in the executable
extern "C" float DAT_142c5b754;

// Returns the scaled value for the index, or the object's default.
// src: reasoned name
float FUN_14230b610(ValueObject* self, unsigned int aIndex)
{
    if ((aIndex & 0xFFFF) == 0xFFFF)
        return self->m_pVtable->m_pGetSpecial(self);

    if ((unsigned long long)aIndex < self->m_uiCount)
    {
        float value = (float)self->m_pEntries[aIndex].m_usField8 / DAT_142c5b754;
        if (value != 0.0f)
            return value;
    }

    return self->m_pVtable->m_pGetDefault(self);
}
}   // namespace f4m_14230b610

// @f4 0x14230b660
namespace f4m_14230b660 {
// FUN_14230b660: calls virtual function 5 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230b660 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();  // 28
};

struct Object_14230b660 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230b660* inner;  // 38

    void FUN_14230b660();
};

void Object_14230b660::FUN_14230b660()
{
    inner->Unk05();
}
}   // namespace f4m_14230b660

// @f4 0x14230b670
namespace f4m_14230b670 {
extern const float DAT_142c57bbc;

struct Track_14230b670
{
    float FUN_14230b560(uint16_t index);
};

class Owner_14230b670
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual float V21();

    float FUN_14230b670(uint32_t index);

    char pad08[0x50 - 8];
    Track_14230b670 track;             // 0x50
    char pad51[0x94 - 0x51];
    uint32_t count;                    // 0x94
};

float Owner_14230b670::FUN_14230b670(uint32_t index)
{
    if ((index & 0xffff) == 0xffff)
        return V21();
    uint32_t n = count;
    return track.FUN_14230b560(index) * DAT_142c57bbc / (float)n;
}
}   // namespace f4m_14230b670

// @f4 0x14230b6c0
namespace f4m_14230b6c0 {
extern float DAT_142c57bbc;

struct Table_14230b6c0
{
    float FUN_14230b440(uint32_t index);
};

class Object_14230b6c0
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20();
    virtual float Fallback(uint32_t index);

    char pad08[0x60 - 0x8];
    Table_14230b6c0 table;          // 0x60
    char pad61[0x78 - 0x61];
    uint32_t count;                 // 0x78
    char pad7c[0xa4 - 0x7c];
    uint32_t divisor;               // 0xa4

    float FUN_14230b6c0(uint32_t index);
};

float Object_14230b6c0::FUN_14230b6c0(uint32_t index)
{
    if ((index & 0xffff) == 0xffff || index >= count)
        return Fallback(index);
    int64_t d = divisor;
    return table.FUN_14230b440(index) * DAT_142c57bbc / (float)d;
}
}   // namespace f4m_14230b6c0

// @f4 0x14230b7f0
namespace f4m_14230b7f0 {
uint64_t FUN_142124630(uint64_t, uint64_t, uint32_t);

uint64_t FUN_14230b7f0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>((value1 & 0xfffffffffffffffcULL));
    const uint64_t callResult1 = FUN_142124630(((value1 & 0xfffffffffffffffcULL) + 12), (value2 & 0x7fffffffffffffffULL), 0x1505);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return (((static_cast<uint64_t>(value5) ^ (value4 >> 7)) ^ value6) ^ callResult1);
}
}   // namespace f4m_14230b7f0

// @f4 0x14230b840
namespace f4m_14230b840 {
// A string reached through a tagged pointer: the low two bits of the pointer
// are flags, the leading word holds the length (its top bit is a flag), and
// the characters begin at offset 0x0c.
struct TaggedInlineString {
    uint64_t length;      // +0x00
    uint8_t  reserved[4]; // +0x08
    char     text[1];     // +0x0c
};

// The record whose fields are folded together with the string hash.
struct HashRecord {
    uint8_t             unused[0x10]; // +0x00
    uint64_t            salt;         // +0x10
    TaggedInlineString* name;         // +0x18
    uint32_t            tag;          // +0x20
};

// Case-insensitive djb2-style hash over a byte string.
extern uint64_t FUN_142124630(const char* text, uint64_t length, uint64_t seed);

uint64_t FUN_14230b840(void* context, const HashRecord* record)
{
    TaggedInlineString* name =
        (TaggedInlineString*)((uintptr_t)record->name & ~(uintptr_t)3);
    uint64_t length = name->length & 0x7fffffffffffffffULL;
    uint64_t hash = FUN_142124630(name->text, length, 0x1505ULL);
    uint64_t salt = record->salt;
    return hash ^ salt ^ (salt >> 7) ^ (uint64_t)record->tag;
}
}   // namespace f4m_14230b840

// @f4 0x14230baf0
namespace f4m_14230baf0 {
// src: PC_PDB_2019 0x14230baf0
// Looks the character pair up in the font's kerning table; pairs without an entry
// need no adjustment.

namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;
    typedef unsigned char UByte;
    typedef unsigned short UInt16;

    template <class C>
    class FixedSizeHash
    {
    public:
        static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
        {
            const UByte* data = static_cast<const UByte*>(data_in);
            UPInt h = seed;
            while (size > 0)
            {
                size--;
                h = (h << 16) + (h << 6) - h + static_cast<UPInt>(data[size]);
            }
            return h;
        }

        UPInt operator()(const C& data) const { return SDBM_Hash(&data, sizeof(C)); }
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        C First;
        U Second;
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const
        {
            (void)maskValue;
            return HashValue;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        template <class K>
        const C* Get(const K& key) const
        {
            SPInt index = findIndex(key);
            if (index >= 0)
                return &E(index).Value;
            return 0;
        }

        template <class K>
        SPInt findIndex(const K& key) const
        {
            if (pTable == 0)
                return -1;
            UPInt hashValue = HashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class K>
        SPInt findIndexCore(const K& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const Entry* e = &E(index);
            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;
            for (;;)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value.First == key)
                    return index;
                index = e->NextInChain;
                if (index == static_cast<UPInt>(-1))
                    break;
                e = &E(index);
            }
            return -1;
        }

        const Entry& E(UPInt index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

        TableType* pTable;
    };

    namespace GFx
    {
        class FontData
        {
        public:
            struct KerningPair
            {
                UInt16 Char1;
                UInt16 Char2;

                bool operator==(const KerningPair& other) const { return Char1 == other.Char1 && Char2 == other.Char2; }
            };

            typedef HashNode<KerningPair, float, FixedSizeHash<KerningPair> > KerningNode;
            typedef HashSetBase<KerningNode, FixedSizeHash<KerningPair>,
                                HashsetCachedNodeEntry<KerningNode, FixedSizeHash<KerningPair> > >
                KerningHash;

            virtual float GetKerningAdjustment(unsigned int LastCode, unsigned int code) const;

            uint8_t fontBase[0x80 - 8];
            KerningHash KerningPairs;
        };

        float FontData::GetKerningAdjustment(unsigned int LastCode, unsigned int code) const
        {
            KerningPair k;
            k.Char1 = static_cast<UInt16>(LastCode);
            k.Char2 = static_cast<UInt16>(code);
            const KerningNode* node = KerningPairs.Get(k);
            if (node)
                return node->Second;
            return 0;
        }
    }
}
}   // namespace f4m_14230baf0

// @f4 0x14230bbc0
namespace f4m_14230bbc0 {
// FUN_14230bbc0: calls virtual function 4 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230bbc0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();  // 20
};

struct Object_14230bbc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230bbc0* inner;  // 38

    void FUN_14230bbc0();
};

void Object_14230bbc0::FUN_14230bbc0()
{
    inner->Unk04();
}
}   // namespace f4m_14230bbc0

// @f4 0x14230bbd0
namespace f4m_14230bbd0 {
struct MeterOwner_14230bbd0 {
    uint8_t unk00[0x50];
    uint8_t body[0x44];
    uint32_t divisor;
};

float FUN_14230ba10(void* self, float value);

float FUN_14230bbd0(MeterOwner_14230bbd0* self, float value)
{
    float scaled = FUN_14230ba10(&self->body, value);
    int64_t divisor = self->divisor;
    return scaled * 1024.0f / (float)divisor;
}
}   // namespace f4m_14230bbd0

// @f4 0x14230bc10
namespace f4m_14230bc10 {
float FUN_14230b8c0(uint64_t);

float FUN_14230bc10(uint64_t arg1)
{
    const float callResult131 = FUN_14230b8c0((arg1 + 0x60));
    const uint32_t value181 = *reinterpret_cast<const uint32_t*>(arg1 + 0xa4);
    const float value271 = 1024.0f;
    return ((callResult131 * value271) / static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value181))));
}
}   // namespace f4m_14230bc10

// @f4 0x14230bc50
namespace f4m_14230bc50 {
struct Object;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
};

void FUN_142127090(unsigned __int64, void*);

unsigned __int64 FUN_14230bc50(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_142127090(auiArg1, &apThis->k28);
	return auiArg1;
}
}   // namespace f4m_14230bc50

// @f4 0x14230bc70
namespace f4m_14230bc70 {
// Returns zero.
int FUN_14230bc70() { return 0; }
}   // namespace f4m_14230bc70

// @f4 0x14230bc80
namespace f4m_14230bc80 {
struct Obj {
    char m_pad[0x50];
    float m_value;
};

float FUN_14230bc80(Obj* self) { return self->m_value; }
}   // namespace f4m_14230bc80

// @f4 0x14230bc90
namespace f4m_14230bc90 {
struct Record_14230bc90
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
};
int FUN_14230bc90(const Record_14230bc90* record)
{
    return record->unk14;
}
}   // namespace f4m_14230bc90

// @f4 0x14230bca0
namespace f4m_14230bca0 {
struct Record_14230bca0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
};
int FUN_14230bca0(const Record_14230bca0* record)
{
    return record->unk14;
}
}   // namespace f4m_14230bca0

// @f4 0x14230bcb0
namespace f4m_14230bcb0 {
struct Object_14230bcb0
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t FUN_14230bcb0(const Object_14230bcb0* object)
{
    return object->value;
}
}   // namespace f4m_14230bcb0

// @f4 0x14230bcc0
namespace f4m_14230bcc0 {
struct Record_14230bcc0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int FUN_14230bcc0(const Record_14230bcc0* record)
{
    return record->unk18;
}
}   // namespace f4m_14230bcc0

// @f4 0x14230bcd0
namespace f4m_14230bcd0 {
// FUN_14230bcd0: returns the pointer field at offset 0x28.
// src: reasoned name from the field access shape.
struct Unk14230bcd0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* FUN_14230bcd0(Unk14230bcd0* self) {
    return self->value28;
}
}   // namespace f4m_14230bcd0

// @f4 0x14230bce0
namespace f4m_14230bce0 {
// FUN_14230bce0: returns the pointer field at offset 0x28.
// src: reasoned name from the field access shape.
struct Unk14230bce0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* FUN_14230bce0(Unk14230bce0* self) {
    return self->value28;
}
}   // namespace f4m_14230bce0

// @f4 0x14230bcf0
namespace f4m_14230bcf0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    void* unk38;
};

void* FUN_14230bcf0(C* self)
{
    return self->unk38;
}
}   // namespace f4m_14230bcf0

// @f4 0x14230bd00
namespace f4m_14230bd00 {
// FUN_14230bd00: calls virtual function 1 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230bd00 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_14230bd00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230bd00* inner;  // 38

    void FUN_14230bd00();
};

void Object_14230bd00::FUN_14230bd00()
{
    inner->Unk01();
}
}   // namespace f4m_14230bd00

// @f4 0x14230bd10
namespace f4m_14230bd10 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    void* unk78;
};

void* FUN_14230bd10(C* self)
{
    return self->unk78;
}
}   // namespace f4m_14230bd10

// @f4 0x14230bd20
namespace f4m_14230bd20 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* FUN_14230bd20(Obj* self) { return self->m_value; }
}   // namespace f4m_14230bd20

// @f4 0x14230bd30
namespace f4m_14230bd30 {
float FUN_14230bd30()
{
    return 1024.0f;
}
}   // namespace f4m_14230bd30

// @f4 0x14230bd40
namespace f4m_14230bd40 {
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
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void target();
};
struct Obj {
    char m_pad[0x38];
    Base* m_obj;
};

void FUN_14230bd40(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14230bd40

// @f4 0x14230bd50
namespace f4m_14230bd50 {
float FUN_14230bd50()
{
    return 512.0f;
}
}   // namespace f4m_14230bd50

// @f4 0x14230bd60
namespace f4m_14230bd60 {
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
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void target();
};
struct Obj {
    char m_pad[0x38];
    Base* m_obj;
};

void FUN_14230bd60(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14230bd60

// @f4 0x14230bd70
namespace f4m_14230bd70 {
struct Record_14230bd70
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
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
};
int FUN_14230bd70(const Record_14230bd70* record)
{
    return record->unk44;
}
}   // namespace f4m_14230bd70

// @f4 0x14230bd80
namespace f4m_14230bd80 {
struct Record_14230bd80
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
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
};
int FUN_14230bd80(const Record_14230bd80* record)
{
    return record->unk44;
}
}   // namespace f4m_14230bd80

// @f4 0x14230bd90
namespace f4m_14230bd90 {
struct Object_14230bd90
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t FUN_14230bd90(const Object_14230bd90* object)
{
    return object->value;
}
}   // namespace f4m_14230bd90

// @f4 0x14230bda0
namespace f4m_14230bda0 {
struct Record_14230bda0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int FUN_14230bda0(const Record_14230bda0* record)
{
    return record->unk10;
}
}   // namespace f4m_14230bda0

// @f4 0x14230bdb0
namespace f4m_14230bdb0 {
struct Record_14230bdb0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int FUN_14230bdb0(const Record_14230bdb0* record)
{
    return record->unk18;
}
}   // namespace f4m_14230bdb0

// @f4 0x14230bdc0
namespace f4m_14230bdc0 {
struct Record_14230bdc0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int FUN_14230bdc0(const Record_14230bdc0* record)
{
    return record->unk18;
}
}   // namespace f4m_14230bdc0

// @f4 0x14230bdd0
namespace f4m_14230bdd0 {
// FUN_14230bdd0: returns the entry at the index, or null when the index is out of range.

struct IndexedEntries
{
    void* FUN_14230bdd0(unsigned int a_index) const;

    unsigned char pad00[0x48];
    void** entries;
    unsigned long long count;
};

void* IndexedEntries::FUN_14230bdd0(unsigned int a_index) const
{
    if (a_index < count) {
        return entries[a_index];
    }
    return 0;
}
}   // namespace f4m_14230bdd0

// @f4 0x14230bdf0
namespace f4m_14230bdf0 {
// FUN_14230bdf0: calls virtual function 14 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230bdf0 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();  // 70
};

struct Object_14230bdf0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230bdf0* inner;  // 38

    void FUN_14230bdf0();
};

void Object_14230bdf0::FUN_14230bdf0()
{
    inner->Unk0E();
}
}   // namespace f4m_14230bdf0

// @f4 0x14230be00
namespace f4m_14230be00 {
// Reports that no special handling is requested.
int FUN_14230be00()
{
    return 0;
}
}   // namespace f4m_14230be00

// @f4 0x14230be10
namespace f4m_14230be10 {
// Returns zero.
int FUN_14230be10() { return 0; }
}   // namespace f4m_14230be10

// @f4 0x14230be20
namespace f4m_14230be20 {
struct Object_14230be20
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_14230be20(const Object_14230be20* object)
{
    return object->value;
}
}   // namespace f4m_14230be20

// @f4 0x14230be30
namespace f4m_14230be30 {
__int64 FUN_14230be30(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14230be30

// @f4 0x14230be40
namespace f4m_14230be40 {
__int64 FUN_14230be40(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14230be40

// @f4 0x14230be50
namespace f4m_14230be50 {
int FUN_14230be50(void* self) { return 512; }
}   // namespace f4m_14230be50

// @f4 0x14230be60
namespace f4m_14230be60 {
struct C {
    long long unk00;
    void* unk08;
};

void* FUN_14230be60(C* self)
{
    return self->unk08;
}
}   // namespace f4m_14230be60

// @f4 0x14230be70
namespace f4m_14230be70 {
struct C {
    long long unk00;
    void* unk08;
};

void* FUN_14230be70(C* self)
{
    return self->unk08;
}
}   // namespace f4m_14230be70

// @f4 0x14230be80
namespace f4m_14230be80 {
// FUN_14230be80: getter at offset 0x8 (src: reasoned from mov rax,[rcx+0x8]; ret).
struct Self14230be80 {
    long long unk00;
    long long value;
};

long long FUN_14230be80(Self14230be80* self)
{
    return self->value;
}
}   // namespace f4m_14230be80

// @f4 0x14230be90
namespace f4m_14230be90 {
// Stand-in for a class whose member at offset 8 is a pointer.
class Class_14230be90 {
public:
    unsigned __int64 unk00;
    void *unk08;

    void *FUN_14230be90();
};

// Returns the pointer member at offset 8.
void *Class_14230be90::FUN_14230be90() {
    return unk08;
}
}   // namespace f4m_14230be90

// @f4 0x14230bea0
namespace f4m_14230bea0 {
// Owner type is not in the shared headers yet; layout taken from the field accesses.
class Unk14230bea0 {
public:
    void* unk00;
    void* unk08;

    void* FUN_14230bea0();
};

// Returns the pointer stored at offset 8.
void* Unk14230bea0::FUN_14230bea0() {
    return unk08;
}
}   // namespace f4m_14230bea0

// @f4 0x14230beb0
namespace f4m_14230beb0 {
// FUN_14230beb0: getter at offset 0x8 (src: reasoned from mov rax,[rcx+0x8]; ret).
struct Self14230beb0 {
    long long unk00;
    long long value;
};

long long FUN_14230beb0(Self14230beb0* self)
{
    return self->value;
}
}   // namespace f4m_14230beb0

// @f4 0x14230bec0
namespace f4m_14230bec0 {
// Returns the qword stored at offset 8 of the object.
int64_t FUN_14230bec0(int64_t *base)
{
    return base[1];
}
}   // namespace f4m_14230bec0

// @f4 0x14230bed0
namespace f4m_14230bed0 {
struct PointerChain_14230bed0 {
    PointerChain_14230bed0* next;
};

PointerChain_14230bed0* FUN_14230bed0(PointerChain_14230bed0* chain)
{
    if (chain->next == 0)
        return chain->next;
    return chain->next->next;
}
}   // namespace f4m_14230bed0

// @f4 0x14230bee0
namespace f4m_14230bee0 {
struct PointerChain {
    PointerChain* next;
};

PointerChain* FUN_14230bee0(PointerChain* chain)
{
    if (chain->next == 0)
        return chain->next;
    return chain->next->next;
}
}   // namespace f4m_14230bee0

// @f4 0x14230bef0
namespace f4m_14230bef0 {
struct Node_14230bef0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int value;
};
struct Record_14230bef0
{
    Node_14230bef0* target;
};
unsigned int FUN_14230bef0(const Record_14230bef0* record)
{
    return record->target->value;
}
}   // namespace f4m_14230bef0

// @f4 0x14230bf00
namespace f4m_14230bf00 {
struct Node_14230bf00
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int value;
};
struct Record_14230bf00
{
    Node_14230bf00* target;
};
unsigned int FUN_14230bf00(const Record_14230bf00* record)
{
    return record->target->value;
}
}   // namespace f4m_14230bf00

// @f4 0x14230bf10
namespace f4m_14230bf10 {
// Always false (a trivial override).
bool FUN_14230bf10()
{
    return false;
}
}   // namespace f4m_14230bf10

// @f4 0x14230bf20
namespace f4m_14230bf20 {
// FUN_14230bf20: calls virtual function 15 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230bf20 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();  // 78
};

struct Object_14230bf20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230bf20* inner;  // 38

    void FUN_14230bf20();
};

void Object_14230bf20::FUN_14230bf20()
{
    inner->Unk0F();
}
}   // namespace f4m_14230bf20

// @f4 0x14230bf30
namespace f4m_14230bf30 {
void FUN_142304230(void*, void*, void*, void*);

void FUN_14230bf30(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    FUN_142304230(apArg1, apArg2, apArg4, apArg4);
}
}   // namespace f4m_14230bf30

// @f4 0x14230bf40
namespace f4m_14230bf40 {
void FUN_1423047f0(void*, void*, void*, void*);

void FUN_14230bf40(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    FUN_1423047f0(apArg1, apArg2, apArg4, apArg4);
}
}   // namespace f4m_14230bf40

// @f4 0x14230bf50
namespace f4m_14230bf50 {
// Returns zero.
int FUN_14230bf50() { return 0; }
}   // namespace f4m_14230bf50

// @f4 0x14230bf60
namespace f4m_14230bf60 {
class ItemContainer;

void* FUN_14230bfa0(ItemContainer* container, uint32_t index);

class ItemContainer {
public:
    uint8_t pad0[0x28];
    uint32_t count;
};

class ItemOwner {
public:
    void* GetItem(uint32_t index);

    uint8_t pad0[0x40];
    ItemContainer* container;
};

void* ItemOwner::GetItem(uint32_t index)
{
    ItemContainer* c = container;
    if (c != nullptr && index < c->count) {
        return FUN_14230bfa0(c, index);
    }
    return nullptr;
}
}   // namespace f4m_14230bf60

// @f4 0x14230bf80
namespace f4m_14230bf80 {
struct IndexedList;

extern void* FUN_14230bfa0(IndexedList* list, uint32_t index);

struct IndexedList {
    uint8_t pad0[0x28];
    uint32_t count;
};

class ListOwner {
public:
    void* GetAt(uint32_t index);

    uint8_t pad0[0x40];
    IndexedList* list;
};

void* ListOwner::GetAt(uint32_t index)
{
    if (list && index < list->count) {
        return FUN_14230bfa0(list, index);
    }
    return nullptr;
}
}   // namespace f4m_14230bf80

// @f4 0x14230bfa0
namespace f4m_14230bfa0 {
// Scaleform::Render::TextureGlyph vftable
extern const void* const DAT_142eba348[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    namespace Render
    {
        class Image
        {
        public:
            virtual ~Image();
            virtual void AddRef();
            virtual void Release();
        };

        template <class T>
        class __declspec(align(16)) Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}
            void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }

            T x1, y1, x2, y2;
        };

        template <class T>
        class Point
        {
        public:
            Point() {}
            void SetPoint(T x_, T y_) { x = x_; y = y_; }

            T x, y;
        };

        // The game's TextureGlyph vftable (DAT_142eba348) has no symbol-map name,
        // so the ctor stores it by hand.
        struct __declspec(novtable) TextureGlyph : public RefCountBase<TextureGlyph, 2>
        {
            TextureGlyph() : pImage((*reinterpret_cast<const void* const**>(this) = DAT_142eba348, Ptr<Image>())), BindIndex(~0u) {}

            Ptr<Image> pImage;
            Rect<float> UvBounds;
            Point<float> UvOrigin;
            unsigned int BindIndex;
        };

    }
}

// GetTextureGlyph's dummyTextureGlyph, its init guard ($S4) and its atexit destructor thunk
extern Scaleform::Render::TextureGlyph DAT_146591a10;
extern unsigned int DAT_146591a50;
void __cdecl FUN_142c01820();

namespace Scaleform
{
    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }

        struct
        {
            T* Data;
            UPInt Size;
            SizePolicy Policy;
        } Data;
    };

    template <class C, int StatType>
    class RefCountBaseNTS
    {
    public:
        void* vfptr;
        int RefCount;
    };

    namespace GFx
    {
        // stand-in: only the glyph array is reached here
        class TextureGlyphData : public RefCountBaseNTS<TextureGlyphData, 261>
        {
        public:
            const Render::TextureGlyph& GetTextureGlyph(unsigned int glyphIndex) const;

            void* PackTextureConfig[2];
            ArrayLH<Render::TextureGlyph, 261, ArrayDefaultPolicy> TextureGlyphs;
        };

        // src: PC_PDB_2019 0x14230bfa0
        const Render::TextureGlyph& TextureGlyphData::GetTextureGlyph(unsigned int glyphIndex) const
        {
            if (glyphIndex >= TextureGlyphs.GetSize())
            {
                if (!(DAT_146591a50 & 1))
                {
                    DAT_146591a50 |= 1;
                    ::new (&DAT_146591a10) Render::TextureGlyph();
                    atexit(FUN_142c01820);
                }
                return DAT_146591a10;
            }
            return TextureGlyphs[glyphIndex];
        }
    }
}
}   // namespace f4m_14230bfa0
