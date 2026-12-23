// src/f4staging/f4blk_1421a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1421ab070
namespace f4m_1421ab070 {
__int64 FUN_142936c92(__int64, __int64, __int64, __int64);

__int64 FUN_1421ab070(__int64 obj, __int64 obj2, __int64 value)
{
    __int64 ptr;
    __int64 ptr2;
    __int64 value2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 value3;
    __int64 result;
    ptr = *(__int64*)obj;
    ptr2 = ((value + 1) << 4) + ptr;
    value2 = value;
    if (*(__int64*)ptr2 != -2) {
        ptr3 = *(__int64*)((char*)ptr2 + 8);
        if (((unsigned int)*(int*)((char*)ptr3 + 0x1c) & *(__int64*)((char*)ptr + 8)) == value2) {
            again:
            ptr4 = *(__int64*)((char*)ptr2 + 8);
            ptr3 = (unsigned int)*(int*)((char*)ptr4 + 0x1c) & *(__int64*)((char*)ptr + 8);
            if (ptr3 == value) {
                value3 = *(__int64*)((char*)obj2 + 0x10);
                ptr3 = (unsigned int)*(int*)((char*)ptr4 + 0x20);
                if (ptr3 == value3) {
                    ptr3 = FUN_142936c92(*(__int64*)ptr4, *(__int64*)obj2, value3, ptr);
                    if ((unsigned int)ptr3 == 0) goto done;
                }
            }
            value2 = *(__int64*)ptr2;
            if (value2 == -1) goto done2;
            ptr = *(__int64*)obj;
            ptr2 = ((value2 + 1) << 4) + ptr;
            goto again;
            done:
            result = value2;
            goto done3;
        }
    }
    done2:
    result = ptr3 | -1;
    done3:
    return result;
}
}   // namespace f4m_1421ab070

// @f4 0x1421ab2e0
namespace f4m_1421ab2e0 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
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
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1421ab2e0(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421ab2e0

// @f4 0x1421ab340
namespace f4m_1421ab340 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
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
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1421ab340(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421ab340

// @f4 0x1421ab3a0
namespace f4m_1421ab3a0 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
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
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1421ab3a0(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421ab3a0

// @f4 0x1421ab6b0
namespace f4m_1421ab6b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1421ab6b0(Object* apArg1, void* apArg2)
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
}   // namespace f4m_1421ab6b0

// @f4 0x1421ab6f0
namespace f4m_1421ab6f0 {
namespace Scaleform { namespace GFx {

struct ASStringNode;

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr, size_t len);
};

struct ASStringNode
{
    char pad00[8];
    ASStringManager* pManager;          // 0x08
    char pad10[8];
    int32_t RefCount;                   // 0x18
    void ReleaseNode();
};

class ASString
{
public:
    // src: PC_PDB_2019 0x1421ab6f0
    void operator=(const char* pstr);
    ASStringNode* pNode;
};

void ASString::operator=(const char* pstr)
{
    ASStringManager* pmgr = pNode->pManager;
    size_t len = strlen(pstr);
    ASStringNode* pnew = pmgr->CreateStringNode(pstr, len);
    ++pnew->RefCount;
    ASStringNode* pold = pNode;
    if (--pold->RefCount == 0)
        pold->ReleaseNode();
    pNode = pnew;
}

} }
}   // namespace f4m_1421ab6f0

// @f4 0x1421ab750
namespace f4m_1421ab750 {
// src: PC_PDB_2019 0x1421ab750
namespace Scaleform { namespace GFx {

struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

struct ASStringKey {
    const char* pStr;
    unsigned __int64 HashValue;
    unsigned __int64 Length;
};

extern "C" int strncmp(const char* a, const char* b, size_t n);

bool operator==(ASStringNode* pnode, const ASStringKey& str)
{
    unsigned __int64 length = str.Length;
    if (pnode->Size != length)
        return false;
    if (!strncmp(pnode->pData, str.pStr, length))
        return true;
    return false;
}

}}
}   // namespace f4m_1421ab750

// @f4 0x1421ab780
namespace f4m_1421ab780 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0;
};

