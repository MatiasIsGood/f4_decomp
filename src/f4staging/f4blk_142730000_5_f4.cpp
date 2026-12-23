// src/f4staging/f4blk_142730000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <memory>
#include <intrin.h>
#include <stdlib.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x142735000
namespace f4m_142735000 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString(const char* s) throw();
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();
    const char* QString() const throw();


    const char* data;
};

extern unsigned int DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
void FUN_142b57d10();
extern const char DAT_142c4bb83[];
inline void* operator new(size_t, BSFixedString* p) throw() { return p; }
inline const BSFixedString& BSShaderDataEmptyPath() throw()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

extern const char DAT_14307e518[];

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* p) throw()
    {
        _InterlockedIncrement(&p->refCount);
    }
};

template <class T, class Manager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pPtr(0) {}
    BSTSmartPointer(T* p) throw() : pPtr(0)
    {
        if (p)
        {
            Manager::Acquire(p);
            pPtr = p;
        }
    }
    BSTSmartPointer(const BSTSmartPointer& other) throw() : pPtr(other.pPtr)
    {
        if (other.pPtr)
            Manager::Acquire(other.pPtr);
    }
    ~BSTSmartPointer() throw()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }

    T* pPtr;
};

template <class T>
class BSScrapArray;

template <class T>
class BSTThreadScrapSTLAllocator : public std::allocator<T>
{
public:
    template <class U>
    struct rebind
    {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };

    BSTThreadScrapSTLAllocator() {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction(F* f) throw() : std::function<F>(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), f)
    {
    }
    ~BSTThreadScrapFunction() throw() {}
};

namespace BSScript
{
    class Variable;

    bool ZeroFunctionArguments(BSScrapArray<Variable>& args);

    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor() throw();
        virtual void v01();
        virtual void v02();
        virtual void OnBegin_142735000() throw();
        virtual void OnEnd_142735000() throw();

        long refCount;
    };

    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo() throw();

        long refCount;
        char pad0C[4];
        BSFixedString name;
    };

    class Object
    {
    public:
        char pad00[8];
        ObjectTypeInfo* type;
        long refCount;
    };

    class IFunction
    {
    public:
        virtual ~IFunction() throw();

        long refCount;
    };

    class TypeInfo_142735000
    {
    public:
        TypeInfo_142735000() throw()
        {
            data.complexType = 0;
            data.rawType = 0;
        }

        union
        {
            void* complexType;
            int rawType;
        } data;
    };

    class PropertyTypeInfo
    {
    public:
        PropertyTypeInfo() throw()
            : mode(0), autoVarIndex(0xFFFFFFFFu), userFlags(0), sourceName(BSShaderDataEmptyPath())
        {
        }

        BSFixedString name;
        BSFixedString docString;
        TypeInfo_142735000 type;
        int mode;
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> getFunction;
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> setFunction;
        unsigned int autoVarIndex;
        int userFlags;
        BSFixedString sourceName;
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() throw();
        virtual ~ICachedErrorMessage() throw();
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T value) throw() : message(value) {}

            T message;
            BSFixedString text;
        };
    }

    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo,
            kWarning,
            kError
        };

        void PostError_142735000(char* message, Severity severity)
        {
            Internal::CachedErrorMessageImpl<char*> cached(message);
            PostCachedError(cached, severity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& message, Severity severity) throw();
    };

    namespace Internal
    {

        class AutoMemoryContext_142735000
        {
        public:
            AutoMemoryContext_142735000(unsigned int context) throw() : previous(DAT_146a8c9c0)
            {
                DAT_146a8c9c0 = context;
            }
            ~AutoMemoryContext_142735000() throw() { DAT_146a8c9c0 = previous; }

            unsigned int previous;
        };

        class AutoDispatch_142735000
        {
        public:
            AutoDispatch_142735000(
                const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& c) throw()
                : callback(c)
            {
                if (callback.pPtr)
                    callback.pPtr->OnBegin_142735000();
            }
            ~AutoDispatch_142735000() throw()
            {
                if (callback.pPtr)
                    callback.pPtr->OnEnd_142735000();
            }

            BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> callback;
        };

        class VirtualMachine
        {
        public:
            virtual bool GetPropertyValue(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apSelf,
                const char* asPropName,
                const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& akCallback);
            __declspec(noalias) bool GetProperty(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& type,
                const char* name, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& owner,
                PropertyTypeInfo& info) const throw();

        private:
            bool DispatchPropCallImpl(bool get,
                const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& self, const BSFixedString& name,
                const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arguments,
                const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& callback) throw();

            char pad08[0x78];
            ErrorLogger& errorLogger;
        };
    }
}

