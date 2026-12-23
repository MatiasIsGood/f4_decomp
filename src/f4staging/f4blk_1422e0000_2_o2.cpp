// src/f4staging/f4blk_1422e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x1422e23c0
namespace f4m_1422e23c0 {
struct Entry { __int64 next; unsigned __int64 hash; void* key; void* value; };
struct Table { __int64 count; unsigned __int64 mask; Entry e[1]; };
inline unsigned __int64 HashBytes(const void* data, unsigned __int64 size) {
    const unsigned char* b = (const unsigned char*)data;
    unsigned __int64 h = 5381;
    while (size > 0) { --size; h = h * 65599 + b[size]; }
    return h;
}
struct HashSet {
    Table* table;
    __int64 FindCore(void* const& key, unsigned __int64 hashValue) {
        __int64 index = (__int64)hashValue;
        Entry* e = &table->e[index];
        if (e->next == -2 || e->hash != hashValue) return -1;
        for (;;) {
            if (e->hash == hashValue && e->key == key) break;
            index = e->next;
            if (index == -1) return -1;
            e = &table->e[index];
        }
        return index;
    }
    __int64 FUN_1422e23c0(void* const& key);
};
__int64 HashSet::FUN_1422e23c0(void* const& key) {
    if (!table) return -1;
    return FindCore(key, HashBytes(&key, sizeof(key)) & table->mask);
}
}   // namespace f4m_1422e23c0

// @f4 0x1422e2450
namespace f4m_1422e2450 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ShapeMeshProvider;

struct HashNode
{
    intptr_t next;
    uintptr_t hash;
    ShapeMeshProvider* value;
    uint8_t unknown018[0x8];
};

struct HashTable
{
    uint8_t unknown000[0x10];
    HashNode entries[1];
};

class HashSetBase
{
public:
    int64_t FUN_1422e2450(ShapeMeshProvider* const& key, uintptr_t hash) const;
    HashTable* table;
};

int64_t HashSetBase::FUN_1422e2450(ShapeMeshProvider* const& key, uintptr_t hash) const
{
    HashTable* table = this->table;
    HashNode* entry = &table->entries[hash];
    uintptr_t index = hash;
    if (entry->next == -2 || entry->hash != hash)
        return -1;
    while (true)
    {
        if (entry->hash == hash && entry->value == key)
            return index;
        index = entry->next;
        if (index == -1)
            return -1;
        entry = &table->entries[index];
    }
}
}   // namespace f4m_1422e2450

