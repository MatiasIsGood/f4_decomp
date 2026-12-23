// src/f4staging/f4blk_142280000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142282100
namespace f4m_142282100 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
};

extern unsigned char DAT_142ee00b8[];
void FUN_142276890(void*, void*, void*);

void* FUN_142282100(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_142276890(apArg1, apArg3, apArg3);
    apArg1->m48 = apArg2;
    apArg1->m0 = DAT_142ee00b8;
    return apArg1;
}
}   // namespace f4m_142282100

// @f4 0x142282190
namespace f4m_142282190 {
namespace Scaleform {

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void FUN_14210ec90() throw();       // Release
    long RefCount;
};

template <class T>
class Ptr
{
public:
    Ptr() throw() : pObject(0) {}
    ~Ptr() throw() { if (pObject) pObject->FUN_14210ec90(); }
    Ptr& operator=(T* p) throw()
    {
        if (p)
            p->RefCount++;
        if (pObject)
            pObject->FUN_14210ec90();
        pObject = p;
        return *this;
    }
    T* pObject;
};

template <class C> class IdentityHash {};

template <class K, class V, int N, class H>
class HashIdentityDH {};

namespace Render {
namespace Text {

class TextFormat;
class FontHandle : public RefCountVImpl {};

class DocView
{
public:
    struct FindFontInfo
    {
        typedef HashIdentityDH<const TextFormat*, Ptr<FontHandle>, 74, IdentityHash<const TextFormat*> > FontCache;

        FindFontInfo(FontCache* pfc);

        FontCache* pFontCache;                  // 0x00
        const TextFormat* pCurrentFormat;       // 0x08
        const TextFormat* pPrevFormat;          // 0x10
        Ptr<FontHandle> pCurrentFont;           // 0x18
    };
};

// src: PC_PDB_2019 0x142282190
DocView::FindFontInfo::FindFontInfo(FontCache* pfc)
    : pFontCache(pfc)
{
    pPrevFormat = 0;
    pCurrentFormat = 0;
    pCurrentFont = 0;
}

}
}
}
}   // namespace f4m_142282190

// @f4 0x1422821d0
namespace f4m_1422821d0 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

extern void* DAT_146577eb0;
void FUN_142122f90(void*, void*);

Object* FUN_1422821d0(Object* apArg1, int apArg2)
{
    apArg1->m0 = apArg2;
    FUN_142122f90(&apArg1->m8, DAT_146577eb0);
    return apArg1;
}
}   // namespace f4m_1422821d0

// @f4 0x142282220
namespace f4m_142282220 {
struct Object;

struct Object
{
    void* __restrict m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    __int64 m30;
    void* __restrict m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    uint8_t m70;
    uint8_t pad71[0x3fu];
    void* mb0;
    void* mb8;
    unsigned short mc0;
    uint8_t padc2[0x6];
    void* mc8;
    int md0;
    char padd4[0x4];
    void* md8;
    void* me0;
    void* me8;
    int32_t mf0;
    uint8_t padf4[0x4];
    void* mf8;
    uint32_t m100;
    bool pad104[0x4];
    void* m108;
    void* m110;
    void* m118;
    void* m120;
    int m128;
    unsigned int m12c;
    int m130;
    uint8_t pad134[0x4];
    void* m138;
    void* m140;
    unsigned short m148;
    bool pad14a[0x6];
    unsigned char m150;
    uint8_t pad151[0x7u];
    void* m158;
};

void FUN_142275f80(void*, void*, int) throw();
void* FUN_142282220(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = 0;
    (&apArg1->m8)[0] = 0;
    (&apArg1->m10)[0] = 0;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m28 = 0;
    (&apArg1->m48)[0] = apArg2;
    (&apArg1->m30)[0] = -1;
    (&apArg1->m38)[0] = 0;
    (&apArg1->m40)[0] = 0;
    (&apArg1->m50)[0] = apArg3;
    (&apArg1->m58)[0] = 0;
    (&apArg1->m60)[0] = 0;
    (&apArg1->m68)[0] = 0;
    FUN_142275f80(&apArg1->m70, apArg3, (0));
    (&apArg1->mb0)[0] = 0;
    (&apArg1->mb8)[0] = 0;
    (&apArg1->mc0)[0] = 0;
    (&apArg1->mc8)[0] = 0;
    apArg1->md0 = 0;
    (&apArg1->md8)[0] = 0;
    (&apArg1->me0)[0] = 0;
    (&apArg1->me8)[0] = 0;
    (&apArg1->mf0)[0] = 0;
    (&apArg1->mf8)[0] = 0;
    (&apArg1->m100)[0] = 0x3f800000;
    (&apArg1->m108)[0] = 0;
    (&apArg1->m110)[0] = 0;
    (&apArg1->m118)[0] = 0;
    (&apArg1->m120)[0] = 0;
    (&apArg1->m128)[0] = 0;
    (&apArg1->m12c)[0] = 0xffffffff;
    (&apArg1->m130)[0] = 0;
    (&apArg1->m138)[0] = 0;
    (&apArg1->m140)[0] = 0;
    (&apArg1->m148)[0] = 0;
    *(unsigned short*)(((((uint8_t*)apArg1))) + 0x151) = 0;
    *(void**)((((uint8_t*)apArg1)) + 0x158) = 0;
    apArg1->m150 = 0;
    return apArg1;
}
}   // namespace f4m_142282220

