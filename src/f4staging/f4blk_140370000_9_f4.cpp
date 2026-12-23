// src/f4staging/f4blk_140370000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"

// @f4 0x1403795d0
namespace f4m_1403795d0 {
// The constructor of ConcreteObjectFormFactory<BGSLightingTemplate, 112, 87, 7>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 112 (0x70); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSLightingTemplate;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1403795d0 {
public:
    IFormFactory_1403795d0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1403795d0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1403795d0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1403795d0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1403795d0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSLightingTemplate, 112, 87, 7>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1403795d0

// @f4 0x1403796d0
namespace f4m_1403796d0 {
// The destructor of ConcreteFormFactory<BGSLightingTemplate, 112>: clears the factory slot of form type 112 (0x70), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1403796d0 {
public:
    virtual ~FormFactoryBase_1403796d0() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSLightingTemplate;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1403796d0 {
public:
    void FUN_1403796d0();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1403796d0()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSLightingTemplate, 112>::FUN_1403796d0();
}   // namespace f4m_1403796d0

// @f4 0x140379a70
namespace f4m_140379a70 {
// LoadedReferenceMap::AddReference
// src: PC_PDB_2019 0x140379a70
// src: New Vegas twin LoadedReferenceMap::AddReference (fnv_decomp fallout_shared/bgsloadedreferencecollection.cpp), CC0

class HandleManager;

class BSHandleRefObject : public NiRefObject
{
public:
	uint32_t QRefCount() const { return m_uiRefCount & 0x3FF; }
};

class TESForm
{
public:
	virtual ~TESForm();
	uint32_t GetFormID() const { return formID; }

	uint8_t pad08[0xc];
	uint32_t formID;   // 14
	uint8_t pad18[0x8];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	uint32_t iBits;
};

extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;   // the invalid handle

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}

	Handle hUntyped;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static BSPointerHandle<T> CreateHandle(T* apPtr);
};

template <class T>
inline BSPointerHandle<T> GetHandle(T* apPtr)
{
	if (apPtr && !apPtr->QRefCount())
		return BSPointerHandle<T>(DAT_1438cce04);
	return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(apPtr);
}

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForWrite();
	void UnlockWrite();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForWrite(); }
	static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableBase : public Traits::HashPolicyType
{
	template <class, class> friend class BSTHashMap;

private:
	void Rehash();

public:
	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const typename Traits::EntryType* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct NoOpPreviousValueFunctor
	{
	};

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& arValue, Functor& arFunctor);
};

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<Key>,
	BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
	typedef typename BSTHashMap::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

	void SetAt(Key akKey, const Value& arValue)
	{
		unsigned int uiHash = this->GetHash(akKey);
		NoOpPreviousValueFunctor kFunctor;
		while (!BSTHashMap::BSTScatterTableKernel::SetAt(this->kAllocator.pEntries, uiHash, akKey, arValue, kFunctor))
			this->Rehash();
	}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class LoadedReferenceMap
{
public:
	void AddReference(TESObjectREFR* apRef);

	BSReadWriteLock kLock;      // 00
	unsigned __int64 uiPad08;
	BSTHashMap<unsigned int, ObjectRefHandle> kReferences;    // 10
};

void LoadedReferenceMap::AddReference(TESObjectREFR* apRef)
{
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kAutoLock(kLock);
	ObjectRefHandle hRef = GetHandle(apRef);
	kReferences.SetAt(apRef->GetFormID(), hRef);
}
}   // namespace f4m_140379a70

// @f4 0x140379b50
namespace f4m_140379b50 {
void FUN_141b109b0(void*);
void FUN_141b107a0(void*, int, int);
void FUN_141b10c00(void*);
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void*, size_t, const void*, size_t);

struct BSReadWriteLock
{
    uint32_t writerThread;
    uint32_t locks;
    void LockForWrite() { FUN_141b109b0(this); }
    void UnlockWrite() { FUN_141b10c00(this); }
};

template <class T>
struct BSAutoWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

struct Entry
{
    uint32_t key;
    uint32_t pad;
    Entry* next;
};

struct HashMap
{
    uint8_t pad[0x0c];
    uint32_t mask;
    uint32_t freeCount;
    Entry* sentinel;
    uint8_t pad2[0x08];
    Entry* table;

    __forceinline bool Remove(uint32_t key)
    {
        uint32_t crc;
        FUN_141b107a0(&crc, key, 0);
        Entry* curTable = table;
        bool result = false;
        if (curTable != 0)
        {
            Entry* cur = &curTable[crc & (mask - 1)];
            if (cur->next != 0)
            {
                Entry* prev = 0;
            loop:
                if (cur->key != key)
                {
                    prev = cur;
                    cur = cur->next;
                    if (cur != sentinel)
                        goto loop;
                    goto done;
                }
                Entry* next = cur->next;
                Entry* sent = sentinel;
                result = true;
                if (next == sent)
                {
                    if (prev != 0)
                    {
                        prev->next = sent;
                    }
                    cur->next = 0;
                }
                else
                {
                    cur->next = 0;
                    memcpy_s(cur, 16, next, 16);
                    next->next = 0;
                }
                freeCount += 1;
            }
        }
    done:
        return result;
    }
};

struct LoadedReferenceMap
{
    BSReadWriteLock Lock;
    HashMap ReferenceMap;

    bool FUN_140379b50(void* apRef);
};

bool LoadedReferenceMap::FUN_140379b50(void* apRef)
{
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> lock(Lock);
    return ReferenceMap.Remove(*(uint32_t*)((uint8_t*)apRef + 0x14));
}
}   // namespace f4m_140379b50
