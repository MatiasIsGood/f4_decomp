// src/f4staging/f4blk_1421b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421b50c0
namespace f4m_1421b50c0 {
// src: PC_PDB_2019 0x1421b50c0
namespace Scaleform {
class StringDataPtr { char pad_[0x10]; };
template <class K> class FixedSizeHash {
public:
    size_t operator()(K const& data) const {
        size_t i = sizeof(K);
        size_t hash = 0x1505;
        unsigned char const* bytes = (unsigned char const*)&data;
        do { --i; size_t product = hash * 0x1003f; hash = bytes[i] + product; } while (i);
        return hash;
    }
};
template <class C, class U, class H> struct HashNode {
    C First; U Second;
    template <class K> bool operator==(K const& src) const { return First == src; }
    template <class K> static unsigned __int64 CalcHash(K const& data) { return H()(data); }
    unsigned __int64 GetHash() const { return H()(First); }
    struct NodeHashF { template <class K> unsigned __int64 operator()(K const& data) const { return data.GetHash(); } };
    struct NodeAltHashF { template <class K> unsigned __int64 operator()(K const& data) const { return HashNode::CalcHash(data); } };
};
template <class T, int SID> struct AllocatorGH {};
template <class C, class HashF> class HashsetCachedNodeEntry {
public:
    size_t NextInChain; size_t CachedHash; C Value;
    bool IsEmpty() const { return NextInChain == (size_t)-2; }
    size_t GetCachedHash(size_t) const { return CachedHash; }
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    typedef struct { size_t EntryCount; size_t SizeMask; } TableType;
    TableType* pTable;
    const Entry& E(size_t index) const { return *(((const Entry*)(pTable + 1)) + index); }
private:
    template <class K> __int64 findIndexAlt(const K& key) const;
        template <class K> __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
__int64 HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexAlt(const K& key) const
{
    TableType* const tbl = pTable;
    if (!tbl) return -1;
    unsigned __int64 hashValue = AltHashF()(key) & tbl->SizeMask;
    return findIndexCore(key, hashValue);

}
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
__int64 HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexCore(const K& key, unsigned __int64 hashValue) const
{
    unsigned __int64 index = hashValue;
    const Entry* e = &E(index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != index) return -1;
    while (1) {
        if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key) return index;
        index = e->NextInChain;
        if (index == (unsigned __int64)-1) return -1;
        e = &E(index);
    }
}
} // namespace Scaleform
typedef Scaleform::HashNode<int, Scaleform::StringDataPtr, Scaleform::FixedSizeHash<int> > IntNode;
template __int64 Scaleform::HashSetBase<IntNode, IntNode::NodeHashF, IntNode::NodeAltHashF, Scaleform::AllocatorGH<int,2>, Scaleform::HashsetCachedNodeEntry<IntNode, IntNode::NodeHashF> >::findIndexAlt<int>(int const&) const;
}   // namespace f4m_1421b50c0

// @f4 0x1421b5150
namespace f4m_1421b5150 {
struct Node_1421b5150 {
    int64_t next;     
    uint64_t key;     
    uint32_t value;   
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
};

int64_t FUN_1421b5150(void** containerPtr, uint32_t* keyPtr, uint64_t index)
{
    Node_1421b5150* nodes = (Node_1421b5150*)*containerPtr;
    int64_t result = index;

    Node_1421b5150* node = (Node_1421b5150*)((uint8_t*)nodes + (result * 5 + 2) * 8);
    if (node->next != -2 && node->key == index)
    {
        for (;;)
        {
            if (node->key == index && node->value == *keyPtr)
                return result;

            int64_t next = node->next;
            if (next == -1)
                break;

            result = next;
            node = (Node_1421b5150*)((uint8_t*)nodes + (result * 5 + 2) * 8);
        }
    }

    return -1;
}
}   // namespace f4m_1421b5150