// src: PC_PDB_2019 0x142735000
bool BSScript::Internal::VirtualMachine::GetPropertyValue(
    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apSelf, const char* asPropName,
    const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& akCallback)
{
    AutoMemoryContext_142735000 memoryContext(0x12);
    AutoDispatch_142735000 autoDispatch(akCallback);
    bool result = false;
    struct Z0 { ~Z0() {} };
    if (apSelf.pPtr)
    {
        (void)(apSelf.pPtr ? Z0() : Z0());
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> kactualObjType(apSelf.pPtr->type);
        PropertyTypeInfo kpropInfo;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pobjType;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>* apObj[1] = { &pobjType };
        if (!GetProperty(kactualObjType, asPropName, *apObj[0], kpropInfo))
        {
            char serrorText[1024];
            FormatTextBuffer(serrorText, sizeof(serrorText), "%s does not have a property named %s.",
                kactualObjType.pPtr->name.QString(), asPropName);
            errorLogger.PostError_142735000(serrorText, ErrorLogger::kError);
        }
        else if (kpropInfo.mode == 2)
        {
            char serrorText[1024];
            FormatTextBuffer(serrorText, sizeof(serrorText), DAT_14307e518, asPropName,
                kactualObjType.pPtr->name.QString());
            errorLogger.PostError_142735000(serrorText, ErrorLogger::kError);
        }
        else
        {
            result = DispatchPropCallImpl(true, apSelf, BSFixedString(asPropName), ZeroFunctionArguments, akCallback);
        }
    }
    else
    {
        char serrorText[1024];
        FormatTextBuffer(serrorText, sizeof(serrorText), "Cannot get property \"%s\" on a None object.",
            asPropName);
        errorLogger.PostError_142735000(serrorText, ErrorLogger::kError);
    }
    return result;
}
}   // namespace f4m_142735000

