// src/f4staging/f4blk_1414a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1414ac010
namespace f4m_1414ac010 {
class ResourceID;
class ResourceHandle;
class DemandArgs;
class EntryDatabase;

void FUN_1414abf00(EntryDatabase* database, void* entry, ResourceID& id, ResourceHandle& handle, bool wait, DemandArgs& args);

class EntryDatabase
{
public:
    void FUN_1414ac010(ResourceID& id, ResourceHandle& handle, bool wait, DemandArgs& args);
};

void EntryDatabase::FUN_1414ac010(ResourceID& id, ResourceHandle& handle, bool wait, DemandArgs& args)
{
    FUN_1414abf00(this, NULL, id, handle, wait, args);
}
}   // namespace f4m_1414ac010

// @f4 0x1414ac040
namespace f4m_1414ac040 {
struct TempBuffer {
    uint8_t data[0x10];
};

void* FUN_141b6f0e0(TempBuffer* buffer);
void FUN_1414abf00(void* target, void* a, void* b, void* c, bool flag, void* extra);

void FUN_1414ac040(void* target, void* arg2, void* arg3, bool arg4, void* arg5)
{
    TempBuffer buffer;
    FUN_1414abf00(target, arg2, FUN_141b6f0e0(&buffer), arg3, arg4, arg5);
}
}   // namespace f4m_1414ac040

