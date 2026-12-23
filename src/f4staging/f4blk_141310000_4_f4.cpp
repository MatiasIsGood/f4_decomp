// src/f4staging/f4blk_141310000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x141314390
namespace f4m_141314390 {
// Papyrus save game: reads a list of script names, each with the object type IDs
// that were bound to it, rebuilds a name -> type-set map and hands it to the caller.

class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

struct CachedString_FUN_141b41ca0 {
    CachedString_FUN_141b41ca0();
    BSFixedString str;
};

class ErrorMessageCore_FUN_14270a120 {
public:
    ErrorMessageCore_FUN_14270a120();
    virtual void Unk00();
};

class ErrorMessage_FUN_14270a140 : public ErrorMessageCore_FUN_14270a120 {
public:
    ~ErrorMessage_FUN_14270a140();
};

namespace BSScript {
namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ErrorMessage_FUN_14270a140 {
public:
    CachedErrorMessageImpl(T m) : message(m) {}
    virtual void Unk00();
    T message;                              // +0x08
    CachedString_FUN_141b41ca0 cached;      // +0x10
};
}
}

extern "C" const char DAT_142d8f538[];
extern const void* const DAT_142d8f6b0[];

void FUN_14270a120(void* self);
void FUN_14270a140(void* self);

struct LambdaCapture {
    const uint64_t& objHandle;
    LambdaCapture(const uint64_t& h) : objHandle(h) {}
};

struct LambdaErrorBase {
    void* vtable;
    __forceinline LambdaErrorBase() { FUN_14270a120(this); }
    __forceinline ~LambdaErrorBase() { FUN_14270a140(this); }
};

struct LambdaErrorHead : public LambdaErrorBase {
    const LambdaCapture* lambda;
    __forceinline LambdaErrorHead(const LambdaCapture& l)
    {
        vtable = (void*)DAT_142d8f6b0;
        lambda = &l;
    }
};

struct LambdaErrorMessage : public LambdaErrorHead {
    CachedString_FUN_141b41ca0 cached;
    __forceinline LambdaErrorMessage(const LambdaCapture& l)
        : LambdaErrorHead(l)
    {}
};

class SaveStream {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual int Read(uint32_t size, void* out);
};

template <class T>
static inline bool ReadValue(SaveStream* stream, T& out)
{
    __declspec(align(8)) T value;
    int result = stream->Read(sizeof(T), &value);
    if (result == 0)
        out = value;
    return result == 0;
}

static inline void* HeapAllocate(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

static inline void HeapFree(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}

__declspec(noalias) void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);

struct ObjectTypeInfo;
void FUN_1426ed160(ObjectTypeInfo* type);
int FUN_1426ed210(ObjectTypeInfo* type);
void FUN_1426ebfa0(ObjectTypeInfo* type);

struct TypePtr {
    TypePtr() : ptr(0) {}
    TypePtr(const TypePtr& other) : ptr(other.ptr)
    {
        if (other.ptr)
            FUN_1426ed160(other.ptr);
    }
    ~TypePtr()
    {
        ObjectTypeInfo* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            HeapFree(p);
        }
    }
    ObjectTypeInfo* ptr;
};

struct TypeEntry {
    TypePtr key;
    TypeEntry* next;                        // +0x08
};

extern char DAT_14380b50c[];
void FUN_1413033a0(void* entry);

struct TypeSet_FUN_141318270 {
    __declspec(noalias) TypeSet_FUN_141318270(uint32_t count);
    TypeSet_FUN_141318270() : capacity(0), free(0), good(0), sentinel((TypeEntry*)DAT_14380b50c), entries(0) {}
    ~TypeSet_FUN_141318270();
    void Swap(TypeSet_FUN_141318270& other)
    {
        uint32_t c = capacity; capacity = other.capacity; other.capacity = c;
        uint32_t f = free; free = other.free; other.free = f;
        uint32_t g = good; good = other.good; other.good = g;
        TypeEntry* s = sentinel; sentinel = other.sentinel; other.sentinel = s;
        TypeEntry* e = entries; entries = other.entries; other.entries = e;
    }
    uint32_t unk00;
    uint32_t capacity;                      // +0x04
    uint32_t free;                          // +0x08
    uint32_t good;                          // +0x0c
    TypeEntry* sentinel;                    // +0x10
    uint64_t allocator;                     // +0x18
    TypeEntry* entries;                     // +0x20
};

__declspec(noalias) void FUN_1412f9a60(TypeSet_FUN_141318270* set, void (*release)(void*), bool freeMemory);
void FUN_141303820(TypeSet_FUN_141318270* set)
{
    uint32_t oldCap = set->capacity;
    uint32_t newCap = oldCap ? (oldCap * 2) : 8;
    TypeEntry* oldEntries = set->entries;
    TypeEntry* newEntries = (TypeEntry*)HeapAllocate(sizeof(TypeEntry) * newCap);
    for (uint32_t i = 0; i < newCap; ++i)
        newEntries[i].next = 0;
    set->capacity = newCap;
    set->free = newCap;
    set->good = newCap;
    set->entries = newEntries;
    if (oldEntries) {
        for (uint32_t i = 0; i < oldCap; ++i) {
            if (oldEntries[i].next) {
                uint32_t h;
                FUN_141b10830(&h, oldEntries[i].key.ptr, 0);
                TypeEntry* e = &newEntries[h & (newCap - 1)];
                e->key.ptr = oldEntries[i].key.ptr;
                e->next = set->sentinel;
                --set->free;
            }
        }
        HeapFree(oldEntries);
    }
}

