// src/f4staging/f4blk_1401f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1401f5330
namespace f4m_1401f5330 {
extern "C" void FUN_14000ab60(void* self, void** out);
extern "C" bool FUN_1401f4a60(void* self, uint32_t flags);
extern "C" void FUN_140213350(void* self, void* arg);
extern "C" char DAT_1458df96c;
extern "C" uint8_t DAT_1458df5f1;

struct RefCounted_1401f5330 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool FUN_1401f5330(void* arg)
{
    void* result = nullptr;
    FUN_14000ab60(&DAT_1458df96c, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        if (DAT_1458df5f1 == 0) {
            if (FUN_1401f4a60(ptr, 0)) {
                FUN_140213350(ptr, arg);
            }
        }
        RefCounted_1401f5330* rc = reinterpret_cast<RefCounted_1401f5330*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return false;
}
}   // namespace f4m_1401f5330

// @f4 0x1401f54f0
namespace f4m_1401f54f0 {
// The fallback getter.  src: traced callee
extern "C" void* FUN_14040bc80(void* p);

// The forwarding target.  src: traced callee
extern "C" void FUN_1401f5540(void* x, void* a2, uint32_t a3);

// The effect.  src: reasoned name
struct Effect {
    uint8_t m_pad000[0x1a];
    uint8_t m_ucKind1a;     // +0x1a
    uint8_t m_pad01b[0xc5];
    void* m_pField0e0;      // +0xe0
};

// Resolves the effect and forwards the arguments.  src: reasoned name
void FUN_1401f54f0(Effect* self, void* a2, uint32_t a3)
{
    Effect* p = (self->m_ucKind1a == 0x41) ? self : 0;
    void* x;

    if (p)
        x = FUN_14040bc80(self);
    else
        x = self->m_pField0e0;

    FUN_1401f5540(x, a2, a3);
}
}   // namespace f4m_1401f54f0

// @f4 0x1401f5540
namespace f4m_1401f5540 {
extern unsigned char DAT_1436dbd84[];
extern unsigned char DAT_1436dbd90[];
extern unsigned char DAT_1436dbda0[];
unsigned char FUN_14014f2a0();
unsigned int FUN_140665370(TESForm const&, unsigned int, bool, bool);
void FUN_141b107a0(void*, int, int);

static __forceinline void Help_1(__int64& v1044, __int64& v1043, __int64& v1042, __int64& v1045)
{
    v1044 = (__int64)(v1043 & v1042);
    v1045 = (__int64)(v1044 << (unsigned char)4);
}

unsigned int FUN_1401f5540(__int64 a0, __int64 a1, int a2)
{
    unsigned int v1006;
    unsigned char v1013;
    unsigned int v1022;
    bool v1053;
    bool v1050;
    __int64 v1007;
    __int64 v1008;

    v1006 = (unsigned int)(a2);
    v1007 = a1;
    {
        __int64& v1008_in1 = v1008;
        __int64 a0_in1 = a0;
        unsigned char& v1013_in1 = v1013;
        unsigned int& v1022_in1 = v1022;
        v1008_in1 = a0_in1;
        v1013_in1 = (unsigned char)FUN_14014f2a0();
        v1022_in1 = (unsigned int)v1013_in1;
    }
    if (v1008 != 0) {
        int v_lh2;
        __int64 v1040;
        unsigned int v1023;
        
        unsigned int v1041;
        __int64 v1042;
        __int64 v1043;
        __int64 v1044;
        __int64 v1045;
        __int64 v1046;
        
        unsigned int v1048;

        v1023 = *(unsigned int*)((char*)(v1008) + 20);
        FUN_141b107a0((void*)&v_lh2, (int)v1023, 0);
        v1040 = *(__int64*)DAT_1436dbda0;
        __int64 v1047;
        if (v1040 != 0) {
            v1041 = *(unsigned int*)DAT_1436dbd84;
            v1042 = (__int64)(unsigned int)v_lh2;
            v1043 = (__int64)(unsigned int)(v1041 - 1);
            Help_1(v1044, v1043, v1042, v1045);
            v1046 = (__int64)(v1045 + v1040);
            if (v1046 != 0) {
                if (*(__int64*)((char*)(v1046) + 8) != 0) {
                    v1047 = *(__int64*)DAT_1436dbd90;
                    Lloop:;
                    if (*(int*)((char*)(v1046)) == (int)(v1023)) goto Lfound;
                    v1046 = (__int64)(*(__int64*)((char*)(v1046) + 8));
                    if (v1046 != 0) {
                        if (v1046 != v1047) goto Lloop;
                    }
                }
            }
        }
        if ((unsigned char)(v1022) == (unsigned char)0) goto LsetTrue;
        Lfound:;
        v1053 = false;
        if ((unsigned char)(v1022) == (unsigned char)0) goto Ldone;
        v1048 = (unsigned int)(*(unsigned char*)((char*)(v1008) + 26));
        if ((unsigned char)(v1048) != (unsigned char)43) {
            if ((unsigned char)(v1048) != (unsigned char)29) goto Ldone;
        }
        LsetTrue:;
        v1053 = true;
        Ldone:;
        v1050 = (*(unsigned char*)((char*)(v1008) + 26) == (unsigned char)35);
    } else {
        v1053 = false;
        v1050 = false;
    }
    return FUN_140665370(*(TESForm const*)(v1007), v1006, v1053, v1050);
}
}   // namespace f4m_1401f5540

// @f4 0x1401f5610
namespace f4m_1401f5610 {
struct Vec3_1401f5610
{
    float x, y, z;
    Vec3_1401f5610() {}
    Vec3_1401f5610(const Vec3_1401f5610& o) : x(o.x), y(o.y), z(o.z) {}
};

struct Object_1401f5610;

struct Inner_1401f5610
{
    Vec3_1401f5610* pos;
    float* radius;
    Object_1401f5610* self;
    void** result;
};

struct Outer_1401f5610
{
    void** target;
    Inner_1401f5610* inner;
};

extern void* DAT_145aa4288;
extern float DAT_142c48d68;

void FUN_140226b60(void* manager, Outer_1401f5610* functor, int flags);

struct Object_1401f5610
{
    char pad[0xb8];
    void* target;       // 0xb8
    char padc0[0x10];
    Vec3_1401f5610 pos; // 0xd0
    void* FUN_1401f5610();
};

void* Object_1401f5610::FUN_1401f5610()
{
    void* result = 0;
    void* target = this->target;
    if (target) {
        Vec3_1401f5610 position(pos);
        float radius = DAT_142c48d68;
        Inner_1401f5610 inner = { &position, &radius, this, &result };
        Outer_1401f5610 outer = { &target, &inner };
        FUN_140226b60(DAT_145aa4288, &outer, 0);
    }
    return result;
}
}   // namespace f4m_1401f5610

// @f4 0x1401f56c0
namespace f4m_1401f56c0 {
struct Record_1401f56c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t type;
};

struct Object_1401f56c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t count;
};