// @f4 0x1421b51b0
namespace f4m_1421b51b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1421b51b0(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421b51b0

// @f4 0x1421b51d0
namespace f4m_1421b51d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1421b51d0(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421b51d0

// @f4 0x1421b51f0
namespace f4m_1421b51f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1421b51f0(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421b51f0

// @f4 0x1421b5210
namespace f4m_1421b5210 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1421b5210(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5210

// @f4 0x1421b5230
namespace f4m_1421b5230 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_1421b5230(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5230

// @f4 0x1421b5240
namespace f4m_1421b5240 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};


Object2* FUN_1421b5240(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_1421b5240

// @f4 0x1421b5260
namespace f4m_1421b5260 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object3* FUN_1421b5260(Object3* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0->m0;
    Object4* value3 = apArg2->m8;
    apArg1->m8 = apArg2->m8->m0;
    apArg1->m10 = value3->m8;
    return apArg1;
}
}   // namespace f4m_1421b5260

// @f4 0x1421b5280
namespace f4m_1421b5280 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_1421b5280(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5280

// @f4 0x1421b5290
namespace f4m_1421b5290 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_1421b5290(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5290

// @f4 0x1421b52a0
namespace f4m_1421b52a0 {
uint64_t * FUN_1421b52a0(uint64_t *argument1,uint32_t *argument2,uint64_t argument3)
{
  *argument1 = argument3;
  *(uint32_t *)(argument1 + 2) = *argument2;
  argument1[3] = *(uint64_t *)(argument2 + 2);
  argument1[4] = *(uint64_t *)(argument2 + 4);
  return argument1;
}
}   // namespace f4m_1421b52a0

// @f4 0x1421b52c0
namespace f4m_1421b52c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    Object3* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_1421b52c0(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    apArg1->m10 = apArg2->m0->m0;
    Object4* value3 = apArg2->m8;
    apArg1->m18 = apArg2->m8->m0;
    apArg1->m20 = value3->m8;
    return apArg1;
}
}   // namespace f4m_1421b52c0

// @f4 0x1421b52f0
namespace f4m_1421b52f0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    void* m20; // +0x20
};


Object2* FUN_1421b52f0(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    apArg1->m20 = apArg2->m20;
    return apArg1;
}
}   // namespace f4m_1421b52f0

// @f4 0x1421b5320
namespace f4m_1421b5320 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};


Object* FUN_1421b5320(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5320

// @f4 0x1421b5340
namespace f4m_1421b5340 {
struct InlineStorage {
    void* allocator;
    char reserved[0x200];
    void* inlineBuffer;
    void* capacity;
};

struct Offset {
    uint64_t value;
    uint64_t operator-(uint64_t base) const { return base - value; }
};

InlineStorage* FUN_1421b5340(InlineStorage* self, void* allocator)
{
    self->allocator = allocator;
    Offset buffer = { (((uint64_t)self + 7) & ~7ULL) + 8 };
    self->inlineBuffer = (void*)buffer.value;
    self->capacity = (void*)(buffer - (uint64_t)self + 0x208);
    return self;
}
}   // namespace f4m_1421b5340

// @f4 0x1421b5370
namespace f4m_1421b5370 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1421b5370(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    apArg1->m10 = apArg4;
    return apArg1;
}
}   // namespace f4m_1421b5370

// @f4 0x1421b5380
namespace f4m_1421b5380 {
extern void* const DAT_142ec4090[];

struct ObjectState_1421b5380
{
    void* vfptr;        
    void* value;        
    uint8_t unk10;      
    uint8_t unk11;      
    uint16_t unk12;     
    uint32_t unk14;     
    uint8_t flags;      
    uint8_t unk19;      
    uint16_t unk1a;     
    uint32_t unk1c;     
    uint64_t unk20;     
    uint64_t unk28;     
};

ObjectState_1421b5380* FUN_1421b5380(ObjectState_1421b5380* self, void* value, uint8_t flag)
{
    self->value = value;
    (&self->unk10)[0] = 0;
    self->vfptr = (void*)DAT_142ec4090;
    (&self->flags)[0] = (self->flags & 0xfc) | (flag & 1);
    self->unk20 = 0;
    self->unk28 = 0;
    return self;
}
}   // namespace f4m_1421b5380

// @f4 0x1421b53b0
namespace f4m_1421b53b0 {
namespace Scaleform
{
    class MsgFormat;

    // Vftables of the formatter classes; the shared map does not name them, so they are addressed by their place.
    extern unsigned char DAT_142ec3f90[]; // ??_7Formatter@Scaleform@@6B@, stored by the base constructor
    extern unsigned char DAT_142ec41a0[]; // DoubleFormatter's table for its Formatter subobject
    extern unsigned char DAT_142ec4220[]; // DoubleFormatter's table for its String::InitStruct subobject

    // Last byte of the text buffer: the place the empty text's terminator goes.
    struct DoubleFormatterBufferEnd
    {
        unsigned char Null; // +0x00
    };

    class DoubleFormatter
    {
    public:
        DoubleFormatter(MsgFormat& f, double v);

        void* VTable;              // +0x00
        MsgFormat* pMsgFormat;     // +0x08
        unsigned char Flag;        // +0x10
        uint8_t unk11[0x7];        // +0x11
        void* InitStructVTable;    // +0x18
        int Flags;                 // +0x20
        unsigned char Kind;        // +0x24
        unsigned char Align;       // +0x25
        unsigned char Style;       // +0x26
        uint8_t unk27[0x1];        // +0x27
        void* pText;               // +0x28
        int Type;                  // +0x30
        uint8_t unk34[0x4];        // +0x34
        double Value;              // +0x38
        void* Len;                 // +0x40
        uint8_t unk48[0x15b];      // +0x48
        unsigned char Buff;        // +0x1a3
    };

    // src: PC_PDB_2019 0x1421b53b0
    DoubleFormatter::DoubleFormatter(MsgFormat& f, double v)
    {
        // Q14: the Formatter table is stored through an alias-free view of the object, as the game's unit does
        unsigned char* __restrict base = (unsigned char*)this;
        pMsgFormat = &f; Flag = 0; VTable = DAT_142ec3f90;
        int value = (&Style)[0];
        Flags &= -0x3df;
        (&Kind)[0] &= -0x60;
        Flags |= 0x21;
        Kind |= 0x20;
        (&Align)[0] = 0;
        Style = (unsigned char)((value & 0xf1) | 1);
        (&Value)[0] = v;
        (&Type)[0] = 0;
        *(void**)(base) = DAT_142ec41a0;
        (&Len)[0] = 0;
        InitStructVTable = DAT_142ec4220;
        pText = &Buff;
        DoubleFormatterBufferEnd* sub = (DoubleFormatterBufferEnd*)&Buff;
        sub->Null = 0;
        Flags &= -0x1a;
        Flags |= 6;
    }
}
}   // namespace f4m_1421b53b0

// @f4 0x1421b5420
namespace f4m_1421b5420 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
    unsigned char m25; // +0x25
    unsigned char m26; // +0x26
    uint8_t pad27[0x1];
    void* m28; // +0x28
    int m30; // +0x30
    uint8_t pad34[0x4];
    double m38; // +0x38
    void* m40; // +0x40
    uint8_t pad48[0x15b];
    unsigned char m1a3; // +0x1a3
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_142ec3f90[];
extern unsigned char DAT_142ec41a0[];
extern unsigned char DAT_142ec4220[];

Object* FUN_1421b5420(Object* apArg1, double apArg2)
{
    apArg1->m0 = DAT_142ec3f90;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    int value = (&apArg1->m26)[0];
    apArg1->m20 &= -0x3df;
    (&apArg1->m24)[0] &= -0x60;
    apArg1->m20 |= 0x21;
    apArg1->m24 |= 0x20;
    (&apArg1->m25)[0] = 0;
    apArg1->m26 = (value & 0xf1) | 1;
    (&apArg1->m30)[0] = 0;
    (&apArg1->m40)[0] = 0;
    (&apArg1->m38)[0] = apArg2;
    apArg1->m0 = DAT_142ec41a0;
    apArg1->m18 = DAT_142ec4220;
    apArg1->m28 = &apArg1->m1a3;
    Object2* sub = (Object2*)&apArg1->m1a3;
    sub->m0 = 0;
    apArg1->m20 &= -0x1a;
    apArg1->m20 |= 6;
    return apArg1;
}
}   // namespace f4m_1421b5420

// @f4 0x1421b5490
namespace f4m_1421b5490 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec3f78[];

Object* FUN_1421b5490(Object* apArg1)
{
    apArg1->m0 = DAT_142ec3f78;
    return apArg1;
}
}   // namespace f4m_1421b5490

// @f4 0x1421b54a0
namespace f4m_1421b54a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142ec3f90[];

Object* FUN_1421b54a0(Object* apArg1, void* apArg2)
{
    apArg1->m8 = apArg2;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142ec3f90;
    return apArg1;
}
}   // namespace f4m_1421b54a0

// @f4 0x1421b54c0
namespace f4m_1421b54c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142ec3f90[];

Object* FUN_1421b54c0(Object* apArg1)
{
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142ec3f90;
    return apArg1;
}
}   // namespace f4m_1421b54c0

// @f4 0x1421b54e0
namespace f4m_1421b54e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eaf310[];

Object* FUN_1421b54e0(Object* apArg1)
{
    apArg1->m0 = DAT_142eaf310;
    return apArg1;
}
}   // namespace f4m_1421b54e0

// @f4 0x1421b54f0
namespace f4m_1421b54f0 {
// src: Scaleform/Kernel/SF_MsgFormat.cpp
namespace Scaleform
{
    // vtables in the game's read-only data
    extern const void* DAT_142ec3f90;   // Formatter
    extern const void* DAT_142ec4110;   // LongFormatter
    extern const void* DAT_142ec4190;   // String::InitStruct

    class MsgFormat
    {
    public:
        MsgFormat() {}
    };

    class Formatter
    {
    public:
        Formatter(const MsgFormat& f)
        {
            pVTable = &DAT_142ec3f90;
            pFormat = &f;
            bFlag = 0;
        }

        const void* pVTable;          // 0
        const MsgFormat* pFormat;     // 8
        unsigned char bFlag;          // 0x10
    };

    class String
    {
    public:
        class InitStruct
        {
        public:
            InitStruct()
            {
                // vtable set by the derived constructor
            }

            const void* pInitStructVTable;   // 0 (at 0x18 in LongFormatter)
        };
    };

    class NumericBase
    {
    public:
        NumericBase()
        {
            m_f2 = 0;
            m_g2 = 0;
            m_f1 = 0x21;
            m_g1 = 0x20;
            b25 = 0;
            pszBuff = 0;
            m_h1 = 1;
            m_h2 = 0;
        }