// @f4 0x142282340
namespace f4m_142282340 {
inline void ClearRange2(uint64_t *p)
{
    p[0] = 0;
    p[1] = 0;
    *(uint16_t *)(p + 2) = 0;
}

inline void ClearRange4(uint64_t *p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    *(uint16_t *)(p + 4) = 0;
}

uint64_t * FUN_142282340(uint64_t *a1)
{
    *a1 = 0;
    a1[1] = 0;
    a1[2] = 0;
    a1[3] = 0;
    a1[4] = 0;
    a1[5] = 0;
    a1[7] = 0;
    a1[8] = 0;
    a1[9] = 0;
    a1[10] = 0;
    a1[0xb] = 0;
    a1[0xc] = 0;
    a1[0xd] = 0;
    a1[6] = 0xffffffffffffffff;
    ClearRange2(a1 + 0xe);
    a1[0x11] = 0;
    a1[0x12] = 0;
    a1[0x13] = 0xffffffffffffffff;
    ClearRange4(a1 + 0x14);
    a1[0x19] = 0;
    *(uint32_t *)(a1 + 0x1a) = 0;
    a1[0x1b] = 0;
    a1[0x1c] = 0;
    a1[0x1d] = 0;
    *(uint32_t *)(a1 + 0x1e) = 0;
    a1[0x1f] = 0;
    *(uint32_t *)(a1 + 0x20) = 0x3f800000;
    a1[0x21] = 0;
    a1[0x22] = 0;
    a1[0x23] = 0;
    a1[0x24] = 0;
    *(uint32_t *)(a1 + 0x25) = 0;
    *(uint32_t *)(a1 + 0x26) = 0;
    *(uint32_t *)((int64_t)a1 + 300) = 0xffffffff;
    a1[0x27] = 0;
    a1[0x28] = 0;
    *(uint16_t *)(a1 + 0x29) = 0;
    *(uint16_t *)((int64_t)a1 + 0x151) = 0;
    a1[0x2b] = 0;
    *(uint8_t *)(a1 + 0x2a) = 0;
    return a1;
}
}   // namespace f4m_142282340

// @f4 0x142282460
namespace f4m_142282460 {
struct Holder { void* ptr; };
Holder* FUN_142282460(Holder* h) { memset(h, 0, sizeof(*h)); return h; }
}   // namespace f4m_142282460

// @f4 0x142282470
namespace f4m_142282470 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};


Object2* FUN_142282470(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace f4m_142282470

// @f4 0x1422824a0
namespace f4m_1422824a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};