// @f4 0x142735830
namespace f4m_142735830 {
// The running thread's memory context.  src: PDB 1.10.155
extern __declspec(thread) unsigned int DAT_146a8c9c0;

// The marker that ends a chain in an event relay's table.  src: PDB 1.10.155
extern char DAT_1438bec98[];

// Switches the thread's memory context for its scope.  src: PDB 1.10.155
class AutoMemContext
{
public:
    AutoMemContext(uint32_t aeContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = aeContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

// Keeps the reference count of the object a BSTSmartPointer owns.  src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* object)
    {
        object->IncRef();
    }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

// The engine's reference-counted handle to an object.  src: PDB 1.10.155
template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (object)
            Manager::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (previous != object) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// The reference count every engine object starts with.  src: PDB 1.10.155
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

// A table entry holds the key, the value and the next entry of its chain.  src: PDB 1.10.155
struct BSTScatterTableDefaultKVStorage
{
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy
{
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator
{
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(Entry* marker) : uiSize(0), uiFreeCount(0), uiLastFree(0), pTerminator(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (uiSize - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    Entry* pTerminator;
};

// @f4-second-body 0x142756d60
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, pTerminator);
            --uiFreeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != pTerminator);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, pTerminator);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : BSTScatterTableKernel<Traits>(reinterpret_cast<typename Kernel::Entry*>(DAT_1438bec98)) { this->entries = 0; }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

    // 0x142769240
    void FUN_142769240();

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap
{
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSScript
{
class Object;

namespace Internal
{
class EventRelay : public BSIntrusiveRefCounted
{
public:
    class TargetList;

    // The relays' targets, by event name.
    struct TargetMap
    {
        struct Table
        {
            // The kernel's no-op previous-value functor.  0x142767c00
            static void FUN_142767c00(const BSFixedString& akKey, const BSTSmartPointer<TargetList>& akValue);
            // 0x142753550
            void FUN_142753550(void (*apFunctor)(const BSFixedString&, const BSTSmartPointer<TargetList>&), bool abFree);

            Table() : uiSize(0), uiFreeCount(0), uiLastFree(0), pTerminator(reinterpret_cast<void*>(DAT_1438bec98)) { entries = 0; }
            ~Table() { FUN_142753550(FUN_142767c00, true); }

            uint32_t unk00;
            uint32_t uiSize;
            uint32_t uiFreeCount;
            uint32_t uiLastFree;
            void* pTerminator;
            uint64_t unk18;
            void* entries;
        };

        uint64_t unk00;
        Table table;
    };

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void AddRelay(const BSFixedString& asEventName, const BSTSmartPointer<Object>& apDestObj);   // 0x142795030

    TargetMap kEvents;
};

class VirtualMachine
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual bool HandleImplementsEvent(unsigned __int64 ahObject, const BSFixedString& asEventName);
    virtual bool AddEventRelay(unsigned __int64 ahSourceObject, const BSFixedString& asEventName,
        const BSTSmartPointer<Object>& apDestObj);

    uint8_t pad08[0xbfb0 - 8];
    BSSpinLock kEventRelayLock;
    BSTHashMap<unsigned __int64, BSTSmartPointer<EventRelay>, BSTDefaultScatterTable> kEventRelays;
};

// src: PC_PDB_2019 0x142735830
bool VirtualMachine::AddEventRelay(unsigned __int64 ahSourceObject, const BSFixedString& asEventName,
    const BSTSmartPointer<Object>& apDestObj)
{
    bool bResult = HandleImplementsEvent(ahSourceObject, asEventName);
    if (bResult) {
        AutoMemContext context(0x12);
        BSAutoLock<BSSpinLock> lock(kEventRelayLock);

        BSTSmartPointer<EventRelay> sprelay;
        if (!kEventRelays.GetAt(ahSourceObject, sprelay) || !sprelay) {
            sprelay = new EventRelay;
            kEventRelays.SetAt(ahSourceObject, sprelay);
        }
        sprelay->AddRelay(asEventName, apDestObj);
    }
    return bResult;
}
}
}
}   // namespace f4m_142735830

// @f4 0x142735cb0
namespace f4m_142735cb0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct AllocatorContext
{
    AllocatorContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AllocatorContext() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct BSAutoLock
{
    BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { lock->Lock(); }
    ~BSAutoLock() { if (lock) lock->Unlock(); }

    BSSpinLock* lock;
};

struct UnkEntry;

struct UnkKey
{
    UnkKey(UnkEntry* entry) : entry(entry) {}

    UnkEntry* entry;
};

struct UnkSet
{
    uint64_t unk00;
};

void FUN_14274f620(UnkSet* set, const UnkKey& key);

struct UnkManager
{
    void FUN_142735cb0(UnkEntry* entry);

    uint8_t unk0000[0xbfb0];
    BSSpinLock lock;
    uint64_t unkbfb8;
    UnkSet entries;
};

// Adds the entry to the set under the lock.
void UnkManager::FUN_142735cb0(UnkEntry* entry)
{
    AllocatorContext context(0x12);
    BSAutoLock guard(lock);
    FUN_14274f620(&entries, UnkKey(entry));
}
}   // namespace f4m_142735cb0