        unsigned int m_f1 : 6;        // 0x20 bits 0-5
        unsigned int m_f2 : 4;        // bits 6-9
        unsigned int m_f3 : 22;       // bits 10-31
        unsigned char m_g1 : 6;       // 0x24 bits 0-5
        unsigned char m_g2 : 1;       // bit 6
        unsigned char m_g3 : 1;       // bit 7
        unsigned char b25;            // 0x25
        unsigned char m_h1 : 1;       // 0x26 bit 0
        unsigned char m_h2 : 3;       // bits 1-3
        unsigned char m_h3 : 4;       // bits 4-7
        char* pszBuff;                // 0x28
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(const MsgFormat& f, int v);

        unsigned int Base : 5;        // 0x30
        unsigned int nPad30 : 27;
        const bool SignedValue : 1;   // 0x34 bit 0
        bool IsLongLong : 1;          // bit 1
        bool nPad34 : 6;              // bits 2-7
        __int64 Value;                // 0x38
        char Buff[29];                // 0x40
    };
}

// src: PC_PDB_2019 0x1421b54f0
Scaleform::LongFormatter::LongFormatter(const MsgFormat& f, int v) :
    Formatter(f), InitStruct(), NumericBase(), SignedValue(true)
{
    Base = 10;
    pVTable = &DAT_142ec4110;
    pInitStructVTable = &DAT_142ec4190;
    IsLongLong = false;
    Value = v;
    pszBuff = &Buff[28];
    *pszBuff = 0;
}
}   // namespace f4m_1421b54f0

// @f4 0x1421b5570
namespace f4m_1421b5570 {
// src: Scaleform/Kernel/SF_MsgFormat.cpp
namespace Scaleform
{
    // vtables in the game's read-only data
    extern const void* DAT_142ec3f90;   // Formatter
    extern const void* DAT_142ec4110;   // LongFormatter
    extern const void* DAT_142ec4190;   // String::InitStruct

    class MsgFormat
    {
    public:
        MsgFormat() {}
    };

    class Formatter
    {
    public:
        Formatter(const MsgFormat& f)
        {
            pVTable = &DAT_142ec3f90;
            pFormat = &f;
            bFlag = 0;
        }

        const void* pVTable;          // 0
        const MsgFormat* pFormat;     // 8
        unsigned char bFlag;          // 0x10
    };

    class String
    {
    public:
        class InitStruct
        {
        public:
            InitStruct()
            {
                // vtable set by the derived constructor
            }

            const void* pInitStructVTable;   // 0 (at 0x18 in LongFormatter)
        };
    };

    class NumericBase
    {
    public:
        NumericBase()
        {
            m_f2 = 0;
            m_g2 = 0;
            m_f1 = 0x21;
            m_g1 = 0x20;
            b25 = 0;
            pszBuff = 0;
            m_h1 = 1;
            m_h2 = 0;
        }

        unsigned int m_f1 : 6;        // 0x20 bits 0-5
        unsigned int m_f2 : 4;        // bits 6-9
        unsigned int m_f3 : 22;       // bits 10-31
        unsigned char m_g1 : 6;       // 0x24 bits 0-5
        unsigned char m_g2 : 1;       // bit 6
        unsigned char m_g3 : 1;       // bit 7
        unsigned char b25;            // 0x25
        unsigned char m_h1 : 1;       // 0x26 bit 0
        unsigned char m_h2 : 3;       // bits 1-3
        unsigned char m_h3 : 4;       // bits 4-7
        char* pszBuff;                // 0x28
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(const MsgFormat& f, unsigned int v);

        unsigned int Base : 5;        // 0x30
        unsigned int nPad30 : 27;
        const bool SignedValue : 1;   // 0x34 bit 0
        bool IsLongLong : 1;          // bit 1
        bool nPad34 : 6;              // bits 2-7
        __int64 Value;                // 0x38
        char Buff[29];                // 0x40
    };
}

// src: PC_PDB_2019 0x1421b5570
Scaleform::LongFormatter::LongFormatter(const MsgFormat& f, unsigned int v) :
    Formatter(f), InitStruct(), NumericBase(), SignedValue(false)
{
    Base = 10;
    IsLongLong = false;
    pVTable = &DAT_142ec4110;
    pInitStructVTable = &DAT_142ec4190;
    Value = v;
    pszBuff = &Buff[28];
    *pszBuff = 0;
}
}   // namespace f4m_1421b5570

// @f4 0x1421b55f0
namespace f4m_1421b55f0 {
// Scaleform::LongFormatter::LongFormatter(Scaleform::MsgFormat& f, long v)
// Initialises the formatter bases and stores the sign-extended value.
extern "C" {
extern unsigned char DAT_142ec3f90[];
extern unsigned char DAT_142ec4110[];
extern unsigned char DAT_142ec4190[];
}

struct MsgFormat;
struct Bits34 { unsigned char b0 : 1; unsigned char b1 : 1; };

struct LongFormatterLayout {
    void* volatile Vtbl0;        // 0x00
    MsgFormat*  pFormat;         // 0x08
    unsigned char Flags10;       // 0x10
    unsigned char Pad11[7];      // 0x11
    void*       Vtbl18;          // 0x18
    unsigned int volatile F20;   // 0x20
    unsigned char F24;           // 0x24
    unsigned char B25;           // 0x25
    unsigned char F26;           // 0x26
    unsigned char Pad27;         // 0x27
    char* volatile pStr;         // 0x28
    unsigned int volatile Base;  // 0x30
    Bits34        F34;           // 0x34
    unsigned char Pad35[3];      // 0x35
    long long     Value;         // 0x38
    char          Buff[29];      // 0x40
};

// src: PC_PDB_2019 0x1421b55f0
LongFormatterLayout* FUN_1421b55f0(LongFormatterLayout* p, MsgFormat* f, long v)
{
    p->pFormat = f;
    p->Flags10 = 0;
    p->Vtbl0 = (void*)DAT_142ec3f90;

    unsigned char c = p->F26;
    p->F20 &= 0xfffffc21u;
    p->F24 &= 0xa0;
    p->F20 |= 0x21u;
    p->F24 |= 0x20;
    c = (unsigned char)(c & 0xf1);
    p->B25 = 0;
    p->pStr = 0;
    c = (unsigned char)(c | 1);
    p->F26 = c;

    p->Base &= 0xffffffeau;
    p->Base |= 0xau;

    p->Vtbl0 = (void*)DAT_142ec4110;
    p->Vtbl18 = (void*)DAT_142ec4190;

    p->F34.b0 = 1;
    p->F34.b1 = 0;

    p->Value = v;

    char* str = &p->Buff[28];
    p->pStr = str;
    *str = 0;

    return p;
}
}   // namespace f4m_1421b55f0

// @f4 0x1421b5670
namespace f4m_1421b5670 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
    unsigned char m25; // +0x25
    unsigned char m26; // +0x26
    uint8_t pad27[0x1];
    void* m28; // +0x28
    int m30; // +0x30
    unsigned char m34; // +0x34
    uint8_t pad35[0x3];
    void* m38; // +0x38
    uint8_t pad40[0x1c];
    unsigned char m5c; // +0x5c
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_142ec3f90[];
extern unsigned char DAT_142ec4110[];
extern unsigned char DAT_142ec4190[];