// @f4 0x1422e24b0
namespace f4m_1422e24b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_1422e24b0(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1422e24b0

// @f4 0x1422e24c0
namespace f4m_1422e24c0 {
namespace Scaleform {
class RefCountVImpl { public: virtual ~RefCountVImpl(); };
void FUN_14210ebf0(RefCountVImpl*);
namespace GFx { class Movie; class ASIMEManager : public RefCountVImpl { }; }
template <class C> class Ptr
{
public:
    C* pObject;
    Ptr(const Ptr& o) : pObject(o.pObject) {  }
};
struct HashNodeX
{
    GFx::Movie* First;
    Ptr<GFx::ASIMEManager> Second;
    HashNodeX* FUN_1422e24c0(const HashNodeX& src)
    {
        First = src.First;
        if (src.Second.pObject) FUN_14210ebf0(src.Second.pObject);
        Second.pObject = src.Second.pObject;
        return this;
    }
};
HashNodeX* f(HashNodeX* a, const HashNodeX& b) { return a->FUN_1422e24c0(b); }
}
}   // namespace f4m_1422e24c0

// @f4 0x1422e2500
namespace f4m_1422e2500 {
// src: PC_PDB_2019 0x1422e2500
namespace Scaleform
{
class RefCountVImpl
{
};

// AddRef of the reference-counted object: this pointer in the first argument.
void FUN_14210ebf0(RefCountVImpl* pObject);

namespace GFx
{
class Movie;

class ASIMEManager : public RefCountVImpl
{
};

template<class T>
class Ptr
{
public:
    T* pObject;   // 0x00

    Ptr() : pObject(0) {}

    Ptr(const Ptr& src)
    {
        if (src.pObject)
            FUN_14210ebf0(src.pObject);
        pObject = src.pObject;
    }
};
}

template<class T>
class FixedSizeHash
{
public:
    uint32_t Value;
};

template<class Key, class Value, class HashFnc>
class HashNode
{
public:
    typedef Key KeyType;
    typedef Value ValueType;

    struct NodeRef
    {
        const KeyType* pKey;      // 0x00
        const ValueType* pValue;  // 0x08
    };

    KeyType Key;      // 0x00
    ValueType Value;  // 0x08

    HashNode(const NodeRef& src);
};

template<class Key, class Value, class HashFnc>
HashNode<Key, Value, HashFnc>::HashNode(const NodeRef& src)
    : Key(*src.pKey), Value(*src.pValue)
{
}

template class HashNode<GFx::Movie*, GFx::Ptr<GFx::ASIMEManager>, FixedSizeHash<GFx::Movie*> >;
}
}   // namespace f4m_1422e2500

// @f4 0x1422e2560
namespace f4m_1422e2560 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_14210ebf0(void*, Object2*, void*);

Object* FUN_1422e2560(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    apArg1->m10 = apArg2->m0;
    if (apArg2->m8 != 0)
    {
        FUN_14210ebf0(apArg2->m8, apArg2, apArg3);
    }
    apArg1->m18 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_1422e2560

// @f4 0x1422e25a0
namespace f4m_1422e25a0 {
void FUN_14210ebf0(void* object);

struct Source_1422e25a0
{
    void** unk00;
    void** unk08;
};

struct Result_1422e25a0
{
    void* unk00;      
    uint64_t unk08;   
    void* unk10;      
    void* unk18;      
};

Result_1422e25a0* FUN_1422e25a0(Result_1422e25a0* result, Source_1422e25a0* source, void* value)
{
    result->unk00 = value;
    result->unk10 = *source->unk00;

    void** slot = source->unk08;
    if (*slot != nullptr)
        FUN_14210ebf0(*slot);

    result->unk18 = *slot;
    return result;
}
}   // namespace f4m_1422e25a0

// @f4 0x1422e25e0
namespace f4m_1422e25e0 {
void FUN_14210ebf0(void* object);

struct CopyTarget_1422e25e0
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    void* unk18;      
};

CopyTarget_1422e25e0* FUN_1422e25e0(CopyTarget_1422e25e0* destination, CopyTarget_1422e25e0* source)
{
    destination->unk00 = source->unk00;
    destination->unk08 = source->unk08;
    destination->unk10 = source->unk10;

    if (source->unk18 != nullptr)
        FUN_14210ebf0(source->unk18);

    destination->unk18 = source->unk18;
    return destination;
}
}   // namespace f4m_1422e25e0

// @f4 0x1422e2630
namespace f4m_1422e2630 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1422e2630(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1422e2630

// @f4 0x1422e27c0
namespace f4m_1422e27c0 {
class MemoryManager_1422e27c0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern void* DAT_146577eb0;

struct Slot_1422e27c0 {
    int64_t key;            
    uint64_t unk08;         
    uint64_t unk10;         
    void* obj;              
};

struct Table_1422e27c0 {
    uint64_t unk00;
    uint64_t lastIndex;     
    Slot_1422e27c0 slots[1];    
};
void* FUN_14210ec90(void*);

void FUN_1422e27c0(Table_1422e27c0** self)
{
    Table_1422e27c0* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_1422e27c0& slot = (*self)->slots[index];
            if (slot.key != -2) {
                void* obj = slot.obj;
                if (obj)
                    FUN_14210ec90(obj);
                slot.key = -2;
            }
        }
        Table_1422e27c0* block = *self;
        if (block)
            ((MemoryManager_1422e27c0*)DAT_146577eb0)->unk60(block);
        *self = 0;
    }
}
}   // namespace f4m_1422e27c0

// @f4 0x1422e2880
namespace f4m_1422e2880 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* p);
};

// The global heap.
extern MemoryHeap* DAT_146577eb0;

