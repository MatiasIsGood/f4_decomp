// src/f4staging/f4blk_142300000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14230a060
namespace f4m_14230a060 {
// src: PC_PDB_2019 0x14230a060
// Scaleform Hash<UInt16, UInt16>::Get (const): looks the code up (identity hash); when found, optionally copies its
// mapped value out and returns true, otherwise returns false.

namespace Scaleform
{
template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        __int64 index = findIndexCore(key, AltHashF()(key) & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const Entry*>(ptable + 1)[index].Value;
        return 0;
    }

private:
    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    bool Get(const C& key, U* pvalue) const;

    Container mHash;
};

typedef HashNode<unsigned short, unsigned short, IdentityHash<unsigned short> > CodeNode;
typedef HashsetNodeEntry<CodeNode, CodeNode::NodeHashF> CodeEntry;
typedef AllocatorLH<unsigned short, 261> CodeAllocator;
typedef HashSet<CodeNode, CodeNode::NodeHashF, CodeNode::NodeAltHashF, CodeAllocator, CodeEntry> CodeSet;

template <>
bool Hash<unsigned short, unsigned short, IdentityHash<unsigned short>, CodeAllocator, CodeNode, CodeEntry, CodeSet>::Get(
    const unsigned short& key, unsigned short* pvalue) const
{
    const CodeNode* p = mHash.GetAlt(key);
    if (p)
    {
        if (pvalue)
            *pvalue = p->Second;
        return true;
    }
    return false;
}
}
}   // namespace f4m_14230a060

// @f4 0x14230a0c0
namespace f4m_14230a0c0 {
struct Arg2;
struct Object;
struct Type2_0;

struct Arg2
{
	unsigned int u0;
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	char pad00[0x4];
	unsigned int u4;
};

unsigned __int64 FUN_142305b30();

unsigned char FUN_14230a0c0(Object* apThis, void*, Arg2* apArg2)
{
	unsigned __int64 r0 = FUN_142305b30();
	Type2_0* v2;
	v2 = (Type2_0*)r0;
	if ((__int64)r0 >= 0)
	{
	Type2_0* v0 = (Type2_0*)&apThis->p0[(r0 * 3) + 4];
	if (v0)
	{
	if (apArg2)
	{
	unsigned int v1 = v0->u4;
	apArg2->u0 = v1;
	}
	return 1;
	}
	v2 = (Type2_0*)apThis->p0;
	}
	return 0;
}
}   // namespace f4m_14230a0c0

// @f4 0x14230a1c0
namespace f4m_14230a1c0 {
// src: Scaleform GFx 4.3.28, GFx/GFx_FontResource.cpp, FontData::GetAdvance
namespace Scaleform
{
typedef unsigned __int64 UPInt;

template <class T>
class ArrayStub
{
public:
    T* pData;
    UPInt Size;
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return pData[i]; }
};

namespace Render
{
class Font
{
public:
    virtual ~Font();
    virtual void unk01() const;
    virtual void unk02() const;
    virtual void unk03() const;
    virtual void unk04() const;
    virtual void unk05() const;
    virtual void unk06() const;
    virtual void unk07() const;
    virtual void unk08() const;
    virtual void unk09() const;
    virtual void unk10() const;
    virtual void unk11() const;
    virtual void unk12() const;
    virtual void unk13() const;
    virtual void unk14() const;
    virtual void unk15() const;
    virtual void unk16() const;
    virtual void unk17() const;
    virtual void unk18() const;
    virtual void unk19() const;
    virtual void unk20() const;
    virtual float GetNominalGlyphWidth() const;
    unsigned char FontBase[48];
};
}

namespace GFx
{
class FontData : public Render::Font
{
public:
    struct AdvanceEntry
    {
        float Advance;
        short Left;
        short Pad;
        int Pad2;
    };

    float GetAdvance(unsigned glyphIndex) const;

