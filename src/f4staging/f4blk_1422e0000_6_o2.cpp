// src/f4staging/f4blk_1422e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1422e60b0
namespace f4m_1422e60b0 {
namespace Scaleform { namespace Render { class Texture; } }
class NiTexture;

void FUN_14210ebf0(Scaleform::Render::Texture* p);
void FUN_14210ec90(Scaleform::Render::Texture* p);

namespace Scaleform
{
    template <class T>
    class Ptr
    {
    public:
        Ptr& operator=(const Ptr& other)
        {
            if (other.pObject)
                FUN_14210ebf0(other.pObject);
            if (pObject)
                FUN_14210ec90(pObject);
            pObject = other.pObject;
            return *this;
        }

        T* pObject;
    };
}

namespace BSScaleformImageLoader
{
    class TextureEntry
    {
    public:
        Scaleform::Ptr<Scaleform::Render::Texture> spScaleformTexture;  // 0x00
        NiTexture* pGamebryoTexture;                                    // 0x08
        unsigned int uiUseCount;                                        // 0x10
    };
}

struct BSTScatterTableDefaultKVStorage {};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template <class E>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableKernel;

template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
class BSTScatterTableKernel<BSTScatterTableTraits<K, V, Storage, Hash, Alloc, N> >
{
public:
    template <class Value>
    bool GetAt(const BSTScatterTableEntry<K, V, Storage>* apTable, unsigned int auiHashValue, const K& aKey, Value& aValue) const;

    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry<K, V, Storage>* pTerminator;
};

typedef BSTScatterTableEntry<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage> TextureEntrySlot;
typedef BSTScatterTableTraits<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<TextureEntrySlot>, 8> TextureTraits;

// src: PC_PDB_2019 0x1422e60b0
template <>
template <>
bool BSTScatterTableKernel<TextureTraits>::GetAt<BSScaleformImageLoader::TextureEntry>(const TextureEntrySlot* apTable, unsigned int auiHashValue, const unsigned int& aKey, BSScaleformImageLoader::TextureEntry& aValue) const
{
    const TextureEntrySlot* found = 0;
    if (apTable)
    {
        const TextureEntrySlot* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    bool result = found != 0;
    if (result)
        aValue = found->value;
    return result;
}
}   // namespace f4m_1422e60b0

// @f4 0x1422e6160
namespace f4m_1422e6160 {
struct Entry {
    unsigned int key;       // +0
    void* value;            // +8
    uint64_t reserved10;    // +0x10
    uint64_t reserved18;    // +0x18
    void* link;             // +0x20
};

struct Table {
    unsigned int reserved0; // +0
    unsigned int count;     // +4
    unsigned int field8;    // +8
    unsigned int fieldC;    // +0xc
    uint64_t reserved10;    // +0x10
    uint64_t reserved18;    // +0x18
    Entry* table;           // +0x20
};

extern char DAT_1438cc980;
extern char DAT_1438cce00;

extern "C" void FUN_14210ec90(void* obj);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* a, void* b, bool c);



// src: PC_PDB_2019 0x1422e6160
void FUN_1422e6160(Table* self, void (*functor)(unsigned int&, void*&), unsigned char freeMemory)
{
    Entry* p = self->table;
    unsigned int zero = 0;
    unsigned char doFree = freeMemory;
    if (p) {
        unsigned int n = self->count;
        if (n) {
            do {
                --n;
                if (p->link) {
                    functor(p->key, p->value);
                    void** pl = &p->link;
                    void** pv = &p->value;
                    *pl = 0;
                    if (*pv)
                        FUN_14210ec90(*pv);
                }
                p = (Entry*)((char*)p + 0x28);
            } while (n);
        }
        if (doFree) {
            Entry* table = self->table;
            if (*(unsigned int*)&DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, table, false);
            self->count = zero;
            self->table = 0;
        }
    } else {
        self->count = zero;
    }
    unsigned int v = self->count;
    self->field8 = v;
    self->fieldC = v;
}
}   // namespace f4m_1422e6160

