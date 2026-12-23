// src/f4staging/f4blk_142260000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14226e040
namespace f4m_14226e040 {
namespace Scaleform {

template <class C, class H>
class HashsetCachedEntry
{
public:
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    bool IsEmpty() const { return NextInChain == (int64_t)-2; }
    int64_t NextInChain;        // 0x00
    uint64_t HashValue;         // 0x08
    C Value;                    // 0x10
};

template <class C, int Id>
struct AllocatorLH {};

namespace Render { namespace Text {

class ParagraphFormat
{
public:
    struct HashFunctor
    {
        static uint64_t CalcHash(const ParagraphFormat& f);
    };
    void* pAllocator;
    uint32_t RefCount;
    uint32_t* pTabStops;
};

} }

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;    // 0x00
        uint64_t SizeMask;      // 0x08
    };

    Entry& E(uint64_t index) const { return *(Entry*)((char*)pTable + sizeof(TableType) + index * sizeof(Entry)); }

    template <class CRef>
    void Set(void* pmemAddr, const CRef& key);

    int64_t FindIndex(C key, uint64_t hashValue) const
    {
        uint64_t index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != index)
            return -1;
        for (;;)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                return index;
            index = e->NextInChain;
            if (index == (uint64_t)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, uint64_t hashValue);
};

// src: PC_PDB_2019 0x14226e040
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class CRef>
void HashSetBase<C, HashF, AltHashF, Allocator, Entry>::Set(void* pmemAddr, const CRef& key)
{
    C k = key;
    uint64_t hashValue = HashF::CalcHash(*k);
    if (pTable)
    {
        int64_t index = FindIndex(k, hashValue & pTable->SizeMask);
        if (index >= 0)
        {
            E(index).Value = k;
            return;
        }
    }
    add(pmemAddr, key, hashValue);
}

typedef Render::Text::ParagraphFormat PF;
template void HashSetBase<PF*, PF::HashFunctor, PF::HashFunctor, AllocatorLH<PF*, 74>, HashsetCachedEntry<PF*, PF::HashFunctor> >::Set<PF*>(void*, PF* const&);

}
}   // namespace f4m_14226e040

// @f4 0x14226e100
namespace f4m_14226e100 {
namespace Scaleform {
namespace Render { namespace Text {
class TextFormat {
public:
    struct HashFunctor {
        static size_t CalcHash(const TextFormat& format);
        size_t operator()(TextFormat* format) const { return CalcHash(*format); }
    };
};
} }

template<class T, int Stat> struct AllocatorLH;

template<class T, class Hash> class HashsetCachedEntry {
public:
    intptr_t NextInChain;
    size_t HashValue;
    T Value;
};

template<class T, class Hash, class AltHash, class Alloc, class Entry>
class HashSetBase {
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
        Entry Entries[1];
    };
    TableType* pTable;

    template<class K> void add(void* pmemAddr, const K& key, size_t hash);

    template<class K> intptr_t findIndexCore(const K& key, size_t hash) const {
        if (!pTable)
            return -1;
        size_t bucket = hash & pTable->SizeMask;
        intptr_t index = bucket;
        const Entry* entry = &pTable->Entries[index];
        if (entry->NextInChain != -2 && entry->HashValue == bucket) {
            for (;;) {
                if (entry->HashValue == bucket && entry->Value == key)
                    return index;
                index = entry->NextInChain;
                if (index == -1)
                    break;
                entry = &pTable->Entries[index];
            }
        }
        return -1;
    }
public:
    // src: PC_PDB_2019 0x14226e100
    template<class K> void Set(void* pmemAddr, const K& key) {
        size_t hash = Hash()(key);
        intptr_t index = findIndexCore(key, hash);
        if (index >= 0)
            pTable->Entries[index].Value = key;
        else
            add(pmemAddr, key, hash);
    }
};

typedef Render::Text::TextFormat TextFormat;
typedef TextFormat::HashFunctor TextHash;
typedef HashSetBase<TextFormat*, TextHash, TextHash, AllocatorLH<TextFormat*, 74>,
                    HashsetCachedEntry<TextFormat*, TextHash> > TextFormatSet;
template void TextFormatSet::Set<TextFormat*>(void*, TextFormat* const&);
}
}   // namespace f4m_14226e100