    char* Name;
    void* pTGData;
    ArrayStub<void*> Glyphs;
    UPInt GlyphsCap;
    void* CodeTable;
    ArrayStub<AdvanceEntry> AdvanceTable;
};

extern bool DAT_146591a54;

float FontData::GetAdvance(unsigned glyphIndex) const
{
    const FontData* __restrict self = this;

    if ((glyphIndex & 0xFFFF) == 0xFFFF)
        return self->GetNominalGlyphWidth();

    if (self->AdvanceTable.GetSize() == 0)
    {
        if (DAT_146591a54 == false)
        {
            DAT_146591a54 = true;
        }
        return self->GetNominalGlyphWidth();
    }

    if (glyphIndex < self->AdvanceTable.GetSize())
    {
        return self->AdvanceTable[glyphIndex].Advance;
    }
    return 0;
}
}
} // Scaleform
}   // namespace f4m_14230a1c0

// @f4 0x14230a220
namespace f4m_14230a220 {
// FUN_14230a220: calls virtual function 3 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230a220 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();  // 18
};

struct Object_14230a220 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230a220* inner;  // 38

    void FUN_14230a220();
};

void Object_14230a220::FUN_14230a220()
{
    inner->Unk03();
}
}   // namespace f4m_14230a220

// @f4 0x14230a230
namespace f4m_14230a230 {
namespace Scaleform {

typedef unsigned char UInt8;
typedef short SInt16;
typedef unsigned int UInt32;

namespace Render {

// The font interface of the renderer.  src: RTTI
class Font {
public:
    virtual ~Font();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual float GetNominalGlyphWidth() const;
    virtual float GetAdvance(unsigned glyphIndex) const = 0;

    char FontPad[48];
};

}  // namespace Render

// A plain byte array.
template <class T, int SID>
class ArrayUnsafeLH_POD {
public:
    const T& ValueAt(unsigned i) const { return Data[i]; }

    T* Data;
    size_t Size;
    size_t Policy;
};

namespace GFx {

// A font packed into a byte array.
template <class ContainerType>
class CompactedFont {
public:
    SInt16 ReadSInt16(unsigned pos) const
    {
        return Font->ValueAt(pos) | SInt16(Font->ValueAt(pos + 1) << 8);
    }

    UInt32 GetGlyphAdvance(unsigned glyphIndex) const
    {
        return ReadSInt16(GlyphInfoTable + glyphIndex * 8 + 2);
    }

    UInt32 GetNominalSize() const { return NominalSize; }

    char Pad00[16];
    const ContainerType* Font;
    char Pad18[4];
    UInt32 GlyphInfoTable;
    char Pad20[36];
    UInt32 NominalSize;
    char Pad48[8];
};

// A font whose glyph data is stored compacted.
class FontDataCompactedGfx : public Render::Font {
public:
    virtual float GetAdvance(unsigned glyphIndex) const;

