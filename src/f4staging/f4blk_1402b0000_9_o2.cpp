// src/f4staging/f4blk_1402b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1402b90b0
namespace f4m_1402b90b0 {
class BSFixedString;
class NiNode;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiExtraData : public NiRefObject
{
public:
    char cUnk10[0x8];
    unsigned int uiUnk18;  // 0x18
};

class NiObject : public NiRefObject
{
public:
    virtual void* GetRTTI() const;   // slot 2
    virtual NiNode* IsNode();        // slot 4 (overloads are laid out in reverse)
    virtual const NiNode* IsNode() const;  // slot 3
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

class NiAVObject : public NiObjectNET
{
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;                  // 0x08
    unsigned short m_usMaxSize;  // 0x10
    unsigned short m_usSize;     // 0x12
    unsigned short m_usESize;    // 0x14
    unsigned short m_usGrowBy;   // 0x16
};

extern const BSFixedString DAT_1458e2a00;

struct DismemberTarget
{
    char cUnk00[0x8c];
    unsigned int uiUnk8C;  // 0x8C
};

// The BSDismember.cpp lambda: finds the child node tagged with the request's id.
struct lambda_ec2ceb6391c7248898396184d2381c55
{
    NiPointer<NiNode>& rspNode;           // 0x00 (captured by reference)
    const DismemberTarget* pRequest;  // 0x08
};

class NiNode : public NiAVObject
{
public:
    char cUnk10[0x120 - 0x10];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 0x120

    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& aFunctor) const;
};

// src: PC_PDB_2019 0x1402b90b0
template <>
BSContainer::ForEachResult NiNode::ForEachChild<lambda_ec2ceb6391c7248898396184d2381c55>(const lambda_ec2ceb6391c7248898396184d2381c55& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; eResult == BSContainer::Continue && i < m_kChildren.m_usSize; ++i)
    {
        NiAVObject* pChild = m_kChildren.m_pBase[i].m_pObject;
        if (pChild)
        {
            NiExtraData* pExtra = pChild->GetExtraData(DAT_1458e2a00);
            if (pExtra && pExtra->uiUnk18 == aFunctor.pRequest->uiUnk8C)
            {
                aFunctor.rspNode = pChild->IsNode();
                eResult = BSContainer::Stop;
            }
            else
                eResult = BSContainer::Continue;
        }
    }
    return eResult;
}
}   // namespace f4m_1402b90b0

// @f4 0x1402b9180
namespace f4m_1402b9180 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
void FUN_1402b8730(void* sub, void* arg);
}

struct _1402b9180_AutoLock {
    BSSpinLock* lock;
    _1402b9180_AutoLock(BSSpinLock* l) : lock(l) { FUN_1400244d0(l, 0); }
    ~_1402b9180_AutoLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct _LockedUpdater_1402b9180 {
    uint8_t pad00[0xf8];
    uint8_t sub[0x18];
    BSSpinLock lock;

    void UpdateMember_1402b9180(void* arg);
};

// Acquires member spin-lock and updates subobject via FUN_1402b8730.
// src: reasoned name
void _LockedUpdater_1402b9180::UpdateMember_1402b9180(void* arg) {
    _1402b9180_AutoLock guard(&lock);
    FUN_1402b8730(sub, arg);
}
}   // namespace f4m_1402b9180