Object* FUN_1422824a0(Object* apArg1, void* apArg2, int apArg3, void* apArg4)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg4;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m14 = apArg3;
    return apArg1;
}
}   // namespace f4m_1422824a0

// @f4 0x1422824c0
namespace f4m_1422824c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};


Object* FUN_1422824c0(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    return apArg1;
}
}   // namespace f4m_1422824c0

// @f4 0x1422824e0
namespace f4m_1422824e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    uint8_t pad18[0x8];
    void* m20; // +0x20
    void* m28; // +0x28
    __int64 m30; // +0x30
    void* m38; // +0x38
    __int64 m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    unsigned char m68; // +0x68
    uint8_t pad69[0x7];
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
};

void FUN_1423ebe20(Object*, void*, int, void*) throw();
Object* FUN_1422824e0(Object* apArg1, void* apArg2, int32_t apArg3, void* apArg4)
{
    apArg1->m30 = -1;
    (&apArg1->m40)[0] = -1;
    apArg1->m38 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m28 = 0;
    apArg1->m20 = 0;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    (&apArg1->m88)[0] = 0;
    apArg1->m90 = 0;
    apArg1->m0 = apArg2;
    apArg1->m8 = ((uint8_t*)apArg2 + ((unsigned __int64)(unsigned int)apArg3) * 8);
    apArg1->m10 = apArg4;
    FUN_1423ebe20(apArg1, apArg2, apArg3, apArg4);
    return apArg1;
}
}   // namespace f4m_1422824e0

// @f4 0x142282590
namespace f4m_142282590 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    unsigned int m38; // +0x38
    unsigned int m3c; // +0x3c
    unsigned short m40; // +0x40
};

void FUN_1423e76e0(void*);

void* FUN_142282590(Object* apArg1)
{
    FUN_1423e76e0(apArg1);
    apArg1->m40 = 0;
    apArg1->m38 = 0xbf800000;
    apArg1->m3c = 0xbf800000;
    return apArg1;
}
}   // namespace f4m_142282590

// @f4 0x1422826b0
namespace f4m_1422826b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x15f];
    unsigned char m180; // +0x180
    uint8_t pad181[0xf];
    void* m190; // +0x190
    void* m198; // +0x198
    void* m1a0; // +0x1a0
    void* m1a8; // +0x1a8
    unsigned char m1b0; // +0x1b0
    uint8_t pad1b1[0x15f];
    unsigned char m310; // +0x310
    uint8_t pad311[0x15f];
    unsigned char m470; // +0x470
    uint8_t pad471[0x38f];
    void* m800; // +0x800
    void* m808; // +0x808
    void* m810; // +0x810
    void* m818; // +0x818
    uint8_t pad820[0x8];
    void* m828; // +0x828
    uint8_t pad830[0x430];
    void* mc60; // +0xc60
    void* mc68; // +0xc68
    void* mc70; // +0xc70
    uint8_t padc78[0xc];
    unsigned short mc84; // +0xc84
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x10];
    Object5* m10; // +0x10
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf3();
    virtual void vf2();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void* vf15(void*);
};

struct Object5
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

struct Object6
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern Object4* DAT_146577eb0;
void* FUN_14210ec90(void*);
void* FUN_142282340(void*);

void* FUN_1422826b0(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    FUN_142282340(&apArg1->m20);
    void* value4;
    if (!apArg2->m10->m10)
    {
        void* result2 = DAT_146577eb0->vf15(apArg2->m10);
        value4 = result2;
    }
    else
    {
        value4 = apArg2->m10->m10->m30;
    }
    Object6* sub = (Object6*)&apArg1->m180;
    sub->m0 = 0;
    sub->m8 = value4;
    apArg1->m190 = sub;
    (&apArg1->m1a8)[0] = 0;
    (&apArg1->m1a0)[0] = 0;
    apArg1->m198 = 0;
    if ((&apArg1->m1a8)[0] != 0)
    {
        auto t1 = apArg1->m1a8;
        FUN_14210ec90(t1);
    }
    apArg1->m1a8 = 0;
    FUN_142282340(&apArg1->m1b0);
    FUN_142282340(&apArg1->m310);
    FUN_142282340(&apArg1->m470);
    apArg1->m828 = 0;
    apArg1->mc60 = 0;
    apArg1->mc68 = 0;
    apArg1->mc84 = 0;
    apArg1->mc70 = apArg3;
    apArg1->m800 = 0;
    apArg1->m808 = 0;
    apArg1->m810 = 0;
    apArg1->m818 = 0;
    return apArg1;
}
}   // namespace f4m_1422826b0