    ArrayUnsafeLH_POD<UInt8, 261> Container;
    CompactedFont<ArrayUnsafeLH_POD<UInt8, 261> > CompactedFontValue;
};

// The advance of a glyph, scaled to 1024 units.  src: PC_PDB_2019 0x14230a230
float FontDataCompactedGfx::GetAdvance(unsigned glyphIndex) const
{
    if ((glyphIndex & 0xFFFF) == 0xFFFF)
        return GetNominalGlyphWidth();
    return float(CompactedFontValue.GetGlyphAdvance(glyphIndex)) * 1024.0f / float(CompactedFontValue.GetNominalSize());
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14230a230

// @f4 0x14230a290
namespace f4m_14230a290 {
namespace Scaleform {
typedef unsigned char UByte;
typedef short SInt16;
typedef unsigned short UInt16;
typedef size_t UPInt;

template <class T, int PageSh>
class ArrayPagedBase {
public:
    enum PageConsts {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };

    const T& operator[](UPInt i) const { return Pages[i >> PageShift][PageMask & i]; }

    void* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

namespace Render {

template <class ContainerType>
class PathDataDecoder {
public:
    int ReadSInt16fixlen(unsigned pos) const
    {
        return SInt16(Data[pos + 1] << 8) | Data[pos];
    }

    const ContainerType& Data;
};

template <class ContainerType>
class CompactedFont {
public:
    unsigned GetNumGlyphs() const { return NumGlyphs; }
    unsigned GetNominalSize() const { return NominalSize; }

    const ContainerType& Data;
    PathDataDecoder<ContainerType> Decoder;
    unsigned NumGlyphs;
    unsigned GlyphInfoTable;
    unsigned KerningTable;
    unsigned NumKerningPairs;
    unsigned NumChars;
    unsigned CharTable;
    unsigned NameOffset;
    unsigned NameLength;
    unsigned Flags;
    unsigned FontOffset;
    unsigned FontLength;
    unsigned NominalSize;
};

class Font {
public:
    virtual ~Font();
    virtual void Unk01() throw();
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
    virtual float GetNominalGlyphWidth() const;
    virtual float GetAdvance(unsigned glyphIndex) const;

    char unk08[0x60];
};
}

namespace GFx {

class FontDataCompactedSwf : public Render::Font {
public:
    typedef ArrayPagedBase<UByte, 12> ContainerType;
    typedef Render::CompactedFont<ContainerType> CompactedFontType;

    virtual float GetAdvance(unsigned glyphIndex) const;

    CompactedFontType CompactFont;
};
}
}

extern float DAT_142c57bbc;

float Scaleform::GFx::FontDataCompactedSwf::GetAdvance(unsigned glyphIndex) const
{
    if ((glyphIndex & 0xFFFF) == 0xFFFF || glyphIndex >= (&CompactFont.NumGlyphs)[0]) {
        return GetNominalGlyphWidth();
    }

    unsigned offset;
    auto* __restrict fieldPtr1 = &CompactFont.GlyphInfoTable;
    offset = (fieldPtr1)[0] + glyphIndex * 8 + 2;
    uint32_t high = CompactFont.Decoder.Data[offset];

    float result;
    result = (float)((SInt16)((CompactFont.Decoder.Data[offset + 1]) << 8) | high);
    result *= DAT_142c57bbc;
    result /= ((float)((&CompactFont.NominalSize)[0]));
    return result;
}
}   // namespace f4m_14230a290

// @f4 0x14230a370
namespace f4m_14230a370 {
uint32_t FUN_14230a370(int64_t argument1,int argument2)



{

  uint32_t value1;

  

  value1 = argument2 * 8 + 2 + *(int *)(argument1 + 0x1c);

  return (int)(short)((uint16_t)*(uint8_t *)((uint64_t)(value1 + 1) + **(int64_t **)(argument1 + 0x10)) <<

                     8) | (uint32_t)*(uint8_t *)((uint64_t)value1 + **(int64_t **)(argument1 + 0x10));

}
}   // namespace f4m_14230a370

// @f4 0x14230a3a0
namespace f4m_14230a3a0 {
struct Obj {
    char m_pad[0x48];
    float m_value;
};

float FUN_14230a3a0(Obj* self) { return self->m_value; }
}   // namespace f4m_14230a3a0

// @f4 0x14230a3b0
namespace f4m_14230a3b0 {
// src: reasoned name. Converts four signed 16-bit fields to floats and returns the output.
struct Src
{
    uint8_t pad[0xc]; // 0x00
    int16_t a;   // 0x0c
    int16_t b;   // 0x0e
    int16_t c;   // 0x10
    int16_t d;   // 0x12
};
struct F4 { float w, x, y, z; };
float* FUN_14230a3b0(Src* src, float* out)
{
    F4 f;
    f.w = (float)src->a;
    f.x = (float)src->b;
    f.y = (float)src->c;
    f.z = (float)src->d;
    out[0] = f.w;
    out[1] = f.x;
    out[2] = f.y;
    out[3] = f.z;
    return out;
}
}   // namespace f4m_14230a3b0

// @f4 0x14230a400
namespace f4m_14230a400 {
// src: reasoned name. Converts four signed 16-bit fields to floats and returns the output.
struct Src
{
    uint8_t pad[0xc]; // 0x00
    int16_t a;   // 0x0c
    int16_t b;   // 0x0e
    int16_t c;   // 0x10
    int16_t d;   // 0x12
};
struct F4 { float w, x, y, z; };
float* FUN_14230a400(Src* src, float* out)
{
    F4 f;
    f.w = (float)src->a;
    f.x = (float)src->b;
    f.y = (float)src->c;
    f.z = (float)src->d;
    out[0] = f.w;
    out[1] = f.x;
    out[2] = f.y;
    out[3] = f.z;
    return out;
}
}   // namespace f4m_14230a400

// @f4 0x14230a450
namespace f4m_14230a450 {
// FUN_14230a450: returns the pointer field at offset 0x8.
// src: reasoned name from the field access shape.
struct Unk14230a450 {
    void* f00;
    void* value08;
};

void* FUN_14230a450(Unk14230a450* self) {
    return self->value08;
}
}   // namespace f4m_14230a450

// @f4 0x14230a460
namespace f4m_14230a460 {
// Stand-in for the owning class; only the field this getter reads is known.
class Unk14230A460 {
public:
    void* unk00;
    void* unk08;

    void* FUN_14230a460();
};

// Returns the pointer held at offset 8 of the object.
void* Unk14230A460::FUN_14230a460()
{
    return unk08;
}
}   // namespace f4m_14230a460

// @f4 0x14230a470
namespace f4m_14230a470 {
// Object whose 16-bit field at +8 is read through a mask.
struct MaskedFlagsHolder {
    uint64_t unk00;
    uint16_t unk08;
};

static_assert(offsetof(MaskedFlagsHolder, unk08) == 8, "field offset");

// Returns the 16-bit field at +8, zero-extended and masked by the given bits.
uint64_t FUN_14230a470(MaskedFlagsHolder* obj, uint64_t mask) {
    return obj->unk08 & mask;
}
}   // namespace f4m_14230a470

// @f4 0x14230a480
namespace f4m_14230a480 {
// FUN_14230a480: 5-byte leaf getter at offset 0x10 (src: reasoned from mov rax,[rcx+0x10]; ret).
struct GetterSelf14230a480 {
    long long unk00, unk08;
    long long value;
};

long long FUN_14230a480(GetterSelf14230a480* self)
{
    return self->value;
}
}   // namespace f4m_14230a480

// @f4 0x14230a490
namespace f4m_14230a490 {
// FUN_14230a490: returns the pointer field at offset 0x10.
// src: reasoned name from the field access shape.
struct Unk14230a490 {
    void* f00;
    void* f08;
    void* value10;
};

void* FUN_14230a490(Unk14230a490* self) {
    return self->value10;
}
}   // namespace f4m_14230a490

// @f4 0x14230a4a0
namespace f4m_14230a4a0 {
// FUN_14230a4a0: returns the pointer field at offset 0x10.
// src: reasoned name from the field access shape.
struct Unk14230a4a0 {
    void* f00;
    void* f08;
    void* value10;
};

void* FUN_14230a4a0(Unk14230a4a0* self) {
    return self->value10;
}
}   // namespace f4m_14230a4a0

// @f4 0x14230a4b0
namespace f4m_14230a4b0 {
// FUN_14230a4b0: returns the pointer field at offset 0x10.
// src: reasoned name from the field access shape.
struct Unk14230a4b0 {
    void* f00;
    void* f08;
    void* value10;
};

void* FUN_14230a4b0(Unk14230a4b0* self) {
    return self->value10;
}
}   // namespace f4m_14230a4b0

// @f4 0x14230a4c0
namespace f4m_14230a4c0 {
extern unsigned char DAT_142c4bb83[];
void FUN_142122cc0(void*, void*);

void* FUN_14230a4c0(void* apArg1, void* apArg2)
{
    FUN_142122cc0(apArg2, DAT_142c4bb83);
    return apArg2;
}
}   // namespace f4m_14230a4c0

// @f4 0x14230a700
namespace f4m_14230a700 {
struct Object;
class Type1_38;

struct Object
{
	char pad00[0x38];
	Type1_38* p38;
};

class Type1_38
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
};



unsigned __int64 FUN_14230a700(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->p38->V20();
	return auiArg1;
}
}   // namespace f4m_14230a700

// @f4 0x14230a720
namespace f4m_14230a720 {
void FUN_142303be0(void*, void*);

void* FUN_14230a720(void* apArg1, void* apArg2)
{
    FUN_142303be0(apArg2, apArg1);
    return apArg2;
}
}   // namespace f4m_14230a720

// @f4 0x14230a740
namespace f4m_14230a740 {
void FUN_142303e00(void*, void*);

void* FUN_14230a740(void* apArg1, void* apArg2)
{
    FUN_142303e00(apArg2, apArg1);
    return apArg2;
}
}   // namespace f4m_14230a740

// @f4 0x14230a760
namespace f4m_14230a760 {
// Always returns -1.
int32_t FUN_14230a760()
{
    return -1;
}
}   // namespace f4m_14230a760

// @f4 0x14230a770
namespace f4m_14230a770 {
// src: PC_PDB_2019 0x14230a770
// Scaleform::GFx::FontData::GetCharValue
namespace Scaleform { namespace GFx {
struct CodeTableNode { unsigned short First; unsigned short Second; };
struct CodeTableEntry { long long NextInChain; CodeTableNode Value; char pad[4]; };
struct CodeTableData { unsigned __int64 EntryCount; unsigned __int64 SizeMask; CodeTableEntry Entries[1]; };
struct CodeTable;
struct ConstIterator {
    const CodeTable* pHash; long long Index;
    inline ConstIterator(const CodeTable* h, long long i) : pHash(h), Index(i) {}

    inline bool IsEnd() const;
    inline const CodeTableNode& operator*() const;
    inline const CodeTableNode* operator->() const;
    inline void operator++();
};
struct CodeTable {
    CodeTableData* pTable;
    inline ConstIterator Begin() const {
        if (!pTable) return ConstIterator(0, 0);
        unsigned __int64 index = 0;
        while (index <= pTable->SizeMask && pTable->Entries[index].NextInChain == -2) ++index;
        return ConstIterator(this, index);
    }
};
inline bool ConstIterator::IsEnd() const { return !pHash || !pHash->pTable || Index > (long long)pHash->pTable->SizeMask; }
inline const CodeTableNode& ConstIterator::operator*() const { return pHash->pTable->Entries[Index].Value; }
inline const CodeTableNode* ConstIterator::operator->() const { return &pHash->pTable->Entries[Index].Value; }
inline void ConstIterator::operator++() {
    if (Index <= (long long)pHash->pTable->SizeMask) {
        ++Index;
        while ((unsigned long long)Index <= pHash->pTable->SizeMask && pHash->pTable->Entries[Index].NextInChain == -2) ++Index;
    }
}
class FontData {
public:
    virtual ~FontData();
    char pad[0x58];
    CodeTable mCodeTable;
    virtual int GetCharValue(unsigned int glyphIndex) const;
};
int FontData::GetCharValue(unsigned int glyphIndex) const {
    ConstIterator tmp = mCodeTable.Begin();
    ConstIterator iter = tmp;
    while (!iter.IsEnd()) {
        if (iter->Second == glyphIndex) return iter->First;
        ++iter;
    }
    return -1;
}
} } // namespaces
}   // namespace f4m_14230a770

// @f4 0x14230a830
namespace f4m_14230a830 {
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
    char m_pad[0x38];
    Base* m_obj;
};

void FUN_14230a830(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14230a830

// @f4 0x14230a840
namespace f4m_14230a840 {
struct Data
{
    uint8_t unknown000[0x60];
    uint8_t** buffer;
    uint32_t count;
    uint32_t unknown06c;
};

uint32_t FUN_14230a840(Data* object, uint32_t index)
{
    if (index < object->count)
    {
        uint32_t offset = object->unknown06c + index * 8;
        uint8_t* base = *object->buffer;
        uint32_t high = base[offset + 1];
        uint32_t low = base[offset];
        return (high << 8) | low;
    }
    return -1;
}
}   // namespace f4m_14230a840

// @f4 0x14230a870
namespace f4m_14230a870 {
// src: PC_PDB_2019 0x14230a870

namespace Scaleform
{
    template <class T, int S, int P, int M>
    class ArrayPagedLH_POD
    {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        T** Pages;

        const T& operator[](size_t i) const
        {
            return Pages[i >> S][i & ((1 << S) - 1)];
        }
    };

    namespace Render
    {
        class Font
        {
        public:
            virtual ~Font() {}
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
        };
    }

    namespace GFx
    {
        template <class ContainerType>
        class CompactedFont
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
            const ContainerType* pContainer;
            uint32_t NumGlyphs;
            uint32_t GlyphInfoTablePos;

            unsigned int ReadUInt16(unsigned int pos) const
            {
                unsigned int lo = (*pContainer)[pos];
                unsigned int hi = (*pContainer)[pos + 1];
                return (hi << 8) | lo;
            }

            int GetGlyphCode(unsigned int glyphIndex) const
            {
                if (glyphIndex < NumGlyphs)
                {
                    return (int)ReadUInt16(GlyphInfoTablePos + glyphIndex * 8);
                }
                return -1;
            }
        };

        class FontDataCompactedSwf : public Render::Font
        {
        public:
            ArrayPagedLH_POD<unsigned char, 12, 256, 261> Container;
            CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > CompactedFontValue;

            virtual int GetCharValue(unsigned int glyphIndex) const;
        };

        int FontDataCompactedSwf::GetCharValue(unsigned int glyphIndex) const
        {
            return CompactedFontValue.GetGlyphCode(glyphIndex);
        }
    }
}
}   // namespace f4m_14230a870

// @f4 0x14230a8c0
namespace f4m_14230a8c0 {
struct Record_14230a8c0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
};
unsigned int FUN_14230a8c0(const Record_14230a8c0* record)
{
    return record->unk1c & 0x300u;
}
}   // namespace f4m_14230a8c0

// @f4 0x14230a8d0
namespace f4m_14230a8d0 {
// FUN_14230a8d0: returns the address of the sub-object at offset 0x50.
// src: reasoned name from the field access shape.
struct Unk14230a8d0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    char  value50;
};

void* FUN_14230a8d0(Unk14230a8d0* self) {
    return &self->value50;
}
}   // namespace f4m_14230a8d0

// @f4 0x14230a8e0
namespace f4m_14230a8e0 {
// FUN_14230a8e0: returns the address of the sub-object at offset 0x60.
// src: reasoned name from the field access shape.
struct Unk14230a8e0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    char  value60;
};

void* FUN_14230a8e0(Unk14230a8e0* self) {
    return &self->value60;
}
}   // namespace f4m_14230a8e0

// @f4 0x14230a8f0
namespace f4m_14230a8f0 {
// FUN_14230a8f0: returns the address of the sub-object at offset 0x38.
// src: reasoned name from the field access shape.
struct Unk14230a8f0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    char  value38;
};

void* FUN_14230a8f0(Unk14230a8f0* self) {
    return &self->value38;
}
}   // namespace f4m_14230a8f0

