// src/f4staging/f4blk_1416a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1416ac220
namespace f4m_1416ac220 {
struct SubgraphIdentifier { uint64_t ulIdentifier; };
class IAnimationStanceData;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class P> class BSTSmartPointer {
public:
    T* pPtr;
};

struct BSTObjectArenaHeapAlloc {};
template<class T, class A, unsigned N> class BSTObjectArena : public A {
public:
    struct Page {
        T Items[N]; // element storage for one arena page
        Page* pNext;
    };

    struct Iterator {
        Iterator(char* pos, Page* page) : pPos(pos), pPage(page) {}
        const T& operator*() const { return *reinterpret_cast<const T*>(pPos); }
        bool operator!=(const Iterator& other) const { return pPos != other.pPos; }
        Iterator& operator++()
        {
            pPos += sizeof(T);
            if (pPos >= reinterpret_cast<char*>(pPage->Items + N)) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = reinterpret_cast<char*>(pPage->Items);
            }
            return *this;
        }

        char* pPos;
        Page* pPage;
    };

    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    Iterator end() const
    {
        char* pos = pCurrAddPos;
        if (pCurr && pos >= reinterpret_cast<char*>(pCurr->Items + N) && pCurr->pNext)
            pos = reinterpret_cast<char*>(pCurr->pNext->Items);
        return Iterator(pos, 0);
    }

    BSTObjectArena() throw() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0),
        pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena() throw();
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32> StanceArena;
namespace AnimationSystemUtils {
    void RetrieveStanceInfoSubgraphsWithFiles(StanceArena&) throw();
}
namespace BSCRC32 {
    void GenerateCRC(unsigned int&, uint64_t, unsigned int) throw();
}

extern unsigned char DAT_14382c0c8;
template<class K, class V> struct BSTScatterTableDefaultKVStorage;
template<class K, class V, template<class, class> class S> struct BSTScatterTableEntry;
template<class K> struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& key) const throw() {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key.ulIdentifier, 0);
        return crc;
    }
};
template<class E> struct BSTScatterTableHeapAllocator {};
template<class K, class V, template<class, class> class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K,V,S> Entry;
    typedef A Allocator;
    typedef H Hash;
};
template<class Traits>
class BSTScatterTableKernel : public Traits, public Traits::Hash {
public:
    struct NoOpPreviousValueFunctor {};
    template<class F> bool SetAt(typename Traits::Entry*, unsigned int,
        const typename Traits::Key&, const typename Traits::Value&, F&) throw();
    BSTScatterTableKernel() throw() : uiSize(0), uiFree(0), uiLastFree(0),
        pTerminator(reinterpret_cast<typename Traits::Entry*>(&DAT_14382c0c8)) {}
    unsigned int uiSize, uiFree, uiLastFree;
    typename Traits::Entry* pTerminator;
};
template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::Allocator {
public:
    BSTScatterTableBase() throw() : pTable(0) {}
    void SetAtImpl(const typename Traits::Key& key, const typename Traits::Value& value) throw() {
        NoOpPreviousValueFunctor previous;
        const unsigned int hash = this->Hash::operator()(key);
        while (!this->SetAt(pTable, hash, key, value, previous))
            Rehash();
    }
private:
    void Rehash() throw();
    typename Traits::Entry* pTable;
};
template<class K, class V> struct BSTDefaultScatterTable {
    typedef BSTScatterTableEntry<K,V,BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K,V,BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,BSTScatterTableHeapAllocator<Entry>,8> > Table;
};
template<class K,class V, template<class,class> class T> struct BSTHashMapTraits {};
template<class K,class V, template<class,class> class T> class BSTHashMap :
    public BSTHashMapTraits<K,V,T>, public T<K,V>::Table {};

class BSReadWriteLock {
public:
    BSReadWriteLock() throw();
    void LockForWrite() throw();
    void UnlockWrite() throw();
    unsigned int uiWriterThread; // inferred name
    volatile unsigned int uiLockCount; // inferred name
};
template<class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) throw() { lock.LockForWrite(); }
    static void Unlock(T& lock) throw() { lock.UnlockWrite(); }
};

class AnimationStanceDataHelperSingleton;
extern AnimationStanceDataHelperSingleton* DAT_145b02fb8;
template<class T> struct BSTSingletonSDMOpStaticBuffer {};
template<class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template<class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template<class T, template<class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > >
{
    BSTSingletonSDM() throw() { DAT_145b02fb8 = static_cast<T*>(this); }
};