class RefCountNTSImpl {
public:
    void Release() const;
};

// Thread-safe virtual reference count (Release out of line).
class RefCountVImpl {
public:
    void FUN_14210ec90();
};

// Destructor of the state's reference-count base.
void FUN_14210ead0(void* apObject);

namespace GFx {

class ASIMEManager : public RefCountVImpl {
};

class TextField : public RefCountNTSImpl {
};

class Movie;
class Loader;
class Log;

struct StringData {
    uint64_t Size;
    long RefCount;
};

// Movie to IME manager hash (its destructor is out of line).
struct MovieIMEManagerHash {
    void* pTable;

    void FUN_1422e27c0();
};

// Vtables of IMEManagerBase and State.
extern const void* DAT_142ee7fe0[];
extern const void* DAT_142eb8ff8[];

class IMEManagerBase {
public:
    const void* const* vtable;
    uint8_t unk08[0x10];
    ASIMEManager* pASIMEManager;          // 18
    Movie* pMovie;                        // 20
    Loader* pLoader;                      // 28
    TextField* pTextField;                // 30
    int64_t CursorPosition;               // 38
    uintptr_t CandidateSwfPath;           // 40
    bool IMEDisabled;                     // 48
    MovieIMEManagerHash MovieASIMEManagerHash;  // 50
    bool bCheckIMEExists;                 // 58
    Log* pLog;                            // 60

    void FUN_1422e2880();
};

// Destructor: drops the active IME manager, destroys the members, then runs the State destructor.
void IMEManagerBase::FUN_1422e2880()
{
    vtable = DAT_142ee7fe0;
    if (pASIMEManager)
        pASIMEManager->FUN_14210ec90();
    pASIMEManager = 0;

    MovieASIMEManagerHash.FUN_1422e27c0();

    StringData* data = reinterpret_cast<StringData*>(CandidateSwfPath & ~static_cast<uintptr_t>(3));
    if (_InterlockedDecrement(&data->RefCount) == 0)
        DAT_146577eb0->Free(data);

    if (pTextField)
        pTextField->Release();
    if (pASIMEManager)
        pASIMEManager->FUN_14210ec90();

    vtable = DAT_142eb8ff8;
    FUN_14210ead0(this);
}

}
}
}   // namespace f4m_1422e2880

// @f4 0x1422e2900
namespace f4m_1422e2900 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_14210ebf0(void*, Object*);
void FUN_14210ec90(void*);

void* FUN_1422e2900(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    if (apArg2->m8 != 0)
    {
        FUN_14210ebf0(apArg2->m8, apArg2);
    }
    if (apArg1->m8 != 0)
    {
        FUN_14210ec90(apArg1->m8);
    }
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_1422e2900

// @f4 0x1422e2950
namespace f4m_1422e2950 {
void FUN_14210ebf0(void* object);
void* FUN_14210ec90(void*);

struct RefSlot_1422e2950 {
    void* object;                     
};

struct Source_1422e2950 {
    RefSlot_1422e2950* first;         
    RefSlot_1422e2950* second;        
};

struct Dest_1422e2950 {
    void* field0;                     
    void* field1;                     
};

void* FUN_1422e2950(Dest_1422e2950* self, const Source_1422e2950* source)
{
    self->field0 = source->first->object;
    RefSlot_1422e2950* second = source->second;
    if (second->object)
        FUN_14210ebf0(second->object);
    if (self->field1)
        FUN_14210ec90(self->field1);
    return self->field1 = second->object;
}
}   // namespace f4m_1422e2950

// @f4 0x1422e29a0
namespace f4m_1422e29a0 {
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

void* FUN_1422e29a0(Object2* apArg1, Object* apArg2)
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
}   // namespace f4m_1422e29a0

// @f4 0x1422e29e0
namespace f4m_1422e29e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1422e29e0(Object* apArg1, void* apArg2)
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
}   // namespace f4m_1422e29e0