Object* FUN_1421b5670(Object* apArg1, void* apArg2, int apArg3)
{
    apArg1->m8 = apArg2;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142ec3f90;
    int value = (&apArg1->m26)[0];
    apArg1->m20 &= -0x3df;
    apArg1->m24 &= -0x60;
    apArg1->m20 |= 0x21;
    apArg1->m24 |= 0x20;
    (&apArg1->m25)[0] = 0;
    (&apArg1->m28)[0] = 0;
    (&apArg1->m26)[0] = (value & 0xf1) | 1;
    apArg1->m30 &= -0x16;
    apArg1->m30 |= 0xa;
    apArg1->m34 &= -4;
    apArg1->m0 = DAT_142ec4110;
    apArg1->m18 = DAT_142ec4190;
    apArg1->m38 = (void*)(unsigned __int64)(unsigned int)apArg3;
    apArg1->m28 = &apArg1->m5c;
    Object2* sub = (Object2*)&apArg1->m5c;
    sub->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5670

// @f4 0x1421b56f0
namespace f4m_1421b56f0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
    unsigned char m25; // +0x25
    unsigned char m26; // +0x26
    uint8_t pad27[0x1];
    void* m28; // +0x28
    int m30; // +0x30
    unsigned char m34; // +0x34
    uint8_t pad35[0x3];
    void* m38; // +0x38
    uint8_t pad40[0x1c];
    unsigned char m5c; // +0x5c
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_142ec3f90[];
extern unsigned char DAT_142ec4110[];
extern unsigned char DAT_142ec4190[];

Object* FUN_1421b56f0(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m8 = apArg2;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142ec3f90;
    int value = (&apArg1->m26)[0];
    apArg1->m20 &= -0x3df;
    apArg1->m24 &= -0x60;
    apArg1->m20 |= 0x21;
    apArg1->m24 |= 0x20;
    (&apArg1->m25)[0] = 0;
    (&apArg1->m28)[0] = 0;
    (&apArg1->m26)[0] = (value & 0xf1) | 1;
    apArg1->m30 &= -0x16;
    apArg1->m30 |= 0xa;
    apArg1->m34 |= 3;
    apArg1->m38 = apArg3;
    apArg1->m0 = DAT_142ec4110;
    apArg1->m18 = DAT_142ec4190;
    apArg1->m28 = &apArg1->m5c;
    Object2* sub = (Object2*)&apArg1->m5c;
    sub->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421b56f0

// @f4 0x1421b5760
namespace f4m_1421b5760 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
    unsigned char m25; // +0x25
    unsigned char m26; // +0x26
    uint8_t pad27[0x1];
    void* m28; // +0x28
    int m30; // +0x30
    unsigned char m34; // +0x34
    uint8_t pad35[0x3];
    void* m38; // +0x38
    uint8_t pad40[0x1c];
    unsigned char m5c; // +0x5c
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_142ec3f90[];
extern unsigned char DAT_142ec4110[];
extern unsigned char DAT_142ec4190[];

Object* FUN_1421b5760(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m8 = apArg2;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142ec3f90;
    int value = (&apArg1->m26)[0];
    apArg1->m20 &= -0x3df;
    apArg1->m24 &= -0x60;
    apArg1->m20 |= 0x21;
    apArg1->m24 |= 0x20;
    (&apArg1->m25)[0] = 0;
    (&apArg1->m28)[0] = 0;
    (&apArg1->m26)[0] = (value & 0xf1) | 1;
    apArg1->m30 &= -0x16;
    apArg1->m34 &= -2;
    apArg1->m30 |= 0xa;
    apArg1->m34 |= 2;
    apArg1->m0 = DAT_142ec4110;
    apArg1->m38 = apArg3;
    apArg1->m18 = DAT_142ec4190;
    apArg1->m28 = &apArg1->m5c;
    Object2* sub = (Object2*)&apArg1->m5c;
    sub->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5760

// @f4 0x1421b57e0
namespace f4m_1421b57e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
    unsigned char m25; // +0x25
    unsigned char m26; // +0x26
    uint8_t pad27[0x1];
    void* m28; // +0x28
    int m30; // +0x30
    unsigned char m34; // +0x34
    uint8_t pad35[0x3];
    __int64 m38; // +0x38
    uint8_t pad40[0x1c];
    unsigned char m5c; // +0x5c
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_142ec3f90[];
extern unsigned char DAT_142ec4110[];
extern unsigned char DAT_142ec4190[];

Object* FUN_1421b57e0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec3f90;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    int value = (&apArg1->m26)[0];
    apArg1->m20 &= -0x3df;
    apArg1->m24 &= -0x60;
    apArg1->m20 |= 0x21;
    apArg1->m24 |= 0x20;
    apArg1->m25 = 0;
    (&apArg1->m28)[0] = 0;
    (&apArg1->m26)[0] = (value & 0xf1) | 1;
    apArg1->m30 &= -0x16;
    apArg1->m30 |= 0xa;
    apArg1->m0 = DAT_142ec4110;
    apArg1->m18 = DAT_142ec4190;
    (&apArg1->m34)[0] = (apArg1->m34 & 0xfd) | 1;
    apArg1->m38 = (__int64)apArg2;
    apArg1->m28 = &apArg1->m5c;
    Object2* sub = (Object2*)&apArg1->m5c;
    sub->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421b57e0

// @f4 0x1421b5860
namespace f4m_1421b5860 {
// src: Scaleform/Kernel/SF_MsgFormat.cpp
namespace Scaleform
{
    // vtables in the game's read-only data
    extern const void* DAT_142ec3f90;   // Formatter
    extern const void* DAT_142ec4110;   // LongFormatter
    extern const void* DAT_142ec4190;   // String::InitStruct

    class MsgFormat
    {
    public:
        MsgFormat() {}
    };

    class Formatter
    {
    public:
        Formatter()
        {
            pFormat = 0;
            bFlag = 0;
            pVTable = &DAT_142ec3f90;
        }

        const void* pVTable;          // 0
        const MsgFormat* pFormat;     // 8
        unsigned char bFlag;          // 0x10
    };

    class String
    {
    public:
        class InitStruct
        {
        public:
            InitStruct()
            {
                // vtable set by the derived constructor
            }

            const void* pInitStructVTable;   // 0 (at 0x18 in LongFormatter)
        };
    };

    class NumericBase
    {
    public:
        NumericBase()
        {
            m_f2 = 0;
            m_g2 = 0;
            m_f1 = 0x21;
            m_g1 = 0x20;
            b25 = 0;
            pszBuff = 0;
            m_h1 = 1;
            m_h2 = 0;
        }

        unsigned int m_f1 : 6;        // 0x20 bits 0-5
        unsigned int m_f2 : 4;        // bits 6-9
        unsigned int m_f3 : 22;       // bits 10-31
        unsigned char m_g1 : 6;       // 0x24 bits 0-5
        unsigned char m_g2 : 1;       // bit 6
        unsigned char m_g3 : 1;       // bit 7
        unsigned char b25;            // 0x25
        unsigned char m_h1 : 1;       // 0x26 bit 0
        unsigned char m_h2 : 3;       // bits 1-3
        unsigned char m_h3 : 4;       // bits 4-7
        char* pszBuff;                // 0x28
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned int v);

        unsigned int Base : 5;        // 0x30
        unsigned int nPad30 : 27;
        const bool SignedValue : 1;   // 0x34 bit 0
        bool IsLongLong : 1;          // bit 1
        bool nPad34 : 6;              // bits 2-7
        __int64 Value;                // 0x38
        char Buff[29];                // 0x40
    };
}

// src: PC_PDB_2019 0x1421b5860
Scaleform::LongFormatter::LongFormatter(unsigned int v) :
    Formatter(), InitStruct(), NumericBase(), SignedValue(false)
{
    Base = 10;
    IsLongLong = false;
    pVTable = &DAT_142ec4110;
    pInitStructVTable = &DAT_142ec4190;
    Value = v;
    pszBuff = &Buff[28];
    *pszBuff = 0;
}
}   // namespace f4m_1421b5860

// @f4 0x1421b58e0
namespace f4m_1421b58e0 {
// src: PC_PDB_2019 0x1421b58e0

extern "C" char DAT_142ec3f90[];
extern "C" char DAT_142ec4110[];
extern "C" char DAT_142ec4190[];

union Bits26 {
    uint8_t raw;
    struct { uint8_t bit0 : 1; uint8_t bits1_3 : 3; uint8_t bits4_7 : 4; } bits;
};

union Bits34 {
    uint8_t raw;
    struct { uint8_t bit0 : 1; uint8_t bit1 : 1; uint8_t bits2_7 : 6; } bits;
};

struct LongFormatterLayout {
    void* volatile vptr;           // 0x00
    uint64_t volatile reserved08;  // 0x08
    uint8_t volatile reserved10;   // 0x10
    uint8_t pad11[7];              // 0x11
    void* stringVptr;              // 0x18
    uint32_t volatile flags20;     // 0x20
    uint8_t field24;               // 0x24
    uint8_t field25;               // 0x25
    uint8_t volatile field26;      // 0x26
    uint8_t pad27;                 // 0x27
    void* volatile bufferPtr;      // 0x28
    uint32_t volatile flags30;     // 0x30
    uint8_t volatile field34;      // 0x34
    uint8_t pad35[3];              // 0x35
    int64_t Value;                 // 0x38
    char Buff[29];                 // 0x40
};

LongFormatterLayout* FUN_1421b58e0(LongFormatterLayout* self, long v)
{
    self->vptr = DAT_142ec3f90;
    self->reserved08 = 0;
    self->reserved10 = 0;

    Bits26 b26;
    b26.raw = self->field26;

    self->flags20 &= 0xfffffc21u;
    self->field24 &= 0xa0;
    self->flags20 |= 0x21u;
    self->field24 |= 0x20;
    b26.bits.bits1_3 = 0;
    b26.bits.bit0 = 1;

    self->field25 = 0;
    self->bufferPtr = NULL;
    self->field26 = b26.raw;

    self->flags30 &= 0xffffffea;
    self->flags30 |= 0x0a;

    self->vptr = DAT_142ec4110;
    self->stringVptr = DAT_142ec4190;

    Bits34 b34;
    b34.raw = self->field34;
    b34.bits.bit1 = 0;
    b34.bits.bit0 = 1;
    self->field34 = b34.raw;

    self->Value = static_cast<int64_t>(static_cast<int32_t>(v));

    char* const end = &self->Buff[28];
    self->bufferPtr = end;
    *end = 0;
    return self;
}
}   // namespace f4m_1421b58e0

// @f4 0x1421b5960
namespace f4m_1421b5960 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: Scaleform/Kernel/SF_MsgFormat.cpp
namespace Scaleform
{
    // vtables in the game's read-only data
    extern const void* DAT_142ec3f90;   // Formatter
    extern const void* DAT_142ec4110;   // LongFormatter_1421b5960
    extern const void* DAT_142ec4190;   // String::InitStruct

    class MsgFormat
    {
    public:
        MsgFormat() {}
    };

    class Formatter
    {
    public:
        Formatter()
        {
            pFormat = 0;
            bFlag = 0;
            pVTable = &DAT_142ec3f90;
        }

        const void* pVTable;          // 0
        const MsgFormat* pFormat;     // 8
        unsigned char bFlag;          // 0x10
    };

    class String
    {
    public:
        class InitStruct
        {
        public:
            InitStruct()
            {
                // vtable set by the derived constructor
            }

            const void* pInitStructVTable;   // 0 (at 0x18 in LongFormatter_1421b5960)
        };
    };

    class NumericBase
    {
    public:
        NumericBase()
        {
            m_f2 = 0;
            m_g2 = 0;
            m_f1 = 0x21;
            m_g1 = 0x20;
            b25 = 0;
            pszBuff = 0;
            m_h1 = 1;
            m_h2 = 0;
        }

        unsigned int m_f1 : 6;        // 0x20 bits 0-5
        unsigned int m_f2 : 4;        // bits 6-9
        unsigned int m_f3 : 22;       // bits 10-31
        unsigned char m_g1 : 6;       // 0x24 bits 0-5
        unsigned char m_g2 : 1;       // bit 6
        unsigned char m_g3 : 1;       // bit 7
        unsigned char b25;            // 0x25
        unsigned char m_h1 : 1;       // 0x26 bit 0
        unsigned char m_h2 : 3;       // bits 1-3
        unsigned char m_h3 : 4;       // bits 4-7
        char* pszBuff;                // 0x28
    };

    class LongFormatter_1421b5960 : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter_1421b5960(unsigned int v);

        unsigned int Base : 5;        // 0x30
        unsigned int nPad30 : 27;
        const bool SignedValue : 1;   // 0x34 bit 0
        bool IsLongLong : 1;          // bit 1
        bool nPad34 : 6;              // bits 2-7
        __int64 Value;                // 0x38
        char Buff[29];                // 0x40
    };
}

// src: PC_PDB_2019 0x1421b5960
Scaleform::LongFormatter_1421b5960::LongFormatter_1421b5960(unsigned int v) :
    Formatter(), InitStruct(), NumericBase(), SignedValue(false)
{
    Base = 10;
    IsLongLong = false;
    pVTable = &DAT_142ec4110;
    pInitStructVTable = &DAT_142ec4190;
    Value = v;
    pszBuff = &Buff[28];
    *pszBuff = 0;
}
}   // namespace f4m_1421b5960