// @f4 0x14226e1c0
namespace f4m_14226e1c0 {
// src: PC_PDB_2019 0x14226e1c0

extern void FUN_142271e80(void* self, void* out, unsigned long long newCap);

struct Bucket_14226e1c0 {
    unsigned long long next;
    unsigned long long key;
    unsigned long long val;
};

struct Table_14226e1c0 {
    unsigned long long count;
    unsigned long long mask;
    Bucket_14226e1c0 buckets[1];
};

struct Hash_14226e1c0 {
    Table_14226e1c0* tab;
};

void fn_14226e1c0(Hash_14226e1c0* self, void* out, unsigned long long* val, unsigned long long hash) {
    Table_14226e1c0* t = self->tab;
    if (!t) {
        FUN_142271e80(self, out, 8);
    } else if (t->count * 5 > t->mask * 4 + 4) {
        FUN_142271e80(self, out, t->mask * 2 + 2);
    }
    t = self->tab;
    hash &= t->mask;
    self->tab->count++;
    t = self->tab;
    Bucket_14226e1c0* b = &t->buckets[hash];
    unsigned long long next = b->next;
    unsigned long long v;
    if (next == (unsigned long long)-2) {
        b->next = (unsigned long long)-1;
        v = *val;
    } else {
        unsigned long long mask = t->mask;
        unsigned long long idx = hash;
        do {
            idx = (idx + 1) & mask;
        } while (t->buckets[idx].next != (unsigned long long)-2);
        Bucket_14226e1c0* freeB = &t->buckets[idx];
        if (b->key == hash) {
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            v = *val;
            b->next = idx;
        } else {
            unsigned long long prev = b->key;
            Bucket_14226e1c0* p = &t->buckets[prev];
            while (p->next != hash) {
                prev = p->next;
                p = &t->buckets[prev];
            }
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            p->next = idx;
            v = *val;
            b->next = (unsigned long long)-1;
        }
    }
    b->key = hash;
    b->val = v;
}
}   // namespace f4m_14226e1c0

// @f4 0x14226e310
namespace f4m_14226e310 {
// src: PC_PDB_2019 0x14226e310

extern void FUN_142271fc0(void* self, void* out, unsigned long long newCap);

struct Bucket_14226e310 {
    unsigned long long next;
    unsigned long long key;
    unsigned long long val;
};

struct Table_14226e310 {
    unsigned long long count;
    unsigned long long mask;
    Bucket_14226e310 buckets[1];
};

struct Hash_14226e310 {
    Table_14226e310* tab;
};

void fn_14226e310(Hash_14226e310* self, void* out, unsigned long long* val, unsigned long long hash) {
    Table_14226e310* t = self->tab;
    if (!t) {
        FUN_142271fc0(self, out, 8);
    } else if (t->count * 5 > t->mask * 4 + 4) {
        FUN_142271fc0(self, out, t->mask * 2 + 2);
    }
    t = self->tab;
    hash &= t->mask;
    self->tab->count++;
    t = self->tab;
    Bucket_14226e310* b = &t->buckets[hash];
    unsigned long long next = b->next;
    unsigned long long v;
    if (next == (unsigned long long)-2) {
        b->next = (unsigned long long)-1;
        v = *val;
    } else {
        unsigned long long mask = t->mask;
        unsigned long long idx = hash;
        do {
            idx = (idx + 1) & mask;
        } while (t->buckets[idx].next != (unsigned long long)-2);
        Bucket_14226e310* freeB = &t->buckets[idx];
        if (b->key == hash) {
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            v = *val;
            b->next = idx;
        } else {
            unsigned long long prev = b->key;
            Bucket_14226e310* p = &t->buckets[prev];
            while (p->next != hash) {
                prev = p->next;
                p = &t->buckets[prev];
            }
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            p->next = idx;
            v = *val;
            b->next = (unsigned long long)-1;
        }
    }
    b->key = hash;
    b->val = v;
}
}   // namespace f4m_14226e310

// @f4 0x14226e460
namespace f4m_14226e460 {
__int64 FUN_14226f100(__int64);

__int64 FUN_14226e460(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1007;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 t3;
    __int64 t4;
    __int64 t10;
    __int64 t11;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    if (v1004 == (__int64)0) {
        v1005 = (__int64)((__int64)(-1));
        return (__int64)(v1005);
    }
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
    v1023 = (__int64)((__int64)FUN_14226f100((__int64)(v1007)) & (__int64)*(__int64*)((char*)(v1004) + 8));
    v1024 = (__int64)(v1023);
    v1025 = (__int64)(v1023 + (__int64)1);
    t3 = (__int64)(v1025 << (int)1);
    v1026 = (__int64)(v1023 + t3);
    t4 = (__int64)(v1026 << (int)3);
    v1027 = (__int64)(v1004 + t4);
    if ((__int64)*(__int64*)((char*)(v1027)) != (__int64)(-2)) {
        if ((__int64)*(__int64*)((char*)(v1027) + 8) == v1023) {
            L14226e4b0:;
            if ((__int64)*(__int64*)((char*)(v1027) + 8) == v1023) {
                if ((__int64)*(__int64*)((char*)(v1027) + 16) == v1007) goto L14226e4d7;
            }
            v1024 = (__int64)(*(__int64*)((char*)(v1027)));
            if (v1024 != (__int64)(-1)) {
                v1028 = (__int64)(v1024 + (__int64)1);
                t10 = (__int64)(v1028 << (int)1);
                v1029 = (__int64)(v1024 + t10);
                t11 = (__int64)(v1029 << (int)3);
                v1027 = (__int64)(v1004 + t11);
                goto L14226e4b0;
            }
        }
    }
    v1024 = (__int64)((__int64)(-1));
    L14226e4d7:;
    return (__int64)(v1024);
}
}   // namespace f4m_14226e460

