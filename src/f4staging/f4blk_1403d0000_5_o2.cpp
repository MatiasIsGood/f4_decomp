// src/f4staging/f4blk_1403d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1403d5080
namespace f4m_1403d5080 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void FUN_1403db970(void* entry, void* field);
void FUN_141b14580(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void FUN_1403d5080(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_1403db970(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_1403d5080

// @f4 0x1403d5120
namespace f4m_1403d5120 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}

struct EntryValue
{
    void* resource;
};

struct Entry
{
    uint32_t key;
    EntryValue value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t allocationCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void FUN_1403db980(const uint32_t* key, EntryValue* value);

void FUN_1403d5120(ScatterTable* table)
{
    Entry* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                const uint32_t key = entry->key;
                FUN_1403db980(&key, &entry->value);
                entry->next = 0;
            }
        }
        FreeAllocation(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->freeSlotHint = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->freeSlotHint = 0;
    }
}
}   // namespace f4m_1403d5120

// @f4 0x1403d51f0
namespace f4m_1403d51f0 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_1403db990(uint32_t* key, uint64_t* value);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b0f450(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void FUN_1403d51f0(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                FUN_1403db990(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_1403d51f0

// @f4 0x1403d52c0
namespace f4m_1403d52c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}

struct Resource
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long referenceCount;
};

struct EntryValue
{
    Resource* resource;
};

struct Entry
{
    uint32_t key;
    EntryValue value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t allocationCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void FUN_1403db9a0(const uint32_t* key, EntryValue* value);

void FUN_1403d52c0(ScatterTable* table)
{
    Entry* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                const uint32_t key = entry->key;
                FUN_1403db9a0(&key, &entry->value);
                Resource* resource = entry->value.resource;
                entry->next = 0;
                if (resource && _InterlockedDecrement(&resource->referenceCount) == 0)
                    resource->DeleteThis();
            }
        }
        FreeAllocation(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->freeSlotHint = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->freeSlotHint = 0;
    }
}
}   // namespace f4m_1403d52c0

// @f4 0x1403d5390
namespace f4m_1403d5390 {
struct RefObject_1403d5390
{
    virtual void unk00(int flags) = 0;
    long refCount;                             
};

struct Object_1403d5390
{
    RefObject_1403d5390* object;               
    Object_1403d5390* next;                     
};

struct Table_1403d5390
{
    uint32_t unk00;                            
    uint32_t count;                            
    uint32_t unk08;                            
    uint32_t unk0c;                            
    uint64_t unk10;                            
    uint64_t unk18;                            
    Object_1403d5390* buckets;                  
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1403db9b0(Object_1403d5390* entry, Object_1403d5390* context);
void FUN_141b0f450(void*,int*);
void FUN_141b0f2e0(uint64_t*,void*,int);

void FUN_1403d5390(Table_1403d5390* table)
{
    Object_1403d5390* entry = table->buckets;
    if (entry != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_1403db9b0(entry, entry);
                    RefObject_1403d5390* object = entry->object;
                    entry->next = 0;
                    if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
                        object->unk00(1);
                }
                ++entry;
            } while (remaining != 0);
        }
        entry = table->buckets;
        if ((*reinterpret_cast<uint32_t*>(&DAT_1438cce00)) != 2)
            FUN_141b0f450(reinterpret_cast<uint8_t*>(&DAT_1438cc980), (int*)(reinterpret_cast<uint32_t*>(&DAT_1438cce00)));
        FUN_141b0f2e0((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), entry, false);
        table->count = 0;
        table->unk08 = 0;
        table->buckets = 0;
        table->unk0c = 0;
    } else {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace f4m_1403d5390

// @f4 0x1403d5710
namespace f4m_1403d5710 {
class TESForm;
class TESObjectCELL;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectCELL, 63>::~ConcreteFormFactory()
{
    FUN_140151c30(63);
    FUN_140151af0(this);
}
}   // namespace f4m_1403d5710

// @f4 0x1403d5840
namespace f4m_1403d5840 {
struct Member40
{
	char data[0x40];
};

struct Member80
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40 k40;
	Member80 k80;
};
void FUN_1403d49f0(void* apThis);
void FUN_1403023b0(void* apThis);
void FUN_1403d4b20(Object* apThis);

void FUN_1403d5840(Object* apThis)
{
	FUN_1403d49f0(&apThis->k80);
	FUN_1403023b0(&apThis->k40);
	FUN_1403d4b20(apThis);
}
}   // namespace f4m_1403d5840

