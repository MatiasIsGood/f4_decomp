// src/f4staging/f4blk_142110000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <atomic>

// @f4 0x142116170
namespace f4m_142116170 {
namespace ScaleformFile
{
    struct FileData;
    struct DBTraits;
}

namespace BSResource
{
    struct DAP
    {
        static void* Allocate(unsigned int aSize);
    };

    template <class T>
    class EntryDB
    {
    };

    template <class T, class U>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class TData, class TArgs, class TAlloc, unsigned int N>
    struct EntryCacheTraits
    {
    };

    struct CacheLock
    {
        volatile uint32_t lockWord;
        uint32_t operator=(const CacheLock& other)
        {
            lockWord = other.lockWord;
            return lockWord;
        }
    };

    template <class TTraits>
    class REntryCache
    {
    public:
        CacheLock m_lock;
        uint32_t m_pad04;
        void* m_entries;
        uint32_t m_capacity;
        uint32_t m_used;
        uint32_t m_freeCount;
        uint32_t m_bucketCount;
        uint32_t m_bucketMask;

        REntryCache();
    };

    // src: PC_PDB_2019 0x142116170
    template <>
    REntryCache<EntryCacheTraits<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs, DAP, 64> >::REntryCache()
    {
        CacheLock zero = { 0 };
        m_lock = zero;
        void* entries = DAP::Allocate(0x200);
        m_capacity = 0x40;
        m_used = 0;
        m_freeCount = 0;
        m_entries = entries;
        m_bucketCount = 0x10;
        m_bucketMask = 0;
        memset(entries, 0, 0x200);
    }
}
}   // namespace f4m_142116170

// @f4 0x142116320
namespace f4m_142116320 {
void FUN_141b41d40(void*);

void* FUN_142116320(void* apArg1)
{
    FUN_141b41d40(apArg1);
    return apArg1;
}
}   // namespace f4m_142116320

// @f4 0x142116340
namespace f4m_142116340 {
void FUN_141b41ca0(void*);

void* FUN_142116340(void* apArg1)
{
    FUN_141b41ca0(apArg1);
    return apArg1;
}
}   // namespace f4m_142116340

// @f4 0x142116360
namespace f4m_142116360 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141b41ca0(void*);