inline TypeSet_FUN_141318270::~TypeSet_FUN_141318270()
{
    FUN_1412f9a60(this, FUN_1413033a0, true);
}

struct TypeSet {
    TypeSet(uint32_t count) : base(count) {}
    TypeSet() {}
    uint64_t header;
    TypeSet_FUN_141318270 base;
};

struct TypeSetHolder {
    TypeSetHolder() : refCount(0) {}
    long refCount;
    uint32_t pad04;
    TypeSet set;                            // +0x08 (base at +0x10)
};

struct TypeSetPtr {
    TypeSetPtr(TypeSetHolder* p) : ptr(p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }
    ~TypeSetPtr()
    {
        TypeSetHolder* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->set.base.~TypeSet_FUN_141318270();
            HeapFree(p);
        }
    }
    TypeSetHolder* operator->() const { return ptr; }
    TypeSetHolder* ptr;
};

struct MapEntry;
extern char DAT_14380db24[];
void FUN_14131a7d0(void* entry);

struct TypeMap_FUN_141318370 {
    __declspec(noalias) TypeMap_FUN_141318370(uint32_t count);
    TypeMap_FUN_141318370() : capacity(0), free(0), good(0), sentinel((MapEntry*)DAT_14380db24), entries(0) {}
    ~TypeMap_FUN_141318370();
    void Swap(TypeMap_FUN_141318370& other)
    {
        uint32_t c = capacity; capacity = other.capacity; other.capacity = c;
        uint32_t f = free; free = other.free; other.free = f;
        uint32_t g = good; good = other.good; other.good = g;
        MapEntry* s = sentinel; sentinel = other.sentinel; other.sentinel = s;
        MapEntry* e = entries; entries = other.entries; other.entries = e;
    }
    uint32_t unk00;
    uint32_t capacity;                      // +0x04
    uint32_t free;                          // +0x08
    uint32_t good;                          // +0x0c
    MapEntry* sentinel;                     // +0x10
    uint64_t allocator;                     // +0x18
    MapEntry* entries;                      // +0x20
};

__declspec(noalias) void FUN_141317470(TypeMap_FUN_141318370* map, void (*release)(void*), bool freeMemory);
struct MapEntry {
    BSFixedString key;
    TypeSetPtr value;
    MapEntry* next;
};
bool FUN_141317c50(TypeMap_FUN_141318370* map, MapEntry* entries, uint32_t hash, const CachedString_FUN_141b41ca0* key, const TypeSetPtr* value, bool* inserted)
{
    if (!entries)
        return false;
    uint32_t mask = map->capacity - 1;
    MapEntry* e = &entries[hash & mask];
    if (!e->next) {
        e->key.data = key->str.data;
        e->value.ptr = value->ptr;
        if (value->ptr) _InterlockedIncrement(&value->ptr->refCount);
        e->next = map->sentinel;
        --map->free;
        return true;
    }
    MapEntry* p = e;
    do {
        if (p->key.data == key->str.data) {
            p->value.ptr = value->ptr;
            return true;
        }
        p = p->next;
    } while (p != map->sentinel);
    if (!map->free)
        return false;
    MapEntry* slot = 0;
    do {
        map->good = (map->good - 1) & mask;
        if (!entries[map->good].next)
            slot = &entries[map->good];
    } while (!slot);
    --map->free;
    uint32_t homeHash;
    FUN_141b10830(&homeHash, e->key.data, 0);
    MapEntry* home = &entries[homeHash & (map->capacity - 1)];
    if (e == home) {
        slot->key.data = key->str.data;
        slot->value.ptr = value->ptr;
        slot->next = e->next;
        e->next = slot;
    } else {
        MapEntry* prev = home;
        while (prev->next != e) prev = prev->next;
        memcpy_s(slot, sizeof(MapEntry), e, sizeof(MapEntry));
        prev->next = slot;
        e->key.data = key->str.data;
        e->value.ptr = value->ptr;
        e->next = map->sentinel;
    }
    return true;
}
__declspec(noalias) void FUN_14131aa90(TypeMap_FUN_141318370* map);

inline TypeMap_FUN_141318370::~TypeMap_FUN_141318370()
{
    FUN_141317470(this, FUN_14131a7d0, true);
}

struct TypeMap {
    TypeMap(uint32_t count) : base(count) {}
    TypeMap() {}
    uint64_t header;
    TypeMap_FUN_141318370 base;
};

