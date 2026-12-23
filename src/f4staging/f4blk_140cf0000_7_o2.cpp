// src/f4staging/f4blk_140cf0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x140cf7180
namespace f4m_140cf7180 {
// The head of a record: a 32-bit value followed by an embedded container
// starting at offset 8.
struct RecordHead
{
    int value;
    int unk04;
};

void FUN_141b41d70(void* container, void* other);

// src: reasoned name (stores the incoming value, initialises the embedded
// container and returns the record).
RecordHead* FUN_140cf7180(RecordHead* self, const int* value, void* other)
{
    self->value = *value;
    FUN_141b41d70((unsigned char*)self + 8, other);
    return self;
}
}   // namespace f4m_140cf7180

// @f4 0x140cf71b0
namespace f4m_140cf71b0 {
struct RefPtr {
    void* pointee;
};
void FUN_141b41d70(void*,void*);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

RefCountedHolder* FUN_140cf71b0(RefCountedHolder* self, const RefCountedHolder* rhs, const RefPtr* extra)
{
    self->unk00 = rhs->unk00;
    FUN_141b41d70((void*)&self->unk08, (void*)extra);
    return self;
}
}   // namespace f4m_140cf71b0

// @f4 0x140cf71e0
namespace f4m_140cf71e0 {
// src: reasoned name. Constructor of a small record holding an id, a BSFixedString name and an owner
// pointer, built from (owner, id, name); no RTTI or string names the record.

struct BSFixedString;
void FUN_141b41d70(BSFixedString* self, const BSFixedString* rhs);   // BSFixedString copy constructor

struct BSFixedString
{
    BSFixedString(const BSFixedString& rhs) { FUN_141b41d70(this, &rhs); }
    const char* data;
};

struct NamedIdRecord_140cf71e0
{
    NamedIdRecord_140cf71e0(void* owner, const uint32_t& id, const BSFixedString& name);

    uint32_t id;
    BSFixedString name;
    void* owner;
};

NamedIdRecord_140cf71e0::NamedIdRecord_140cf71e0(void* owner, const uint32_t& id, const BSFixedString& name)
    : id(id), name(name), owner(owner)
{
}
}   // namespace f4m_140cf71e0

// @f4 0x140cf7230
namespace f4m_140cf7230 {
void FUN_141b41d70(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140cf7230(char* arg0, char* arg1, char* arg2, char* arg3)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    *reinterpret_cast<char**>(arg0) = value1;
    FUN_141b41d70((arg0 + 0x8), arg3);
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace f4m_140cf7230

// @f4 0x140cf73f0
namespace f4m_140cf73f0 {
void FUN_140cf7410(void* apThis);

void* FUN_140cf73f0(void* apThis)
{
	FUN_140cf7410(apThis);
	return apThis;
}
}   // namespace f4m_140cf73f0

// @f4 0x140cf7410
namespace f4m_140cf7410 {
namespace SaveLoad {
struct BGSSaveLoadFile;

struct FixedString {
    const char* data;
    void FUN_141b41ca0();
};

struct AsyncRequest {
    unsigned taskTypeID;
    BGSSaveLoadFile* savefile;
    void (*taskFinishedCallback)(bool);
    FixedString previousSaveToDelete;

    AsyncRequest() : taskTypeID(0), savefile(0), taskFinishedCallback(0) {
        previousSaveToDelete.FUN_141b41ca0();
    }
};

struct PointerQueue {
    AsyncRequest* data[16];
    __declspec(align(64)) volatile unsigned start;
    char startCacheSpacing[124];
    __declspec(align(64)) volatile unsigned fetched;
    char fetchedCacheSpacing[124];
    __declspec(align(64)) volatile unsigned end;
    char endCacheSpacing[124];
    __declspec(align(64)) volatile unsigned allocated;
    char allocatedCacheSpacing[124];

    PointerQueue() {
        memset(data, 0, sizeof(data));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
    void FUN_140cf9020(AsyncRequest* request);
};

struct RequestQueue {
    AsyncRequest data[8];
    PointerQueue queued;
    PointerQueue free;
    RequestQueue();
};
// src: queue storage constructor in the save/load thread
RequestQueue::RequestQueue() {
    for (unsigned i = 0; i < 8; ++i)
        free.FUN_140cf9020(&data[i]);
}
}
}   // namespace f4m_140cf7410

// @f4 0x140cf7620
namespace f4m_140cf7620 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x80];
    uint32_t count080;
    char unknown084[0x7c];
    uint32_t count100;
    char unknown104[0x7c];
    uint32_t count180;
    char unknown184[0x7c];
    uint32_t count200;

    Buffers* FUN_140cf7620();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_140cf7620()
{
    memset(data, 0, sizeof(data));
    count080 = 0;
    count180 = 0;
    count100 = 0;
    count200 = 0;
    return this;
}
}   // namespace f4m_140cf7620

// @f4 0x140cf7690
namespace f4m_140cf7690 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct Src_140cf7690 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" Src_140cf7690* FUN_140cf7690(Src_140cf7690* self, const Src_140cf7690* other)
{
    self->unk00 = other->unk00;
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    FUN_141b41d70(&self->unk18, &other->unk18);
    return self;
}
}   // namespace f4m_140cf7690

