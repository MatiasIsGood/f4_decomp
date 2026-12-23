// src/f4staging/f4blk_140760000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140762000
namespace f4m_140762000 {
struct BhkNPCollisionObject;  // bhkNPCollisionObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator>
struct BhkNPCollisionObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140762000();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkNPCollisionObjectPtrArray::FUN_140762000()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140762000

// @f4 0x140762040
namespace f4m_140762040 {
class RefCounted_140762040
{
public:
    virtual void* Destroy(uint32_t flags);
    char pad08[0x28];
    uint32_t refCount;              // 0x30
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

struct Owner_FUN_140762040
{
    ~Owner_FUN_140762040() throw();

    void* unknown00;                // 0x00
    RefCounted_140762040** data;    // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    BSTArrayBase_FUN_141b10fc0 base;    // 0x18
};

void FUN_141b114b0(Owner_FUN_140762040* owner) throw();

Owner_FUN_140762040::~Owner_FUN_140762040() throw()
{
    RefCounted_140762040** entry = data;
    if (entry)
    {
        uint32_t count = base.size;
        if (count)
        {
            uint64_t n = count;
            do
            {
                RefCounted_140762040* object = *entry;
                if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
                    object->Destroy(1);
                ++entry;
            } while (--n);
        }
        FUN_141b114b0(this);
        base.size = 0;
    }
}
}   // namespace f4m_140762040

// @f4 0x1407620b0
namespace f4m_1407620b0 {
struct RefBase_1407620b0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1407620b0 { RefBase_1407620b0* obj; };

struct ScrapArr_1407620b0 {
    Elem_1407620b0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1407620b0();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1407620b0::FUN_1407620b0() {
    Elem_1407620b0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_1407620b0

// @f4 0x140762210
namespace f4m_140762210 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct Entry140762210 {
    uint8_t key[0x8];
    uint8_t value[0x8];
    Entry140762210* next;
};

struct Table140762210 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    uint8_t unk10[0x10];
    Entry140762210* entries;
};

void FUN_140764bb0(Entry140762210* entry, void* value);

// Destroys every used entry, frees the storage and resets the table.
void FUN_140762210(Table140762210* table)
{
    Entry140762210* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                FUN_140764bb0(entry, entry->value);
                entry->next = nullptr;
            }
            ++entry;
        }
        Entry140762210* entries = table->entries;
        FUN_141b0f2e0(GetMemoryManager(), entries, false);
        table->capacity = 0;
        table->free = 0;
        table->entries = nullptr;
        table->good = 0;
    } else {
        table->capacity = 0;
        table->free = 0;
        table->good = 0;
    }
}
}   // namespace f4m_140762210

// @f4 0x1407622d0
namespace f4m_1407622d0 {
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
void FUN_140764bc0(Entry_140364e60* apEntry, RefObj_140364e60** apValue);
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);
void FUN_141b0f2e0(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void FUN_1407622d0(Table_140364e60* apThis)
{
    if (apThis->pTable)
    {
        Entry_140364e60* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                FUN_140764bc0(pEntry, &pEntry->value);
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
}   // namespace f4m_1407622d0

// @f4 0x1407623a0
namespace f4m_1407623a0 {
// One slot of the scatter table: the key/value pair followed by the chain pointer.
// src: PDB 1.10.155
struct BSTScatterTableEntry
{
    const void* Item;
    BSTScatterTableEntry* pNext;
};

// Hash table storage of the navmesh obstacle set; the entry block is owned by the GameHeap.
// src: PDB 1.10.155
struct BSTScatterTableBase
{
    uint8_t gap0[4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
    uint8_t gap18[8];
    BSTScatterTableEntry* pTable;
};

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void FUN_140764bd0(const void* lhs, const void* rhs);
void FUN_141b0f450(void* manager, unsigned int* initFence);
void FUN_141b0f2e0(void* manager, void* data, bool aligned);

// BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject const*, bhkNPCollisionObject const*,
// BSTSetKeyValuePolicy, ...> >::~BSTScatterTableBase: drops every entry's chain pointer, then frees the block.
// src: PDB 1.10.155
void FUN_1407623a0(BSTScatterTableBase* table)
{
    BSTScatterTableEntry* entry = table->pTable;
    if (entry != nullptr)
    {
        uint32_t remaining = table->uiSize;
        for (; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->pNext != nullptr)
            {
                FUN_140764bd0(&entry->Item, &entry->Item);
                entry->pNext = nullptr;
            }
        }
        entry = table->pTable;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, entry, false);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = nullptr;
        table->uiLastFree = 0;
    }
    else
    {
        table->uiSize = 0;
        table->uiFree = 0;
        table->uiLastFree = 0;
    }
}
}   // namespace f4m_1407623a0

// @f4 0x140762460
namespace f4m_140762460 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

class RefTarget_140762460
{
public:
	virtual void v0();
	virtual void Destroy() throw();
	volatile long refCount;        // 0x08
};

struct Entry_140762460
{
	void* key;                     // 0x00
	RefTarget_140762460* value;    // 0x08
	void* next;                    // 0x10: null when the slot is empty
};

void FUN_140764be0(Entry_140762460* entry, RefTarget_140762460** value) throw();

struct Table_140762460
{
	uint32_t pad00;
	uint32_t capacity;             // 0x04
	uint32_t freeCount;            // 0x08
	uint32_t freeIndex;            // 0x0c
	char pad10[0x10];
	Entry_140762460* entries;      // 0x20

	void FUN_140762460();
};

void Table_140762460::FUN_140762460()
{
	Entry_140762460* entry = entries;
	if (entry)
	{
		uint32_t n = capacity;
		if (n)
		{
			do
			{
				--n;
				if (entry->next)
				{
					FUN_140764be0(entry, &entry->value);
					RefTarget_140762460* v = entry->value;
					entry->next = 0;
					if (v && AtomicDecrement(&v->refCount) == 0)
						v->Destroy();
				}
				++entry;
			} while (n);
		}
		Entry_140762460* storage = entries;
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		((MemoryManager*)&DAT_1438cc980)->Deallocate(storage, false);
		capacity = 0;
		entries = 0;
	}
	else
	{
		capacity = 0;
	}
	freeCount = capacity;
	freeIndex = capacity;
}
}   // namespace f4m_140762460