// @f4 0x1414ac0a0
namespace f4m_1414ac0a0 {
extern "C" int FUN_141b6da10(void*, void*, void*, void*, void*, bool) throw();
extern "C" void FUN_1414aa8c0(void*, void*) throw();
extern "C" void FUN_141b41ca0(void*) throw();
extern "C" void* FUN_141b41fe0(void const*) throw();
extern "C" void FUN_1414a5fd0(void*, void*, void*, void*, void*) throw();
extern "C" void FUN_141b6dca0(void*) throw();
extern "C" void FUN_141b41e60(void*) throw();

// src: PC_PDB_2019 0x1414ac0a0
class BSAnimationDBData;
struct BSFixedString_1414ac0a0;
namespace BSResource_1414ac0a0 { class Stream_1414ac0a0 {
public:
    virtual void Release(unsigned int) throw() = 0;
    virtual void V1() throw() = 0;
    virtual void V2() throw() = 0;
    virtual void V3() throw() = 0;
    virtual void V4() throw() = 0;
    virtual void V5() throw() = 0;
    virtual void V6() throw() = 0;
    virtual void V7() throw() = 0;
    virtual void V8() throw() = 0;
    virtual void V9() throw() = 0;
    virtual void V10() throw() = 0;
    virtual void V11() throw() = 0;
    virtual void V12() throw() = 0;
    virtual void V13() throw() = 0;
    virtual void V14() throw() = 0;
    virtual bool GetName(BSFixedString_1414ac0a0*) throw() = 0;
    char pad[4]; long refCount;
}; }
struct BSFixedString_1414ac0a0 {
    char const* data;
    BSFixedString_1414ac0a0() throw() { FUN_141b41ca0(this); }
    ~BSFixedString_1414ac0a0() throw() { FUN_141b41e60(this); }
    char const* QString() const throw() { return (char const*)FUN_141b41fe0(this); }
};
struct BSTSmartPointerIntrusiveRefCount_1414ac0a0 {};
template <class T, class P> class BSTSmartPointer_1414ac0a0 {
public:
    T* ptr;
    BSTSmartPointer_1414ac0a0() throw() : ptr(0) {}
    ~BSTSmartPointer_1414ac0a0() throw() {
        T* p = ptr;
        if (p) {
            long oldVal = p->refCount;
            long newVal;
            long expected;
            do {
                expected = oldVal;
                newVal = expected - 0x1000;
                oldVal = _InterlockedCompareExchange(&p->refCount, newVal, expected);
            } while (oldVal != expected);
            if ((newVal & 0xfffff000) == 0)
                p->Release(1);
        }
    }
};
namespace BShkbHkxDB_1414ac0a0 {
struct DBTraits_1414ac0a0 {
    class ArgsType_1414ac0a0 { public: bool* pLoadedToken; BSFixedString_1414ac0a0 DBDataType_1414ac0a0; };
    static void Create(BSTSmartPointer_1414ac0a0<BSResource_1414ac0a0::Stream_1414ac0a0, BSTSmartPointerIntrusiveRefCount_1414ac0a0>&, char const*, ArgsType_1414ac0a0 const&, BSAnimationDBData*&, unsigned int&) throw();
};
}
namespace BSResource_1414ac0a0 {
class Stream_1414ac0a0;
struct EntryBase;
class CArgs_1414ac0a0 {};
template <class T> class EntryDB_1414ac0a0 {};
template <class T, class A> struct EntryDBTraits_1414ac0a0 { public: struct CArgs_1414ac0a0 {}; };
template <class T, class A> class Entry_1414ac0a0 { public: char pad[0x20]; T data; unsigned int flags; };
enum ErrorCode_1414ac0a0 { ERROR_OK = 0 };
 
class EntryDBBaseUtil_1414ac0a0 {
public:
    enum RequestAction_1414ac0a0 { REQUEST_NONE = 0, REQUEST_ONE = 1 };
public:
    ErrorCode_1414ac0a0 DemandEntryAction(char const*, EntryBase*, BSTSmartPointer_1414ac0a0<Stream_1414ac0a0, BSTSmartPointerIntrusiveRefCount_1414ac0a0>&, RequestAction_1414ac0a0&, bool) const throw();
    static void PostDemandEntryAction(EntryBase*) throw();
};
template <class E, class DB> class RHandleType_1414ac0a0 {
public:
    E* m_pEntry;
    RHandleType_1414ac0a0& operator=(E* p) throw();
};
}
namespace BShkbHkxDB_1414ac0a0 {
struct TraitsOps_1414ac0a0 {
public:
    static void Create(BSTSmartPointer_1414ac0a0<BSResource_1414ac0a0::Stream_1414ac0a0, BSTSmartPointerIntrusiveRefCount_1414ac0a0>&, char const*, DBTraits_1414ac0a0::ArgsType_1414ac0a0 const&, void**&, unsigned int&) throw();
};
}
typedef BSResource_1414ac0a0::Entry_1414ac0a0<BSAnimationDBData*, BSResource_1414ac0a0::EntryDBTraits_1414ac0a0<BShkbHkxDB_1414ac0a0::DBTraits_1414ac0a0, BSResource_1414ac0a0::EntryDB_1414ac0a0<BShkbHkxDB_1414ac0a0::DBTraits_1414ac0a0> >::CArgs_1414ac0a0> MyEntry_1414ac0a0;
typedef BSResource_1414ac0a0::RHandleType_1414ac0a0<MyEntry_1414ac0a0, BSResource_1414ac0a0::EntryDB_1414ac0a0<BShkbHkxDB_1414ac0a0::DBTraits_1414ac0a0> > MyHandle_1414ac0a0;
namespace BSResource_1414ac0a0 {
template <class T> struct EntryDBBase_1414ac0a0 {
public:
    ErrorCode_1414ac0a0 DemandEntry(char const*, MyEntry_1414ac0a0*, MyHandle_1414ac0a0&, BShkbHkxDB_1414ac0a0::DBTraits_1414ac0a0::ArgsType_1414ac0a0 const&, bool) throw();
};
}
BSResource_1414ac0a0::ErrorCode_1414ac0a0 BSResource_1414ac0a0::EntryDBBase_1414ac0a0<BSResource_1414ac0a0::EntryDBTraits_1414ac0a0<BShkbHkxDB_1414ac0a0::DBTraits_1414ac0a0, BSResource_1414ac0a0::EntryDB_1414ac0a0<BShkbHkxDB_1414ac0a0::DBTraits_1414ac0a0> > >::DemandEntry(char const* name, MyEntry_1414ac0a0* entry, MyHandle_1414ac0a0& result, BShkbHkxDB_1414ac0a0::DBTraits_1414ac0a0::ArgsType_1414ac0a0 const& args, bool search) throw()
{
    BSTSmartPointer_1414ac0a0<BSResource_1414ac0a0::Stream_1414ac0a0, BSTSmartPointerIntrusiveRefCount_1414ac0a0> spStream;
    BSResource_1414ac0a0::EntryDBBaseUtil_1414ac0a0::RequestAction_1414ac0a0 eaction = BSResource_1414ac0a0::EntryDBBaseUtil_1414ac0a0::REQUEST_NONE;
    BSResource_1414ac0a0::ErrorCode_1414ac0a0 e = (BSResource_1414ac0a0::ErrorCode_1414ac0a0)FUN_141b6da10(this, (void*)name, (void*)entry, (void*)&spStream, (void*)&eaction, (int)search);
    FUN_1414aa8c0(&result, entry);
    if (eaction == BSResource_1414ac0a0::EntryDBBaseUtil_1414ac0a0::REQUEST_ONE)
    {
        BSFixedString_1414ac0a0 streamName;
        char const* pcurr = name;
        if (!name || !name[0])
        {
            if (spStream.ptr->GetName(&streamName))
                pcurr = streamName.QString();
        }
        FUN_1414a5fd0(&spStream, (void*)pcurr, (void*)&args, (void*)&entry->data, (void*)&entry->flags);
        FUN_141b6dca0((void*)entry);
    }
    return e;
}
}   // namespace f4m_1414ac0a0