// @f4 0x1422e2a20
namespace f4m_1422e2a20 {
// src: PC_PDB_2019 0x1422e2a20
namespace Scaleform
{
	namespace GFx
	{
		namespace ASIMEManager
		{
			class IMEFuncHandler;
		}
	}
	void FUN_14210ec90(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ec90(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::ASIMEManager::IMEFuncHandler>;
}
}   // namespace f4m_1422e2a20

// @f4 0x1422e2a60
namespace f4m_1422e2a60 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_1422e2a60(Holder* destination, Holder* source)
{
    RefCounted* replacement = source->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1422e2a60

// @f4 0x1422e2aa0
namespace f4m_1422e2aa0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_1422e2aa0(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_1422e2aa0

// @f4 0x1422e2c30
namespace f4m_1422e2c30 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_140003110(void*);
void FUN_14210ec90(void*, int);

void* FUN_1422e2c30(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        FUN_14210ec90(apArg1->m8, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422e2c30

// @f4 0x1422e2c70
namespace f4m_1422e2c70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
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
extern unsigned char DAT_142d274e0[];
void FUN_14210ead0(Object*, int);

void* FUN_1422e2c70(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d274e0;
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422e2c70

// @f4 0x1422e2cc0
namespace f4m_1422e2cc0 {
struct Object;

struct Object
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

extern Object* DAT_146577eb0;
void FUN_1422e2880(void*, int);

void* FUN_1422e2cc0(void* apArg1, int apArg2)
{
    FUN_1422e2880(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422e2cc0

// @f4 0x1422e2d00
namespace f4m_1422e2d00 {
// Scaleform::Hash<...>::Add(const C& key, const U& value), key size 8
// src: PC_PDB_2019 0x1422e2d00
struct Key_1422e2d00 { char bytes[8]; };
struct Value_1422e2d00 { void* p; };

// HashNode<C, U, HashF>::NodeRef
struct NodeRef_1422e2d00
{
    const Key_1422e2d00* pFirst;
    const Value_1422e2d00* pSecond;
    NodeRef_1422e2d00(const Key_1422e2d00& f, const Value_1422e2d00& s) : pFirst(&f), pSecond(&s) {}
};

// Scaleform::FixedSizeHash<C>: SDBM hash of the key's bytes
inline unsigned __int64 SDBM_Hash_1422e2d00(const void* dataIn, unsigned __int64 size)
{
    const unsigned char* data = (const unsigned char*)dataIn;
    unsigned __int64 h = 5381;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (unsigned __int64)data[size];
    }
    return h;
}

struct HashSet_1422e2d00
{
    void* pTable;
    void FUN_1422e2200(void* pheapAddr, const NodeRef_1422e2d00& key, unsigned __int64 hashValue); // HashSetBase::add<NodeRef>
};

struct Hash_1422e2d00
{
    HashSet_1422e2d00 mHash;
    void FUN_1422e2d00(const Key_1422e2d00& key, const Value_1422e2d00& value);
};

void Hash_1422e2d00::FUN_1422e2d00(const Key_1422e2d00& key, const Value_1422e2d00& value)
{
    NodeRef_1422e2d00 e(key, value);
    mHash.FUN_1422e2200(this, e, SDBM_Hash_1422e2d00(&key, sizeof(Key_1422e2d00)));
}
}   // namespace f4m_1422e2d00

// @f4 0x1422e2d50
namespace f4m_1422e2d50 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_142c4bb83[];

void FUN_1422e2d50(int64_t argument1)
{
  int64_t *value1;

  value1 = *(int64_t **)(argument1 + 0x18);
  if (value1 == (int64_t *)0x0) {
    return;
  }
                     ((Callback2V)(*(uint64_t *)(*value1 + 0x60)))((uint64_t)(value1), (uint64_t)(DAT_142c4bb83));
  return;
}
}   // namespace f4m_1422e2d50

// @f4 0x1422e2d70
namespace f4m_1422e2d70 {
// src: PC_PDB_2019 0x1422e2d70

namespace Scaleform
{
namespace GFx
{
// The platform IME manager the base class forwards to. Its full virtual order is
// not described by the shared headers; only the slot this forwarder reaches is
// named.
class IMEManagerImpl
{
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();

    virtual void BroadcastIMEConversion(const wchar_t* pString);
};

class IMEManagerBase
{
public:
    virtual void BroadcastIMEConversion(const wchar_t* pString);

private:
    unsigned char m_state[0x10];
    IMEManagerImpl* m_impl;
};
}
}

void Scaleform::GFx::IMEManagerBase::BroadcastIMEConversion(const wchar_t* pString)
{
    if (m_impl)
    {
        m_impl->BroadcastIMEConversion(pString);
    }
}
}   // namespace f4m_1422e2d70

// @f4 0x1422e2d90
namespace f4m_1422e2d90 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_142c4bb83[];

void FUN_1422e2d90(int64_t argument1)
{
  int64_t *value1;

  value1 = *(int64_t **)(argument1 + 0x18);
  if (value1 == (int64_t *)0x0) {
    return;
  }
                     ((Callback2V)(*(uint64_t *)(*value1 + 0x58)))((uint64_t)(value1), (uint64_t)(DAT_142c4bb83));
  return;
}
}   // namespace f4m_1422e2d90

// @f4 0x1422e2db0
namespace f4m_1422e2db0 {
namespace Scaleform {
namespace GFx {

class ASIMEManager {
public:
    virtual void BroadcastIMEComposition() {}
    virtual void OnCandidateListLoaded(char const* pString) {}
    virtual void SetActiveMovie(void* pMovie) {}
    virtual void ClearActiveMovie() {}
    virtual void StartComposition() {}
    virtual void FinalizeComposition() {}
    virtual void OnEnableIME(bool bEnable) {}
    virtual void SetConversionMode(unsigned int mode) {}
    virtual void SetWideCursor(bool bWide) {}
    virtual void OnShutdown() {}
    virtual void SetCurrentInputLanguage(char const* pString) {}
};

class IMEManagerBase {
public:
    virtual void BroadcastSetCurrentInputLanguage(char const* pString); // src: PC_PDB_2019 0x1422e2db0

    __int64 unk08;
    __int64 unk10;
    ASIMEManager* pASIMEManager;
};

void IMEManagerBase::BroadcastSetCurrentInputLanguage(char const* pString)
{
    if (pASIMEManager)
        pASIMEManager->SetCurrentInputLanguage(pString);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422e2db0

// @f4 0x1422e2dd0
namespace f4m_1422e2dd0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class ASIMEManager
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040(const char* pString);
};

struct IMEManagerBase
{
    uint8_t unknown000[0x18];
    ASIMEManager* pASIMEManager;
};

void FUN_1422e2dd0(IMEManagerBase* object, const char* pString)
{
    ASIMEManager* manager = object->pASIMEManager;
    if (manager != nullptr)
        manager->unknown040(pString);
}
}   // namespace f4m_1422e2dd0

// @f4 0x1422e2df0
namespace f4m_1422e2df0 {
namespace Scaleform { namespace GFx {
class Movie {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void SetSupportedIMEs(const char* pString);   // 48
};
class IMEManagerBase {
public:
    virtual ~IMEManagerBase();
    virtual void BroadcastSetSupportedIMEs(const char* pString);
    uint64_t unk08, unk10;
    Movie* pMovie;   // 18
};
}}

// src: PC_PDB_2019 0x1422e2df0
void Scaleform::GFx::IMEManagerBase::BroadcastSetSupportedIMEs(const char* pString) {
    if (pMovie)
        pMovie->SetSupportedIMEs(pString);
}
}   // namespace f4m_1422e2df0

// @f4 0x1422e2e10
namespace f4m_1422e2e10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct ASIMEManager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(const char* pString);
};

struct IMEManagerBase
{
    uint8_t unknown000[0x18];
    ASIMEManager* pASIMEManager;
};

void FUN_1422e2e10(IMEManagerBase* object, const char* pString)
{
    ASIMEManager* manager = object->pASIMEManager;
    if (manager != NULL)
        manager->unknown038(pString);
}
}   // namespace f4m_1422e2e10

// @f4 0x1422e2e30
namespace f4m_1422e2e30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace GFx
{

class ASIMEManager
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030(const char* pString) = 0;
};

struct IMEManagerBase
{
    uint8_t unknown000[0x18];
    ASIMEManager* pASIMEManager;
};

}
}

void FUN_1422e2e30(Scaleform::GFx::IMEManagerBase* object, const char* pString)
{
    Scaleform::GFx::ASIMEManager* manager = object->pASIMEManager;
    if (manager != nullptr)
        manager->unknown030(pString);
}
}   // namespace f4m_1422e2e30

// @f4 0x1422e2e50
namespace f4m_1422e2e50 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

struct IMEState
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
};

struct IMEManagerBase
{
    uint8_t unknown000[0x18];
    IMEState* pASIMEManager;
};

}
}

void FUN_1422e2e50(Scaleform::GFx::IMEManagerBase* const object, const char* pString)
{
    Scaleform::GFx::IMEState* imeManager = object->pASIMEManager;
    if (imeManager != NULL)
        imeManager->unknown028();
}
}   // namespace f4m_1422e2e50