struct TypeMapHolder {
    TypeMapHolder() : refCount(0) {}
    long refCount;
    uint32_t pad04;
    TypeMap map;                            // +0x08 (base at +0x10)
};

struct TypeMapPtr {
    void Assign(TypeMapHolder* p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
        TypeMapHolder* old = ptr;
        if (old != p) {
            ptr = p;
            p = old;
        }
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->map.base.~TypeMap_FUN_141318370();
            HeapFree(p);
        }
    }
    TypeMapHolder* ptr;
};

class StringTable;
bool FUN_14270e130(StringTable* strings, SaveStream* stream, CachedString_FUN_141b41ca0* name);

class LoadContext {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a();
    virtual bool GetTypeInfo(uint64_t typeID, TypePtr* out);
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14();
    virtual StringTable* GetStrings();
};

class ErrorLog {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1a(); virtual void V1b();
    virtual void V1c(); virtual void V1d(); virtual void V1e(); virtual void V1f();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2a(); virtual void V2b();
    virtual void V2c(); virtual void V2d(); virtual void V2e(); virtual void V2f();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V3a(); virtual void V3b();
    virtual void V3c();
    virtual void PostError(const ErrorMessage_FUN_14270a140& error, int severity);
};

bool FUN_141314390(SaveStream* stream, LoadContext* context, ErrorLog* log, bool* outOk, TypeMapPtr* outMap)
{
    uint32_t count = 0;
    bool ok = ReadValue(stream, count);
    TypeMap map(count);
    for (uint32_t i = 0; i < count; ++i) {
        if (!ok)
            break;
        CachedString_FUN_141b41ca0 name;
        uint32_t typeCount = 0;
        ok = FUN_14270e130(context->GetStrings(), stream, &name) && ReadValue(stream, typeCount);
        TypeSet set(typeCount);
        for (uint32_t j = 0; j < typeCount; ++j) {
            if (!ok)
                break;
            uint64_t typeID = 0;
            ok = ReadValue(stream, typeID);
            if (ok) {
                TypePtr type;
                if (context->GetTypeInfo(typeID, &type)) {
                    uint32_t hash;
                    FUN_141b10830(&hash, type.ptr, 0);
                    for (;;) {
                        TypeEntry* entries = set.base.entries;
                        if (entries) {
                            uint32_t mask = set.base.capacity - 1;
                            TypeEntry* e = &entries[hash & mask];
                            if (!e->next) {
                                new (&e->key) TypePtr(type);
                                e->next = set.base.sentinel;
                                --set.base.free;
                                break;
                            }
                            TypeEntry* p = e;
                            do {
                                if (p->key.ptr == type.ptr)
                                    goto found;
                                p = p->next;
                            } while (p != set.base.sentinel);
                            TypeEntry* slot = 0;
                            if (set.base.free) {
                                do {
                                    set.base.good = (set.base.good - 1) & mask;
                                    TypeEntry* c = &entries[set.base.good];
                                    if (!c->next)
                                        slot = c;
                                } while (!slot);
                                --set.base.free;
                                uint32_t homeHash;
                                FUN_141b10830(&homeHash, e->key.ptr, 0);
                                TypeEntry* home = &entries[homeHash & (set.base.capacity - 1)];
                                if (e == home) {
                                    TypeEntry* next = e->next;
                                    new (&slot->key) TypePtr(type);
                                    slot->next = next;
                                    e->next = slot;
                                } else {
                                    TypeEntry* prev = home;
                                    while (prev->next != e)
                                        prev = prev->next;
                                    memcpy_s(slot, sizeof(TypeEntry), e, sizeof(TypeEntry));
                                    prev->next = slot;
                                    new (&e->key) TypePtr(type);
                                    e->next = set.base.sentinel;
                                }
                                break;
                            }
                        }
                        FUN_141303820(&set.base);
                    }
                found:;
                } else {
                    LambdaCapture cap(typeID);
                    { LambdaErrorMessage msg(cap); log->PostError(*reinterpret_cast<const ErrorMessage_FUN_14270a140*>(&msg), 2); }
                    *outOk = false;
                }
            }
        }
        if (ok) {
            if (set.base.capacity != set.base.free) {
                void* memory = HeapAllocate(sizeof(TypeSetHolder));
                TypeSetHolder* holder = memory ? new (memory) TypeSetHolder : 0;
                TypeSetPtr value(holder);
                set.base.Swap(value->set.base);
                uint32_t hash;
                FUN_141b10830(&hash, name.str.data, 0);
                bool inserted;
                while (!FUN_141317c50(&map.base, map.base.entries, hash, &name, &value, &inserted))
                    FUN_14131aa90(&map.base);
            }
        } else {
            log->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142d8f538), 2);
        }
    }
    if (ok && (map.base.capacity - map.base.free) != 0) {
        void* memory = HeapAllocate(sizeof(TypeMapHolder));
        TypeMapHolder* holder = memory ? new (memory) TypeMapHolder : 0;
        outMap->Assign(holder);
        map.base.Swap(outMap->ptr->map.base);
    }
    return ok;
}
}   // namespace f4m_141314390