// @f4 0x140cf76d0
namespace f4m_140cf76d0 {
class BSFixedString_FUN_141b41ca0
{
public:
    BSFixedString_FUN_141b41ca0() throw();
    const char* data;
};

class Obj_140cf76d0
{
public:
    Obj_140cf76d0() throw();
    uint32_t a;                          // 0x00
    void* b;                             // 0x08
    void* c;                             // 0x10
    BSFixedString_FUN_141b41ca0 name;    // 0x18
};

Obj_140cf76d0::Obj_140cf76d0() throw()
    : a(0), b(0), c(0)
{
}
}   // namespace f4m_140cf76d0

// @f4 0x140cf7900
namespace f4m_140cf7900 {
void FUN_142936d38(char*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140cf7900(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x110)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x118)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x120)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x128)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x130)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x138)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x140)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x148)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x150)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x158)) = 0;
    *reinterpret_cast<uint8_t*>((arg0 + 0x15C)) = static_cast<uint8_t>(0);
    FUN_142936d38(arg0, 0, 0x104);
    return arg0;
}
}   // namespace f4m_140cf7900

// @f4 0x140cf7a20
namespace f4m_140cf7a20 {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void FUN_140cf8360(Entry* entry);
void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* count);

void FUN_140cf7a20(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                FUN_140cf8360(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_140cf7a20

// @f4 0x140cf7a80
namespace f4m_140cf7a80 {
struct BGSSaveLoadFileEntry;  // BGSSaveLoadFileEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>
struct BGSSaveLoadFileEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140cf7a80();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSSaveLoadFileEntryPtrArray::FUN_140cf7a80()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140cf7a80

// @f4 0x140cf7ac0
namespace f4m_140cf7ac0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct RefCounted_140cf7ac0 {
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;             // 0x08
};

struct Item_140cf7ac0 {
    char pad00[0x10];
    RefCounted_140cf7ac0 handle;        // 0x10
};

void FUN_141b10fc0(BSTArrayBase*) throw();

struct ItemArray_140cf7ac0 : BSScrapArrayAllocator {
    BSTArrayBase base;                  // 0x18

    void FUN_140cf7ac0();
};

void ItemArray_140cf7ac0::FUN_140cf7ac0()
{
    if (data)
    {
        Item_140cf7ac0** p = (Item_140cf7ac0**)data;
        uint32_t count = base.size;
        if (count)
        {
            for (uint64_t n = count; n; --n, ++p)
            {
                Item_140cf7ac0* item = *p;
                if (item)
                {
                    RefCounted_140cf7ac0* handle = &item->handle;
                    if (AtomicDecrement(&handle->refCount) == 0)
                        handle->DeleteThis();
                }
            }
        }
        Deallocate();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140cf7ac0

// @f4 0x140cf7b30
namespace f4m_140cf7b30 {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void FUN_140cf8360(Entry* entry);
void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* count);

void FUN_140cf7b30(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                FUN_140cf8360(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_140cf7b30

// @f4 0x140cf7d30
namespace f4m_140cf7d30 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void FUN_140cfaca0(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_140cf7d30(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_140cfaca0(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140cf7d30

// @f4 0x140cf7e00
namespace f4m_140cf7e00 {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class RefObj_140364e60
{
public:
    virtual ~RefObj_140364e60();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry_140364e60
{
    void* key;
    RefObj_140364e60* value;
    Entry_140364e60* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table_140364e60
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry_140364e60* pTable;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void FUN_140cfacc0(Entry_140364e60* apEntry, RefObj_140364e60** apValue);
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);
void FUN_141b0f2e0(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void FUN_140cf7e00(Table_140364e60* apThis)
{
    if (apThis->pTable)
    {
        Entry_140364e60* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                FUN_140cfacc0(pEntry, &pEntry->value);
                RefObj_140364e60* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace f4m_140cf7e00

// @f4 0x140cf7ed0
namespace f4m_140cf7ed0 {
struct OwnedObject;

struct PoolEntry2;
struct PoolTable2;

void FUN_140cfacd0(void*, void*);
void FUN_141b41e60(void*);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);
void FUN_141b0f450(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct PoolTable2
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry2* entries;
};

struct PoolEntry2
{
    uint64_t unk00;
    uint64_t unk08;
    int64_t unk10;
};

void FUN_140cf7ed0(void* tablePtr)
{
    PoolTable2* table = (PoolTable2*)tablePtr;
    PoolEntry2* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->unk10 != 0)
                {
                    FUN_140cfacd0(entry, &entry->unk08);
                    entry->unk10 = 0;
                    FUN_141b41e60(&entry->unk08);
                }
                ++entry;
            } while (remaining != 0);
        }
        PoolEntry2* released = table->entries;
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)released, 0);
        table->count = 0;
        table->unk08 = 0;
        table->entries = nullptr;
        table->unk0c = 0;
    }
    else
    {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace f4m_140cf7ed0

// @f4 0x140cf7fc0
namespace f4m_140cf7fc0 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);

void FUN_140cf7fc0(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_140cf7fc0