// @f4 0x1403d58e0
namespace f4m_1403d58e0 {
extern void* DAT_142c87358[];
extern void* DAT_142c87340[];
void FUN_140434fc0(void* apThis);

void FUN_1403d58e0(void** apThis)
{
	*apThis = DAT_142c87358;
	FUN_140434fc0(apThis);
	*apThis = DAT_142c87340;
}
}   // namespace f4m_1403d58e0

// @f4 0x1403d5920
namespace f4m_1403d5920 {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_1403d5920
{
    virtual ~NiRefObject_1403d5920();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

extern void* DAT_1458d0a90; // the current instance

// src: reasoned
struct Holder_1403d5920
{
    void FUN_1403d5920();

    NiRefObject_1403d5920* object; // 0x00
};

// Drops the held reference and clears the current instance.
void Holder_1403d5920::FUN_1403d5920()
{
    NiRefObject_1403d5920* o = object;
    if (o && _InterlockedDecrement(&o->refCount) == 0)
    {
        o->DeleteThis();
    }
    DAT_1458d0a90 = NULL;
}
}   // namespace f4m_1403d5920

// @f4 0x1403d5980
namespace f4m_1403d5980 {
struct LOADED_CELL_DATA;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct EntryQueue;
struct Entry;

struct LOADED_CELL_DATA
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x2f];
    unsigned char m38;
    uint8_t pad39[0x2f];
    unsigned char m68;
    uint8_t pad69[0x2f];
    unsigned char m98;
    uint8_t pad99[0x27];
    unsigned char mc0;
    uint8_t padc1[0x17];
    unsigned char md8;
    uint8_t padd9[0x17];
    void* mf0;
    uint8_t padf8[0x8];
    int m100;
    uint8_t pad104[0x4];
    void* m108;
    uint8_t pad110[0x8];
    int m118;
    uint8_t pad11c[0x4];
    void* m120;
    uint8_t pad128[0x8];
    int m130;
    uint8_t pad134[0x4];
    void* m138;
    uint8_t pad140[0x8];
    int m148;
    uint8_t pad14c[0x4];
    void* m150;
    uint8_t pad158[0x8];
    int m160;
    uint8_t pad164[0x4];
    void* m168;
    uint8_t pad170[0x8];
    int m178;
    uint8_t pad17c[0xc];
    void* m188;
    Object9* m190;
    unsigned char m198;
    uint8_t pad199[0xf];
    unsigned char m1a8;
    uint8_t pad1a9[0xf];
    Object8* m1b8;
    Object7* m1c0;
    Object6* m1c8;
    Object5* m1d0;
    Object4* m1d8;
    Object3* m1e0;
    Object2* m1e8;
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object8
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object9
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30;
};

struct Object10
{
    uint8_t pad0[0x980];
    uint8_t queues[0x78 * 0x18];
    uint8_t pad14c0[0xc0];
    uint32_t m1580;
};

extern "C" Object10* DAT_1458e3f80;
void* FUN_1400aa980(void*);
extern "C" void FUN_1400f0440(EntryQueue*, Entry*);
void* FUN_1403d4190(void*);
void* FUN_1403d4f20(void*);
void* FUN_1403d5120(void*);
void FUN_1403d51f0(void*);
void* FUN_1403d52c0(void*);
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);
unsigned char FUN_141b6e100(void*);