void* FUN_142116360(Object* apArg1)
{
    FUN_141b41ca0(apArg1);
    FUN_141b41ca0(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_142116360

// @f4 0x1421163a0
namespace f4m_1421163a0 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void FUN_141b41d70(void*, void*, void*);

Object* FUN_1421163a0(Object* apArg1, int apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    FUN_141b41d70(&apArg1->m8, apArg3, apArg3);
    return apArg1;
}
}   // namespace f4m_1421163a0

// @f4 0x1421164e0
namespace f4m_1421164e0 {
extern "C" {
char* FUN_141b41fe0(void* str);
void FUN_142116450(void* self, const char* name, const unsigned char* data, int size);
extern char DAT_142eb9778;
}

struct EntryInfo
{
    int count;
    int reserved;
    char name[8];
    unsigned char data[1];
};

struct HandleNode
{
    char pad[0x20];
    EntryInfo* info;
};

struct Handle
{
    HandleNode* node;
};

struct MemoryFile
{
    void* vptr;
    char base[0x28];
    HandleNode* handle;
};

MemoryFile* FUN_1421164e0(MemoryFile* self, Handle* arHandle)
{
    HandleNode* node = arHandle->node;
    EntryInfo* info = node->info;
    const unsigned char* data;
    if (info->count != 0)
        data = (const unsigned char*)info + 0x10;
    else
        data = 0;
    char* name = FUN_141b41fe0(info->name);
    FUN_142116450(self, name, data, node->info->count);
    self->vptr = &DAT_142eb9778;
    HandleNode* moved = arHandle->node;
    arHandle->node = 0;
    self->handle = moved;
    return self;
}
}   // namespace f4m_1421164e0

// @f4 0x1421165d0
namespace f4m_1421165d0 {
extern "C" void FUN_141b138c0(void* alloc, void* page);
extern "C" void FUN_141b13890(void* q);

struct Page_1421165d0 {
    uint64_t items[128];
    Page_1421165d0* next;
};

struct Arena_1421165d0 {
    void* alloc;
    Page_1421165d0* head;
    Page_1421165d0** tailNext;
    Page_1421165d0* tail;
    Page_1421165d0* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_1421165d0* cur, Page_1421165d0* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~Arena_1421165d0();
};

// Drains remaining uint64 items and releases active and free-list pages.
// src: PC_PDB_2019 0x1421165d0
Arena_1421165d0::~Arena_1421165d0() {
    while (count != 0) {
        Page_1421165d0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[128]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1421165d0* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_1421165d0

// @f4 0x142116740
namespace f4m_142116740 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object2
{
    uint8_t pad0[0x880];
    unsigned char m880;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x690];
    unsigned char m720;
};

struct Object4
{
    void* m0;
    void* m8;
};

extern __int64 DAT_146577f78;
extern unsigned char DAT_142eb9738[];
void FUN_141b41e60(void*);
void FUN_141b6d1a0(Object*);
void FUN_141b7dbe0(void*);
void FUN_142115480(void*, void*);
void FUN_1421177a0(void*);
void FUN_142117fc0(void*);

void FUN_142116740(Object* apArg1)
{
    apArg1->m0 = DAT_142eb9738;
    FUN_142117fc0(&apArg1->m100);
    Object3* sub2 = (Object3*)&apArg1->m100;
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 2;
        do
        {
            Object2* sub = (Object2*)sub2;
            FUN_142115480(&sub->m880, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    DAT_146577f78 = cur;
    Object4* cur2 = (Object4*)&sub2->m720;
    int cur3 = 1;
    do
    {
        --cur2;
        FUN_141b41e60(&cur2->m8);
        FUN_141b41e60(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    FUN_1421177a0(&sub2->m80);
    FUN_141b7dbe0(sub2->m88);
    FUN_141b6d1a0(apArg1);
}
}   // namespace f4m_142116740

// @f4 0x142116800
namespace f4m_142116800 {
struct StringPair_142116920;

struct FixedStringHandle_142116800;
void FUN_141b41e60(StringPair_142116920*);
void FUN_1421177a0(void* obj);
void FUN_141b7dbe0(void* ptr);

struct Object_142116800 {
    uint8_t unk000[0x80];
    uint8_t unk080[0x08];
    void* unk088;               
    uint8_t unk090[0x690];
    uint8_t unk720[0x10];       
};

void FUN_142116800(Object_142116800* self)
{
    char* cursor = (char*)self + 0x720;
    int i = 1;
    do {
        cursor -= 0x10;
        FUN_141b41e60((StringPair_142116920*)((FixedStringHandle_142116800*)(cursor + 8)));
        FUN_141b41e60((StringPair_142116920*)((FixedStringHandle_142116800*)cursor));
        --i;
    } while (i >= 0);
    FUN_1421177a0((char*)self + 0x80);
    FUN_141b7dbe0(self->unk088);
}
}   // namespace f4m_142116800

// @f4 0x142116890
namespace f4m_142116890 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_141b7dbe0(void*);
void FUN_1421177a0(void*);

void FUN_142116890(Object* apArg1)
{
    FUN_1421177a0(apArg1);
    FUN_141b7dbe0(apArg1->m8);
}
}   // namespace f4m_142116890

// @f4 0x1421168b0
namespace f4m_1421168b0 {
struct EntryNode_1421168b0 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_1421168b0* apEntry);
extern "C" void FUN_142118e80(void* apQueue, EntryNode_1421168b0* apEntry);

struct QueueSlot_1421168b0 {
    EntryNode_1421168b0* pHead;
    EntryNode_1421168b0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1421168b0* apEntry) {
        FUN_142118e80(this, apEntry);
    }
};

struct BucketQueue_1421168b0 {
    QueueSlot_1421168b0 Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1421168b0* apEntry) {
        uint32_t s = uiStep + (2U - 1U);
        Buckets[s & (2U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1421168b0 {
    uint64_t aHeader[304];
    BucketQueue_1421168b0 ReleaseQueue;
};

extern "C" EntryDBMgr_1421168b0* DAT_146577f78;

struct RHandle_1421168b0 {
    EntryNode_1421168b0* pEntry;
    ~RHandle_1421168b0();
};

// src: PC_PDB_2019 0x1421168b0
RHandle_1421168b0::~RHandle_1421168b0() {
    EntryNode_1421168b0* entry = pEntry;
    if (entry) {
        EntryDBMgr_1421168b0* db = DAT_146577f78;
        if (FUN_141b6e100(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_1421168b0

// @f4 0x142116920
namespace f4m_142116920 {
struct StringPair_142116920;
void FUN_141b41e60(StringPair_142116920* str);

struct LargeObject_142116920 {
    uint64_t unk000[196];
};

void FUN_142116920(LargeObject_142116920* self)
{
    char* cursor = (char*)self + 0x620;
    int i = 1;
    do {
        cursor -= 0x10;
        FUN_141b41e60((StringPair_142116920*)(cursor + 8));
        FUN_141b41e60((StringPair_142116920*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142116920

// @f4 0x142116980
namespace f4m_142116980 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141b41e60(void*);

void FUN_142116980(Object* apArg1)
{
    FUN_141b41e60(&apArg1->m8);
    FUN_141b41e60(apArg1);
}
}   // namespace f4m_142116980

// @f4 0x1421169e0
namespace f4m_1421169e0 {
struct RefCountedBlock_1421169e0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner_1421169e0
{
    uint8_t unk00[0x10];
    uint64_t block;
};

struct Object_1421169e0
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
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern Object_1421169e0* DAT_146577eb0;

void FUN_14210ead0(Owner_1421169e0* owner);

void FUN_1421169e0(Owner_1421169e0* owner)
{
    RefCountedBlock_1421169e0* block = (RefCountedBlock_1421169e0*)(owner->block & 0xfffffffffffffffcu);
    if (_InterlockedDecrement((long*)&block->unk08) == 0)
        DAT_146577eb0->unk60(block);
    FUN_14210ead0(owner);
}
}   // namespace f4m_1421169e0

// @f4 0x142116a20
namespace f4m_142116a20 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12(__int64);
};

extern unsigned char DAT_142eb9778[];
extern unsigned char DAT_146577eb0[];
extern unsigned char DAT_146577f78[];
bool FUN_141b6e100(__int64);
void FUN_14210ead0(__int64);
void FUN_142118e80(__int64, __int64);

void FUN_142116a20(__int64 a0)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned char v1013;
    unsigned int v1022;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1043;
    __int64 v1045;
    __int64 v1046;

    __int64 v1061;
    __int64 t4;
    __int64 t5;
    __int64 t8;
    __int64 t10;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 48));
    v1005 = (__int64)((__int64)DAT_142eb9778);
    v1006 = (__int64)((__int64)(a0));
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1005);
    if (v1004 != (__int64)0) {
        v1007 = (__int64)(v1004);
        v1008 = (__int64)((__int64)(*(__int64*)DAT_146577f78));
        v1013 = (unsigned char)FUN_141b6e100((__int64)(v1007));
        if (v1013 != (unsigned char)0) {
            v1022 = (unsigned int)(*(int*)((char*)(v1008) + 2480));
            v1023 = (__int64)(v1004);
            v1024 = (unsigned int)(v1022 + (unsigned int)1);
            v1025 = (unsigned int)(v1024 & (unsigned int)1);
            t4 = (__int64)(v1025 << (int)1);
            v1026 = (__int64)(v1025 + t4);
            v1027 = (__int64)(v1026 + (__int64)304);
            t5 = (__int64)(v1027 << (int)3);
            v1028 = (__int64)(v1008 + t5);
            FUN_142118e80((__int64)(v1028), (__int64)(v1023));
        }
    }
    v1043 = (__int64)(*(__int64*)((char*)(v1006) + 16));
    v1045 = (__int64)(v1043 & (__int64)(-4));
    t8 = (__int64)((__int64)&*(int*)((char*)(v1045) + 8));
    t10 = (int)_InterlockedDecrement((long*)(t8));
    if (t10 == (int)0) {
        v1046 = (__int64)((__int64)(*(__int64*)DAT_146577eb0));
        __assume(v1046 != 0);
        ((vc0*)(v1046))->s12((__int64)(v1045));
    }
    v1061 = (__int64)(v1006);
    FUN_14210ead0((__int64)(v1061));
    return;
}
}   // namespace f4m_142116a20

// @f4 0x142116ac0
namespace f4m_142116ac0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0efd0(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);

void FUN_142116ac0(int64_t argument1,uint32_t argument2)
{
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  FUN_141b0efd0((uint64_t)(DAT_1438cc980), (uint64_t)(argument1 + (uint64_t)argument2), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace f4m_142116ac0

// @f4 0x142116b10
namespace f4m_142116b10 {
// src: PC_PDB_2019 0x142116b10

namespace ScaleformFile { struct FileData; struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<ScaleformFile::FileData*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[136];
    EntryBucketQueue<EntryType, 2> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<ScaleformFile::DBTraits>* DAT_146577f78;

namespace BSResource {

template <>
RHandleType<
    Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs>,
    EntryDB<ScaleformFile::DBTraits>
>& RHandleType<
    Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs>,
    EntryDB<ScaleformFile::DBTraits>
>::operator=(Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<ScaleformFile::DBTraits>* db = DAT_146577f78;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_142116b10

// @f4 0x142116b90
namespace f4m_142116b90 {
void FUN_141b41ed0(void*);

void* FUN_142116b90(void* apArg1)
{
    FUN_141b41ed0(apArg1);
    return apArg1;
}
}   // namespace f4m_142116b90

// @f4 0x142116bb0
namespace f4m_142116bb0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141b41ed0(void*, void*);

void* FUN_142116bb0(Object2* apArg1, Object* apArg2)
{
    FUN_141b41ed0(apArg1, apArg2);
    FUN_141b41ed0(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace f4m_142116bb0

// @f4 0x142116d50
namespace f4m_142116d50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b6d030(void*, int);

void* FUN_142116d50(void* apArg1, int apArg2)
{
    FUN_141b6d030(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142116d50

// @f4 0x142116db0
namespace f4m_142116db0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142116740(void*, int);

void* FUN_142116db0(void* apArg1, int apArg2)
{
    FUN_142116740(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142116db0

// @f4 0x142116e10
namespace f4m_142116e10 {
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

void* FUN_142116e10(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142116e10

// @f4 0x142116e50
namespace f4m_142116e50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eb8ff8[];
void FUN_14210ead0(Object*, int);

void* FUN_142116e50(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142116e50

// @f4 0x142116ea0
namespace f4m_142116ea0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// src: symbol map (??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

class CArgs_142116ea0
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    void* FUN_142116ea0(uint32_t flags);

    BSFixedString UserArgs;   // 0x00
    BSFixedString NameText;   // 0x08
};

void* CArgs_142116ea0::FUN_142116ea0(uint32_t flags)
{
    this->CArgs_142116ea0::~CArgs_142116ea0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142116ea0

// @f4 0x142116f10
namespace f4m_142116f10 {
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

void* FUN_142116f10(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142116f10

// @f4 0x142116f50
namespace f4m_142116f50 {
// The owner whose second word is initialized by the reset call.
struct OwnerBlock
{
    uint64_t tag;    // 0x00
    uint64_t body;   // 0x08
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b41e60(void*);
void FUN_141b0f450(void*, int*);
void FUN_141b0f2e0(void*, void*, bool);

// Resets the block and, when asked to, runs the release pass.
void* FUN_142116f50(OwnerBlock* owner, int flags)
{
    FUN_141b41e60(&owner->body);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, owner, 0);
    }
    return owner;
}
}   // namespace f4m_142116f50

// @f4 0x142116fb0
namespace f4m_142116fb0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eb8ff8[];
void FUN_14210ead0(Object*, int);

void* FUN_142116fb0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142116fb0
