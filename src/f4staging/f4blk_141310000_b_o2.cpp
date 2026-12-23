// src/f4staging/f4blk_141310000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x14131b040
namespace f4m_14131b040 {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void FUN_14131b040(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Slot* slots = static_cast<Slot*>(DAT_1438cc980.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace f4m_14131b040

// @f4 0x14131b190
namespace f4m_14131b190 {
extern "C" {
    void FUN_1412d07d0(void* param);
    void FUN_1413191d0(void* param1, void* param2);
}

void FUN_14131b190(void* param, void* param2) {
    FUN_1412d07d0(param);
    FUN_1413191d0((uint8_t*)param + 8, (uint8_t*)param2 + 8);
}
}   // namespace f4m_14131b190

// @f4 0x14131b1c0
namespace f4m_14131b1c0 {
extern "C" {
    void FUN_1412d07d0(void* param);
    void FUN_1413191d0(void* param1, void* param2);
}

void FUN_14131b1c0(void* param_rcx, void* param_rdx, void* param_r8) {
    void* rbx = param_rcx;
    void* rdi = param_r8;

    FUN_1412d07d0(rbx);

    void* arg_rcx = (uint8_t*)rbx + 0x8;
    void* arg_rdx = rdi;

    FUN_1413191d0(arg_rcx, arg_rdx);
}
}   // namespace f4m_14131b1c0

// @f4 0x14131b1f0
namespace f4m_14131b1f0 {
extern "C" {
    void FUN_141b41ed0(void* param);
    void FUN_141319270(void* param1, void* param2);
}

void FUN_14131b1f0(void* param, void* param2) {
    FUN_141b41ed0(param);
    FUN_141319270((uint8_t*)param + 8, (uint8_t*)param2 + 8);
}
}   // namespace f4m_14131b1f0

// @f4 0x14131b220
namespace f4m_14131b220 {
extern "C" {
    void FUN_141b41ed0(void* param);
    void FUN_141319270(void* param1, void* param2);
}

void FUN_14131b220(void* param_rcx, void* param_rdx, void* param_r8) {
    void* rbx = param_rcx;
    void* rdi = param_r8;

    FUN_141b41ed0(rbx);

    void* arg_rcx = (uint8_t*)rbx + 0x8;
    void* arg_rdx = rdi;

    FUN_141319270(arg_rcx, arg_rdx);
}
}   // namespace f4m_14131b220

// @f4 0x14131b270
namespace f4m_14131b270 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_14131a5e0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14131b270(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_14131a5e0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14131b270

// @f4 0x14131b3c0
namespace f4m_14131b3c0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_14131a640(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14131b3c0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_14131a640(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14131b3c0

// @f4 0x14131b510
namespace f4m_14131b510 {
struct HashMap_14131b510
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141317ad0(HashMap_14131b510* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14131a980(HashMap_14131b510* map);

void FUN_14131b510(HashMap_14131b510* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141317ad0(map, map->entries, keyHash, key, value, &result))
        FUN_14131a980(map);
}
}   // namespace f4m_14131b510

// @f4 0x14131b5a0
namespace f4m_14131b5a0 {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);

struct FunctionTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool FUN_141317c50(Entry* storage, uint32_t hash, const void* const& key,
                       void* const& value, bool* inserted);
    void FUN_14131aa90();
    void FUN_14131b5a0(const void* const& key, void* const& value);
};

void FunctionTable::FUN_14131b5a0(const void* const& key, void* const& value)
{
    uint32_t hashValue;
    FUN_141b10830(&hashValue, key, 0);
    const uint32_t hash = hashValue;
    bool inserted;
    while (!FUN_141317c50(entries, hash, key, value, &inserted))
        FUN_14131aa90();
}
}   // namespace f4m_14131b5a0

// @f4 0x14131b870
namespace f4m_14131b870 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f748;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b71d28fc0f58e163d52c746c9185a6bc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_b71d28fc_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f748;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_14131b870

// @f4 0x14131b900
namespace f4m_14131b900 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b71d28fc...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdab71d28fcFuncImpl
{
    virtual Lambdab71d28fcFuncImpl* _Copy(void* where) = 0;
    virtual Lambdab71d28fcFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab71d28fcFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdab71d28fcFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14131b900

// @f4 0x14131b960
namespace f4m_14131b960 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1413150e0(void*);

void FUN_14131b960(Object* apArg1)
{
    FUN_1413150e0(&apArg1->m8);
}
}   // namespace f4m_14131b960

// @f4 0x14131b970
namespace f4m_14131b970 {
void* FUN_14131b970(void* value)
{
    return value;
}
}   // namespace f4m_14131b970

// @f4 0x14131b980
namespace f4m_14131b980 {
void* FUN_14131b980(void* value)
{
    return value;
}
}   // namespace f4m_14131b980

// @f4 0x14131b990
namespace f4m_14131b990 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14131b990(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14131b990

// @f4 0x14131b9a0
namespace f4m_14131b9a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f748;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b71d28fc0f58e163d52c746c9185a6bc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_b71d28fc_Move(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f748;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_14131b9a0

// @f4 0x14131ba30
namespace f4m_14131ba30 {
// src: reasoned name

extern unsigned char DAT_14380db30[];

void* FUN_14131ba30()
{
    return DAT_14380db30;
}
}   // namespace f4m_14131ba30

// @f4 0x14131ba40
namespace f4m_14131ba40 {
struct MemoryManager;
struct ScrapHeap;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
ScrapHeap* FUN_141b0e470(MemoryManager* manager);
void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, size_t alignment);

struct ScratchEntryAllocator
{
    void* FUN_14131ba40(size_t count);
};

void* ScratchEntryAllocator::FUN_14131ba40(size_t count)
{
    const size_t entrySize = 48;
    const size_t entryAlignment = 8;
    const size_t bytes = count * entrySize;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, entryAlignment);
}
}   // namespace f4m_14131ba40

// @f4 0x14131ba90
namespace f4m_14131ba90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_14131ba90(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_14131ba90

// @f4 0x14131baf0
namespace f4m_14131baf0 {
// The engine's fixed string; only its destructor is needed here.  src: reasoned name
class BSFixedString
{
public:
    ~BSFixedString();

    void* m_pData;  // 0x00
};

// The manager instance and its initialisation guard.  src: reasoned name
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

extern "C" void FUN_141b0f450(void* pObject, uint32_t* puiState);
extern "C" void FUN_141cf38f0(void* pBuffer);

// The manager, initialising the instance on first use.  src: reasoned name
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return (MemoryManager*)DAT_1438cc980;
}

// The script log writer's base, whose destructor is the next step of the chain.  src: reasoned name
class _FUN_14270a220
{
public:
    virtual ~_FUN_14270a220();
};

namespace GameScript
{
// The script log writer.  src: RTTI (class key)
class Logger : public _FUN_14270a220
{
public:
    virtual ~Logger() throw();

    uint8_t m_auUnk008[0x98];
    BSFixedString m_kName;  // 0xA0
    void* m_pBuffer;        // 0xA8
};
}

// Frees the log buffer and the name.  src: reasoned name
GameScript::Logger::~Logger() throw()
{
    void* pBuffer = m_pBuffer;
    if (pBuffer != NULL)
    {
        FUN_141cf38f0(pBuffer);
        GetMemoryManager()->Deallocate(pBuffer, false);
    }
}
}   // namespace f4m_14131baf0

// @f4 0x14131bb70
namespace f4m_14131bb70 {
struct Obj { uint8_t unknown0[0x28]; uint32_t f28; };
Obj* FUN_14131bc40();
void FUN_14131bd70(Obj* p, uint32_t v, bool flag);
// Resolves the current object and forwards it with its field set.
void FUN_14131bb70()
{
    Obj* p = FUN_14131bc40();
    if (p)
        FUN_14131bd70(p, p->f28, true);
}
}   // namespace f4m_14131bb70

// @f4 0x14131bba0
namespace f4m_14131bba0 {
// A lazy resource owner: resolves its resource on first use.  src: symbol
class LazyResourceOwner14131bc40 {
public:
    void* GetResource();
};

// Constructs the name string in place.  src: traced callee
extern "C" void* FUN_141b41ca0(void* pName);
// Returns the text held by the name string.  src: traced callee
extern "C" const char* FUN_141b41fe0(void* pName);
// Applies a named setting to the resource.  src: reasoned name
extern "C" void FUN_141cf3d20(void* pResource, const char* pName, bool bFlag);

// Ownership-checked string; only its destructor is needed here.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();
};

// The eight bytes of a name string.  src: reasoned name
struct NameHolder {
    char m_aucData[8];
};

// The object that supplies the name.  src: reasoned name
struct NameProvider {
    virtual void Unknown00();                 // +0x00
    virtual void GetName(NameHolder* pName);  // +0x08
};

// Applies the object's name to the resource and refreshes the cache at the
// requested level.  src: reasoned name
void FUN_14131bba0(LazyResourceOwner14131bc40* self, NameProvider* pObject,
                   int32_t iLevel)
{
    void* pResource = self->GetResource();
    if (pResource != NULL)
    {
        NameHolder name;
        FUN_141b41ca0(&name);
        pObject->GetName(&name);
        FUN_141cf3d20(pResource, FUN_141b41fe0(&name), false);
        ((BSFixedString*)&name)->~BSFixedString();
    }

    if (iLevel >= 2)
    {
        NameHolder name;
        FUN_141b41ca0(&name);
        pObject->GetName(&name);
        ((BSFixedString*)&name)->~BSFixedString();
    }
}
}   // namespace f4m_14131bba0

// @f4 0x14131bc40
namespace f4m_14131bc40 {
struct MemoryManager14131bc40;
extern MemoryManager14131bc40 DAT_1438cc980;
extern int DAT_1438cce00;
extern bool DAT_14380e140;
void FUN_141b0f450(MemoryManager14131bc40* pool, int* initFlag);
void* FUN_141b0efd0(MemoryManager14131bc40* pool, size_t size, uint32_t alignment, bool aligned);
const char* FUN_141b41fe0(void** str);
void* FUN_141cf37f0(void* mem, const char* path, const char* name, bool flag, uint32_t type, uint32_t flags);

struct LazyResourceOwner14131bc40 {
    char unk00[0x60];
    void* path;
    char unk68[0x38];
    void* name;
    void* resource;
    void* GetResource();
};

// src: reasoned name (creates the 0x58-byte resource on first use from the stored strings)
void* LazyResourceOwner14131bc40::GetResource()
{
    void* result = 0;
    if (DAT_14380e140) {
        if (!resource) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
            if (mem)
                result = FUN_141cf37f0(mem, FUN_141b41fe0(&path), FUN_141b41fe0(&name), true, 4, 0x800);
            resource = result;
        }
        result = resource;
    }
    return result;
}
}   // namespace f4m_14131bc40

// @f4 0x14131bd10
namespace f4m_14131bd10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14131baf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14131bd10(void* apArg1, int apArg2)
{
    FUN_14131baf0(apArg1, apArg2);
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
}   // namespace f4m_14131bd10

// @f4 0x14131be10
namespace f4m_14131be10 {
// Does nothing (an empty override or callback).
void FUN_14131be10()
{
}
}   // namespace f4m_14131be10

// @f4 0x14131be20
namespace f4m_14131be20 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14131be20(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14131be20

// @f4 0x14131be40
namespace f4m_14131be40 {
void FUN_141b45660();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &FUN_141b45660;
}

bool FUN_14131be40(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_14131be40

// @f4 0x14131be80
namespace f4m_14131be80 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_14131be80(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14131be80

// @f4 0x14131beb0
namespace f4m_14131beb0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_14131beb0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14131beb0