// @f4 0x14230a900
namespace f4m_14230a900 {
// FUN_14230a900: returns the address of the sub-object at offset 0x38.
// src: reasoned name from the field access shape.
struct Unk14230a900 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    char  value38;
};

void* FUN_14230a900(Unk14230a900* self) {
    return &self->value38;
}
}   // namespace f4m_14230a900

// @f4 0x14230a910
namespace f4m_14230a910 {
__int64 FUN_14230a910(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14230a910

// @f4 0x14230a920
namespace f4m_14230a920 {
__int64 FUN_14230a920(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14230a920

// @f4 0x14230a930
namespace f4m_14230a930 {
struct Obj {
    char m_pad[0x4c];
    float m_value;
};

float FUN_14230a930(Obj* self) { return self->m_value; }
}   // namespace f4m_14230a930

// @f4 0x14230a940
namespace f4m_14230a940 {
// FUN_14230a940: returns the address of the sub-object at offset 0x30.
// src: reasoned name from the field access shape.
struct Unk14230a940 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    char  value30;
};

void* FUN_14230a940(Unk14230a940* self) {
    return &self->value30;
}
}   // namespace f4m_14230a940

// @f4 0x14230a950
namespace f4m_14230a950 {
struct Record_14230a950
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
};
int FUN_14230a950(const Record_14230a950* record)
{
    return record->unk40;
}
}   // namespace f4m_14230a950

// @f4 0x14230ad60
namespace f4m_14230ad60 {
// FUN_14230ad60: calls virtual function 7 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230ad60 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();  // 38
};

struct Object_14230ad60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230ad60* inner;  // 38

    void FUN_14230ad60();
};

void Object_14230ad60::FUN_14230ad60()
{
    inner->Unk07();
}
}   // namespace f4m_14230ad60

