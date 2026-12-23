// src/f4staging/f4blk_141a50000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141a5e000
namespace f4m_141a5e000 {
// src: PC_PDB_2019 0x141a5e000

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbScriptAssetLoader
{
public:
    struct ScriptEntry
    {
    };
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>;
}   // namespace f4m_141a5e000

// @f4 0x141a5e020
namespace f4m_141a5e020 {
void FUN_1417c8910(void*);
void FUN_141a5e280(void*);

void FUN_141a5e020(void* apArg1)
{
    FUN_141a5e280(apArg1);
    FUN_1417c8910(apArg1);
}
}   // namespace f4m_141a5e020

// @f4 0x141a5e050
namespace f4m_141a5e050 {
class Allocator_141a5e050 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern char DAT_14382a4d0;

void FUN_1414b01c0(void* obj);

struct Object_141a5e050 {
    uint32_t field00;
    uint32_t unk04;
    void* data;
    uint32_t field10;
    int32_t count;
    uint32_t unk18;
    uint32_t unk1c;
};

void FUN_141a5e050(Object_141a5e050* buffer)
{
    FUN_1414b01c0(&buffer->unk18);

    int32_t count = buffer->count;
    buffer->field10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        reinterpret_cast<Allocator_141a5e050&>(DAT_14382a4d0).unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141a5e050

// @f4 0x141a5e0b0
namespace f4m_141a5e0b0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141a5e0b0(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace f4m_141a5e0b0

// @f4 0x141a5e0e0
namespace f4m_141a5e0e0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141a5e0e0(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_141a5e0e0

// @f4 0x141a5e120
namespace f4m_141a5e120 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141a5e120(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a5e120

// @f4 0x141a5e170
namespace f4m_141a5e170 {
extern void* (__stdcall *DAT_142c175d0)(unsigned long index);   // TlsGetValue import slot
extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);       // 0x20
};

extern hkMemoryAllocator DAT_14382a4d0;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)DAT_142c175d0(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkStringPtr
{
public:
    ~hkStringPtr() throw();
    const char* m_stringAndFlag;
};

class hkContainerCharArray
{
public:
    ~hkContainerCharArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    char* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbScriptAssetLoader
{
public:
    // src: PC_PDB_2019 0x141a5e170
    struct ScriptEntry
    {
        static void operator delete(void* p, size_t nbytes)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
        }

        void* FUN_141a5e170(uint32_t flags);

        bool m_precompiled;                 // 0x00
        hkContainerCharArray m_content;     // 0x08
        hkStringPtr m_filePath;             // 0x18
    };
};

void* hkbScriptAssetLoader::ScriptEntry::FUN_141a5e170(uint32_t flags)
{
    this->ScriptEntry::~ScriptEntry();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_141a5e170

// @f4 0x141a5e200
namespace f4m_141a5e200 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141a5daf0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141a5e200(hkObj* self, uint32_t flags) {
    FUN_141a5daf0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a5e200

// @f4 0x141a5e280
namespace f4m_141a5e280 {
class Dummy;
class hkMemoryAllocator;
struct hkStringMapOperations {};

extern hkMemoryAllocator DAT_14382a4d0;     // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

namespace hkString
{
    void strFree(char* s, hkMemoryAllocator& a);
}

class hkbScriptAssetLoader
{
public:
    struct ScriptEntry;
};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    void clear();
    Dummy* getIterator() const;
    Dummy* getNext(Dummy* it) const;
    uint64_t getKey(Dummy* it) const;
    hkBool isValid(Dummy* it) const;
    char data[24];
};

template <typename V, typename Alloc>
class hkStringMap
{
public:
    typedef Dummy* Iterator;
    Iterator getIterator() const { return m_map.getIterator(); }
    const char* getKey(Iterator i) const { return (const char*)m_map.getKey(i); }
    Iterator getNext(Iterator i) const { return m_map.getNext(i); }
    hkBool isValid(Iterator i) const { return m_map.isValid(i); }
    void clear() { m_map.clear(); }

    hkCachedHashMap<hkStringMapOperations, Alloc> m_map;
};

template <typename V, typename Alloc>
class hkStorageStringMap : public hkStringMap<V, Alloc>
{
public:
    void clear();
};

template <typename V, typename Alloc>
void hkStorageStringMap<V, Alloc>::clear()
{
    for (typename hkStringMap<V, Alloc>::Iterator i = this->getIterator(); this->isValid(i); i = this->getNext(i))
        hkString::strFree(const_cast<char*>(this->getKey(i)), hkContainerHeapAllocator().get());
    hkStringMap<V, Alloc>::clear();
}

// src: PC_PDB_2019 0x141a5e280
template void hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry*, hkContainerHeapAllocator>::clear();
}   // namespace f4m_141a5e280

// @f4 0x141a5e370
namespace f4m_141a5e370 {
extern char DAT_14382a4d0;

// src: PC_PDB_2019 0x1417c8ad0
class Dummy;

// src: PC_PDB_2019 0x141654ea0
class hkMemoryAllocator;

// src: PC_PDB_2019 hkBool
class hkBool {
public:
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
struct hkStringMapOperations {
};

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
struct hkContainerHeapAllocator;

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    struct Elem;

    // src: PC_PDB_2019 0x1417c8ee0
    void insert(unsigned __int64 key, unsigned __int64 val);
    // src: PC_PDB_2019 0x1417c8ad0
    Dummy* findKey(unsigned __int64 key) const;
    // src: PC_PDB_2019 0x1417c8d60
    unsigned __int64 getKey(Dummy* it) const;
    // src: PC_PDB_2019 0x1417c90b0
    hkBool isValid(Dummy* it) const;

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> StringHashMap_141a5e370;

// src: PC_PDB_2019 0x141654ea0
namespace hkString {
char* strDup(const char* src, hkMemoryAllocator& alloc);
}

void FUN_1417c93d0(StringHashMap_141a5e370* map, Dummy* it, unsigned __int64 val);

struct Type_141a5e370;

// A string-keyed map: thin typed wrappers over the shared hash map.
struct StringMap_141a5e370 {
    Dummy* findKey(const char* key) const { return map.findKey((unsigned __int64)key); }
    hkBool isValid(Dummy* it) const { return map.isValid(it); }
    const char* getKey(Dummy* it) const { return (const char*)map.getKey(it); }
    void setValue(Dummy* it, Type_141a5e370* val) { FUN_1417c93d0(&map, it, (unsigned __int64)val); }
    void insert(const char* key, Type_141a5e370* val) { map.insert((unsigned __int64)key, (unsigned __int64)val); }

    StringHashMap_141a5e370 map;
};

// A string map that owns copies of its keys.
struct StorageStringMap_141a5e370 : StringMap_141a5e370 {
};

// Sets the value stored under key, copying the key when it is new, and returns the stored key.
const char* FUN_141a5e370(StorageStringMap_141a5e370* self, const char* key, Type_141a5e370* val)
{
    Dummy* it = self->findKey(key);
    if (!self->isValid(it))
    {
        key = hkString::strDup(key, *(hkMemoryAllocator*)&DAT_14382a4d0);
        self->insert(key, val);
    }
    else
    {
        key = self->getKey(it);
        self->setValue(it, val);
    }
    return key;
}
}   // namespace f4m_141a5e370

// @f4 0x141a5e420
namespace f4m_141a5e420 {
void FUN_1417c90b0(void*, void*);

void* FUN_141a5e420(void* apArg1, void* apArg2)
{
    FUN_1417c90b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141a5e420

// @f4 0x141a5e480
namespace f4m_141a5e480 {
void FUN_1414b0950(void* object);

void FUN_141a5e480(void* object)
{
    if (object != 0)
        FUN_1414b0950(object);
}
}   // namespace f4m_141a5e480

// @f4 0x141a5e4a0
namespace f4m_141a5e4a0 {
void FUN_1414b01c0();

void FUN_141a5e4a0(void)
{
    FUN_1414b01c0();
    return;
}
}   // namespace f4m_141a5e4a0

// @f4 0x141a5e4b0
namespace f4m_141a5e4b0 {
void FUN_1414b0e40(void* object);

void FUN_141a5e4b0(void* object)
{
    if (object != 0)
        FUN_1414b0e40(object);
}
}   // namespace f4m_141a5e4b0

// @f4 0x141a5e4d0
namespace f4m_141a5e4d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


void FUN_1414b01c0(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141a5e4d0(Object* apArg1)
{
    if (apArg1->m8 != 0)
    {
        HkRemoveReference(apArg1->m8);
    }
    apArg1->m8 = 0;
    FUN_1414b01c0(apArg1);
}
}   // namespace f4m_141a5e4d0

// @f4 0x141a5e530
namespace f4m_141a5e530 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_1414b0e10(void* apThis);

void FUN_141a5e530(void* apThis)
{
	if (apThis)
		FUN_1414b0e10(apThis);
}
}   // namespace f4m_141a5e530

// @f4 0x141a5e550
namespace f4m_141a5e550 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141a5e550(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a5e550

// @f4 0x141a5e560
namespace f4m_141a5e560 {
// src: REASONED 0x141a5e560

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hknpRefMaterial
{
public:
    hknpRefMaterial(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[88];
};

void* getDefaulthknpRefMaterialName()
{
    hknpRefMaterial data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace f4m_141a5e560

// @f4 0x141a5e580
namespace f4m_141a5e580 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


void FUN_1414b01c0(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141a5e580(Object* apArg1)
{
    if (apArg1->m8 != 0)
    {
        HkRemoveReference(apArg1->m8);
    }
    apArg1->m8 = 0;
    FUN_1414b01c0(apArg1);
}
}   // namespace f4m_141a5e580

// @f4 0x141a5e610
namespace f4m_141a5e610 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void FUN_141a5e610(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a5e610

// @f4 0x141a5e650
namespace f4m_141a5e650 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};


extern int DAT_145b02960;
void FUN_1414b01c0(Object*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* FUN_141a5e650(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        HkRemoveReference(apArg1->m8);
    }
    apArg1->m8 = 0;
    FUN_1414b01c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Object2* result2 = (Object2*)TlsGetValue(DAT_145b02960);
        result2->m58->vf2(apArg1, 0x18);
    }
    return apArg1;
}
}   // namespace f4m_141a5e650

// @f4 0x141a5e700
namespace f4m_141a5e700 {
void FUN_1417bf060(void* object);

void FUN_141a5e700(void* object)
{
    if (object != 0)
        FUN_1417bf060(object);
}
}   // namespace f4m_141a5e700

// @f4 0x141a5e720
namespace f4m_141a5e720 {
void FUN_141a5e720()
{
}
}   // namespace f4m_141a5e720

// @f4 0x141a5e730
namespace f4m_141a5e730 {
// src: PC_PDB_2019 0x141a5e730  static void* hknpMotionProperties::operator new(unsigned __int64, void* p)
void* FUN_141a5e730(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141a5e730

// @f4 0x141a5e740
namespace f4m_141a5e740 {
extern unsigned char DAT_145b0a680[];

void* FUN_141a5e740()
{
    return DAT_145b0a680;
}
}   // namespace f4m_141a5e740

// @f4 0x141a5e750
namespace f4m_141a5e750 {
void FUN_141a5e750()
{
}
}   // namespace f4m_141a5e750

// @f4 0x141a5e760
namespace f4m_141a5e760 {
// src: PC_PDB_2019 0x141a5e760

struct hkRefObj_141a5e760 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger_141a5e760 {
    uint8_t unk00[0x50];
    hkRefObj_141a5e760* m_pntr;
};

void target_141a5e760(hkbClipTrigger_141a5e760* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141a5e760

// @f4 0x141a5e840
namespace f4m_141a5e840 {
void FUN_141a5e840()
{
}
}   // namespace f4m_141a5e840

// @f4 0x141a5e850
namespace f4m_141a5e850 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5e850)

struct hkMemoryAllocator_141a5e850 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5e850 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5e850 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5e850*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5e850<Elem_141a5e850>;
}   // namespace f4m_141a5e850

// @f4 0x141a5e8c0
namespace f4m_141a5e8c0 {
void FUN_141a5e8c0()
{
}
}   // namespace f4m_141a5e8c0

// @f4 0x141a5e8d0
namespace f4m_141a5e8d0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a5e8d0)

struct hkMemoryAllocator_141a5e8d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5e8d0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141a5e8d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141a5e8d0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5e8d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5e8d0<Elem_141a5e8d0>;
}   // namespace f4m_141a5e8d0

// @f4 0x141a5e940
namespace f4m_141a5e940 {
void FUN_141a5e940()
{
}
}   // namespace f4m_141a5e940

// @f4 0x141a5e950
namespace f4m_141a5e950 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5e950)

struct hkMemoryAllocator_141a5e950 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5e950 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5e950 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5e950*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5e950<Elem_141a5e950>;
}   // namespace f4m_141a5e950

// @f4 0x141a5e9c0
namespace f4m_141a5e9c0 {
// src: PC_PDB_2019 0x141a5e9c0
class hkBaseObject {
public:
    virtual void FUN_141a5e9c0();
};

void hkBaseObject::FUN_141a5e9c0() {}
}   // namespace f4m_141a5e9c0

// @f4 0x141a5e9d0
namespace f4m_141a5e9d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5e9d0)

struct hkMemoryAllocator_141a5e9d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5e9d0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141a5e9d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5e9d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5e9d0<Elem_141a5e9d0>;
}   // namespace f4m_141a5e9d0

// @f4 0x141a5ea40
namespace f4m_141a5ea40 {
void FUN_141a5ea40()
{
}
}   // namespace f4m_141a5ea40

// @f4 0x141a5ea50
namespace f4m_141a5ea50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5ea50)

struct hkMemoryAllocator_141a5ea50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5ea50 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5ea50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5ea50*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5ea50<Elem_141a5ea50>;
}   // namespace f4m_141a5ea50

// @f4 0x141a5eac0
namespace f4m_141a5eac0 {
void FUN_141a5eac0()
{
}
}   // namespace f4m_141a5eac0

// @f4 0x141a5ead0
namespace f4m_141a5ead0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a5ead0)

struct hkMemoryAllocator_141a5ead0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5ead0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141a5ead0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141a5ead0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5ead0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5ead0<Elem_141a5ead0>;
}   // namespace f4m_141a5ead0

// @f4 0x141a5eb40
namespace f4m_141a5eb40 {
// src: PC_PDB_2019 0x141a5eb40
// Havok reflection "finish loaded object" hook for the dynamic tree storage
// type. The reflection metadata needs no post-load fixup for this type, so
// the body is intentionally empty.
void finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16(
    void* p, void* finishing)
{
}
}   // namespace f4m_141a5eb40

// @f4 0x141a5eb50
namespace f4m_141a5eb50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5eb50)

struct hkMemoryAllocator_141a5eb50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5eb50 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5eb50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5eb50*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5eb50<Elem_141a5eb50>;
}   // namespace f4m_141a5eb50