// @f4 0x142282830
namespace f4m_142282830 {
// src: PC_PDB_2019 0x142282830 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ee00a8[];
void FUN_1423e5af0(uint8_t*);

uint64_t FUN_142282830(uint8_t* a0)
{
    *(uint32_t*)(a0 + 0x8) = 1;
    ((uint64_t*)(a0))[0] = (uint64_t)DAT_142ee00a8;
    *(uint32_t*)(a0 + 0x20) = 1;
    *(uint32_t*)(a0 + 0x24) = 0x42c80000;
    ((uint64_t*)(a0 + 0x28))[0] = (uint64_t)0x42c80000;
    *(uint32_t*)(a0 + 0x1c) = 0;
    *(uint32_t*)(a0 + 0x30) = 0;
    ((uint32_t*)(a0 + 0x34))[0] = 0x3f800000;
    *(uint32_t*)(a0 + 0x39) = 0xff0000;
    *(uint8_t*)(a0 + 0x38) = (uint8_t)0x0;
    *(uint16_t*)(a0 + 0x3d) = (uint16_t)0x0;
    *(uint8_t*)(a0 + 0x3f) = (uint8_t)0x0;
    FUN_1423e5af0(a0);
    return (uint64_t)a0;
}
}   // namespace f4m_142282830

// @f4 0x142282950
namespace f4m_142282950 {
// src: PC_PDB_2019 0x142282950
// Scaleform HashSetBase<HashNode<const TextFormat*, Ptr<FontHandle>>>::~HashSetBase: drops the font handles of all used
// entries, marks them empty, frees the table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace Render
{
namespace Text
{
class TextFormat;

class FontHandle
{
public:
    void FUN_14210ec90();   // drops a reference (not bound to its name)
};
}
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->FUN_14210ec90();
    }

    C* pObject;
};

template <class C>
class IdentityHash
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
    };

    C First;
    U Second;
};

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorDH
{
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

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

    ~HashSetBase();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef HashNode<const Render::Text::TextFormat*, Ptr<Render::Text::FontHandle>, IdentityHash<const Render::Text::TextFormat*> > SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorDH<SetC, 2> SetAllocator;
typedef HashsetNodeEntry<SetC, SetHashF> SetEntry;

template <>
HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::~HashSetBase()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_142282950

// @f4 0x142282a70
namespace f4m_142282a70 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
namespace Scaleform
{
namespace Render
{
namespace Text
{

struct DocView;
struct Object2_142282a70;
struct Object3_142282a70;

struct DocView
{
    ~DocView();
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    Object3_142282a70* m28; // +0x28
    void* m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0x87];
    void* md8; // +0xd8
    unsigned char me0; // +0xe0
    uint8_t pade1[0x4f];
    void* m130; // +0x130
};

struct Object2_142282a70
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object3_142282a70
{
    void* m0; // +0x0
};

extern Object2_142282a70* DAT_146577eb0;
extern unsigned char DAT_142ee00f0[];
void* FUN_142067270(void*);
void FUN_14210ead0(void*);
void* FUN_14210eae0(void*);
void* FUN_14210ec90(void*);
void* FUN_14210ecb0(void*);
void* FUN_142284890(DocView*);
void* FUN_1423e93c0(void*);

// src: PC_PDB_2019 0x142282a70
DocView::~DocView()
{
    this->m0 = DAT_142ee00f0;
    FUN_142284890(this);
    void* value5 = this->m30;
    if (this->m30 != 0)
    {
        void* value2 = this->m30;
        FUN_142067270(this->m30);
        DAT_146577eb0->vf12(value2);
        value5 = value2;
    }
    Object3_142282a70* value6 = this->m28;
    this->m30 = 0;
    if (value6 != 0)
    {
        DAT_146577eb0->vf12(value6->m0);
        DAT_146577eb0->vf12(value6);
    }
    if (this->m130 != 0)
    {
        FUN_14210ec90(this->m130);
    }
    FUN_14210eae0(&this->me0);
    if (this->md8 != 0)
    {
        FUN_14210ec90(this->md8);
    }
    FUN_1423e93c0(&this->m50);
    if (this->m20 != 0)
    {
        FUN_14210ecb0(this->m20);
    }
    if (this->m18 != 0)
    {
        FUN_14210ec90(this->m18);
    }
    if (this->m10 != 0)
    {
        FUN_14210ecb0(this->m10);
    }
    FUN_14210ead0(this);
}
}
}
}
}   // namespace f4m_142282a70