// @f4 0x1421b59e0
namespace f4m_1421b59e0 {
extern const void* DAT_142ec3f90;
extern const void* DAT_142ec4110;
extern const void* DAT_142ec4190;

namespace Scaleform
{

class MsgFormat;

class Formatter
{
public:
    Formatter()
        : vftable(&DAT_142ec3f90)
        , pMsgFormat(0)
        , Converted(0)
    {
    }

    const void* vftable;
    MsgFormat* pMsgFormat;
    uint8_t Converted;
};

class String
{
public:
    struct InitStruct
    {
        const void* vftable;
    };
};

class NumericBase
{
public:
    NumericBase()
        : Precision(1)
        , Width(1)
        , Flags24(0x20)
        , PrefixChar(0)
        , R0(1)
        , R1(0)
        , R2(0)
        , R3(0)
        , ValueStr(0)
    {
    }

    uint32_t Precision : 5;
    uint32_t Width : 5;
    uint32_t Unused0 : 22;
    uint8_t Flags24 : 7;
    uint8_t Unused1 : 1;
    uint8_t PrefixChar;
    bool R0 : 1;
    bool R1 : 1;
    bool R2 : 1;
    bool R3 : 1;
    char* ValueStr;
};

class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
{
public:
    LongFormatter(__int64 v);

    unsigned int Base : 5;
    unsigned int Unused5 : 27;
    const bool SignedValue : 1;
    bool IsLongLong : 1;
    const __int64 Value;
    char Buff[29];
};

// src: PC_PDB_2019 0x1421b59e0
LongFormatter::LongFormatter(__int64 v)
    : Base(10)
    , SignedValue(true)
    , IsLongLong(true)
    , Value(v)
{
    Formatter::vftable = &DAT_142ec4110;
    String::InitStruct::vftable = &DAT_142ec4190;
    ValueStr = &Buff[sizeof(Buff) - 1];
    *ValueStr = '\0';
}

}
}   // namespace f4m_1421b59e0