void FUN_1403d5980(LOADED_CELL_DATA* apThis)
{
    if (apThis->m1e8 != 0)
    {
        Object2* value = apThis->m1e8;
        long c1 = _InterlockedDecrement((long*)&apThis->m1e8->m8);
        if (c1 == 0)
        {
            value->vf1();
        }
    }
    if (apThis->m1e0 != 0)
    {
        Object3* value3 = apThis->m1e0;
        long c2 = _InterlockedDecrement((long*)&apThis->m1e0->m8);
        if (c2 == 0)
        {
            value3->vf1();
        }
    }
    if (apThis->m1d8 != 0)
    {
        Object4* value5 = apThis->m1d8;
        long c3 = _InterlockedDecrement((long*)&apThis->m1d8->m8);
        if (c3 == 0)
        {
            value5->vf1();
        }
    }
    if (apThis->m1d0 != 0)
    {
        Object5* value7 = apThis->m1d0;
        long c4 = _InterlockedDecrement((long*)&apThis->m1d0->m8);
        if (c4 == 0)
        {
            value7->vf1();
        }
    }
    if (apThis->m1c8 != 0)
    {
        Object6* value9 = apThis->m1c8;
        long c5 = _InterlockedDecrement((long*)&apThis->m1c8->m8);
        if (c5 == 0)
        {
            value9->vf1();
        }
    }
    if (apThis->m1c0 != 0)
    {
        Object7* value11 = apThis->m1c0;
        long c6 = _InterlockedDecrement((long*)&apThis->m1c0->m8);
        if (c6 == 0)
        {
            value11->vf1();
        }
    }
    if (apThis->m1b8 != 0)
    {
        Object8* value13 = apThis->m1b8;
        long c7 = _InterlockedDecrement((long*)&apThis->m1b8->m8);
        if (c7 == 0)
        {
            value13->vf1();
        }
    }
    FUN_1400aa980(&apThis->m1a8);
    FUN_1400aa980(&apThis->m198);
    if (apThis->m190 != 0)
    {
        Object9* value17 = apThis->m190;
        long c8 = _InterlockedDecrement((long*)&apThis->m190->m30);
        if (c8 == 0)
        {
            value17->vf0(1);
        }
    }
    void* value23 = apThis->m188;
    if (apThis->m188 != 0)
    {
        void* value19 = apThis->m188;
        Object10* value20 = DAT_1458e3f80;
        unsigned char result11 = FUN_141b6e100(apThis->m188);
        if (result11 != 0)
        {
            const uint32_t& q = value20->m1580 + 0x7f;
            uint32_t index = q & 0x7f;
            EntryQueue* queue = (EntryQueue*)((uint8_t*)value20 + (uint64_t)index * 3 * 8 + 0x980);
            FUN_1400f0440(queue, (Entry*)value19);
        }
        value23 = value19;
    }
    if (apThis->m168 != 0)
    {
        FUN_141b111f0(&apThis->m168);
        apThis->m178 = 0;
    }
    FUN_141b10fc0(&apThis->m178);
    FUN_141b11250(&apThis->m168);
    if (apThis->m150 != 0)
    {
        FUN_141b111f0(&apThis->m150);
        apThis->m160 = 0;
    }
    FUN_141b10fc0(&apThis->m160);
    FUN_141b11250(&apThis->m150);
    if (apThis->m138 != 0)
    {
        FUN_141b111f0(&apThis->m138);
        apThis->m148 = 0;
    }
    FUN_141b10fc0(&apThis->m148);
    FUN_141b11250(&apThis->m138);
    if (apThis->m120 != 0)
    {
        FUN_141b111f0(&apThis->m120);
        apThis->m130 = 0;
    }
    FUN_141b10fc0(&apThis->m130);
    FUN_141b11250(&apThis->m120);
    if (apThis->m108 != 0)
    {
        FUN_141b111f0(&apThis->m108);
        apThis->m118 = 0;
    }
    FUN_141b10fc0(&apThis->m118);
    FUN_141b11250(&apThis->m108);
    if (apThis->mf0 != 0)
    {
        FUN_141b111f0(&apThis->mf0);
        apThis->m100 = 0;
    }
    FUN_141b10fc0(&apThis->m100);
    FUN_141b11250(&apThis->mf0);
    FUN_1403d4190(&apThis->md8);
    FUN_1403d4190(&apThis->mc0);
    FUN_1403d4f20(&apThis->m98);
    FUN_1403d52c0(&apThis->m68);
    FUN_1403d5120(&apThis->m38);
    FUN_1403d51f0(&apThis->m8);
}
}   // namespace f4m_1403d5980