struct Manager_1401f56c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Object_1401f56c0* collection;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Record_1401f56c0* target;
};

extern Manager_1401f56c0* DAT_145aa4288;

Record_1401f56c0** FUN_1401d2d00(Object_1401f56c0* collection, uint32_t index, uint32_t subIndex);
Record_1401f56c0* FUN_1400f5350(Manager_1401f56c0* manager);
void FUN_140227be0(Record_1401f56c0* record, void** output);

void FUN_1401f56c0(void* arg)
{
    Manager_1401f56c0* manager = DAT_145aa4288;
    void* collected = arg;

    if (manager->target != 0)
    {
        FUN_140227be0(manager->target, &collected);
        return;
    }

    Object_1401f56c0* collection = manager->collection;
    for (uint32_t index = 0; index < collection->count; ++index)
    {
        for (uint32_t subIndex = 0; subIndex < collection->count; ++subIndex)
        {
            Record_1401f56c0* candidate = *FUN_1401d2d00(collection, index, subIndex);
            if (candidate != 0 && candidate->type == 8)
                FUN_140227be0(candidate, &collected);
        }
    }

    Record_1401f56c0* result = FUN_1400f5350(manager);
    if (result != 0 && result->type == 8)
        FUN_140227be0(result, &collected);
}
}   // namespace f4m_1401f56c0