// @f4 0x1422e2e70
namespace f4m_1422e2e70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void FUN_1422e2e70(Object* apArg1)
{
    apArg1->m10->vf3();
}
}   // namespace f4m_1422e2e70

// @f4 0x1422e2e80
namespace f4m_1422e2e80 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1422e3db0(Container* object, void* context, uint64_t size);

void FUN_1422e2e80(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1422e3db0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1422e3db0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1422e2e80

// @f4 0x1422e2ed0
namespace f4m_1422e2ed0 {
class MemoryManager_1422e2ed0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern void* DAT_146577eb0;

struct Slot_1422e2ed0 {
    int64_t key;            
    uint64_t unk08;         
    uint64_t unk10;         
    void* obj;              
};

struct Table_1422e2ed0 {
    uint64_t unk00;
    uint64_t lastIndex;     
    Slot_1422e2ed0 slots[1];    
};
void* FUN_14210ec90(void*);

void FUN_1422e2ed0(Table_1422e2ed0** self)
{
    Table_1422e2ed0* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_1422e2ed0& slot = (*self)->slots[index];
            if (slot.key != -2) {
                void* obj = slot.obj;
                if (obj)
                    FUN_14210ec90(obj);
                slot.key = -2;
            }
        }
        Table_1422e2ed0* block = *self;
        if (block)
            ((MemoryManager_1422e2ed0*)DAT_146577eb0)->unk60(block);
        *self = 0;
    }
}
}   // namespace f4m_1422e2ed0