// @f4 0x1422e6240
namespace f4m_1422e6240 {
extern "C" {
void FUN_14210ebf0(void* obj);
void FUN_14210ec90(void* obj);
}
struct TexEntry_1422e6240 {
    void* obj;
    uint64_t b;
    uint32_t c;
    __forceinline void InitFrom(const TexEntry_1422e6240& o) {
        if (o.obj) { FUN_14210ebf0(o.obj); }
        obj = o.obj;
        b = o.b;
        c = o.c;
    }
    __forceinline void Assign(const TexEntry_1422e6240& o) {
        if (o.obj) { FUN_14210ebf0(o.obj); }
        if (obj) { FUN_14210ec90(obj); }
        obj = o.obj;
        b = o.b;
        c = o.c;
    }
};
struct ScatterEntry_1422e6240;
struct ScatterTable_1422e6240;

extern "C" {
void FUN_1422e6a10(ScatterEntry_1422e6240* dst, ScatterEntry_1422e6240* next, const uint32_t* key, const TexEntry_1422e6240* value);
}
extern ScatterEntry_1422e6240* FUN_1422e6bf0(ScatterTable_1422e6240* table, ScatterEntry_1422e6240* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterEntry_1422e6240 {
    uint32_t key;
    TexEntry_1422e6240 value;
    ScatterEntry_1422e6240* next;

    __forceinline ScatterEntry_1422e6240(ScatterEntry_1422e6240* nextEntry, const uint32_t& newKey, const TexEntry_1422e6240& newValue) {
        key = newKey; value.InitFrom(newValue); next = nextEntry;
    }
};

struct ScatterTable_1422e6240 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1422e6240* sentinel;

    bool SetAt(ScatterEntry_1422e6240* entries, uint32_t hash, const uint32_t* key, const TexEntry_1422e6240* value);
};

// src: PC_PDB_2019 0x1422e6240
bool ScatterTable_1422e6240::SetAt(ScatterEntry_1422e6240* entries, uint32_t hash, const uint32_t* key, const TexEntry_1422e6240* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1422e6240* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1422e6240(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1422e6240* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1422e6240* freeEntry = FUN_1422e6bf0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1422e6240* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1422e6a10(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1422e6240), entry, sizeof(ScatterEntry_1422e6240));
                        home->next = freeEntry;
                        FUN_1422e6a10(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1422e6240

// @f4 0x1422e63e0
namespace f4m_1422e63e0 {
struct Context_1422e63e0 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    void* unk20;    
};

struct Request_1422e63e0 {
    uint32_t unk00; 
};

void FUN_141b107a0(uint32_t* result, uint32_t value, uint32_t flags);
bool FUN_1422e6240(Context_1422e63e0* context, void* table, uint32_t hash, Request_1422e63e0* request, void* extra1, void* extra2);
void FUN_1422e6d40(Context_1422e63e0* context);

void FUN_1422e63e0(Context_1422e63e0* context, Request_1422e63e0* request, void* extra1, void* extra2)
{
    uint32_t scratch;
    FUN_141b107a0(&scratch, request->unk00, 0);
    uint32_t hash = scratch;

    while (!FUN_1422e6240(context, context->unk20, hash, request, extra1, extra2))
        FUN_1422e6d40(context);
}
}   // namespace f4m_1422e63e0

// @f4 0x1422e6510
namespace f4m_1422e6510 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

void FUN_14210ebf0(void*, Object*, Object3*);

void* FUN_1422e6510(Object2* apArg1, Object* apArg2, Object3* apArg3)
{
    apArg1->m0 = apArg2->m0;
    if (apArg3->m0 != 0)
    {
        FUN_14210ebf0(apArg3->m0, apArg2, apArg3);
    }
    apArg1->m8 = apArg3->m0;
    apArg1->m10 = apArg3->m8;
    apArg1->m18 = apArg3->m10;
    return apArg1;
}
}   // namespace f4m_1422e6510

// @f4 0x1422e6560
namespace f4m_1422e6560 {
// src: PC_PDB_2019 0x1422e6560
// BSTScatterTableEntry<unsigned int, BSScaleformImageLoader::TextureEntry,
//                      BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry
// The instantiation is a COMDAT, so it is emitted through an explicit instantiation of the
// template with the shared arguments. TextureEntry's own copy constructor is bound to its own
// address in the shared symbols, so the stand-in that gets inlined here carries a local name and
// is written inline.

namespace Scaleform
{
	namespace Render
	{
		class Texture;
	}
}

// The shared symbols do not bind Scaleform::RefCountVImpl::AddRef, so it is called through its
// placeholder, as the shared header convention allows.
extern "C" void FUN_14210ebf0(void* pTexture);

class TextureEntry
{
public:
	TextureEntry(const TextureEntry& aCopy)
	{
		if (aCopy.spScaleformTexture) {
			FUN_14210ebf0(aCopy.spScaleformTexture);
		}
		spScaleformTexture = aCopy.spScaleformTexture;
		pGamebryoTexture = aCopy.pGamebryoTexture;
		uiUseCount = aCopy.uiUseCount;
	}