// @f4 0x1401f5770
namespace f4m_1401f5770 {
// FUN_1401f5770: 127 bytes.
// Real name (PC_PDB_2019): Workshop::SetIsWorkshopItem
// Declaration: void Workshop::SetIsWorkshopItem(TESObjectREFR& arRefr, bool abValue, TESObjectREFR* apWorkshop)
// Decorated: ?SetIsWorkshopItem@Workshop@@YAXAEAVTESObjectREFR@@_NPEAV2@@Z
// Original source file: Shared/misc/Workshop.cpp
// Tag it: // src: PC_PDB_2019 0x1401f5770   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1401f5770` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

class BGSKeyword;
class BGSLocationRefType;
class BGSLocation;

class TESObjectREFR
{
public:
    void SetLinkedRef(TESObjectREFR* apRef, BGSKeyword* apKeyword);
    BGSLocationRefType* GetBaseLocationRefType() const;
    BGSLocation* GetCurrentLocation() const;
};

class BGSLocation
{
public:
    void AddNewSpecialRef(TESObjectREFR* apRef, BGSLocationRefType* apType);
};

extern BGSKeyword* DAT_1458dff40;

namespace Workshop
{
    // src: PC_PDB_2019 0x1401f5770
    void SetIsWorkshopItem(TESObjectREFR& arRefr, bool abValue, TESObjectREFR* apWorkshop)
    {
        if (abValue && apWorkshop) {
            arRefr.SetLinkedRef(apWorkshop, DAT_1458dff40);
        } else {
            arRefr.SetLinkedRef(nullptr, DAT_1458dff40);
        }
        if (apWorkshop) {
            BGSLocationRefType* pRefType = arRefr.GetBaseLocationRefType();
            if (pRefType) {
                apWorkshop->GetCurrentLocation()->AddNewSpecialRef(&arRefr, abValue ? pRefType : nullptr);
            }
        }
    }
}
}   // namespace f4m_1401f5770

// @f4 0x1401f5800
namespace f4m_1401f5800 {
extern "C" void* DAT_1458dff40;
extern "C" void FUN_14008dc80(void* rcx, void* rdx, uint8_t r8b);

void FUN_1401f5800(void* rcx) {
    void* rdx = DAT_1458dff40;
    void* ptr_100 = *(void**)((uint8_t*)rcx + 0x100);
    uint8_t r8b = 1;

    FUN_14008dc80(ptr_100, rdx, r8b);
}
}   // namespace f4m_1401f5800

// @f4 0x1401f5860
namespace f4m_1401f5860 {
// Finds the object registered for the host.  src: reasoned name
extern "C" void* FUN_14040eff0(void* host);

// Hands the found object to the callback with the result slot.  src: reasoned name
extern "C" void FUN_140228490(void* object, int** result);

// A global registration table that must exist before the check runs.  src: reasoned name
extern "C" void* DAT_1458dfde8;

// The virtual table of the sub-object at 0x50.  src: reasoned name
struct SubVTable {
    void* unused00;                                          // 0x00
    bool (*check)(void* sub, void* table, int32_t mode);     // 0x08
};

// A sub-object embedded at 0x50 of the host.  src: reasoned name
struct SubObject {
    SubVTable* vtable;  // 0x00
};

// The host owning the sub-object.  src: reasoned name
struct Host {
    uint8_t pad000[0x50];
    SubObject sub;  // 0x50
};

// Looks the host's object up and stores the result through the caller's slot when the
// sub-object accepts the registration table.  src: reasoned name
int* FUN_1401f5860(int* result, Host* host)
{
    void* object = FUN_14040eff0(host);
    *result = 0;

    if (object != NULL && DAT_1458dfde8 != NULL) {
        if (host->sub.vtable->check(&host->sub, DAT_1458dfde8, 0)) {
            int* slot = result;
            FUN_140228490(object, &slot);
        }
    }
    return result;
}
}   // namespace f4m_1401f5860

// @f4 0x1401f58e0
namespace f4m_1401f58e0 {
extern uint32_t DAT_1458dfe3c; // the default value

struct Object_1401f58e0
{
    Object_1401f58e0* FUN_1401f58e0();

    uint32_t value; // 0x00
};

// Constructor: starts with the default value.
Object_1401f58e0* Object_1401f58e0::FUN_1401f58e0()
{
    value = DAT_1458dfe3c;
    return this;
}
}   // namespace f4m_1401f58e0

// @f4 0x1401f5b80
namespace f4m_1401f5b80 {
extern void *DAT_1459d6fb0;
extern void *DAT_1436dbb58;
extern void *FUN_1401599b0(void *state);
// src: reasoned — resolves an object's state, using the shared default when
// selected.
void *ResolveObjectStateOrDefault(const void *object) {
  void *state = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(object) + 0x60);
  if (DAT_1459d6fb0 != state) {
    return FUN_1401599b0(state);
  }
  return DAT_1436dbb58;
}
}   // namespace f4m_1401f5b80