// @f4 0x1422e2f60
namespace f4m_1422e2f60 {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

void FUN_14210ec90(void*);

void FUN_1422e2f60(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18);
    }
    apArg1->m0 = -2;
}
}   // namespace f4m_1422e2f60

// @f4 0x1422e2f90
namespace f4m_1422e2f90 {
struct ResourceHolder1422e2f90_1422e2f90
{
    void** vtable;              
    uint64_t unk08;
    uint64_t unk10;
    void* callbackObject;       
    void* pendingList;          
    uint64_t unk28;
    void* allocatedObject;      
};

void FUN_1422e1f50(void* owner, void* list);
void FUN_14210ecb0(void* object);

void FUN_1422e2f90(ResourceHolder1422e2f90_1422e2f90* holder)
{
    if (holder->pendingList != 0)
    {
        FUN_1422e1f50((uint8_t*)holder + 0x50, &holder->pendingList);

        void* callback = holder->callbackObject;
        if (callback != 0)
        {
            void** vtable = *(void***)callback;
            ((void (*)(void*))vtable[1])(callback);
        }

        void* allocated = holder->allocatedObject;
        if (allocated != 0)
            FUN_14210ecb0(allocated);

        holder->allocatedObject = 0;
        holder->pendingList = 0;
        void** vtable = holder->vtable;
        ((void (*)(ResourceHolder1422e2f90_1422e2f90*))vtable[0x17])(holder);
    }
}
}   // namespace f4m_1422e2f90

// @f4 0x1422e2ff0
namespace f4m_1422e2ff0 {
// Empty stub: returns immediately without touching any state.
void FUN_1422e2ff0() {
}
}   // namespace f4m_1422e2ff0
