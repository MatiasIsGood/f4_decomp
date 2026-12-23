// src/f4staging/f4blk_140170000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x140172010
namespace f4m_140172010 {
extern int DAT_1458d4510;
extern unsigned char DAT_142c5aae8[];
extern unsigned char DAT_1458d4518[];
extern void* DAT_1458d4508;
void* FUN_141b41d40(void*, const char*);
void FUN_141cc0b30(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b58800();
void FUN_142b58830();

void FUN_140172010()
{
    if ((DAT_1458d4510 & 1) == 0)
    {
        DAT_1458d4510 = DAT_1458d4510 | 1;
        DAT_1458d4508 = DAT_142c5aae8;
        FUN_142936bcc(FUN_142b58830);
    }
    if ((DAT_1458d4510 & 2) == 0)
    {
        DAT_1458d4510 = DAT_1458d4510 | 2;
        FUN_141b41d40(DAT_1458d4518, "HavokGeometry");
        FUN_142936bcc(FUN_142b58800);
    }
    FUN_141cc0b30(DAT_1458d4518, &DAT_1458d4508);
}
}   // namespace f4m_140172010

// @f4 0x1401720a0
namespace f4m_1401720a0 {
// src: RTTI
class BGSNamedNodeAttach
{
public:
    // src: RTTI
    class AttachPolicy
    {
    public:
        AttachPolicy() {}
        virtual void Unk00();
    };

    bool FUN_1401720a0();
};

extern bool (*DAT_142c5ab40)(BGSNamedNodeAttach::AttachPolicy* policy); // runs the attach with the policy

// Virtual slot 1: runs the attach with the default policy.
bool BGSNamedNodeAttach::FUN_1401720a0()
{
    AttachPolicy policy;
    return DAT_142c5ab40(&policy);
}
}   // namespace f4m_1401720a0

// @f4 0x1401720d0
namespace f4m_1401720d0 {
extern const void* const DAT_142c5ab50[];
struct DetachPolicy_1401720d0 { const void* const* vtable; };
extern void (*DAT_142c5ab58)(DetachPolicy_1401720d0* p);
void RunDetachPolicy_1401720d0(void* self) { DetachPolicy_1401720d0 p; p.vtable = DAT_142c5ab50; DAT_142c5ab58(&p); }
}   // namespace f4m_1401720d0

// @f4 0x140172100
namespace f4m_140172100 {
struct FixedString
{
    const char* data;
};

class BGSNamedNodeAttach
{
public:
    BGSNamedNodeAttach() {}
    virtual ~BGSNamedNodeAttach();
};

extern unsigned int DAT_1458d4528;
extern BGSNamedNodeAttach DAT_1458d4520;
extern FixedString DAT_1458d4530;

void FUN_142b58860();
void FUN_142b58810();
int FUN_142936bcc(void (*cleanup)());
void FUN_141b41d40(FixedString* string, const char* text);
bool FUN_141cc0b30(const FixedString* name, BGSNamedNodeAttach* attachment);

bool FUN_140172100()
{
    const unsigned int attachmentInitialized = 1;
    const unsigned int nameInitialized = 2;
    if (!(DAT_1458d4528 & attachmentInitialized))
    {
        DAT_1458d4528 |= attachmentInitialized;
        new (&DAT_1458d4520) BGSNamedNodeAttach;
        FUN_142936bcc(FUN_142b58860);
    }

    if (!(DAT_1458d4528 & nameInitialized))
    {
        DAT_1458d4528 |= nameInitialized;
        FUN_141b41d40(&DAT_1458d4530, "NamedNode");
        FUN_142936bcc(FUN_142b58810);
    }

    return FUN_141cc0b30(&DAT_1458d4530, &DAT_1458d4520);
}
}   // namespace f4m_140172100

// @f4 0x140172190
namespace f4m_140172190 {
// FUN_140172190: BGSMultiTechniqueAttach, virtual function slot 1.
// Looks up the attach target through a policy object; when one is found, keeps stepping the
// technique list until FUN_140172d20 accepts the target.

struct AttachArgs
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct AttachKey
{
    unsigned int value;
};

class BGSMultiTechniqueAttach
{
public:
    class AttachPolicy
    {
    public:
        virtual void Unk_00();

        void* unk08;
    };

    virtual void Unk_00();
    virtual bool FUN_140172190(AttachArgs* a_args);