// @f4 0x14226e4f0
namespace f4m_14226e4f0 {
// src: PC_PDB_2019 0x14226e4f0
// Scaleform HashSetBase<Render::Text::TextFormat*>::findIndex<const TextFormat*>: -1 for an empty table, otherwise
// hashes the format and returns the index of the matching entry in its bucket chain, or -1.


namespace Scaleform
{
namespace Render
{
namespace Text
{
class TextFormat
{
public:
    struct HashFunctor
    {
        unsigned __int64 operator()(const TextFormat* const& data) const { return CalcHash(*data); }
        unsigned __int64 operator()(TextFormat* const& data) const { return CalcHash(*data); }
        static unsigned __int64 CalcHash(const TextFormat& data);
    };
};
}
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
    {
    }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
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

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndex(const K& key) const;

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

typedef Render::Text::TextFormat* FormatPtr;
typedef Render::Text::TextFormat::HashFunctor FormatHash;
typedef HashsetCachedEntry<FormatPtr, FormatHash> FormatEntry;

typedef const Render::Text::TextFormat* ConstFormatPtr;

template <>
template <>
__int64 HashSetBase<FormatPtr, FormatHash, FormatHash, AllocatorLH<FormatPtr, 74>, FormatEntry>::findIndex<ConstFormatPtr>(
    const ConstFormatPtr& key) const
{
    if (!pTable)
        return -1;
    unsigned __int64 hashValue = FormatHash()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}
}   // namespace f4m_14226e4f0

// @f4 0x14226e780
namespace f4m_14226e780 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned short m18; // +0x18
    unsigned short m1a; // +0x1a
    unsigned short m1c; // +0x1c
    unsigned short m1e; // +0x1e
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    unsigned short m18; // +0x18
    unsigned short m1a; // +0x1a
    unsigned short m1c; // +0x1c
    unsigned short m1e; // +0x1e
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
};

void FUN_14226f650(Object*, void*, void*);

Object* FUN_14226e780(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    apArg1->m8 = 1;
    apArg1->m10 = 0;
    apArg1->m18 = apArg2->m18;
    apArg1->m1a = apArg2->m1a;
    apArg1->m1c = apArg2->m1c;
    apArg1->m1e = apArg2->m1e;
    apArg1->m20 = apArg2->m20;
    apArg1->m22 = apArg2->m22;
    FUN_14226f650(apArg1, apArg2->m10, apArg3);
    return apArg1;
}
}   // namespace f4m_14226e780

// @f4 0x14226e800
namespace f4m_14226e800 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    unsigned short m44; // +0x44
    unsigned short m46; // +0x46
    unsigned char m48; // +0x48
    uint8_t pad49[0x1];
    unsigned short m4a; // +0x4a
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    Object3* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    unsigned short m44; // +0x44
    unsigned short m46; // +0x46
    unsigned char m48; // +0x48
    uint8_t pad49[0x1];
    unsigned short m4a; // +0x4a
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void FUN_14210ebf0(void*);
void FUN_1421247a0(void*, void*, void*);

Object* FUN_14226e800(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    apArg1->m8 = 1;
    FUN_1421247a0(&apArg1->m10, &apArg2->m10, apArg2->m18);
    FUN_1421247a0(&apArg1->m20, &apArg2->m20, apArg2->m18);
    if (apArg2->m30 != 0)
    {
        ++apArg2->m30->m8;
    }
    apArg1->m30 = apArg2->m30;
    if (apArg2->m38 != 0)
    {
        FUN_14210ebf0(apArg2->m38);
    }
    apArg1->m38 = apArg2->m38;
    apArg1->m40 = apArg2->m40;
    apArg1->m44 = apArg2->m44;
    apArg1->m46 = apArg2->m46;
    apArg1->m48 = apArg2->m48;
    apArg1->m4a = apArg2->m4a;
    return apArg1;
}
}   // namespace f4m_14226e800

// @f4 0x14226e8a0
namespace f4m_14226e8a0 {
struct MemoryHeap
{
};

struct StringDH
{
    void* data;
    uint64_t length;
};

struct Allocator
{
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    MemoryHeap* pHeap;
};

struct SpacingFields
{
    uint16_t LetterSpacingValue;
    uint16_t FontSize;
};

union Spacing
{
    uint32_t volatile LetterSpacing;
    SpacingFields Fields;
};

struct TextFormat
{
    Allocator* pAllocator;
    uint32_t RefCount;
    StringDH FontList;
    StringDH Url;
    void* volatile pImageDesc;
    void* volatile pFontHandle;
    uint32_t volatile ColorV;
    Spacing spacing;
    uint8_t volatile FormatFlags;
    uint16_t volatile PresentMask;