struct Object2
{
    void* m0;
    void* m8;
    uint8_t pad10[0x10];
    int m20;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

Object4* FUN_1421ac1a0(void*, void*, uint64_t, void*, uint64_t);

void* FUN_1421ab780(Object* apArg1, Object3* apArg2, Object* apArg3)
{
    auto t1 = apArg1->m0->m8;
    void* result = FUN_1421ac1a0(t1, (&apArg1->m0->m0)[0], (uint64_t)(uint32_t)apArg1->m0->m20, apArg3->m0->m0, (uint64_t)(uint32_t)apArg3->m0->m20);
    apArg2->m0 = result;
    ++((Object4*)result)->m18;
    return apArg2;
}
}   // namespace f4m_1421ab780

// @f4 0x1421ab7c0
namespace f4m_1421ab7c0 {
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        // src: symbol map
        struct ASStringNode
        {
            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;

            void AddRef() { RefCount++; }
        };

        // src: PC_PDB_2019
        class ASStringManager
        {
        public:
            // src: PC_PDB_2019 0x1421ac1a0
            ASStringNode* CreateStringNode(const char* pstr1, size_t l1, const char* pstr2, size_t l2);
        };

        // src: PC_PDB_2019
        class ASConstString
        {
        public:
            ASConstString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            ASStringNode* pNode;
        };

        // src: PC_PDB_2019 0x1421ab7c0
        class ASString : public ASConstString
        {
        public:
            ASString(ASStringNode* pnode) : ASConstString(pnode) {}

            ASString operator+(const char* pstr) const;
        };

        // src: PC_PDB_2019 0x1421ab7c0
        ASString ASString::operator+(const char* pstr) const
        {
            ASStringManager* pmanager = pNode->pManager;
            return ASString(pmanager->CreateStringNode(pNode->pData, pNode->Size, pstr, strlen(pstr)));
        }
    }
}
}   // namespace f4m_1421ab7c0

// @f4 0x1421ab810
namespace f4m_1421ab810 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned int m20; // +0x20
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned int m20; // +0x20
};

int FUN_142936d3e(void*, void*, int);

bool FUN_1421ab810(Object* apArg1, Object2* apArg2)
{
    if ((void*)apArg1->m0 == (void*)apArg2->m0)
    {
        return false;
    }
    int value = apArg2->m0->m20;
    int value2 = apArg1->m0->m20;
    int result = FUN_142936d3e(apArg1->m0->m0, apArg2->m0->m0, (apArg1->m0->m20 < apArg2->m0->m20 ? apArg1->m0->m20 : apArg2->m0->m20));
    if (result != 0)
    {
        return ((int)result < 0);
    }
    return ((unsigned int)value2 < (unsigned int)value);
}
}   // namespace f4m_1421ab810