// @f4 0x1414ac1b0
namespace f4m_1414ac1b0 {
// src: RTTI (class key)
class BSAnimationDBData;

// class key unknown (no RTTI)
class BSFixedString;

// Makes and destroys objects of type T.  src: modding community (Buffout 4 PDB)
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    // src: reasoned (creator slot 1)
    virtual T* CreateImpl() const = 0;
    // src: reasoned (creator slot 2)
    virtual void DestroyImpl(T* object) const = 0;
};

// src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit;

// The creators registered for each key.  src: modding community (Buffout 4 PDB)
template <class Key, class Factory, uint32_t Size, template <class> class Singleton>
class BSTFactoryManager;

typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAnimationDBData>, 32, BSTSingletonImplicit> BSAnimationDBDataFactoryManager;

template <>
class BSTFactoryManager<BSFixedString, IBSTCreator<BSAnimationDBData>, 32, BSTSingletonImplicit> {
public:
    // BSTFactoryManager::GetFactory  // src: modding community (Buffout 4 PDB)
    IBSTCreator<BSAnimationDBData>* FUN_1414ac700(BSFixedString& key);
};

template <>
class BSTSingletonImplicit<BSAnimationDBDataFactoryManager> {
public:
    // BSTSingletonImplicit::QInstance  // src: modding community (Buffout 4 PDB)
    static BSAnimationDBDataFactoryManager* FUN_1414ad010();
};

// Creates and destroys objects through the creator registered for a key.  src: modding community (Buffout 4 PDB)
template <class Key, class T, uint32_t Size>
class BSTCreateFactoryManager {
public:
    static T* Create(Key& key);
    static void Destroy(Key& key, T* object);
};

// Destroys a BSAnimationDBData with the creator registered for key.  src: modding community (Buffout 4 PDB)
template <>
void BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>::Destroy(BSFixedString& key, BSAnimationDBData* object)
{
    IBSTCreator<BSAnimationDBData>* factory = BSTSingletonImplicit<BSAnimationDBDataFactoryManager>::FUN_1414ad010()->FUN_1414ac700(key);
    if (factory) {
        factory->DestroyImpl(object);
    }
}
}   // namespace f4m_1414ac1b0

// @f4 0x1414ac1f0
#pragma push_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")
namespace f4m_1414ac1f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSAnimationDBData_DESTRUCTOR_DECLARED
#define BSAnimationDBData_DESTRUCTOR_DECLARED
class BSAnimationDBData {
public:
    virtual ~BSAnimationDBData();
};
#endif

void FUN_1414ac1f0(void*, BSAnimationDBData* product)
{
    delete product;
}
}   // namespace f4m_1414ac1f0
#pragma pop_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")

// @f4 0x1414ac210
#pragma push_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")
namespace f4m_1414ac210 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSAnimationDBData_DESTRUCTOR_DECLARED
#define BSAnimationDBData_DESTRUCTOR_DECLARED
class BSAnimationDBData {
public:
    virtual ~BSAnimationDBData();
};
#endif