// @f4 0x141a5ebc0
namespace f4m_141a5ebc0 {
// src: PC_PDB_2019 0x141a5ebc0
// Havok reflection "finish loaded object" hook for the dynamic tree storage
// type. The reflection metadata needs no post-load fixup for this type, so
// the body is intentionally empty.
void finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr(
    void* p, void* finishing)
{
}
}   // namespace f4m_141a5ebc0

// @f4 0x141a5ebd0
namespace f4m_141a5ebd0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5ebd0)

struct hkMemoryAllocator_141a5ebd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5ebd0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141a5ebd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5ebd0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5ebd0<Elem_141a5ebd0>;
}   // namespace f4m_141a5ebd0

// @f4 0x141a5ed90
namespace f4m_141a5ed90 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5ed90)

struct hkMemoryAllocator_141a5ed90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5ed90 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5ed90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5ed90*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5ed90<Elem_141a5ed90>;
}   // namespace f4m_141a5ed90

// @f4 0x141a5edf0
namespace f4m_141a5edf0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5edf0)

struct hkMemoryAllocator_141a5edf0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5edf0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5edf0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5edf0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5edf0<Elem_141a5edf0>;
}   // namespace f4m_141a5edf0

// @f4 0x141a5ee50
namespace f4m_141a5ee50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5ee50)