// @f4 0x1401f5ba0
namespace f4m_1401f5ba0 {
struct Obj
{
    uint8_t  m_auGap00[0x14];
    uint32_t m_uField14;
};

struct Self
{
    uint8_t  m_auGap00[0x1a];
    uint8_t  m_byte1a;
    uint8_t  m_auGap1b[0xc5];
    Obj*     m_pFieldE0;
};

extern "C" Obj* FUN_14040bc80(Self* self);
extern "C" void* FUN_1401f5be0(uint32_t x);

void* FUN_1401f5ba0(Self* self)
{
    Self* q = (self->m_byte1a == 0x41) ? self : NULL;
    Obj* p = q ? FUN_14040bc80(self) : self->m_pFieldE0;
    return FUN_1401f5be0(p->m_uField14);
}
}   // namespace f4m_1401f5ba0

// @f4 0x1401f5be0
namespace f4m_1401f5be0 {
// src: PC_PDB_2019 0x1401f5be0
// Shared/misc/Workshop.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// TESForm, only the members these functions read.  src: modding community (layout)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    unsigned int GetFormID() const { return uiFormID; }

    void* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char cFormType;
};

class BGSConstructibleObject : public TESForm
{
};

namespace Workshop
{
    BGSConstructibleObject* GetRecipe(unsigned int aFormID);
}

// the recipe form ID of each workshop object, by form ID
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> DAT_1436dbda8;

BGSConstructibleObject* Workshop::GetRecipe(unsigned int aFormID)
{
    BGSConstructibleObject* pRecipe = 0;
    unsigned int uiRecipeID;
    if (DAT_1436dbda8.GetValue(aFormID, uiRecipeID))
        pRecipe = static_cast<BGSConstructibleObject*>(TESForm::GetFormByNumericID(uiRecipeID));
    return pRecipe;
}
}   // namespace f4m_1401f5be0

// @f4 0x1401f5c70
namespace f4m_1401f5c70 {
// addr: 0x1401f5c70
// src: reasoned


struct BSReadWriteLock_1401f5c70
{
	uint32_t writerThread;
	uint32_t lockValue;
};

extern void FUN_141b10930(BSReadWriteLock_1401f5c70* a_lock) throw();
extern void FUN_141b10bf0(BSReadWriteLock_1401f5c70* a_lock) throw();

struct BSAutoReadLock_1401f5c70
{
	explicit BSAutoReadLock_1401f5c70(BSReadWriteLock_1401f5c70* a_lock) : lock(a_lock)
	{
		if (lock) {
			FUN_141b10930(lock);
		}
	}

	~BSAutoReadLock_1401f5c70()
	{
		if (lock) {
			FUN_141b10bf0(lock);
		}
	}

	BSReadWriteLock_1401f5c70* lock;
};

struct IDList_1401f5c70
{
	BSReadWriteLock_1401f5c70 lock;
	BSTArrayHeapAllocator alloc;
	BSTArrayBase base;
};

extern IDList_1401f5c70 DAT_1458e0770;

class Form_1401f5c70
{
public:
	const uint32_t* FUN_140411410(uint32_t& a_buffer) throw();
	bool FUN_1401f5c70();
};

bool Form_1401f5c70::FUN_1401f5c70()
{
	BSAutoReadLock_1401f5c70 guard(&DAT_1458e0770.lock);
	uint32_t buffer;
	const uint32_t* key = FUN_140411410(buffer);
	uint32_t index = static_cast<uint32_t>(-1);
	const uint32_t count = DAT_1458e0770.base.size;
	for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
		if (static_cast<const uint32_t*>(DAT_1458e0770.alloc.data)[i] == *key) {
			index = i;
		}
	}
	return index < static_cast<uint32_t>(-1);
}
}   // namespace f4m_1401f5c70

// @f4 0x1401f5cf0
namespace f4m_1401f5cf0 {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);

class TESObjectREFR;
extern BSSpinLock DAT_1458e0770;
extern uint32_t DAT_1458dfe4c;
uint32_t* FUN_140411410(TESObjectREFR* reference, uint32_t* handle);

// src: locked comparison of a reference handle with the stored handle.
bool MatchesStoredReferenceHandle(TESObjectREFR* reference)
{
    FUN_141b10930(&DAT_1458e0770);
    uint32_t handle;
    bool matches = DAT_1458dfe4c == *FUN_140411410(reference, &handle);
    FUN_141b10bf0(&DAT_1458e0770);
    return matches;
}
}   // namespace f4m_1401f5cf0