// @f4 0x142282b90
namespace f4m_142282b90 {
namespace Scaleform {

class RefCountNTSImpl { public: void Release() const throw(); };
void FUN_14210ec90(void* p) throw();

namespace Render { namespace Text {

class ParagraphFormatter
{
public:
    void TreatBidirectionalTextInLine();
};

void ParagraphFormatter::TreatBidirectionalTextInLine()
{
    struct FormatDataEntry_
    {
        FormatDataEntry_() : first(0), second(0), third(0) {}
        ~FormatDataEntry_()
        {
            if (third)
                third->Release();
            if (second)
                FUN_14210ec90(second);
        }
        void* first;
        void* second;
        RefCountNTSImpl* third;
    };
    FormatDataEntry_ entry;
}

} }
}
}   // namespace f4m_142282b90

// @f4 0x142282bc0
namespace f4m_142282bc0 {
struct Heap_142282bc0
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 0x60
};

extern Heap_142282bc0* DAT_146577eb0;

namespace Scaleform {

class RefCountVImpl_FUN_14210ec90
{
public:
    void FUN_14210ec90() throw();
};

template <class T>
class Ptr
{
public:
    ~Ptr() throw()
    {
        if (pObject)
            pObject->Release();
    }
    T* pObject;
};

namespace Render {
namespace Text {

class TextFormat
{
public:
    ~TextFormat() throw();
    void Release() throw()
    {
        if (--RefCount == 0)
        {
            this->~TextFormat();
            DAT_146577eb0->Free(this);
        }
    }
    uint64_t pad;
    uint32_t RefCount;
};

class FontHandle : public RefCountVImpl_FUN_14210ec90
{
public:
    void Release() throw() { FUN_14210ec90(); }
};

class CompositionStringBase : public RefCountVImpl_FUN_14210ec90
{
public:
    void Release() throw() { FUN_14210ec90(); }
};

class GFxLineCursor
{
public:
    ~GFxLineCursor() throw();

    char pad0[8];
    Ptr<FontHandle> pLastFont;                  // 0x08
    char pad1[0x28 - 0x10];
    Ptr<CompositionStringBase> pComposStr;      // 0x28
    char pad2[0x70 - 0x30];
    Ptr<TextFormat> pCharIterFormat;            // 0x70
    char pad3[0xb0 - 0x78];
    Ptr<TextFormat> pCharInfoFormat;            // 0xb0
    char pad4[0x138 - 0xb8];
    Ptr<TextFormat> pRLFormat;                  // 0x138
    char pad5[352 - 0x140];
};

// src: PC_PDB_2019 0x142282bc0
GFxLineCursor::~GFxLineCursor() throw()
{
}

}
}
}
}   // namespace f4m_142282bc0