// @f4 0x1421b5a50
namespace f4m_1421b5a50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    int32_t m20; // +0x20
    unsigned char m24; // +0x24
    unsigned char m25; // +0x25
    unsigned char m26; // +0x26
    uint8_t pad27[0x1];
    void* m28; // +0x28
    int m30; // +0x30
    unsigned char m34; // +0x34
    char pad35[0x3];
    void* m38; // +0x38
    uint8_t pad40[0x1c];
    unsigned char m5c; // +0x5c
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_142ec3f90[];
extern unsigned char DAT_142ec4110[];
extern unsigned char DAT_142ec4190[];

Object* FUN_1421b5a50(Object* apArg1, void* apArg2)
{
    apArg1->m0 = DAT_142ec3f90;
    (&apArg1->m8)[0] = 0;
    apArg1->m10 = 0;
    int value = (&apArg1->m26)[0];
    apArg1->m20 &= -0x3df;
    apArg1->m24 &= -0x60;
    apArg1->m20 |= 0x21;
    apArg1->m24 |= 0x20;
    (&apArg1->m25)[0] = 0;
    apArg1->m28 = 0;
    (&apArg1->m26)[0] = (value & 0xf1) | 1;
    apArg1->m30 &= -0x16;
    (&apArg1->m34)[0] &= -2;
    apArg1->m30 |= 0xa;
    apArg1->m34 |= 2;
    (&apArg1->m0)[0] = DAT_142ec4110;
    (&apArg1->m38)[0] = apArg2;
    apArg1->m18 = DAT_142ec4190;
    (&apArg1->m28)[0] = &apArg1->m5c;
    Object2* sub = (Object2*)&apArg1->m5c;
    sub->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5a50

// @f4 0x1421b5ad0
namespace f4m_1421b5ad0 {
// src: PC_PDB_2019 0x1421b5ad0

namespace Scaleform
{

class MemoryHeap;

struct MemPoolImmediateFree
{
    MemPoolImmediateFree(MemoryHeap *pheap);

    MemoryHeap *pHeap;   // 0x00
};

MemPoolImmediateFree::MemPoolImmediateFree(MemoryHeap *pheap)
    : pHeap(pheap)
{
}

}   // namespace Scaleform
}   // namespace f4m_1421b5ad0

// @f4 0x1421b5ae0
namespace f4m_1421b5ae0 {
// Scaleform::MsgFormat vftable
extern const void* const DAT_142ec42b0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap;
    class LocaleProvider;

    class String
    {
    public:
        class InitStruct
        {
        public:
            virtual ~InitStruct();
        };
    };

    class MemPoolImmediateFree
    {
    public:
        MemPoolImmediateFree(MemoryHeap* pheap = 0) : pHeap(pheap) {}

        MemoryHeap* pHeap;
    };

    template <UPInt N, UPInt Align, class Base>
    class StackMemPool : public Base
    {
    public:
        StackMemPool(MemoryHeap* pheap = 0) : Base(pheap)
        {
            BuffPtr = (char*)((((UPInt)Buff - 1) & ~(Align - 1)) + Align);
            BuffSize = Buff + sizeof(Buff) - BuffPtr;
        }

        char Buff[N];
        char* BuffPtr;
        UPInt BuffSize;
    };

    template <class T>
    class ArrayPOD
    {
    public:
        ArrayPOD() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    // The game's MsgFormat vftable (DAT_142ec42b0) has no symbol-map name, so the ctors store it by hand.
    class __declspec(novtable) MsgFormat : public String::InitStruct
    {
    public:
        class Sink
        {
        public:
            enum DataType
            {
                tStr
            };

            DataType Type;
            struct SinkDataType
            {
                void* p0;
                void* p1;
            } SinkData;
        };

        struct fmt_record
        {
            void* p0;
            void* p1;
            void* p2;
        };

        template <class T, int N, class D>
        class StackArray
        {
        public:
            StackArray() : Size(0) {}

            UPInt Size;
            D Values;
            T Static[N];
        };

        MsgFormat(const Sink& r);
        MsgFormat(const Sink& r, const LocaleProvider& loc);

        unsigned char EscapeChar;
        unsigned char FirstArgNum;
        unsigned short NonPosParamNum;
        unsigned short UnboundFmtrInd;
        UPInt StrSize;
        __int64 DataInd;
        const LocaleProvider* pLocaleProvider;
        const Sink Result;
        StackArray<fmt_record, 16, ArrayPOD<fmt_record> > Data;
        StackMemPool<512, 8, MemPoolImmediateFree> MemPool;
    };

    // src: PC_PDB_2019 0x1421b5ae0
    MsgFormat::MsgFormat(const Sink& r)
        : EscapeChar('%'), FirstArgNum((*reinterpret_cast<const void* const**>(this) = DAT_142ec42b0, 0)), NonPosParamNum(0), UnboundFmtrInd((unsigned short)-1),
          StrSize(0), pLocaleProvider(0), Result(r)
    {
    }
}
}   // namespace f4m_1421b5ae0

// @f4 0x1421b5b70
namespace f4m_1421b5b70 {
// Scaleform::MsgFormat vftable
extern const void* const DAT_142ec42b0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap;
    class LocaleProvider;

    class String
    {
    public:
        class InitStruct
        {
        public:
            virtual ~InitStruct();
        };
    };

    class MemPoolImmediateFree
    {
    public:
        MemPoolImmediateFree(MemoryHeap* pheap = 0) : pHeap(pheap) {}

        MemoryHeap* pHeap;
    };

    template <UPInt N, UPInt Align, class Base>
    class StackMemPool : public Base
    {
    public:
        StackMemPool(MemoryHeap* pheap = 0) : Base(pheap)
        {
            BuffPtr = (char*)((((UPInt)Buff - 1) & ~(Align - 1)) + Align);
            BuffSize = Buff + sizeof(Buff) - BuffPtr;
        }

        char Buff[N];
        char* BuffPtr;
        UPInt BuffSize;
    };

    template <class T>
    class ArrayPOD
    {
    public:
        ArrayPOD() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    // The game's MsgFormat vftable (DAT_142ec42b0) has no symbol-map name, so the ctors store it by hand.
    class __declspec(novtable) MsgFormat : public String::InitStruct
    {
    public:
        class Sink
        {
        public:
            enum DataType
            {
                tStr
            };

            DataType Type;
            struct SinkDataType
            {
                void* p0;
                void* p1;
            } SinkData;
        };

        struct fmt_record
        {
            void* p0;
            void* p1;
            void* p2;
        };

        template <class T, int N, class D>
        class StackArray
        {
        public:
            StackArray() : Size(0) {}

            UPInt Size;
            D Values;
            T Static[N];
        };

        MsgFormat(const Sink& r);
        MsgFormat(const Sink& r, const LocaleProvider& loc);

        unsigned char EscapeChar;
        unsigned char FirstArgNum;
        unsigned short NonPosParamNum;
        unsigned short UnboundFmtrInd;
        UPInt StrSize;
        __int64 DataInd;
        const LocaleProvider* pLocaleProvider;
        const Sink Result;
        StackArray<fmt_record, 16, ArrayPOD<fmt_record> > Data;
        StackMemPool<512, 8, MemPoolImmediateFree> MemPool;
    };

    // src: PC_PDB_2019 0x1421b5b70
    MsgFormat::MsgFormat(const Sink& r, const LocaleProvider& loc)
        : EscapeChar('%'), FirstArgNum((*reinterpret_cast<const void* const**>(this) = DAT_142ec42b0, 0)), NonPosParamNum(0), UnboundFmtrInd((unsigned short)-1),
          StrSize(0), pLocaleProvider(&loc), Result(r)
    {
    }
}
}   // namespace f4m_1421b5b70

// @f4 0x1421b5c00
namespace f4m_1421b5c00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_1421b5c00(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace f4m_1421b5c00

// @f4 0x1421b5c10
namespace f4m_1421b5c10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{

class NumericBase
{
public:
    unsigned int Precision : 5;
    unsigned int Width : 5;
    char PrefixChar : 7;
    char SeparatorChar : 7;
    bool ShowSign : 1;
    bool BigLetters : 1;
    bool BlankPrefix : 1;
    bool AlignLeft : 1;
    bool SharpSign : 1;
    char* ValueStr;
};

}

Scaleform::NumericBase* FUN_1421b5c10(Scaleform::NumericBase* object)
{
    object->Precision = 1;
    object->Width = 1;
    object->PrefixChar = 32;
    object->SeparatorChar = 0;
    object->ShowSign = false;
    object->BigLetters = true;
    object->BlankPrefix = false;
    object->AlignLeft = false;
    object->SharpSign = false;
    object->ValueStr = nullptr;
    return object;
}
}   // namespace f4m_1421b5c10

// @f4 0x1421b5c40
namespace f4m_1421b5c40 {
extern uint8_t DAT_142ec4230;

struct Source_1421b5c40 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Provider_1421b5c40 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18();
};

struct Owner_1421b5c40 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Provider_1421b5c40* provider;
};