// @f4 0x1407627b0
namespace f4m_1407627b0 {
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
void* FUN_1407627b0()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace f4m_1407627b0

// @f4 0x1407627e0
namespace f4m_1407627e0 {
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
void* FUN_1407627e0()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace f4m_1407627e0

// @f4 0x140762810
namespace f4m_140762810 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140762810(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_140762810

// @f4 0x140762860
namespace f4m_140762860 {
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
void FUN_140762860(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace f4m_140762860

// @f4 0x1407628a0
namespace f4m_1407628a0 {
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
void FUN_1407628a0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace f4m_1407628a0

// @f4 0x1407628f0
namespace f4m_1407628f0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_1407628f0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_1407628f0(RefObject* other)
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
}   // namespace f4m_1407628f0

// @f4 0x140762930
namespace f4m_140762930 {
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
RefCell42a* FUN_140762930(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_140762930

// @f4 0x140762970
namespace f4m_140762970 {
// A ref-counted engine object: vtable pointer at offset 0, refcount at offset 8.
// The second virtual method is invoked when the refcount drops to zero.
struct RefCountedObject {
    virtual void unusedVirtual();
    virtual void release();
    volatile long refCount;  // offset 8
};

// A wrapper holding one reference-counted pointer at offset 0.
struct RefCountedHandle {
    RefCountedObject* object;  // offset 0

    RefCountedHandle& FUN_140762970(const RefCountedHandle& other);  // src: reasoned name from refcount assignment semantics
};

RefCountedHandle& RefCountedHandle::FUN_140762970(const RefCountedHandle& other) {
    RefCountedObject* newObject = other.object;
    RefCountedObject* oldObject = this->object;
    if (oldObject == newObject)
        return *this;
    if (newObject)
        _InterlockedIncrement(&newObject->refCount);
    this->object = newObject;
    if (oldObject) {
        if (_InterlockedDecrement(&oldObject->refCount) == 0)
            oldObject->release();
    }
    return *this;
}
}   // namespace f4m_140762970

// @f4 0x1407629b0
namespace f4m_1407629b0 {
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
RefCell42a* FUN_1407629b0(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_1407629b0

// @f4 0x140762cb0
namespace f4m_140762cb0 {
class NiRefObject_762cb0
{
public:
    virtual void DeleteThis(uint32_t flags);

    long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        T* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->DeleteThis(1);
    }

    T* object;
};

struct Child;

template <class T>
struct SimpleArray
{
    T operator[](uint32_t index) const { return items[index]; }

    T* items;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t count;
};

class Node : public NiRefObject_762cb0
{
};

extern bool FUN_14250edb0(Child* child, NiPointer<Node>* result) throw();
extern void FUN_1424b5960(Node* node, bool value) throw();

struct Group
{
    uint8_t pad00[0x128];
    SimpleArray<Child*> children;
};

struct GroupList
{
    uint8_t pad00[0x18];
    SimpleArray<Group*> groups;
};

uint32_t FUN_140762cb0(void* unused1, void* unused2, GroupList** list)
{
    for (uint32_t i = 0; i < (*list)->groups.count; ++i)
    {
        for (uint32_t j = 0; j < (*list)->groups.items[i]->children.count; ++j)
        {
            NiPointer<Node> node;
            Child** children = (*list)->groups.items[i]->children.items;
            if (FUN_14250edb0(children[j], &node))
                FUN_1424b5960(node.object, true);
        }
    }
    return 1;
}
}   // namespace f4m_140762cb0

// @f4 0x140762d90
namespace f4m_140762d90 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void FUN_140767250(unsigned __int64, unsigned int, unsigned __int64);

unsigned int FUN_140762d90(Object* apThis, void*, unsigned __int64 auiArg2)
{
	FUN_140767250(auiArg2, 0, apThis->u0);
	return 1;
}
}   // namespace f4m_140762d90

// @f4 0x140762ed0
namespace f4m_140762ed0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140762ed0(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140762ed0

// @f4 0x140762f20
namespace f4m_140762f20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140762f20(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140762f20

// @f4 0x140762f90
namespace f4m_140762f90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140762f90(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140762f90

// @f4 0x140762fe0
namespace f4m_140762fe0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140762fe0(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140762fe0