// @f4 0x1403d5c40
namespace f4m_1403d5c40 {
void FUN_140124690(void*);
void FUN_14074b700(void*);

void FUN_1403d5c40(void* apArg1)
{
    FUN_14074b700(apArg1);
    FUN_140124690(apArg1);
}
}   // namespace f4m_1403d5c40

// @f4 0x1403d5c80
namespace f4m_1403d5c80 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* FUN_1403d5c80()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace f4m_1403d5c80

// @f4 0x1403d5cb0
namespace f4m_1403d5cb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_1403d5cb0(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_1403d5cb0

// @f4 0x1403d5d10
namespace f4m_1403d5d10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(void* object, unsigned int size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    VirtualObject* unknown058;
};

void FUN_1403d5d10(void* object)
{
    if (object == NULL)
        return;
    ThreadData* threadData = (ThreadData*)TlsGetValue(DAT_145b02960);
    unsigned int size = 0x28;
    void* target = object;
    threadData->unknown058->unknown010(target, size);
}
}   // namespace f4m_1403d5d10

// @f4 0x1403d5d50
namespace f4m_1403d5d50 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_1403d5d50(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1403d5d50

// @f4 0x1403d5d90
namespace f4m_1403d5d90 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_1403d5d90(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1403d5d90

// @f4 0x1403d5e20
namespace f4m_1403d5e20 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_1403d5e20(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_1403d5e20(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_1403d5e20

// @f4 0x1403d5e60
namespace f4m_1403d5e60 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_1427acfe0(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_1403d5e60(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_1427acfe0(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_1403d5e60

// @f4 0x1403d5ee0
namespace f4m_1403d5ee0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1403d5ee0(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1403d5ee0

// @f4 0x1403d5f20
namespace f4m_1403d5f20 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1403d5f20(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1403d5f20

// @f4 0x1403d5f70
namespace f4m_1403d5f70 {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R> class BSTSmartPointer {
public:
    T* pObject;
};

namespace BSPrecomputedVisibility {
    class CellVisibilityData;
    namespace BSVisDB {
        struct DBTraits {};
    }
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint32_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType& operator=(T* apRhs);
    };
}

typedef BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> VisDB;
typedef BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, VisDB>::CArgs> VisEntry;

namespace BSResource {
    template <> class EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> {
    public:
        uint8_t unk000[0x2700];
        EntryBucketQueue<VisEntry, 32> ReleaseQueue;
    };
}

extern "C" VisDB* DAT_145975e20;

// src: PC_PDB_2019 0x1403d5f70
template <>
BSResource::RHandleType<VisEntry, VisDB>& BSResource::RHandleType<VisEntry, VisDB>::operator=(VisEntry* apRhs) {
    VisEntry* pOld = pEntry;
    if (apRhs != pOld) {
        pEntry = apRhs;
        if (pOld) {
            VisDB* pDB = DAT_145975e20;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pOld))
                pDB->ReleaseQueue.Push(pOld);
        }
    }
    return *this;
}
}   // namespace f4m_1403d5f70

// @f4 0x1403d5ff0
namespace f4m_1403d5ff0 {
struct FloatHolder_1403d5ff0 {
    void* unk00;   
    float value;   
};

void FUN_141c91e10(FloatHolder_1403d5ff0* self);

FloatHolder_1403d5ff0* FUN_1403d5ff0(FloatHolder_1403d5ff0* self, float value)
{
    self->value = value;
    FUN_141c91e10(self);
    return self;
}
}   // namespace f4m_1403d5ff0