class AnimationStanceDataHelperSingleton :
    public BSTSingletonSDM<AnimationStanceDataHelperSingleton,BSTSingletonSDMOpStaticBuffer> {
public:
    AnimationStanceDataHelperSingleton() throw();
private:
    typedef BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount> StancePtr;
    BSTHashMap<SubgraphIdentifier,StancePtr,BSTDefaultScatterTable> StanceDataMap;
    BSReadWriteLock InternalsLock;
};

// src: PC_PDB_2019 0x1416ac220
AnimationStanceDataHelperSingleton::AnimationStanceDataHelperSingleton() throw()
{
    StanceArena StanceInfoSubgraphsWithFileA;
    AnimationSystemUtils::RetrieveStanceInfoSubgraphsWithFiles(StanceInfoSubgraphsWithFileA);
    BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy> lock(InternalsLock);
    StanceArena::Iterator it = StanceInfoSubgraphsWithFileA.begin();
    StanceArena::Iterator end = StanceInfoSubgraphsWithFileA.end();
    StancePtr empty;
    if (it != end) {
        empty.pPtr = 0;
        do {
            StanceDataMap.SetAtImpl(*it, empty);
            ++it;
        } while (it != end);
    }
}
}   // namespace f4m_1416ac220

// @f4 0x1416ac420
namespace f4m_1416ac420 {
extern void* DAT_142dc08c0[];
void FUN_1414a5bd0(void* apThis);

void** FUN_1416ac420(void** apThis)
{
	*apThis = DAT_142dc08c0;
	FUN_1414a5bd0(apThis + 1);
	return apThis;
}
}   // namespace f4m_1416ac420

// @f4 0x1416ac530
namespace f4m_1416ac530 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry_1416ac530 {
    BSFixedString key;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void FUN_1416ad4f0(Entry_1416ac530* entry, uint64_t* out);

struct Map_1416ac530 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[25];
    Entry_1416ac530* items;

    void FUN_1416ac530();
};