// @f4 0x14230ad70
namespace f4m_14230ad70 {
void FUN_142304090();

void FUN_14230ad70(void)
{
    FUN_142304090();
    return;
}
}   // namespace f4m_14230ad70

// @f4 0x14230ad80
namespace f4m_14230ad80 {
void FUN_142304160();

void FUN_14230ad80(void)
{
    FUN_142304160();
    return;
}
}   // namespace f4m_14230ad80

// @f4 0x14230ade0
namespace f4m_14230ade0 {
struct Source
{
    uint8_t unknown000[0x10];
    uint8_t** data;
    uint8_t unknown018[0x4];
    uint32_t offset;
};

uint32_t FUN_14230ade0(Source* object, uint32_t index)
{
    uint32_t position = object->offset + index * 8;
    uint8_t* bytes = *object->data;
    uint32_t high = bytes[position + 1];
    uint32_t low = bytes[position];
    return (high << 8) | low;
}
}   // namespace f4m_14230ade0

// @f4 0x14230af70
namespace f4m_14230af70 {
// src: PC_PDB_2019 0x14230af70
extern "C" const float DAT_142c5b754;

// Base font interface. Its virtual slot 22 supplies the glyph-height fallback
// used when the requested glyph has no advance entry.
struct RenderFontBase {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void v21();
    virtual float GetGlyphHeightFallback(unsigned int glyphIndex) const;
    virtual float GetGlyphHeight(unsigned int glyphIndex) const;
};

// One advance record; the glyph height is the final 16-bit field.
struct AdvanceEntry {
    uint16_t advance;
    uint16_t bearingX;
    uint16_t bearingY;
    uint16_t width;
    uint16_t leading;
    uint16_t height;
};

namespace Scaleform { namespace GFx {

// src: PC_PDB_2019 0x14230af70
struct FontData : RenderFontBase {
    char pad38[0x68 - sizeof(void*)];
    AdvanceEntry* advanceData;   // +0x68
    uint64_t advanceCount;       // +0x70
    uint64_t advanceCapacity;
    char pad80[0x88 - 0x80];