	Scaleform::Render::Texture* spScaleformTexture;
	void*                       pGamebryoTexture;
	unsigned int                uiUseCount;
};

struct BSTScatterTableDefaultKVStorage
{
	unsigned int key;
	TextureEntry value;
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key   key;
	Value value;

	BSTScatterTableEntry* pNext;

	BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue);
};

template <class Key, class Value, class Storage>
BSTScatterTableEntry<Key, Value, Storage>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue)
	: key(aKey), value(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<unsigned int, TextureEntry, BSTScatterTableDefaultKVStorage>::
	BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, TextureEntry, BSTScatterTableDefaultKVStorage>*,
	                     const unsigned int&, const TextureEntry&);
}   // namespace f4m_1422e6560

// @f4 0x1422e65f0
namespace f4m_1422e65f0 {
extern void FUN_14210ebf0(void* obj);

namespace Scaleform {
namespace Render {

class Texture {
};

}  // namespace Render

template <typename T>
class Ptr {
public:
    T* pObject;

    Ptr(const Ptr<T>& src);
};

// src: PC_PDB_2019 0x1422e65f0
template <typename T>
Ptr<T>::Ptr(const Ptr<T>& src) {
    if (src.pObject) {
        FUN_14210ebf0(src.pObject);
    }
    pObject = src.pObject;
}

template Ptr<Render::Texture>::Ptr(const Ptr<Render::Texture>& src);

}  // namespace Scaleform
}   // namespace f4m_1422e65f0

// @f4 0x1422e6640
namespace f4m_1422e6640 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

void FUN_14210ebf0(void*, Object*);

void* FUN_1422e6640(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_1422e6640

// @f4 0x1422e66c0
namespace f4m_1422e66c0 {
extern char DAT_1438cc980[];      // cbuffer
extern uint32_t DAT_1438cce00;    // uiinitFence

class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }
protected:
    static void UpdateInitState(char*, uint32_t*) throw();
};

void FUN_14210ec90(void* p) throw();

namespace BSScaleformImageLoader
{
    class TextureEntry
    {
    public:
        ~TextureEntry() throw()
        {
            if (pImage)
                FUN_14210ec90(pImage);
        }
        void* pImage;
        char pad08[0x10];
    };
}

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class Traits> class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    static void NoOpFunctor(const key_type&, const mapped_type&);
    uint32_t pad00;
    uint32_t uiCapacity;     // 0x04
    uint32_t uiFreeCount;    // 0x08
    uint32_t uiLastFree;     // 0x0c
    entry_type* pSentinel;   // 0x10
    char pad18[8];
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::entry_type entry_type;
    entry_type* pTable;      // 0x20
protected:
    ~BSTScatterTableBase();
};

typedef BSTScatterTableTraits<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage> >, 8> TextureEntryTraits;