// @f4 0x142282c70
namespace f4m_142282c70 {
void FUN_14210ecb0(void* ptr);
void FUN_14210ec90(void* ptr);

struct Holder_142282c70
{
    uint8_t unk00[0x80];
    void* unk80;   
    void* unk88;   
};

void FUN_142282c70(Holder_142282c70* self)
{
    if (self->unk88)
        FUN_14210ecb0(self->unk88);
    if (self->unk80)
        FUN_14210ec90(self->unk80);
}
}   // namespace f4m_142282c70

// @f4 0x142282d00
namespace f4m_142282d00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
    uint8_t pad21[0x15f];
    unsigned char m180; // +0x180
    uint8_t pad181[0x27];
    void* m1a8; // +0x1a8
    unsigned char m1b0; // +0x1b0
    uint8_t pad1b1[0x15f];
    unsigned char m310; // +0x310
    uint8_t pad311[0x15f];
    unsigned char m470; // +0x470
    uint8_t pad471[0x397];
    void* m808; // +0x808
    void* m810; // +0x810
    void* m818; // +0x818
    uint8_t pad820[0x8];
    void* m828; // +0x828
    uint8_t pad830[0x430];
    void* mc60; // +0xc60
};

struct Object2
{
    uint8_t pad0[0xa0];
    unsigned char ma0; // +0xa0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
void FUN_14210ec90(void*);
void FUN_142282950(void*);
void FUN_142282bc0(void*);
void FUN_1423eac70(void*, void*);

void FUN_142282d00(Object* apArg1)
{
    if (apArg1->mc60 != 0)
    {
        FUN_1423eac70(&apArg1->m0->ma0, apArg1->mc60);
    }
    DAT_146577eb0->vf12(apArg1->m808);
    DAT_146577eb0->vf12(apArg1->m810);
    DAT_146577eb0->vf12(apArg1->m818);
    if (apArg1->m828 != 0)
    {
        FUN_14210ec90(apArg1->m828);
    }
    FUN_142282bc0(&apArg1->m470);
    FUN_142282bc0(&apArg1->m310);
    FUN_142282bc0(&apArg1->m1b0);
    if (apArg1->m1a8 != 0)
    {
        FUN_14210ec90(apArg1->m1a8);
    }
    FUN_142282950(&apArg1->m180);
    FUN_142282bc0(&apArg1->m20);
}
}   // namespace f4m_142282d00

// @f4 0x142282dc0
namespace f4m_142282dc0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226ea00(uint64_t);

void FUN_142282dc0(int64_t argument1)
{
  int *value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1 + 0x30);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_14226ea00((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace f4m_142282dc0

// @f4 0x142282e10
namespace f4m_142282e10 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* DAT_146577eb0;

void FUN_142282e10(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x4a;
    DAT_146577eb0->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_142282e10

// @f4 0x142282e40
namespace f4m_142282e40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_142282e40(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    if (apArg2->m8 != 0)
    {
        FUN_14210ebf0(apArg2->m8, apArg2);
    }
    if (apArg1->m8 != 0)
    {
        FUN_14210ec90(apArg1->m8);
    }
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_142282e40

// @f4 0x142282e90
namespace f4m_142282e90 {
void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

struct RefSlot_142282e90 {
    void* object;                     
};

struct Source_142282e90 {
    RefSlot_142282e90* first;         
    RefSlot_142282e90* second;        
};

struct Dest_142282e90 {
    void* field0;                     
    void* field1;                     
};

void* FUN_142282e90(Dest_142282e90* self, const Source_142282e90* source)
{
    self->field0 = source->first->object;
    RefSlot_142282e90* second = source->second;
    if (second->object)
        FUN_14210ebf0(second->object);
    if (self->field1)
        FUN_14210ec90(self->field1);
    return self->field1 = second->object;
}
}   // namespace f4m_142282e90

// @f4 0x142282ee0
namespace f4m_142282ee0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_142282ee0(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_142282ee0

// @f4 0x142282f30
namespace f4m_142282f30 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_142282f30(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_142282f30

// @f4 0x142282f70
namespace f4m_142282f70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_142282f70(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_142282f70

// @f4 0x142282fb0
namespace f4m_142282fb0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_142282fb0(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_142282fb0