// @f4 0x1402b9200
namespace f4m_1402b9200 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_1402b9200(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1402b9200

// @f4 0x1402b9270
namespace f4m_1402b9270 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool FUN_1402b9270(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1402b9270

// @f4 0x1402b9390
namespace f4m_1402b9390 {
class BSReadWriteLock
{
public:
    void FUN_141b109b0() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1402b9390
{
    explicit BSAutoWriteLock_1402b9390(BSReadWriteLock* lock) throw() : lock(lock) { lock->FUN_141b109b0(); }
    ~BSAutoWriteLock_1402b9390() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Object_1402b9390;

struct Registry_1402b9390
{
    Object_1402b9390** items;       // 0x00
    char pad08[0x18 - 0x8];
    BSReadWriteLock lock;           // 0x18

    Object_1402b9390* FUN_1402b9390(const void* key, void* source);
};

int FUN_141b969f0(Registry_1402b9390* self, const void* key) throw();
Object_1402b9390* FUN_1402b2380(void* source) throw();
void FUN_1401cd450(Registry_1402b9390* self, Object_1402b9390* object) throw();
void FUN_141b96e80(Registry_1402b9390* self) throw();

Object_1402b9390* Registry_1402b9390::FUN_1402b9390(const void* key, void* source)
{
    BSAutoWriteLock_1402b9390 guard(&lock);
    Object_1402b9390* result;
    int index = FUN_141b969f0(this, key);
    if (index >= 0)
    {
        result = items[(uint32_t)index];
    }
    else
    {
        result = FUN_1402b2380(source);
        if (result)
        {
            FUN_1401cd450(this, result);
            FUN_141b96e80(this);
        }
    }
    return result;
}
}   // namespace f4m_1402b9390

// @f4 0x1402b94e0
namespace f4m_1402b94e0 {
struct SubMap_1402b94e0 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" SubMap_1402b94e0* FUN_1401cdab0(void* ptr, uint32_t arg);
extern "C" void FUN_1401cdb60(SubMap_1402b94e0* sub);
extern "C" void FUN_141b109b0(void* lock);
extern "C" void FUN_141b10c00(void* lock);
extern "C" void FUN_1402b92d0(SubMap_1402b94e0* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

static inline void* GetMemMgr_1402b94e0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_1402b94e0 {
    void* lock;
    AutoWriteLock_1402b94e0(void* l) : lock(l) {
        FUN_141b109b0(l);
    }
    ~AutoWriteLock_1402b94e0() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct AutoTag_1402b94e0 {
    uint32_t prev;
    AutoTag_1402b94e0(uint32_t v) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }
    ~AutoTag_1402b94e0() {
        DAT_146a8c9c0 = prev;
    }
};

struct Handler_1402b94e0 {
    uint64_t unk00[4];
    SubMap_1402b94e0* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void Handler_1402b94e0::Dispatch(void* a2, void* a3) {
    AutoTag_1402b94e0 tag(0x3c);
    if (!subMap) {
        void* mem = FUN_141b0efd0(GetMemMgr_1402b94e0(), sizeof(SubMap_1402b94e0), 0, false);
        SubMap_1402b94e0* created = mem ? FUN_1401cdab0(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&subMap), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock_1402b94e0 guard(&created->lock);
            }
            FUN_1401cdb60(created);
            FUN_141b0f2e0(GetMemMgr_1402b94e0(), created, false);
        }
    }
    FUN_1402b92d0(subMap, a2, a3);
}
}   // namespace f4m_1402b94e0

// @f4 0x1402b9620
namespace f4m_1402b9620 {
struct SubMap_1402b9620 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" SubMap_1402b9620* FUN_1401cdab0(void* ptr, uint32_t arg);
extern "C" void FUN_1401cdb60(SubMap_1402b9620* sub);
extern "C" void FUN_141b109b0(void* lock);
extern "C" void FUN_141b10c00(void* lock);
extern "C" void FUN_1402b9390(SubMap_1402b9620* sub, void* a2, void* a3);

extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

static inline void* GetMemMgr_1402b9620() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_1402b9620 {
    void* lock;
    AutoWriteLock_1402b9620(void* l) : lock(l) {
        FUN_141b109b0(l);
    }
    ~AutoWriteLock_1402b9620() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct AutoTag_1402b9620 {
    uint32_t prev;
    AutoTag_1402b9620(uint32_t v) { prev = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~AutoTag_1402b9620() { DAT_146a8c9c0 = prev; }
};

struct Handler_1402b9620 {
    uint64_t unk00[4];
    SubMap_1402b9620* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler_1402b9620::Dispatch(void* a2, void* a3) {
    AutoTag_1402b9620 tag(0x3c);
    if (!subMap) {
        void* mem = FUN_141b0efd0(GetMemMgr_1402b9620(), sizeof(SubMap_1402b9620), 0, false);
        SubMap_1402b9620* created = mem ? FUN_1401cdab0(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock_1402b9620 guard(&created->lock);
            }
            FUN_1401cdb60(created);
            FUN_141b0f2e0(GetMemMgr_1402b9620(), created, false);
        }
    }
    FUN_1402b9390(subMap, a2, a3);
}
}   // namespace f4m_1402b9620

// @f4 0x1402b9760
namespace f4m_1402b9760 {
struct SubMap_1402b9760 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" SubMap_1402b9760* FUN_1401cdab0(void* ptr, uint32_t arg);
extern "C" void FUN_1401cdb60(SubMap_1402b9760* sub);
extern "C" void FUN_141b109b0(void* lock);
extern "C" void FUN_141b10c00(void* lock);
extern "C" void FUN_1402b9420(SubMap_1402b9760* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

static inline void* GetMemMgr_1402b9760() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_1402b9760 {
    void* lock;
    AutoWriteLock_1402b9760(void* l) : lock(l) {
        FUN_141b109b0(l);
    }
    ~AutoWriteLock_1402b9760() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct AutoTag_1402b9760 {
    uint32_t prev;
    AutoTag_1402b9760(uint32_t v) { prev = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~AutoTag_1402b9760() { DAT_146a8c9c0 = prev; }
};

struct Handler_1402b9760 {
    uint64_t unk00[4];
    SubMap_1402b9760* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler_1402b9760::Dispatch(void* a2, void* a3) {
    AutoTag_1402b9760 tag(0x3c);
    if (!subMap) {
        void* mem = FUN_141b0efd0(GetMemMgr_1402b9760(), sizeof(SubMap_1402b9760), 0, false);
        SubMap_1402b9760* created = mem ? FUN_1401cdab0(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock_1402b9760 guard(&created->lock);
            }
            FUN_1401cdb60(created);
            FUN_141b0f2e0(GetMemMgr_1402b9760(), created, false);
        }
    }
    FUN_1402b9420(subMap, a2, a3);
}
}   // namespace f4m_1402b9760

// @f4 0x1402b98a0
namespace f4m_1402b98a0 {
extern uint8_t DAT_1458e29e8[];
extern void FUN_1402b94e0(uint64_t, uint64_t, uint64_t);

void FUN_1402b98a0(uint64_t argument1)
{
  uint64_t* buffer;
  {
    uint64_t storage;
    buffer = &storage;
  }

  return FUN_1402b94e0(argument1, (uint64_t)DAT_1458e29e8, (uint64_t)buffer);
}
}   // namespace f4m_1402b98a0

// @f4 0x1402b98c0
namespace f4m_1402b98c0 {
extern uint8_t DAT_146723118[];
extern void FUN_1402b9760(uint64_t, uint64_t, uint64_t);

void FUN_1402b98c0(uint64_t argument1)
{
  uint64_t* buffer;
  {
    uint64_t storage;
    buffer = &storage;
  }

  return FUN_1402b9760(argument1, (uint64_t)DAT_146723118, (uint64_t)buffer);
}
}   // namespace f4m_1402b98c0