// src: PC_PDB_2019 0x1422e66c0
template <>
BSTScatterTableBase<TextureEntryTraits>::~BSTScatterTableBase()
{
    entry_type* e = pTable;
    if (e)
    {
        uint32_t n = this->uiCapacity;
        while (n)
        {
            --n;
            if (e->next)
            {
                BSTScatterTableKernel<TextureEntryTraits>::NoOpFunctor(e->key, e->value);
                e->next = 0;
                e->value.~TextureEntry();
            }
            ++e;
        }
        entry_type* table = pTable;
        MemoryManager::GetSingleton().Deallocate(table, false);
        this->uiCapacity = 0;
        this->uiFreeCount = 0;
        pTable = 0;
        this->uiLastFree = 0;
    }
    else
    {
        this->uiCapacity = 0;
        this->uiFreeCount = 0;
        this->uiLastFree = 0;
    }
}
}   // namespace f4m_1422e66c0

// @f4 0x1422e67f0
namespace f4m_1422e67f0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_1422e67f0(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1422e67f0

// @f4 0x1422e6830
namespace f4m_1422e6830 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1422e6830(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1422e6830

// @f4 0x1422e6880
namespace f4m_1422e6880 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_1422e6880(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_1422e6880

// @f4 0x1422e68e0
namespace f4m_1422e68e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    void* m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14210ec90(void*, int);

void* FUN_1422e68e0(Object* apArg1, int apArg2)
{
    apArg1->m20 = 0;
    if (apArg1->m8 != 0)
    {
        FUN_14210ec90(apArg1->m8, apArg2);
    }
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
}   // namespace f4m_1422e68e0

// @f4 0x1422e6950
namespace f4m_1422e6950 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eb8ff8[];
extern unsigned char DAT_142ee8420[];
void FUN_14210ead0(void*);
void FUN_14210ec90(void*);
void FUN_1422e66c0(void*, int);

void* FUN_1422e6950(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee8420;
    FUN_1422e66c0(&apArg1->m28, apArg2);
    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18);
    }
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422e6950

// @f4 0x1422e69c0
namespace f4m_1422e69c0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0efd0(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);

void FUN_1422e69c0(uint64_t argument1,uint32_t argument2)
{
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  FUN_141b0efd0((uint64_t)(DAT_1438cc980), (uint64_t)((uint64_t)argument2 * 0x28), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace f4m_1422e69c0

// @f4 0x1422e6a10
namespace f4m_1422e6a10 {
struct RefCounted;

struct TextureEntry
{
    RefCounted* pTexture;
    void* pData;
    volatile uint32_t uiFlags;
};

struct Entry
{
    uint32_t Key;
    TextureEntry Value;
    Entry* volatile pNext;
};

void FUN_14210ebf0(RefCounted*);

void FUN_1422e6a10(Entry* apEntry, Entry* apNext, const uint32_t& aKey, const TextureEntry& aValue)
{
    if (apEntry == 0)
        return;
    apEntry->Key = aKey;
    if (aValue.pTexture != 0)
        FUN_14210ebf0(aValue.pTexture);
    apEntry->Value.pTexture = aValue.pTexture;
    apEntry->Value.pData = aValue.pData;
    apEntry->Value.uiFlags = aValue.uiFlags;
    apEntry->pNext = apNext;
}
}   // namespace f4m_1422e6a10

// @f4 0x1422e6a70
namespace f4m_1422e6a70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1422e6a70(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_1422e6a70

// @f4 0x1422e6ad0
namespace f4m_1422e6ad0 {
// bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSScaleformImageLoader::TextureEntry, BSTDefaultScatterTable<...> > >::GetAt(
//     unsigned int const& aKey, BSScaleformImageLoader::TextureEntry& aValue) const
// src: PC_PDB_2019 0x1422e6ad0
namespace BSCRC32 { void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed); }

namespace BSScaleformImageLoader { struct TextureEntry; }

// BSTScatterTableKernel<...>
struct Kernel_1422e6ad0
{
    char pad[0x20];
    void* pTable;
    bool FUN_1422e60b0(void* table, unsigned int hash, const unsigned int& key, BSScaleformImageLoader::TextureEntry& value) const; // GetAt<TextureEntry>
};

struct HashMap_1422e6ad0
{
    void* vtable;
    Kernel_1422e6ad0 kernel;
    bool FUN_1422e6ad0(const unsigned int& aKey, BSScaleformImageLoader::TextureEntry& aValue) const;
};

bool HashMap_1422e6ad0::FUN_1422e6ad0(const unsigned int& aKey, BSScaleformImageLoader::TextureEntry& aValue) const
{
    const Kernel_1422e6ad0& k = kernel;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, aKey, 0);
    return k.FUN_1422e60b0(k.pTable, hash, aKey, aValue);
}
}   // namespace f4m_1422e6ad0

// @f4 0x1422e6b30
namespace f4m_1422e6b30 {
class BSScaleformImageLoader
{
public:
	struct TextureEntry { uint8_t raw[0x18]; };
};

struct BSTScatterTableDefaultKVStorage;

template <class K, class V, class S>
struct BSTScatterTableEntry
{
	K key;
	V value;
	BSTScatterTableEntry* next;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};

template <class K, class V, class S, class H, class A, int N>
struct BSTScatterTableTraits
{
	typedef K KeyType;
	typedef BSTScatterTableEntry<K, V, S> EntryType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
	typedef typename Traits::KeyType K;
	typedef typename Traits::EntryType Entry;

	const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const K& aKey) const;

	uint32_t pad00;
	uint32_t uiCapacity;    // 04
	uint32_t uiFree;        // 08
	uint32_t uiLastFree;    // 0C
	Entry* pSentinel;       // 10
};

typedef BSTScatterTableTraits<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage> >, 8> TexTraits;

// src: PC_PDB_2019 0x1422e6b30
template <>
const BSTScatterTableKernel<TexTraits>::Entry* BSTScatterTableKernel<TexTraits>::GetAt(const Entry* apTable, unsigned int aHashValue, const unsigned int& aKey) const
{
	const Entry* pResult = 0;
	if (apTable) {
		const Entry* pEntry = apTable + ((uiCapacity - 1) & aHashValue);
		if (pEntry && pEntry->next) {
			do {
				if (pEntry->key == aKey) {
					pResult = pEntry;
					break;
				}
				pEntry = pEntry->next;
			} while (pEntry && pEntry != pSentinel);
		}
	}
	return pResult;
}
}   // namespace f4m_1422e6b30

// @f4 0x1422e6b90
namespace f4m_1422e6b90 {
extern void FUN_141b107a0(uint64_t, uint64_t, uint64_t);
extern void FUN_1422e60b0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1422e6b90(int64_t argument1,uint32_t *argument2,uint64_t argument3)
{
  uint32_t buffer8 [2];

  FUN_141b107a0((uint64_t)(buffer8), (uint64_t)(*argument2), (uint64_t)(0));
  FUN_1422e60b0((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(buffer8[0]), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1422e6b90

// @f4 0x1422e6be0
namespace f4m_1422e6be0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1422e6be0();
};

int BGSActionData::FUN_1422e6be0() {
    return 0;
}
}   // namespace f4m_1422e6be0

// @f4 0x1422e6bf0
namespace f4m_1422e6bf0 {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* FUN_1422e6bf0(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::FUN_1422e6bf0(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1422e6bf0

// @f4 0x1422e6cd0
namespace f4m_1422e6cd0 {
// Does nothing (an empty override or callback).
void FUN_1422e6cd0()
{
}
}   // namespace f4m_1422e6cd0

// @f4 0x1422e6ce0
namespace f4m_1422e6ce0 {
// Returns its argument unchanged.
void* FUN_1422e6ce0(void* object)
{
    return object;
}
}   // namespace f4m_1422e6ce0

// @f4 0x1422e6cf0
namespace f4m_1422e6cf0 {
// Returns its argument unchanged.
void* FUN_1422e6cf0(void* object)
{
    return object;
}
}   // namespace f4m_1422e6cf0

// @f4 0x1422e6d00
namespace f4m_1422e6d00 {
struct Object_1422e6d00
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t FUN_1422e6d00(const Object_1422e6d00* object)
{
    return object->value;
}
}   // namespace f4m_1422e6d00

// @f4 0x1422e6d10
namespace f4m_1422e6d10 {
extern char DAT_143871930;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1422e6d10() const;
};

const void* BGSProcedureRangeExecState::FUN_1422e6d10() const
{
    return &DAT_143871930;
}
}   // namespace f4m_1422e6d10

// @f4 0x1422e6d20
namespace f4m_1422e6d20 {
// lea rax, [rcx + 8]. // src: reasoned name

void* FUN_1422e6d20(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_1422e6d20

// @f4 0x1422e6d30
namespace f4m_1422e6d30 {
// lea rax, [rcx + 8]. // src: reasoned name

void* FUN_1422e6d30(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_1422e6d30

// @f4 0x1422e6d40
namespace f4m_1422e6d40 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_1422e6d40
{
    unsigned int key;
    unsigned int pad04;
    void* value[3];
    Entry_FUN_1422e6d40* next;
};

struct Table_FUN_1422e6d40
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1422e6d40* entries;
};

void FUN_1422e6f20(Table_FUN_1422e6d40* table, Entry_FUN_1422e6d40* entries, unsigned int hash, Entry_FUN_1422e6d40* source);

void FUN_1422e6d40(Table_FUN_1422e6d40* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1422e6d40* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1422e6d40* entries = (Entry_FUN_1422e6d40*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1422e6d40), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1422e6d40* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_1422e6f20(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1422e6d40

// @f4 0x1422e6e50
namespace f4m_1422e6e50 {
struct UnkMap_1422e6e50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1422e6e50
{
    uint64_t unk00;
    UnkMap_1422e6e50 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_1422e5fb0(UnkMap_1422e6e50* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_1422e6e50(UnkOwner_1422e6e50* a_this, const uint32_t* a_key)
{
    UnkMap_1422e6e50* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_1422e5fb0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1422e6e50

// @f4 0x1422e6ea0
namespace f4m_1422e6ea0 {
uintptr_t FUN_1422e5fb0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1422e6ea0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1422e5fb0(self, a, b, c, scratch);
}
}   // namespace f4m_1422e6ea0

// @f4 0x1422e6ec0
namespace f4m_1422e6ec0 {
struct TableEntry;
struct KeyTable {
    unsigned char state[0x20];
    TableEntry* entries;

    bool FUN_1422e6ec0(const uint32_t& key);
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1422e5fb0(KeyTable* table, TableEntry* entries, uint32_t hash,
                   const uint32_t& key, bool* removed);

bool KeyTable::FUN_1422e6ec0(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    bool removed;
    return FUN_1422e5fb0(this, entries, hash, key, &removed);
}
}   // namespace f4m_1422e6ec0

// @f4 0x1422e6f20
namespace f4m_1422e6f20 {
struct ScatterEntry_1422e6f20 {
    uint32_t key;
    uint8_t valueBytes[0x1c];
    ScatterEntry_1422e6f20* next;
};

struct ScatterTable_1422e6f20;
extern ScatterEntry_1422e6f20* FUN_1422e6bf0(ScatterTable_1422e6f20* table, ScatterEntry_1422e6f20* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1422e6f20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1422e6f20* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_1422e6f20* entries, uint32_t hash, const ScatterEntry_1422e6f20* entry);
};

bool ScatterTable_1422e6f20::InsertEntry(ScatterEntry_1422e6f20* entries, uint32_t hash, const ScatterEntry_1422e6f20* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_1422e6f20* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_1422e6f20), entry, sizeof(ScatterEntry_1422e6f20));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_1422e6f20* freeSlot = FUN_1422e6bf0(this, entries);
            uint32_t existingHash;
            FUN_141b107a0(&existingHash, bucket->key, 0);
            ScatterEntry_1422e6f20* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_1422e6f20), entry, sizeof(ScatterEntry_1422e6f20));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_1422e6f20), bucket, sizeof(ScatterEntry_1422e6f20));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_1422e6f20), entry, sizeof(ScatterEntry_1422e6f20));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1422e6f20