struct Result_1421b5c40 {
    void* vtable;
    void* unk08;
    uint8_t unk10;
    uint8_t unk11[7];
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* value;
    uint64_t unk38;
    uint64_t unk40;
};

Result_1421b5c40* FUN_1421b5c40(Result_1421b5c40* result, Owner_1421b5c40* owner, Source_1421b5c40* source)
{
    result->unk08 = owner;
    result->unk10 = 0;
    result->vtable = &DAT_142ec4230;
    result->unk18 = source->unk00;
    result->unk20 = source->unk08;
    result->unk28 = source->unk10;
    result->value = 0;
    result->unk38 = 0;
    result->unk40 = 0;
    result->value = (void*)source->unk10;
    if (result->value == 0)
    {
        Provider_1421b5c40* provider = owner->provider;
        if (provider != 0)
            result->value = provider->unk18();
    }
    return result;
}
}   // namespace f4m_1421b5c40

// @f4 0x1421b5cb0
namespace f4m_1421b5cb0 {
extern uint8_t DAT_142ec4010[];

uint64_t * FUN_1421b5cb0(uint64_t *argument1,uint64_t argument2,uint64_t *argument3)
{
  argument1[1] = argument2;
  *(uint8_t *)(argument1 + 2) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec4010);
  argument1[3] = (*argument3 & 0xfffffffffffffffc) + 0xc;
  argument1[4] = *(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff;
  return argument1;
}
}   // namespace f4m_1421b5cb0

// @f4 0x1421b5cf0
namespace f4m_1421b5cf0 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    void* m8;
    unsigned char m10;
    uint8_t pad11[0x7];
    void* m18;
    void* m20;
};

struct Object2
{
    void* m0;
    void* m8;
};

extern void* DAT_142ec4010;

Object* FUN_1421b5cf0(Object* apArg1, Object2* apArg2, Object2* apArg3)
{
    apArg1->m8 = apArg2;
    apArg1->m10 = 0;
    ((void**)apArg1)[0] = &DAT_142ec4010;
    apArg1->m18 = apArg3->m0;
    apArg1->m20 = apArg3->m8;
    return apArg1;
}
}   // namespace f4m_1421b5cf0

// @f4 0x1421b5d20
namespace f4m_1421b5d20 {
extern "C" uint8_t DAT_142ec4010;

struct String_1421b5d20
{
    void* vtable;        
    void* unk08;         
    uint8_t unk10;       
    uint8_t unk11[7];    
    const char* text;    
    uint64_t length;     
};

String_1421b5d20* FUN_1421b5d20(String_1421b5d20* self, void* arg, const char* text)
{
    self->vtable = &DAT_142ec4010;
    self->unk08 = arg;
    self->unk10 = 0;
    (&self->text)[0] = text;

    if (text != 0)
    {
        self->length = strlen(text);
    }
    else
    {
        self->length = 0;
    }

    return self;
}
}   // namespace f4m_1421b5d20

// @f4 0x1421b5d60
namespace f4m_1421b5d60 {
extern uint8_t DAT_142ec4010[];

uint64_t * FUN_1421b5d60(uint64_t *argument1,uint64_t *argument2)
{
  argument1[1] = 0;
  *(uint8_t *)(argument1 + 2) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec4010);
  argument1[3] = (*argument2 & 0xfffffffffffffffc) + 0xc;
  argument1[4] = *(uint64_t *)(*argument2 & 0xfffffffffffffffc) & 0x7fffffffffffffff;
  return argument1;
}
}   // namespace f4m_1421b5d60

// @f4 0x1421b5db0
namespace f4m_1421b5db0 {
struct StringDataPtr;

struct StringDataPtr
{
    uint64_t ptr;
    uint64_t ptr2;
};

struct StrFormatter;

struct StrFormatter
{
    uint64_t m0;
    uint64_t m8;
    uint8_t m10;
    uint8_t pad11[0x7];
    uint64_t m18;
    uint64_t m20;
};

extern uint64_t DAT_142ec4010;

StrFormatter* FUN_1421b5db0(StrFormatter* apArg1, const StringDataPtr& apArg2)
{
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    ((void**)apArg1)[0] = &DAT_142ec4010;
    apArg1->m18 = apArg2.ptr;
    apArg1->m20 = apArg2.ptr2;
    return apArg1;
}
}   // namespace f4m_1421b5db0

// @f4 0x1421b5de0
namespace f4m_1421b5de0 {
struct StrFormatter;

struct StrFormatter
{
    void* m0;
    void* m8;
    unsigned char m10;
    uint8_t pad11[0x7];
    const char* m18;
    __int64 m20;
};

extern unsigned char DAT_142ec4010[];
extern "C" unsigned __int64 __cdecl strlen(const char*);

StrFormatter* FUN_1421b5de0(StrFormatter* apThis, const char* v)
{
    apThis->m8 = 0;
    apThis->m0 = DAT_142ec4010;
    apThis->m10 = 0;
    (&apThis->m18)[0] = v;
    apThis->m20 = v ? (__int64)strlen(v) : 0;
    return apThis;
}
}   // namespace f4m_1421b5de0

// @f4 0x1421b5e20
namespace f4m_1421b5e20 {
extern uint8_t DAT_142ec42c0;

struct Object1421b5e20_1421b5e20
{
    void* vtable;            
    void* owner;             
    uint8_t flag;            
    uint32_t unk14;          
    uint32_t value;          
    uint64_t slots[5];       
};

Object1421b5e20_1421b5e20* FUN_1421b5e20(Object1421b5e20_1421b5e20* object, void* owner, uint32_t* source)
{
    object->owner = owner;
    object->flag = 0;
    object->vtable = &DAT_142ec42c0;
    object->value = *source;
    for (uint32_t i = 0; i < 5; ++i)
        object->slots[i] = 0;
    return object;
}
}   // namespace f4m_1421b5e20