void FUN_1414ac210(void*, BSAnimationDBData* product)
{
    delete product;
}
}   // namespace f4m_1414ac210
#pragma pop_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")

// @f4 0x1414ac230
namespace f4m_1414ac230 {
// FUN_1414ac230: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_1414ac230 {
public:
    virtual void Unk00(uint32_t a_arg);

    void FUN_1414ac230();
};

void Object_1414ac230::FUN_1414ac230()
{
    Unk00(0);
}
}   // namespace f4m_1414ac230

// @f4 0x1414ac240
namespace f4m_1414ac240 {
struct Self1414ac240 {
    void* f0;
    void* f1;
    void* value;
};

void FUN_1414ac240(Self1414ac240* self)
{
    self->value = nullptr;
}
}   // namespace f4m_1414ac240

// @f4 0x1414ac250
namespace f4m_1414ac250 {
void FUN_141b41e60(void*);

class TESObjectREFR {
public:
    void FUN_1414ac250();
};

void TESObjectREFR::FUN_1414ac250()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    FUN_141b41e60(this);
}
}   // namespace f4m_1414ac250

// @f4 0x1414ac260
namespace f4m_1414ac260 {
void FUN_141b41e60(void*);

class TESObjectREFR {
public:
    void FUN_1414ac260();
};

void TESObjectREFR::FUN_1414ac260()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    FUN_141b41e60(this);
}
}   // namespace f4m_1414ac260

// @f4 0x1414ac270
namespace f4m_1414ac270 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An array of hkRefPtr<T> whose elements live inline at +8 while bit 31 of the first word is set, else behind the
// pointer at +8.  src: reasoned
struct HavokReferenceSmallArray_1414ac270 {
    hkReferencedObject** Data()
    {
        return (sizeAndFlags & 0x80000000) ? inlineData : data;
    }

    uint32_t sizeAndFlags;
    union {
        hkReferencedObject** data;
        hkReferencedObject* inlineData[1];
    };
};

// src: reasoned name (drops the references of count pointers from start, as their destructors do)
void DestructReferences_1414ac270(HavokReferenceSmallArray_1414ac270* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->Data() + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
    }
}
}   // namespace f4m_1414ac270

// @f4 0x1414ac300
namespace f4m_1414ac300 {
class BSAnimationDBData;

namespace BShkbHkxDB
{
    struct DBTraits;
}

namespace BSResource
{
    // Common base of the entries a resource database hands out. // src: PC_PDB_2019
    struct EntryBase
    {
    };

    // Helpers shared by every resource database. // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    // Per-database traits; CArgs carries the request arguments into the entry. // src: PC_PDB_2019
    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // One loaded resource of type T. // src: PC_PDB_2019
    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    // A locked queue of entries. // src: PC_PDB_2019
    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        // Field names reasoned: a lock word, then the head and the tail link of the list.
        uint32_t uiLock;
        T_Entry* pHead;
        T_Entry** ppTail;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    // src: PC_PDB_2019 (EntryBucketQueue<T,N>::Push)
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            uint32_t uiBucket = auiOffset;
            uiBucket += uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;

    // State shared by the databases of one entry type. // src: PC_PDB_2019
    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // An entry whose last handle went away waits a full turn of the release queue.
        void Release(HkxEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 31);
            }
        }

        uint8_t pad0[0x22600];
        EntryBucketQueue<HkxEntry, 32> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    // A resource database. // src: PC_PDB_2019
    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

// BSResource::EntryDB<BShkbHkxDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* DAT_1438ccfd0;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return DAT_1438ccfd0;
    }

    // Handle that keeps an entry of a resource database alive. // src: PC_PDB_2019
    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        ~RHandleType()
        {
            Release(pEntry);
        }

        T_Entry* pEntry;

    private:
        static void Release(T_Entry* apEntry)
        {
            if (apEntry)
            {
                T_EntryDB::QInstance()->Release(apEntry);
            }
        }
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1414ac300
template <class T, class Allocator>
void BSTArray<T, Allocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    T* pItems = static_cast<T*>(Allocator::data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        pItems[i].~T();
}