// @f4 0x1421ab8a0
namespace f4m_1421ab8a0 {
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421ab8a0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421ab8a0

// @f4 0x1421ab8e0
namespace f4m_1421ab8e0 {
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421ab8e0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421ab8e0

// @f4 0x1421ab920
namespace f4m_1421ab920 {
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_1421ab420(void*, int);

void* FUN_1421ab920(void* apArg1, int apArg2)
{
    FUN_1421ab420(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421ab920

// @f4 0x1421ab960
namespace f4m_1421ab960 {
// src: PC_PDB_2019 0x1421ab960
//
// Hands back one string node from the manager's free list, filling the list
// first when it is empty. The node is unlinked from the list before it is
// returned.

namespace Scaleform { namespace GFx {

class ASStringManager;

// The block behind a string: its text, the manager that owns it, the node next
// in the free list and the number of strings pointing at it.
class ASStringNode
{
public:
    const char*      pData;        // +0x00
    ASStringManager* pManager;     // +0x08
    ASStringNode*    pNextAlloc;   // +0x10 the next free node; the lowercase text otherwise
    unsigned         RefCount;     // +0x18
    unsigned         HashFlags;    // +0x1c
    unsigned         Size;         // +0x20
};

// The counted base the engine's memory-side objects start from: a table of
// virtual functions and a reference count.
template <unsigned SID>
class RefCountBase
{
public:
    const void* vfptr;      // +0x00
    unsigned    RefCount;   // +0x08
    unsigned    Reserved;   // +0x0c
};

// Owns every string node of a movie: the set of the strings still in use and
// the pages the nodes and their text come from.
class ASStringManager : public RefCountBase<324>
{
public:
    ASStringNode* AllocStringNode();

private:
    void AllocateStringNodes();

    void*         StringSet;         // +0x10 the set of the strings kept alive
    void*         pHeap;             // +0x18
    ASStringNode* pFreeStringNodes;  // +0x20 the nodes handed out next
    void*         pStringNodePages;  // +0x28
    void*         pFreeTextBuffers;  // +0x30
    void*         pTextBufferPages;  // +0x38
    ASStringNode  EmptyStringNode;   // +0x40
    ASStringNode  NullStringNode;    // +0x68
    void*         pLog;              // +0x90
    void*         FileName;          // +0x98
};

ASStringNode* ASStringManager::AllocStringNode()
{
    if (!pFreeStringNodes)
        AllocateStringNodes();

    // The free list itself is the working pointer here: the head is read once,
    // and the node that follows it becomes the new head.
    ASStringNode*& pfree = pFreeStringNodes;
    ASStringNode* pnode = pfree;
    if (pnode)
        pfree = pnode->pNextAlloc;
    return pnode;
}

}}
}   // namespace f4m_1421ab960

// @f4 0x1421aba20
namespace f4m_1421aba20 {
struct Object;
struct Object2;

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
    virtual void* vf10(unsigned __int64, int);
    uint8_t pad8[0x10];
    Object2* m18;
    uint8_t pad20[0x10];
    void* m30;
};

struct Object2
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
    virtual void* vf10(unsigned __int64, int);
};

void FUN_1421abaf0(Object*, unsigned __int64);

void* FUN_1421aba20(Object* apArg1, unsigned __int64 apArg2)
{
    if ((apArg2) < 0x10)
    {
        if (apArg1->m30 == 0)
        {
            FUN_1421abaf0(apArg1, apArg2);
        }
        void* result = 0;
        void* entry = apArg1->m30;
        if (entry != 0)
        {
            result = entry;
            (&apArg1->m30)[0] = *(void**)entry;
        }
        return result;
    }
    else
    {
        return apArg1->m18->vf10(apArg2 + 1, 0);
    }
}
}   // namespace f4m_1421aba20

// @f4 0x1421aba80
namespace f4m_1421aba80 {
struct Object_1421aba80
{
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
    virtual void* unk50(uint32_t size, uint32_t alignment);
};

struct Node_1421aba80
{
    Node_1421aba80* unk00;
    void* owner;
    void* unk10;
    uint8_t unk18[0x13c0];
    Node_1421aba80* unk13d8;
};

struct Owner_1421aba80
{
    uint8_t unk00[0x18];
    Object_1421aba80* allocator;
    Node_1421aba80* unk20;
    Node_1421aba80* unk28;
};

void FUN_1421aba80(Owner_1421aba80* owner)
{
    Node_1421aba80* block = (Node_1421aba80*)owner->allocator->unk50(0x13e0, 0);
    if (block == 0)
        return;

    block->unk13d8 = owner->unk28;
    owner->unk28 = block;

    Node_1421aba80* node = block;
    for (uint32_t i = 0; i < 0x7f; ++i)
    {
        node->unk00 = 0;
        node->owner = owner;
        node->unk10 = owner->unk20;
        owner->unk20 = node;
        node = (Node_1421aba80*)((uint8_t*)node + 0x28);
    }
}
}   // namespace f4m_1421aba80

// @f4 0x1421abaf0
namespace f4m_1421abaf0 {
namespace Scaleform {
namespace GFx {
struct MemoryHeap {
    virtual void vf0() {} virtual void vf1() {} virtual void vf2() {}
    virtual void vf3() {} virtual void vf4() {} virtual void vf5() {}
    virtual void vf6() {} virtual void vf7() {} virtual void vf8() {}
    virtual void vf9() {}
    virtual void* Alloc(size_t size, unsigned flags) { return 0; }
};
struct TextPage {
    struct Entry { Entry* pNext; unsigned char pad[8]; };
    Entry Entries[126];
    TextPage* pNext;
    void* pRaw;
};
class ASStringManager {
    unsigned char pad0[0x18];
    MemoryHeap* pHeap;
    unsigned char pad1[0x10];
    TextPage::Entry* pFreeTextBuffers;
    TextPage* pTextBufferPages;
    void AllocateTextBuffers();
};
// src: PC_PDB_2019 0x1421abaf0
void ASStringManager::AllocateTextBuffers()
{
    void* raw = pHeap->Alloc(0x7f8, 0);
    TextPage* page = (TextPage*)(((uintptr_t)raw + 7) & ~(uintptr_t)7);
    if (!page) return;
    page->pRaw = raw;
    page->pNext = pTextBufferPages;
    pTextBufferPages = page;
    TextPage::Entry* e = page->Entries;
    for (int i = 0; i < 21; ++i) {
        TextPage::Entry* a = e+0;
        TextPage::Entry* b = e+1;
        TextPage::Entry* c = e+2;
        TextPage::Entry* d = e+3;
        TextPage::Entry* f = e+4;
        TextPage::Entry* g = e+5;
        a->pNext = pFreeTextBuffers;
        b->pNext = a;
        c->pNext = b;
        d->pNext = c;
        f->pNext = d;
        g->pNext = f;
        pFreeTextBuffers = g;
        e += 6;
    }
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421abaf0

// @f4 0x1421abb80
namespace f4m_1421abb80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    Object4* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned int m20; // +0x20
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    int m20; // +0x20
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

Object5* FUN_1421ac1a0(void*, void*, int, void*, __int64);
void* FUN_1421aca00(void*);

void FUN_1421abb80(Object2* apArg1, Object* apArg2)
{
    auto t1 = apArg1->m0->m8;
    Object5* result = (Object5*)(FUN_1421ac1a0(t1, apArg1->m0->m0, apArg1->m0->m20, apArg2->m0->m0, apArg2->m0->m20));
    ++result->m18;
    void* value2 = apArg1->m0;
    if (--apArg1->m0->m18 == 0)
    {
        FUN_1421aca00(value2);
    }
    apArg1->m0 = (Object4*)result;
}
}   // namespace f4m_1421abb80

// @f4 0x1421abbe0
namespace f4m_1421abbe0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0;
};

struct Object2
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    int m18;
    uint8_t pad1c[0x4];
    unsigned int m20;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

void* FUN_1421ac1a0(void*, void*, uint64_t, void*, uint64_t);
void FUN_1421aca00(void*);

void FUN_1421abbe0(Object* apArg1, void* apArg2, uint64_t apArg3)
{
    void* hoist0 = apArg1->m0->m8;
    Object3* result = (Object3*)(FUN_1421ac1a0(hoist0, apArg1->m0->m0, apArg1->m0->m20, apArg2, apArg3));
    ++result->m18;
    void* value2 = apArg1->m0;
    if (--apArg1->m0->m18 == 0)
    {
        FUN_1421aca00(value2);
        apArg1->m0 = (Object2*)result;
        return;
    }
    apArg1->m0 = (Object2*)result;
}
}   // namespace f4m_1421abbe0

// @f4 0x1421abcd0
namespace f4m_1421abcd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    Object4* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0xc];
    int m1c; // +0x1c
    int m20; // +0x20
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x14];
    int m1c; // +0x1c
    unsigned int m20; // +0x20
};

struct Object5
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};