// @f4 0x1421b5e60
namespace f4m_1421b5e60 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};


Object* FUN_1421b5e60(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5e60

// @f4 0x1421b5e70
namespace f4m_1421b5e70 {
// src: PC_PDB_2019 0x1421b5e70 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct Scaleform_ResourceFormatter_ValueType_ResourceTy_ce9c
{
    uint64_t unk00;   // 00
};

namespace Scaleform {
namespace ResourceFormatter {
class ValueType
{
public:
    ValueType(int);

    Scaleform_ResourceFormatter_ValueType_ResourceTy_ce9c Resource;   // 00 Scaleform::ResourceFormatter::ValueType::ResourceType
    bool IsString;   // 08
    void* RC_Provider;   // 10 const Scaleform::ResouceProvider*
};
}
}


Scaleform::ResourceFormatter::ValueType::ValueType(int rc)
    : IsString(true)
{
    RC_Provider = 0;
    Resource.unk00 = (uint64_t)rc;
}
}   // namespace f4m_1421b5e70

// @f4 0x1421b5e90
namespace f4m_1421b5e90 {
// src: PC_PDB_2019 0x1421b5e90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform { class ResouceProvider; }

struct Scaleform_ResourceFormatter_ValueType_ResourceTy_5e0
{
    uint64_t unk00;   // 00
};

namespace Scaleform {
namespace ResourceFormatter {
class ValueType
{
public:
    ValueType(int, Scaleform::ResouceProvider const&);

    Scaleform_ResourceFormatter_ValueType_ResourceTy_5e0 Resource;   // 00 Scaleform::ResourceFormatter::ValueType::ResourceType
    bool IsString;   // 08
    void* RC_Provider;   // 10 const Scaleform::ResouceProvider*
};
}
}


Scaleform::ResourceFormatter::ValueType::ValueType(int rc, Scaleform::ResouceProvider const& provider)
    : IsString(true)
{
    RC_Provider = (void*)&provider;
    Resource.unk00 = (uint64_t)rc;
}
}   // namespace f4m_1421b5e90

// @f4 0x1421b5eb0
namespace f4m_1421b5eb0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {

class ResouceProvider;

namespace ResourceFormatter {

class ValueType
{
public:
    typedef const char* ResourceType;

    ResourceType Resource;
    bool IsString;
    const ResouceProvider* RC_Provider;
};

}

}

Scaleform::ResourceFormatter::ValueType* FUN_1421b5eb0(
    Scaleform::ResourceFormatter::ValueType* const object,
    const char* rc)
{
    object->IsString = true;
    object->RC_Provider = nullptr;
    object->Resource = rc;
    return object;
}
}   // namespace f4m_1421b5eb0

// @f4 0x1421b5ed0
namespace f4m_1421b5ed0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};


Object* FUN_1421b5ed0(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m8 = 1;
    apArg1->m10 = apArg3;
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421b5ed0

// @f4 0x1421b5ee0
namespace f4m_1421b5ee0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};


Object* FUN_1421b5ee0(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421b5ee0

// @f4 0x1421b5f00
namespace f4m_1421b5f00 {
// src: PC_PDB_2019 0x1421b5f00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform { class ResouceProvider; }

struct Scaleform_ResourceFormatter_ValueType_ResourceTy_ed65
{
    uint64_t unk00;   // 00
};

namespace Scaleform {
namespace ResourceFormatter {
class ValueType
{
public:
    ValueType(unsigned __int64, Scaleform::ResouceProvider const&);

    Scaleform_ResourceFormatter_ValueType_ResourceTy_ed65 Resource;   // 00 Scaleform::ResourceFormatter::ValueType::ResourceType
    bool IsString;   // 08
    void* RC_Provider;   // 10 const Scaleform::ResouceProvider*
};
}
}


Scaleform::ResourceFormatter::ValueType::ValueType(unsigned __int64 rc, Scaleform::ResouceProvider const& provider)
    : IsString(false)
{
    RC_Provider = (void*)&provider;
    Resource.unk00 = (uint64_t)rc;
}
}   // namespace f4m_1421b5f00

// @f4 0x1421b5f10
namespace f4m_1421b5f10 {
namespace Scaleform {
namespace SwitchFormatter {

class ValueType {
public:
    int Value;

    ValueType(int value);
};

} // namespace SwitchFormatter
} // namespace Scaleform

// src: PC_PDB_2019 0x1421b5f10
Scaleform::SwitchFormatter::ValueType::ValueType(int value)
    : Value(value)
{
}
}   // namespace f4m_1421b5f10

// @f4 0x1421b5f20
namespace f4m_1421b5f20 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_1421b5f20(Object* apArg1, int apArg2, Object2* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3->m0;
    apArg1->m10 = apArg3->m8;
    return apArg1;
}
}   // namespace f4m_1421b5f20

// @f4 0x1421b5f40
namespace f4m_1421b5f40 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(char* data);
};

struct StringBuffer
{
    char* pData;
    uint64_t Size;
    uint64_t BufferSize;
    uint64_t GrowSize;
    bool LengthIsSize;
    uint8_t unknown021[0x07];
    MemoryHeap* pHeap;
};

extern MemoryHeap* DAT_146577eb0;

void FUN_1421b5f40(StringBuffer* const object)
{
    char* data = object->pData;
    if (data != 0)
        DAT_146577eb0->unknown060(data);
}
}   // namespace f4m_1421b5f40

// @f4 0x1421b5f60
namespace f4m_1421b5f60 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(char* data);
};

struct StringBuffer
{
    char* pData;
    uint64_t Size;
    uint64_t BufferSize;
    uint64_t GrowSize;
    bool LengthIsSize;
    uint8_t unknown021[0x07];
    MemoryHeap* pHeap;
};

extern MemoryHeap* DAT_146577eb0;

void FUN_1421b5f60(StringBuffer* const object)
{
    char* data = object->pData;
    if (data != 0)
        DAT_146577eb0->unknown060(data);
}
}   // namespace f4m_1421b5f60

// @f4 0x1421b5f80
namespace f4m_1421b5f80 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(char* data);
};

struct StringBuffer
{
    char* pData;
    uint64_t Size;
    uint64_t BufferSize;
    uint64_t GrowSize;
    bool LengthIsSize;
    uint8_t unknown021[0x07];
    MemoryHeap* pHeap;
};

extern MemoryHeap* DAT_146577eb0;

void FUN_1421b5f80(StringBuffer* const object)
{
    char* data = object->pData;
    if (data != 0)
        DAT_146577eb0->unknown060(data);
}
}   // namespace f4m_1421b5f80

// @f4 0x1421b5fa0
namespace f4m_1421b5fa0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(char* data);
};

struct StringBuffer
{
    char* pData;
    uint64_t Size;
    uint64_t BufferSize;
    uint64_t GrowSize;
    bool LengthIsSize;
    uint8_t unknown021[0x07];
    MemoryHeap* pHeap;
};

extern MemoryHeap* DAT_146577eb0;

void FUN_1421b5fa0(StringBuffer* const object)
{
    char* data = object->pData;
    if (data != 0)
        DAT_146577eb0->unknown060(data);
}
}   // namespace f4m_1421b5fa0

// @f4 0x1421b5fc0
namespace f4m_1421b5fc0 {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x10];
};

struct Object
{
    Entry* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Entry* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1421b5fc0(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421b5fc0