    TextFormat* FUN_14226e8a0(Allocator* allocator);
};

extern "C" {
extern MemoryHeap* DAT_146577eb0;
void FUN_142123160(StringDH*, MemoryHeap*);
}

TextFormat* TextFormat::FUN_14226e8a0(Allocator* allocator)
{
    pAllocator = allocator;
    RefCount = 1;
    MemoryHeap* heap;
    if (allocator != 0)
        heap = allocator->pHeap;
    else
        heap = DAT_146577eb0;
    FUN_142123160(&FontList, heap);
    if (allocator != 0)
        heap = allocator->pHeap;
    else
        heap = DAT_146577eb0;
    FUN_142123160(&Url, heap);
    pImageDesc = 0;
    pFontHandle = 0;
    spacing.LetterSpacing = 0;
    FormatFlags = 0;
    PresentMask = 0;
    ColorV = 0xff000000;
    return this;
}
}   // namespace f4m_14226e8a0

// @f4 0x14226e920
namespace f4m_14226e920 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    void* m30; // +0x30
    void* m38; // +0x38
    unsigned int m40; // +0x40
    int m44; // +0x44
    unsigned char m48; // +0x48
    uint8_t pad49[0x1];
    unsigned short m4a; // +0x4a
};

extern void* DAT_146577eb0;
void FUN_142123160(void*, void*);

Object* FUN_14226e920(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 1;
    apArg1->m0 = 0;
    FUN_142123160(&apArg1->m10, (apArg2 != 0 ? apArg2 : DAT_146577eb0));
    FUN_142123160(&apArg1->m20, (apArg2 != 0 ? apArg2 : DAT_146577eb0));
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m44 = 0;
    apArg1->m48 = 0;
    apArg1->m4a = 0;
    apArg1->m40 = 0xff000000;
    return apArg1;
}
}   // namespace f4m_14226e920

// @f4 0x14226e9b0
namespace f4m_14226e9b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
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
void FUN_14226dd80(void*, void*);

void FUN_14226e9b0(Object* apArg1)
{
    void* tmp;
    if (apArg1->m0 != 0)
    {
        void* value = &apArg1->m0->m18;
        tmp = apArg1;
        FUN_14226dd80(value, &tmp);
    }
    DAT_146577eb0->vf12(apArg1->m10);
    apArg1->m10 = 0;
}
}   // namespace f4m_14226e9b0

// @f4 0x14226eab0
namespace f4m_14226eab0 {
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

Holder* FUN_14226eab0(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_14226eab0

// @f4 0x14226eb00
namespace f4m_14226eb00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_14226eb00(Object* apArg1, void* apArg2)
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
}   // namespace f4m_14226eb00

// @f4 0x14226eb40
namespace f4m_14226eb40 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    unsigned short m18; // +0x18
    unsigned short m1a; // +0x1a
    unsigned short m1c; // +0x1c
    unsigned short m1e; // +0x1e
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned short m18; // +0x18
    unsigned short m1a; // +0x1a
    unsigned short m1c; // +0x1c
    unsigned short m1e; // +0x1e
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
};

void FUN_14226f650(Object2*, void*);

void* FUN_14226eb40(Object2* apArg1, Object* apArg2)
{
    apArg1->m18 = apArg2->m18;
    apArg1->m1a = apArg2->m1a;
    apArg1->m1c = apArg2->m1c;
    apArg1->m1e = apArg2->m1e;
    apArg1->m20 = apArg2->m20;
    apArg1->m22 = apArg2->m22;
    FUN_14226f650(apArg1, apArg2->m10);
    return apArg1;
}
}   // namespace f4m_14226eb40

// @f4 0x14226ed80
namespace f4m_14226ed80 {
struct Allocator_14226ed80 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual uint32_t* unk50(size_t size, uint32_t flags);
    virtual void unk58();
    virtual void unk60(void* ptr);
};

struct Target_14226ed80 {
    uint64_t unk00;        
    uint64_t unk08;        
    uint32_t* data;        
};

extern void* DAT_146577eb0;

void FUN_14226ed80(Target_14226ed80* target, uint32_t value)
{
    (*reinterpret_cast<Allocator_14226ed80**>(&DAT_146577eb0))->unk60(target->data);
    target->data = 0;

    uint32_t* data = (*reinterpret_cast<Allocator_14226ed80**>(&DAT_146577eb0))->unk50((size_t)(value + 1) * 4, 0);
    target->data = data;
    *data = value;
}
}   // namespace f4m_14226ed80