typedef BSResource::RHandleType<BSResource::HkxEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> > HkxHandle;
template void BSTArray<HkxHandle, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
}   // namespace f4m_1414ac300

// @f4 0x1414ac390
namespace f4m_1414ac390 {
extern "C" void FUN_1414acb90(char*, int, unsigned char);
void FUN_1414ac390(char* self, int a) { FUN_1414acb90(self + 0x100, a, 1); }
}   // namespace f4m_1414ac390

// @f4 0x1414ac3a0
namespace f4m_1414ac3a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_1414adb70(void*);

void FUN_1414ac3a0(Object* apArg1)
{
    FUN_1414adb70(&apArg1->m200);
}
}   // namespace f4m_1414ac3a0

// @f4 0x1414ac4b0
namespace f4m_1414ac4b0 {
void FUN_1414a8740(void* arg, void* local);

void FUN_1414ac4b0(void* base)
{
    char* p = (char*)base;
    p += 0x100;
    void* local = p;
    p += 0x22600;
    FUN_1414a8740(p, &local);
}
}   // namespace f4m_1414ac4b0

// @f4 0x1414ac4e0
namespace f4m_1414ac4e0 {
extern volatile long DAT_145fff094;
extern volatile long DAT_145fff098;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BShkbHkxDB { struct DBTraits; }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x1414ac4e0
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&DAT_145fff094);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&DAT_145fff098);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(4) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_1414ac4e0

// @f4 0x1414ac530
namespace f4m_1414ac530 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1414ac5a0(void*);

void FUN_1414ac530(Object* apArg1)
{
    FUN_1414ac5a0(&apArg1->m8);
}
}   // namespace f4m_1414ac530