struct hkMemoryAllocator_141a5ee50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5ee50 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5ee50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5ee50*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5ee50<Elem_141a5ee50>;
}   // namespace f4m_141a5ee50

// @f4 0x141a5eeb0
namespace f4m_141a5eeb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5eeb0)

struct hkMemoryAllocator_141a5eeb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5eeb0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5eeb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5eeb0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5eeb0<Elem_141a5eeb0>;
}   // namespace f4m_141a5eeb0

// @f4 0x141a5ef20
namespace f4m_141a5ef20 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a5ef20)

struct hkMemoryAllocator_141a5ef20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5ef20 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141a5ef20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141a5ef20() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5ef20*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5ef20<Elem_141a5ef20>;
}   // namespace f4m_141a5ef20

// @f4 0x141a5ef80
namespace f4m_141a5ef80 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5ef80)

struct hkMemoryAllocator_141a5ef80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5ef80 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5ef80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5ef80*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5ef80<Elem_141a5ef80>;
}   // namespace f4m_141a5ef80

// @f4 0x141a5efe0
namespace f4m_141a5efe0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5efe0)

struct hkMemoryAllocator_141a5efe0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a5efe0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141a5efe0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5efe0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5efe0<Elem_141a5efe0>;
}   // namespace f4m_141a5efe0