Object5* FUN_1421ac1a0(void*, void*, int, void*, __int64);

Object5* FUN_1421abcd0(Object* apArg1, Object2* apArg2)
{
    void* hoist0 = apArg1->m0->m8;
    Object5* result = (Object5*)(FUN_1421ac1a0(hoist0, apArg1->m0->m0, apArg1->m0->m20, apArg2->m0->m0, apArg2->m0->m20));
    if ((apArg1->m0->m1c & 0x8000000) != 0 && (apArg2->m0->m1c & 0x8000000) != 0)
    {
        result->m1c |= 0x8000000;
    }
    return result;
}
}   // namespace f4m_1421abcd0

// @f4 0x1421abd80
namespace f4m_1421abd80 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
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
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1421abd80(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421abd80

// @f4 0x1421abdf0
namespace f4m_1421abdf0 {
namespace Scaleform { namespace GFx {

struct ASStringNode;

struct ASStringNodeData
{
    const char* pData;                  // 0x00
    class ASStringManager* pManager;    // 0x08
    char pad10[8];
    int32_t RefCount;                   // 0x18
    char pad1c[4];
    uint32_t Size;                      // 0x20
    char pad24[4];
};

struct ASStringNode : ASStringNodeData
{
    void ReleaseNode();
};

class ASStringManager
{
public:
    char pad00[0x40];
    ASStringNode EmptyStringNode;       // 0x40
};

class ASString
{
public:
    // src: PC_PDB_2019 0x1421abdf0
    void Clear();
    ASStringNode* pNode;
};

void ASString::Clear()
{
    ASStringNode* pempty = &pNode->pManager->EmptyStringNode;
    ++pempty->RefCount;
    ASStringNode* pold = pNode;
    if (--pold->RefCount == 0)
        pold->ReleaseNode();
    pNode = pempty;
}

} }
}   // namespace f4m_1421abdf0

// @f4 0x1421abe30
namespace f4m_1421abe30 {
extern uint64_t FUN_1421abe60(uint64_t, uint64_t, uint64_t, uint64_t);

int64_t * FUN_1421abe30(uint64_t argument1,int64_t *argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5)
{
  int64_t value1;

  value1 = FUN_1421abe60((uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5));
  *argument2 = value1;
  *(int *)(value1 + 0x18) = *(int *)(value1 + 0x18) + 1;
  return argument2;
}
}   // namespace f4m_1421abe30

// @f4 0x1421abe60
namespace f4m_1421abe60 {
namespace Scaleform
{
class MemoryHeap;

// src: PC_PDB_2019 0x142124630
class String
{
public:
    static size_t BernsteinHashFunctionCIS(const void* data, size_t size, size_t seed);
};

namespace GFx
{
class ASStringManager;

// src: PC_PDB_2019 0x1421abe60
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: reasoned field names for the data, hash and length of a string lookup.
struct ASStringKey
{
    const char* pData;
    size_t Hash;
    size_t Length;
};

// src: PC_PDB_2019 0x1421ab070
template <class T>
class ASStringNodeHashFunc;
}

template <class T, int StatId>
struct AllocatorLH;

template <class T, class Hash>
class HashsetEntry
{
public:
    intptr_t NextInChain; // src: reasoned name for the chain link preceding the value.
    T Value;
};

// src: PC_PDB_2019 0x1421ab070
template <class T, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
    struct Table
    {
        size_t EntryCount;
        size_t SizeMask;
    };

    Table* pTable;

    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t bucket) const;

    template <class Value>
    void add(void* heapAddress, const Value& value, size_t hash);

public:
    template <class Key>
    bool GetAlt(const Key& key, T* value) const
    {
        if (pTable)
        {
            const intptr_t index = findIndexCore(key, pTable->SizeMask & key.Hash);
            if (index >= 0)
            {
                *value = reinterpret_cast<const Entry*>(pTable + 1)[index].Value;
                return true;
            }
        }
        return false;
    }

    void Add(const T& value, const T node)
    {
        add(this, value, node->HashFlags);
    }
};

namespace GFx
{
// src: PC_PDB_2019 0x1421abe60
class ASStringManager
{
    // src: reasoned layout of the reference-counted base.
    virtual ~ASStringManager();
    long RefCount;

    typedef ASStringNodeHashFunc<ASStringNode*> NodeHash;
    HashSetBase<ASStringNode*, NodeHash, NodeHash, AllocatorLH<ASStringNode*, 324>,
        HashsetEntry<ASStringNode*, NodeHash> > StringSet;
    MemoryHeap* pHeap;
    ASStringNode* pFreeStringNodes;
    struct StringNodePage;
    StringNodePage* pStringNodePages;
    struct TextPage;
    void* pFreeTextBuffers;
    TextPage* pTextBufferPages;
    ASStringNode EmptyStringNode;

    void AllocateStringNodes(); // src: PC_PDB_2019 0x1421aba80

    ASStringNode* AllocStringNode() // src: reasoned name for taking a node from the free list.
    {
        if (!pFreeStringNodes)
            AllocateStringNodes();
        ASStringNode* pnode = pFreeStringNodes;
        if (pnode)
            pFreeStringNodes = pnode->pNextAlloc;
        return pnode;
    }

public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long stringFlags);
};

// src: PC_PDB_2019 0x1421abe60
ASStringNode* ASStringManager::CreateConstStringNode(
    const char* pstr, size_t length, unsigned long stringFlags)
{
    const unsigned long HashMask = 0x00ffffff; // src: reasoned name for the hash bits.
    const unsigned long ConstData = 0x40000000; // src: reasoned name for the constant-data flag.

    ASStringKey key;
    key.pData = pstr;
    const size_t hash = String::BernsteinHashFunctionCIS(pstr, length, 5381) & HashMask;
    key.Hash = hash;
    key.Length = length;

    ASStringNode* existing;
    if (StringSet.GetAlt(key, &existing))
    {
        existing->HashFlags |= stringFlags;
        return existing;
    }

    // Q14: Keep the inserted value separate from the pointer used to initialize the node.
    ASStringNode* const entry = AllocStringNode();
    ASStringNode* pnode = entry;
    if (pnode)
    {
        ASStringNode& node = *entry;
        ASStringNode*& lower = entry->pLower;
        pnode->RefCount = 0;
        node.Size = static_cast<unsigned int>(length);
        node.pData = pstr;
        node.HashFlags = static_cast<unsigned long>(hash) | stringFlags | ConstData;
        lower = 0;
        StringSet.Add(entry, pnode);
        return pnode;
    }
    return &EmptyStringNode;
}
}
}
}   // namespace f4m_1421abe60