    void* unk08;
    struct TechniqueList
    {
        unsigned char pad00[0x20];
        void* unk20;
    } techniques;
};

extern void (*DAT_142c5abd0)(BGSMultiTechniqueAttach::AttachPolicy* a_policy, void** a_result, AttachArgs* a_args);
void FUN_141b10830(AttachKey* a_out, void* a_source, int a_flags);
bool FUN_140172d20(BGSMultiTechniqueAttach::TechniqueList* a_list, void* a_entry, unsigned int a_key,
                   void** a_source, void** a_result, bool* a_found);
void FUN_140175c20(BGSMultiTechniqueAttach::TechniqueList* a_list);

bool BGSMultiTechniqueAttach::FUN_140172190(AttachArgs* a_args)
{
    AttachArgs* args = a_args;
    AttachPolicy policy;
    void* result = 0;
    DAT_142c5abd0(&policy, &result, args);
    if (result != 0) {
        TechniqueList* list = &techniques;
        AttachKey key;
        FUN_141b10830(&key, args->unk10, 0);
        unsigned int keyValue = key.value;
        bool found;
        while (!FUN_140172d20(list, list->unk20, keyValue, &args->unk10, &result, &found)) {
            FUN_140175c20(list);
        }
    }
    return result != 0;
}
}   // namespace f4m_140172190

// @f4 0x140172270
namespace f4m_140172270 {
class NiAVObject {
public:
  void **methods;
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    long count = _InterlockedDecrement(&m_uiRefCount);
    if (count == 0) {
      typedef void (*DeleteFn)(NiAVObject *);
      reinterpret_cast<DeleteFn>(methods[1])(this);
    }
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  ~BSTArray();
  static void operator delete(void *apMem) {
    MemoryManager::Instance().Deallocate(apMem, false);
  }
};

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

namespace BSAttachTechniques {
struct AttachTechniqueInput {
  virtual ~AttachTechniqueInput();
  virtual void Clear();
  void *spRoot;
  NiPointer<NiAVObject> spAttaching;
  unsigned int uiAttachPoint;
};
class BSAttachTechnique {
public:
  virtual ~BSAttachTechnique();
};
} // namespace BSAttachTechniques

struct RefAttachTechniqueInput : public BSAttachTechniques::AttachTechniqueInput {
  virtual ~RefAttachTechniqueInput();
  virtual void Clear();
  void *pObject;
};

typedef BSTArray<NiPointer<NiAVObject> > AttachObjArray;

struct AttachObjKernel {
  struct Entry {
    NiPointer<NiAVObject> key;
    AttachObjArray *value;
    Entry *next;
  };
  struct AlwaysMatchFunctor {};
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  bool GetAt(const NiPointer<NiAVObject> &key, AttachObjArray *&value) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.m_pObject), 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key.m_pObject == key.m_pObject) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
struct AttachObjMapType {
  void *pad;
  AttachObjKernel kernel;
};
extern bool FUN_140172830(AttachObjKernel *self, AttachObjKernel::Entry *apTable, unsigned int auiHashValue,
                          const NiPointer<NiAVObject> &arKey, AttachObjKernel::AlwaysMatchFunctor &arFunctor);

class BGSMultiTechniqueAttach : public BSAttachTechniques::BSAttachTechnique {
public:
  struct __declspec(novtable) ActionPolicy {
    virtual ~ActionPolicy() {}
    virtual bool Process(AttachObjArray *&arpAttachObjsA, RefAttachTechniqueInput &arData) = 0;
  };
  struct DetachPolicy : ActionPolicy {
    virtual bool Process(AttachObjArray *&arpAttachObjsA, RefAttachTechniqueInput &arData);
  };
  virtual bool Detach(const BSAttachTechniques::AttachTechniqueInput &arData);
  AttachObjMapType AttachObjMap;
};

// src: PC_PDB_2019 0x140172270
bool BGSMultiTechniqueAttach::Detach(const BSAttachTechniques::AttachTechniqueInput &arData) {
  DetachPolicy policy;
  AttachObjArray *pattachObjsA = 0;
  AttachObjKernel &kernel = AttachObjMap.kernel;
  if (!kernel.GetAt(arData.spAttaching, pattachObjsA))
    return false;
  ActionPolicy &rPolicy = policy;
  bool bResult = rPolicy.Process(pattachObjsA, const_cast<RefAttachTechniqueInput &>(static_cast<const RefAttachTechniqueInput &>(arData)));
  if (bResult) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(arData.spAttaching.m_pObject), 0);
    AttachObjKernel::AlwaysMatchFunctor kFunctor;
    FUN_140172830(&kernel, kernel.entries, hash, arData.spAttaching, kFunctor);
  }
  delete pattachObjsA;
  return bResult;
}
}   // namespace f4m_140172270