void Map_1416ac530::FUN_1416ac530() {
    Entry_1416ac530* cur = items;
    if (cur != nullptr) {
        uint32_t n = count;
        if (n != 0) {
            do {
                --n;
                if (cur->ptr10 != nullptr) {
                    FUN_1416ad4f0(cur, &cur->unk08);
                    cur->ptr10 = nullptr;
                    cur->key.~BSFixedString();
                }
                ++cur;
            } while (n != 0);
        }
        count = 0;
        unk08 = 0;
        items = nullptr;
        unk0c = 0;
    } else {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace f4m_1416ac530

// @f4 0x1416ac6d0
namespace f4m_1416ac6d0 {
extern uint8_t DAT_1416ad4e0;
extern void* DAT_145b02fb8;

void FUN_1416abad0(void* arg0, void* arg1, bool arg2);

void FUN_1416ac6d0(uint8_t* object)
{
    FUN_1416abad0(object + 0x10, &DAT_1416ad4e0, true);
    DAT_145b02fb8 = 0;
}
}   // namespace f4m_1416ac6d0

// @f4 0x1416ac700
namespace f4m_1416ac700 {
// The base animation database object.  src: RTTI (base of the class, placeholder name binds the destructor)
class _FUN_1414a5c20
{
public:
    virtual ~_FUN_1414a5c20();
};

// The singleton stance database.  src: RTTI (class key)
class AnimationStanceDataSingletonDBData : public _FUN_1414a5c20
{
public:
    virtual ~AnimationStanceDataSingletonDBData();

    void* m_pUnk008;  // 0x08
};

// The global stance database registry.  src: reasoned name
extern "C" uint8_t* DAT_145b02fb8;

// Removes a registered stance database entry.  src: reasoned name
extern "C" void FUN_1416ad9e0(void* pRegistry, void** ppEntry);

AnimationStanceDataSingletonDBData::~AnimationStanceDataSingletonDBData()
{
    if (DAT_145b02fb8 != NULL && m_pUnk008 != NULL)
        FUN_1416ad9e0(DAT_145b02fb8, &m_pUnk008);
}
}   // namespace f4m_1416ac700

// @f4 0x1416ac750
namespace f4m_1416ac750 {
struct RefCounted_1416ac750 {
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

extern "C" bool FUN_1416ac750(void** slot, void* unused, void** src)
{
    void** target = *reinterpret_cast<void***>(slot);
    RefCounted_1416ac750* incoming = *reinterpret_cast<RefCounted_1416ac750**>(src);
    RefCounted_1416ac750* current = *reinterpret_cast<RefCounted_1416ac750**>(target);
    if (incoming != current) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *target = incoming;
        if (current != nullptr) {
            long prev = _InterlockedExchangeAdd(&current->refCount, -1) - 1;
            if (prev == 0) {
                current->Release(1);
            }
        }
    }
    return true;
}
}   // namespace f4m_1416ac750

// @f4 0x1416ac790
namespace f4m_1416ac790 {
class BSAnimationDBData;

// The engine's heap.  src: modding community (MemoryManager)
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}

    static void operator delete(void* block) { FUN_141b0f2e0(&MemoryManager::GetSingleton(), block, false); }

    void* FUN_1416ac790(uint32_t flags);
};

// The deleting destructor (vtable slot 0) of AutoRegisterCreator<AnimationStanceDataSingletonDBData, ...>, written
// out by hand: the derived destructor is empty, so only the base class part remains.
template <>
void* IBSTCreator<BSAnimationDBData>::FUN_1416ac790(uint32_t flags)
{
    this->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1416ac790

// @f4 0x1416ac7e0
namespace f4m_1416ac7e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class BSAnimationDBData;

// src: RTTI (IBSTCreator<BSAnimationDBData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1416ac7e0(unsigned int flags);
};

template <>
void* IBSTCreator<BSAnimationDBData>::FUN_1416ac7e0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1416ac7e0

// @f4 0x1416ac830
namespace f4m_1416ac830 {
class BSAnimationDBData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<AnimationStanceDataSingletonDBData, BSAnimationDBData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSAnimationDBData>* BSTDerivedCreator_AnimationStanceDataSingletonDBData_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416ac830

// @f4 0x1416ac880
namespace f4m_1416ac880 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct ReferencedObject
{
    virtual ~ReferencedObject() throw();
    long references;
};

struct ObjectHandle
{
    ReferencedObject* object;

    ~ObjectHandle() throw()
    {
        ReferencedObject* current = object;
        if (current && !_InterlockedDecrement(&current->references))
            delete current;
    }
};

struct ObjectOwner
{
    const void* dispatch;
    ObjectHandle object;
    void* context;

    ~ObjectOwner() throw()
    {
        context = 0;
    }

    ObjectOwner* FUN_1416ac880(uint32_t flags);
};

ObjectOwner* ObjectOwner::FUN_1416ac880(uint32_t flags)
{
    this->ObjectOwner::~ObjectOwner();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1416ac880

// @f4 0x1416ac900
namespace f4m_1416ac900 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1416ac900(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_1416ac900

// @f4 0x1416ac960
namespace f4m_1416ac960 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b02fb8;
void* FUN_1416abad0(void*, void (*)(), unsigned char);
void FUN_1416ad4e0();
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1416ac960(Object* apArg1, int apArg2)
{
    FUN_1416abad0(&apArg1->m10, FUN_1416ad4e0, 1);
    DAT_145b02fb8 = 0;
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
}   // namespace f4m_1416ac960

// @f4 0x1416ac9d0
namespace f4m_1416ac9d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142dc08c0[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b02fb8;
void* FUN_1414a5c20(void*);
void* FUN_1416ad9e0(void*, void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1416ac9d0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dc08c0;
    if (DAT_145b02fb8 != 0 && apArg1->m8 != 0)
    {
        FUN_1416ad9e0(DAT_145b02fb8, &apArg1->m8);
    }
    FUN_1414a5c20(apArg1);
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
}   // namespace f4m_1416ac9d0

// @f4 0x1416acb80
namespace f4m_1416acb80 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1416acb80(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1416acb80

// @f4 0x1416acc00
namespace f4m_1416acc00 {
class BSFixedString;
class FactoryManager_1416acc00;

class FactoryCreator_1416acc00
{
public:
    virtual ~FactoryCreator_1416acc00();
    virtual void* Create();
};

FactoryManager_1416acc00* FUN_1416ad630();
FactoryCreator_1416acc00* FUN_1416acfe0(FactoryManager_1416acc00* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1416acc00(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1416acc00* creator = FUN_1416acfe0(FUN_1416ad630(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1416acc00

// @f4 0x1416acc40
namespace f4m_1416acc40 {
struct Result1;

struct Member8_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	Member8_Result1 k8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142dc08c0[];
void FUN_141b0f450(void*, void*);
void FUN_1414a5bd0(void*);

Result1* FUN_1416acc40()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->pVtable = DAT_142dc08c0;
	FUN_1414a5bd0(&r1->k8);
	return r1;
	}
	return r1;
}
}   // namespace f4m_1416acc40

// @f4 0x1416accc0
namespace f4m_1416accc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1416accc0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1416accc0

// @f4 0x1416acd10
#pragma push_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")
namespace f4m_1416acd10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSAnimationDBData_DESTRUCTOR_DECLARED
#define BSAnimationDBData_DESTRUCTOR_DECLARED
class BSAnimationDBData {
public:
    virtual ~BSAnimationDBData();
};
#endif

void FUN_1416acd10(void*, BSAnimationDBData* product)
{
    delete product;
}
}   // namespace f4m_1416acd10
#pragma pop_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")

// @f4 0x1416acd30
namespace f4m_1416acd30 {
extern uint8_t DAT_1416ad4e0;
extern void* DAT_145b02fb8;

void FUN_1416abad0(void* arg0, void* arg1, bool arg2);

void FUN_1416acd30(uint8_t* object)
{
    FUN_1416abad0(object + 0x10, &DAT_1416ad4e0, true);
    DAT_145b02fb8 = 0;
}
}   // namespace f4m_1416acd30

// @f4 0x1416acda0
namespace f4m_1416acda0 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_1416aba30(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_1416aba30(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_1416acda0(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1416acda0

// @f4 0x1416ace10
namespace f4m_1416ace10 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1416ace10(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1416ace10(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1416ace10

// @f4 0x1416ace70
namespace f4m_1416ace70 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1416ace70(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1416ace70(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1416ace70

// @f4 0x1416aced0
namespace f4m_1416aced0 {
struct Resource;
struct ResourceRef {
    Resource* resource;
};

struct ResourceEntry {
    uint64_t key;
    ResourceRef value;
    ResourceEntry* next;
};

struct ResourceMap {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ResourceEntry* endOfChain;
    void* allocator;
    ResourceEntry* entries;

    bool FUN_1416aba30(ResourceEntry* bucketArray, uint32_t hash,
                       const uint64_t& key, ResourceRef* output);
    bool FUN_1416aced0(const uint64_t& key, ResourceRef* output);
};

extern void FUN_141b10830(uint32_t* hash, uint64_t value, uint32_t seed);

bool ResourceMap::FUN_1416aced0(const uint64_t& key, ResourceRef* output) {
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return FUN_1416aba30(entries, hash, key, output);
}
}   // namespace f4m_1416aced0

// @f4 0x1416acf30
namespace f4m_1416acf30 {
// FUN_1416acf30: looks a 64-bit key up in a scatter table that keeps its entries in a fixed block inside the table;
// when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator of 8 entries (field names after CommonLibF4); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    bool FUN_1416acf30(const uint64_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[0xc0];
    Entry* entries;
};

bool ScatterTable::FUN_1416acf30(const uint64_t& key, uint64_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1416acf30

// @f4 0x1416acfd0
namespace f4m_1416acfd0 {
extern char DAT_145b02fb0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1416acfd0() const;
};

const void* BGSProcedureRangeExecState::FUN_1416acfd0() const
{
    return &DAT_145b02fb0;
}
}   // namespace f4m_1416acfd0

// @f4 0x1416acfe0
namespace f4m_1416acfe0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1416acfe0 { uint64_t key; void* value; Entry_1416acfe0* next; };

struct Table_1416acfe0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1416acfe0* sentinel;
    uint8_t pad18[0xc0];
    Entry_1416acfe0* entries;

    __forceinline Entry_1416acfe0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_1416acfe0* result = 0;
        if (entries) {
            Entry_1416acfe0* e = &entries[hash & (capacity - 1)];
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

struct Owner_1416acfe0 {
    uint8_t pad0[0x8];
    Table_1416acfe0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1416acfe0(Owner_1416acfe0* table, const uint64_t& key)
{
    void* value = 0;
    Entry_1416acfe0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1416acfe0