    float GetGlyphHeight(unsigned int glyphIndex) const;
};

// src: PC_PDB_2019 0x14230af70
float FontData::GetGlyphHeight(unsigned int glyphIndex) const
{
    if ((glyphIndex & 0xffff) == 0xffff)
        goto fallback;
    if (advanceCount == 0)
        goto fallback;
    {
        size_t index = glyphIndex;
        if (index < advanceCount)
            return (float)advanceData[index].height / DAT_142c5b754;
    }
    return 0.0f;
fallback:
    return GetGlyphHeightFallback(glyphIndex);
}

} }
}   // namespace f4m_14230af70

// @f4 0x14230afc0
namespace f4m_14230afc0 {
// FUN_14230afc0: calls virtual function 6 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230afc0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object_14230afc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230afc0* inner;  // 38

    void FUN_14230afc0();
};

void Object_14230afc0::FUN_14230afc0()
{
    inner->Unk06();
}
}   // namespace f4m_14230afc0

// @f4 0x14230afd0
namespace f4m_14230afd0 {
// Stand-in for the subobject at offset 0x50 whose lookup routine is called below.
struct ValueLookupBlock {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
};

// The data block this routine works on.  Its virtual table is laid out with the
// forwarding entry at 0xb0; the counter used as the divisor lives at 0x94.
struct ValueTable {
    virtual float virt00() = 0;
    virtual float virt01() = 0;
    virtual float virt02() = 0;
    virtual float virt03() = 0;
    virtual float virt04() = 0;
    virtual float virt05() = 0;
    virtual float virt06() = 0;
    virtual float virt07() = 0;
    virtual float virt08() = 0;
    virtual float virt09() = 0;
    virtual float virt0a() = 0;
    virtual float virt0b() = 0;
    virtual float virt0c() = 0;
    virtual float virt0d() = 0;
    virtual float virt0e() = 0;
    virtual float virt0f() = 0;
    virtual float virt10() = 0;
    virtual float virt11() = 0;
    virtual float virt12() = 0;
    virtual float virt13() = 0;
    virtual float virt14() = 0;
    virtual float virt15() = 0;
    virtual float virt16() = 0;   // vtable slot at 0xb0

    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    ValueLookupBlock lookup;                          // 0x50
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    uint32_t field90;
    uint32_t divisor;                                 // 0x94
};

extern "C" float DAT_142c57bbc;
float FUN_14230aee0(ValueLookupBlock* lookup, unsigned short index);

// FUN_14230afd0: returns the interpolated value, or forwards the lookup to the
// vtable entry when the index is the sentinel 0xffff.
float FUN_14230afd0(ValueTable* self, int index)
{
    if ((index & 0xffff) == 0xffff)
        return self->virt16();

    uint32_t count = self->divisor;
    return FUN_14230aee0(&self->lookup, index) * DAT_142c57bbc / (float)count;
}
}   // namespace f4m_14230afd0