// @f4 0x1414ac540
namespace f4m_1414ac540 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_1414ac540(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1414ac540

// @f4 0x1414ac5a0
namespace f4m_1414ac5a0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1414ac5a0 { uint64_t key; void* value; Entry_1414ac5a0* next; };

struct Table_1414ac5a0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1414ac5a0* sentinel;
    uint8_t pad18[0x300];
    Entry_1414ac5a0* entries;

    __forceinline Entry_1414ac5a0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_1414ac5a0* result = 0;
        if (entries) {
            Entry_1414ac5a0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet_1414ac5a0(Table_1414ac5a0* table, const uint64_t& key, void*& value)
{
    Entry_1414ac5a0* entry = table->find(key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1414ac5a0

// @f4 0x1414ac650
namespace f4m_1414ac650 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* FUN_1414a7d70(char* table, void* key, void (*callback)());
extern void FUN_1414ac970();
extern void* FUN_1414ab340(char* table, void* key);
extern void FUN_141b71700(Handle* handle);
extern bool FUN_141b72000(void* value, void* key);
extern void* FUN_1414a8100(char* table, void* key, Handle** handle);
extern void FUN_141b715e0(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool FUN_1414ac650(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = FUN_1414a7d70(&owner->table, key, FUN_1414ac970);
    } else {
        entry = FUN_1414ab340(&owner->table, key);
        if (!entry) {
            Handle handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle.value, key)) {
                Handle* pointer = &handle;
                entry = FUN_1414a8100(&owner->table, key, &pointer);
            }
            FUN_141b715e0(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_1414ac650

// @f4 0x1414ac700
namespace f4m_1414ac700 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1414ac700 { uint64_t key; void* value; Entry_1414ac700* next; };

struct Table_1414ac700 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1414ac700* sentinel;
    uint8_t pad18[0x300];
    Entry_1414ac700* entries;

    __forceinline Entry_1414ac700* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_1414ac700* result = 0;
        if (entries) {
            Entry_1414ac700* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1414ac700 {
    uint8_t pad0[0x8];
    Table_1414ac700 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1414ac700(Owner_1414ac700* table, const uint64_t& key)
{
    void* value = 0;
    Entry_1414ac700* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1414ac700

// @f4 0x1414ac790
namespace f4m_1414ac790 {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAnimationDBData>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorBSAnimationDBDataEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorBSAnimationDBDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<BSAnimationDBData>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorBSAnimationDBDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorBSAnimationDBDataEntry* GetNewEntry(BSFixedStringIBSTCreatorBSAnimationDBDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorBSAnimationDBDataEntry* BSFixedStringIBSTCreatorBSAnimationDBDataEntryKernel::GetNewEntry(BSFixedStringIBSTCreatorBSAnimationDBDataEntry* entries)
{
    BSFixedStringIBSTCreatorBSAnimationDBDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1414ac790

// @f4 0x1414ac840
namespace f4m_1414ac840 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1438ccfd0;
extern SingletonSource DAT_145adfe60;
Singleton* FUN_1414a94a0(SingletonSource* source);

// Creates the global object on first use.
void FUN_1414ac840()
{
    if (!DAT_1438ccfd0)
        DAT_1438ccfd0 = FUN_1414a94a0(&DAT_145adfe60);
}
}   // namespace f4m_1414ac840

// @f4 0x1414ac870
namespace f4m_1414ac870 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1438ccfd0;
extern SingletonSource DAT_145adfe60;
Singleton* FUN_1414a94a0(SingletonSource* source);

// Creates the global object on first use.
void FUN_1414ac870()
{
    if (!DAT_1438ccfd0)
        DAT_1438ccfd0 = FUN_1414a94a0(&DAT_145adfe60);
}
}   // namespace f4m_1414ac870

// @f4 0x1414ac8c0
namespace f4m_1414ac8c0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_1438ccfd0;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_1414ac8c0() {
    if (DAT_1438ccfd0) {
        DAT_1438ccfd0->Destroy(false);
        DAT_1438ccfd0 = nullptr;
    }
}
}   // namespace f4m_1414ac8c0

// @f4 0x1414ac8f0
namespace f4m_1414ac8f0 {
// BSResource::EntryDB<BShkbHkxDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBShkbHkxDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBShkbHkxDB_DBTraits();
};

extern BSResource_EntryDBBShkbHkxDB_DBTraits* g_1438ccfd0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BShkbHkxDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BShkbHkxDB::DBTraits>>>>
struct BSResource_EntryDBBShkbHkxDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBShkbHkxDB_DBTraitsSDMBase::KillSDM()
{
    if (g_1438ccfd0) {
        g_1438ccfd0->~BSResource_EntryDBBShkbHkxDB_DBTraits();
        g_1438ccfd0 = nullptr;
    }
}
}   // namespace f4m_1414ac8f0

// @f4 0x1414ac940
namespace f4m_1414ac940 {
// Does nothing (an empty override or callback).
void FUN_1414ac940()
{
}
}   // namespace f4m_1414ac940

// @f4 0x1414ac950
namespace f4m_1414ac950 {
// Does nothing (an empty override or callback).
void FUN_1414ac950()
{
}
}   // namespace f4m_1414ac950

// @f4 0x1414ac960
namespace f4m_1414ac960 {
// Does nothing (an empty override or callback).
void FUN_1414ac960()
{
}
}   // namespace f4m_1414ac960

// @f4 0x1414ac970
namespace f4m_1414ac970 {
// Does nothing (an empty override or callback).
void FUN_1414ac970()
{
}
}   // namespace f4m_1414ac970

// @f4 0x1414ac980
namespace f4m_1414ac980 {
// Does nothing (an empty override or callback).
void FUN_1414ac980()
{
}
}   // namespace f4m_1414ac980

// @f4 0x1414ac990
namespace f4m_1414ac990 {
void* FUN_1414ac990(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1414ac990

// @f4 0x1414ac9a0
namespace f4m_1414ac9a0 {
void* FUN_1414ac9a0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1414ac9a0

// @f4 0x1414acea0
namespace f4m_1414acea0 {
struct TrackedTreeObj {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode {
    uint64_t fields0[2];
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj* obj;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner {
    uint8_t headerData[0x22490];
    TaggedRBNode* minNode;
    void* sentinel;
    uint32_t count;
};

extern void FUN_140006640(TaggedRBNode* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode* PruneExpiredTreeNodes(RBTreeOwner* owner, TaggedRBNode** freeList) {
    TaggedRBNode* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode* child = cur;
        TaggedRBNode* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        FUN_140006640(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_1414acea0