// @f4 0x1421abf60
namespace f4m_1421abf60 {
// src: PC_PDB_2019 0x1421abf60
// Scaleform::GFx::ASStringManager::CreateStringNode

namespace Scaleform { namespace GFx {

class ASStringManager;

struct ASStringNode
{
    const char* pData;              // 0x00
    ASStringManager* pManager;      // 0x08
    ASStringNode* pNextAlloc;       // 0x10
    unsigned long RefCount;         // 0x18
    unsigned long HashFlags;        // 0x1C
    unsigned int Size;              // 0x20
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr);
    ASStringNode* CreateStringNode(const char* pstr, unsigned __int64 length);

private:
    unsigned char m_state[0x40];    // 0x00
    ASStringNode EmptyStringNode;   // 0x40
};

ASStringNode* ASStringManager::CreateStringNode(const char* pstr)
{
    if (!pstr)
        return &EmptyStringNode;
    return CreateStringNode(pstr, strlen(pstr));
}

} } // namespace Scaleform::GFx
}   // namespace f4m_1421abf60

// @f4 0x1421abf80
namespace f4m_1421abf80 {
// Scaleform::GFx::ASStringManager vftable
extern const void* const DAT_142ec3d38[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, const void* pinfo = 0);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    namespace Memory
    {
        inline void Free(void* p) { DAT_146577eb0->Free(p); }
    }

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    class String
    {
    public:
        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class C, class HashF>
    class HashsetEntry
    {
    public:
        __int64 NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        HashSetBase() : pTable(0) {}

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

        template <class K>
        bool GetAlt(const K& key, C* pvalue) const
        {
            __int64 index = findIndexAlt(key);
            if (index >= 0)
            {
                if (pvalue)
                    *pvalue = E(index).Value;
                return true;
            }
            return false;
        }

    private:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        const Entry& E(UPInt index) const { return *(((const Entry*)(pTable + 1)) + index); }

        template <class K>
        __int64 findIndexAlt(const K& key) const
        {
            if (pTable == 0)
                return -1;
            UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class K>
        __declspec(noalias) __int64 findIndexCore(const K& key, UPInt hashValue) const;

        template <class CRef>
        __declspec(noalias) void add(void* pheapAddr, const CRef& key, UPInt hashValue);

        TableType* pTable;
    };

    template <class C, class HashF, class AltHashF, int SID>
    class HashSetUncachedLH : public HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
    {
    public:
        template <class CRef>
        void Add(const CRef& key) { HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >::Add(this, key); }
    };

    namespace GFx
    {
        class ASStringManager;
        class LogState;

        struct ASStringNode
        {
            enum
            {
                Flag_HashMask = 0xFFFFFF,
                Flag_Builtin = 0x80000000,
                Flag_ConstData = 0x40000000,
                Flag_IsNull = 0x08000000
            };

            const char* pData;
            ASStringManager* pManager;
            union
            {
                ASStringNode* pLower;
                ASStringNode* pNextAlloc;
            };
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        struct ASStringKey
        {
            ASStringKey() {}
            ASStringKey(const char* pstr, UPInt hashValue, UPInt length)
                : pStr(pstr), HashValue(hashValue), Length(length)
            {
            }

            const char* pStr;
            UPInt HashValue;
            UPInt Length;
        };

        template <class C>
        class ASStringNodeHashFunc
        {
        public:
            UPInt operator()(const C& data) const { return data->HashFlags; }
            UPInt operator()(const ASStringKey& str) const { return str.HashValue; }
        };

        class ASStringManager;
    }

    // The ASStringManager vftable (DAT_142ec3d38, no symbol-map name) is stored by hand right after
    // the refcount base is built, where the compiler would store the real one.
    template <>
    inline RefCountBase<GFx::ASStringManager, 324>::RefCountBase()
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142ec3d38;
    }

    namespace GFx
    {
        // The game's ASStringManager vftable (DAT_142ec3d38) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringNodePage;
            struct TextPage
            {
                enum
                {
                    BuffSize = 16,
                    TextBufferCount = 126
                };

                struct Entry
                {
                    union
                    {
                        Entry* pNextAlloc;
                        char Buff[BuffSize];
                    };
                };

                Entry Entries[TextBufferCount];
                TextPage* pNext;
                void* pMem;
            };

            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASStringNode* CreateStringNode(const char* pstr1, UPInt l1, const char* pstr2, UPInt l2);
            ASStringNode* CreateStringNode(const char* pstr1, UPInt l1, const char* pstr2, UPInt l2, const char* pstr3, UPInt l3);

            char* AllocTextBuffer(UPInt length)
            {
                if (length < TextPage::BuffSize)
                {
                    if (!pFreeTextBuffers)
                        AllocateTextBuffers();
                    char* pbuffer = 0;
                    if (pFreeTextBuffers)
                    {
                        pbuffer = pFreeTextBuffers->Buff;
                        pFreeTextBuffers = pFreeTextBuffers->pNextAlloc;
                    }
                    return pbuffer;
                }
                return (char*)pHeap->Alloc(length + 1);
            }

            void FreeTextBuffer(char* pbuffer, UPInt length)
            {
                if (length < TextPage::BuffSize)
                {
                    TextPage::Entry* pentry = (TextPage::Entry*)pbuffer;
                    pentry->pNextAlloc = pFreeTextBuffers;
                    pFreeTextBuffers = pentry;
                }
                else
                {
                    Memory::Free(pbuffer);
                }
            }

            ASStringNode* AllocStringNode()
            {
                if (!pFreeStringNodes)
                    AllocateStringNodes();
                ASStringNode* pnode = pFreeStringNodes;
                if (pnode)
                    pFreeStringNodes = pnode->pNextAlloc;
                return pnode;
            }

        private:
            void AllocateStringNodes();
            void AllocateTextBuffers();
            void FreeStringNode(ASStringNode* pnode);
            char* AllocTextBuffer(const char* pbuffer, UPInt length);

        public:

            HashSetUncachedLH<ASStringNode*, ASStringNodeHashFunc<ASStringNode*>, ASStringNodeHashFunc<ASStringNode*>, 324> StringSet;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPage::Entry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            Ptr<LogState> pLog;
            StringLH FileName;
        };

        // src: PC_PDB_2019 0x1421abf80
        ASStringNode* ASStringManager::CreateStringNode(const char* pstr1, UPInt l1, const char* pstr2, UPInt l2, const char* pstr3, UPInt l3)
        {
            ASStringNode* pnode;
            UPInt length = l1 + l2 + l3;
            char* pbuffer = AllocTextBuffer(length);

            if (!pbuffer)
                return &EmptyStringNode;

            if (pstr1 && l1)
                memcpy(pbuffer, pstr1, l1);
            if (pstr2 && l2)
                memcpy(pbuffer + l1, pstr2, l2);
            if (pstr3 && l3 > 0)
                memcpy(pbuffer + l1 + l2, pstr3, l3);
            pbuffer[length] = 0;

            ASStringKey key;
            key.pStr = pbuffer;
            UPInt hashValue = String::BernsteinHashFunctionCIS(pbuffer, length) & ASStringNode::Flag_HashMask;
            key.HashValue = hashValue;
            key.Length = length;

            if (StringSet.GetAlt(key, &pnode))
            {
                FreeTextBuffer(pbuffer, length);
                return pnode;
            }

            if ((pnode = AllocStringNode()) != 0)
            {
                ASStringNode* result = pnode;
                pnode->RefCount = 0;
                pnode->Size = (unsigned)length;
                pnode->pData = pbuffer;
                pnode->HashFlags = (unsigned)hashValue;
                pnode->pLower = 0;
                StringSet.Add(pnode);
                return result;
            }
            FreeTextBuffer(pbuffer, length);
            return &EmptyStringNode;
        }
    }
}
}   // namespace f4m_1421abf80