// @f4 0x140172550
namespace f4m_140172550 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140172550(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140172550

// @f4 0x1401725d0
namespace f4m_1401725d0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401725d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401725d0

// @f4 0x140172660
namespace f4m_140172660 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140172660(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140172660

// @f4 0x1401726b0
namespace f4m_1401726b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401726b0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401726b0

// @f4 0x140172730
namespace f4m_140172730 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140172730(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140172730

// @f4 0x140172750
namespace f4m_140172750 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140172750(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140172750

// @f4 0x140172780
namespace f4m_140172780 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

class NiAVObject;

// A BSTArray of NiPointer<NiAVObject>: data, capacity, then the array base holding the size.
class NiAVObjectNiPtrArray
{
public:
	struct Allocator
	{
		NiPointer<NiAVObject>* m_data;    // 00
		unsigned int m_capacity;    // 08
	};

	Allocator m_allocator;          // 00 (the heap allocator: data and capacity, padded to 16 bytes)
	unsigned int m_size;        // 10

	unsigned int Find(const NiPointer<NiAVObject>& a_object) const
	{
		unsigned int result = 0xFFFFFFFF;
		for (unsigned int i = 0; i < m_size && result == 0xFFFFFFFF; ++i) {
			if (m_allocator.m_data[i].m_object == a_object.m_object) {
				result = i;
			}
		}
		return result;
	}

	unsigned int Add(const NiPointer<NiAVObject>& a_object);
	unsigned int FUN_140172780(const NiPointer<NiAVObject>& a_object);
};

// Adds the pointer unless the array already holds it; returns its index either way.
unsigned int NiAVObjectNiPtrArray::FUN_140172780(const NiPointer<NiAVObject>& a_object)
{
	unsigned int index = Find(a_object);
	if (index == 0xFFFFFFFF) {
		index = Add(a_object);
	}
	return index;
}
}   // namespace f4m_140172780

// @f4 0x1401727f0
namespace f4m_1401727f0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1401727f0: hash a 64-bit value with the supplied seed.
uint32_t FUN_1401727f0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1401727f0

// @f4 0x140172810
namespace f4m_140172810 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t FUN_140172810(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_140172810

// @f4 0x140172830
namespace f4m_140172830 {
// addr: 0x140172830
// src: public symbol name, PC_PDB_2019 0x140172830

class NiAVObject_140172830 {
public:
    virtual ~NiAVObject_140172830();
    virtual void DeleteThis();

    void DecRefCount() {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class NiPointer_140172830 {
public:
    ~NiPointer_140172830() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiAVObject_140172830* m_pObject;
};

struct BSTArray_140172830;

struct ScatterEntry_140172830 {
    NiPointer_140172830 key;
    BSTArray_140172830* value;
    ScatterEntry_140172830* next;
};

struct AlwaysMatchFunctor_140172830 {
    bool operator()() { return true; }
};

struct ScatterKernel_140172830 {
    unsigned int pad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry_140172830* pTerminator;

    bool FUN_140172830(ScatterEntry_140172830* apTable, unsigned int auiHashValue,
                       const NiPointer_140172830& arKey, AlwaysMatchFunctor_140172830& arFunctor);
};

// src: PC_PDB_2019 0x140172830
bool ScatterKernel_140172830::FUN_140172830(ScatterEntry_140172830* apTable,
                                            unsigned int auiHashValue,
                                            const NiPointer_140172830& arKey,
                                            AlwaysMatchFunctor_140172830& arFunctor)
{
    bool bRemoved = false;
    if (apTable) {
        ScatterEntry_140172830* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->next) {
            ScatterEntry_140172830* pPrev = 0;
            do {
                if (pEntry->key.m_pObject == arKey.m_pObject) {
                    bRemoved = arFunctor();
                    if (bRemoved) {
                        ScatterEntry_140172830* pNext = pEntry->next;
                        if (pNext == pTerminator) {
                            if (pPrev)
                                pPrev->next = pTerminator;
                            NiAVObject_140172830* pKeyObject = pEntry->key.m_pObject;
                            pEntry->next = 0;
                            if (pKeyObject) {
                                long count = _InterlockedDecrement(&pKeyObject->m_uiRefCount);
                                if (count == 0)
                                    pKeyObject->DeleteThis();
                            }
                        } else {
                            pEntry->next = 0;
                            pEntry->key.~NiPointer_140172830();
                            memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pNext));
                            pNext->next = 0;
                        }
                        ++uiFree;
                    }
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->next;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}
}   // namespace f4m_140172830

// @f4 0x1401729c0
namespace f4m_1401729c0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1401729c0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401729c0

// @f4 0x140172a10
namespace f4m_140172a10 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140172a10(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140172a10

// @f4 0x140172a60
namespace f4m_140172a60 {
extern "C" __declspec(dllimport) int __cdecl strncmp(const char*, const char*, size_t);

struct Cls_140172a60 {
    uint8_t unk00[0x10];
    void** unk10;
    uint32_t unk18;
};

struct Arg_140172a60 {
    uint8_t unk00[0x100];
    void* unk100;
    uint32_t unk108;
};

extern "C" void FUN_140172a60(Cls_140172a60* self, Arg_140172a60* arg)
{
    uint32_t i = 0;
    if (self->unk18 > 0) {
        do {
            void* item = self->unk10[i];
            void** vtbl = *reinterpret_cast<void***>(item);
            void* name = reinterpret_cast<void*(*)(void*)>(vtbl[0x3a])(item);
            if (name != nullptr) {
                if (strncmp(reinterpret_cast<const char*>(name), reinterpret_cast<const char*>(arg), arg->unk108) == 0) {
                    arg->unk100 = name;
                    i = self->unk18;
                }
            }
            ++i;
        } while (i < self->unk18);
    }
    void** vtbl2 = *reinterpret_cast<void***>(self);
    void* found = reinterpret_cast<void*(*)(void*)>(vtbl2[7])(self);
    if (found != nullptr) {
        void** vtbl3 = *reinterpret_cast<void***>(found);
        void* name2 = reinterpret_cast<void*(*)(void*)>(vtbl3[0x3a])(found);
        if (name2 != nullptr) {
            if (strncmp(reinterpret_cast<const char*>(name2), reinterpret_cast<const char*>(arg), arg->unk108) == 0) {
                arg->unk100 = name2;
            }
        }
    }
}
}   // namespace f4m_140172a60

// @f4 0x140172b20
namespace f4m_140172b20 {
// Hash map bucket: key, value, then the chain link.
struct MapEntry
{
    uint64_t key;
    uint64_t value;   // 0x08
    MapEntry* next;   // 0x10
};

// Hash map header: bucket count and the end-of-chain sentinel.
struct MapHeader
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint8_t pad[8];
    MapEntry* sentinel;  // 0x10
};

// Walks the chain for hash looking for key; returns the entry or null.
inline MapEntry* FindEntry(const MapHeader* map, MapEntry* entries, uint32_t hash, const uint64_t* key)
{
    MapEntry* result = 0;
    if (entries)
    {
        MapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    return result;
}

// Looks key up and copies its value out when present.
bool FUN_140172b20(const MapHeader* map, MapEntry* entries, uint32_t hash, const uint64_t* key, uint64_t* value)
{
    MapEntry* entry = FindEntry(map, entries, hash, key);
    bool found = entry != 0;
    if (found)
        *value = entry->value;
    return found;
}
}   // namespace f4m_140172b20

// @f4 0x140172b90
#pragma push_macro("MemoryManager_140172b90")
namespace f4m_140172b90 {
// addr: 0x140172b90
// src: reasoned from PC_PDB_2019 0x140172b90

#define MemoryManager_140172b90 MemoryManager

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager_140172b90 {
public:
    static MemoryManager_140172b90& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager_140172b90*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

class NiRefObject_140172b90 {
public:
    virtual ~NiRefObject_140172b90();
    virtual void DeleteThis();

    long DecRefCount() throw() {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
        return count;
    }

    volatile long m_uiRefCount;
};

class NiAVObject_140172b90 : public NiRefObject_140172b90 {
};

template <class T>
class NiPointer_140172b90 {
public:
    ~NiPointer_140172b90() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

class BSTArrayNiAVObject_140172b90;

struct BSTScatterTableEntry_140172b90 {
    NiPointer_140172b90<NiAVObject_140172b90> key;
    BSTArrayNiAVObject_140172b90* value;
    BSTScatterTableEntry_140172b90* pNext;
};

class BSTScatterTableBase_140172b90 {
public:
    void FUN_140172b90(void (*aFunctor)(const NiPointer_140172b90<NiAVObject_140172b90>&, BSTArrayNiAVObject_140172b90* const&), bool abFreeMemory);

    uint32_t pad00;                              // +0x00
    uint32_t uiSize;                             // +0x04
    uint32_t uiFree;                             // +0x08
    uint32_t uiLastFree;                         // +0x0c
    BSTScatterTableEntry_140172b90* pSentinel;   // +0x10
    uint64_t pad18;                              // +0x18
    BSTScatterTableEntry_140172b90* pTable;      // +0x20
};

// KillTable
void BSTScatterTableBase_140172b90::FUN_140172b90(void (*aFunctor)(const NiPointer_140172b90<NiAVObject_140172b90>&, BSTArrayNiAVObject_140172b90* const&), bool abFreeMemory)
{
    BSTScatterTableEntry_140172b90* pEntry = pTable;
    if (pEntry) {
        uint32_t uiCount = uiSize;
        while (uiCount) {
            --uiCount;
            if (pEntry->pNext) {
                aFunctor(pEntry->key, pEntry->value);
                NiAVObject_140172b90* pObject = pEntry->key.m_pObject;
                pEntry->pNext = nullptr;
                if (pObject)
                    pObject->DecRefCount();
            }
            ++pEntry;
        }
        if (abFreeMemory) {
            BSTScatterTableEntry_140172b90* pOld = pTable;
            MemoryManager_140172b90::GetSingleton().Deallocate(pOld, false);
            uiSize = 0;
            pTable = nullptr;
        }
    } else {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace f4m_140172b90
#pragma pop_macro("MemoryManager_140172b90")

// @f4 0x140172c60
namespace f4m_140172c60 {
struct FixedString
{
    const char* data;
};

struct StringEntry
{
    FixedString key;
    void* value;
    StringEntry* next;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);
void FUN_141b41e60(FixedString* string);

typedef void (*ReleaseEntry)(const FixedString& key, void*& value);

struct StringTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    StringEntry* chainEnd;
    void* allocator;
    StringEntry* entries;

    void FUN_140172c60(ReleaseEntry releaseEntry, bool releaseStorage);
};

inline void FreeEntries(StringEntry* entries)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, entries, false);
}

void StringTable::FUN_140172c60(ReleaseEntry releaseEntry, bool releaseStorage)
{
    StringEntry* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = capacity; remaining; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                releaseEntry(entry->key, entry->value);
                entry->next = 0;
                FUN_141b41e60(&entry->key);
            }
        }

        if (releaseStorage)
        {
            FreeEntries(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeCursor = capacity;
}
}   // namespace f4m_140172c60

// @f4 0x140172d20
namespace f4m_140172d20 {
struct RefTarget {
    void* vt;
    volatile long refCount;
};
struct ScatterKey {
    RefTarget* ptr;
    __forceinline ScatterKey(const ScatterKey& o) {
        ptr = o.ptr;
        RefTarget* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};
typedef void* ScatterVal;
struct ScatterEntry {
    ScatterKey key;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const ScatterKey& k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall FUN_140174fe0(void* table, ScatterEntry* entries);
void __fastcall FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x140172d20
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key.ptr == key.ptr) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = FUN_140174fe0(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b10830(&homeHash, reinterpret_cast<uint64_t>(slot->key.ptr), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140172d20

// @f4 0x140172ec0
namespace f4m_140172ec0 {
// FUN_140172ec0: inserts a key/value pair into a lazily allocated pointer-keyed hash map.
// The key's pointer value is hashed (FUN_141b10830, seed 0), then FUN_140172d20 stores the
// (ref-counted) key and the value cell into the bucket array at map+0x20; while the insert
// reports the table missing, FUN_140175c20 (re)allocates and rehashes the table and the
// insert is retried. The sixth insert argument is reserved and never read by the callee.

// Hash map owner: bucket capacity/counts live below +0x20, the bucket array at +0x20.
struct HashMapOwner
{
    char reserved[0x20];
    void* entries; // bucket array, grown in place by FUN_140175c20
};

void FUN_141b10830(unsigned int* out, void* value, unsigned int seed);
bool FUN_140172d20(HashMapOwner* map, void* entries, unsigned int hash, void** key, void** valueCell, void* reserved);
void FUN_140175c20(HashMapOwner* map);

bool FUN_140172ec0(HashMapOwner* map, void** key, void** valueCell, void* reserved)
{
    unsigned int hashRaw;
    FUN_141b10830(&hashRaw, *key, 0);
    unsigned int hash = hashRaw;
    bool ok = FUN_140172d20(map, map->entries, hash, key, valueCell, reserved);
    while (!ok)
    {
        FUN_140175c20(map);
        ok = FUN_140172d20(map, map->entries, hash, key, valueCell, reserved);
    }
    return ok;
}
}   // namespace f4m_140172ec0
