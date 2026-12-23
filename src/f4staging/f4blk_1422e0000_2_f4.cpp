// src/f4staging/f4blk_1422e0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422e2080
namespace f4m_1422e2080 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) {
        if (p) {
            p->AddRef();
        }
        pObject = p;
    }
    __forceinline Ptr(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        pObject = o.pObject;
    }
    __forceinline ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
    }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K> __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

}
extern void FUN_14210ebf0(void* p);
extern void FUN_14210ec90(void* p);
namespace Scaleform {
namespace GFx {
class Movie {};
class ASIMEManager {
public:
    __forceinline void AddRef() { FUN_14210ebf0(this); }
    __forceinline void Release() { FUN_14210ec90(this); }
};
}

typedef GFx::Movie* KeyT;
typedef HashNode<KeyT, Ptr<GFx::ASIMEManager>, FixedSizeHash<KeyT> > ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<KeyT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1422e2080
template <>
template <>
void TargetHashSet::add<ValT >(void* pmemAddr, const ValT& key, uint64_t hashValue)
{
    CheckExpand(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);
        uint64_t mainIndex = naturalEntry->GetCachedHash(pTable->SizeMask);

        if (mainIndex == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = mainIndex;
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}
}   // namespace f4m_1422e2080

// @f4 0x1422e2200
namespace f4m_1422e2200 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) {
        if (p) {
            p->AddRef();
        }
        pObject = p;
    }
    __forceinline Ptr(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        pObject = o.pObject;
    }
    __forceinline ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
    }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K> __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

}
extern void FUN_14210ebf0(void* p);
extern void FUN_14210ec90(void* p);
namespace Scaleform {
namespace GFx {
class Movie {};
class ASIMEManager {
public:
    __forceinline void AddRef() { FUN_14210ebf0(this); }
    __forceinline void Release() { FUN_14210ec90(this); }
};
}

typedef GFx::Movie* KeyT;
typedef HashNode<KeyT, Ptr<GFx::ASIMEManager>, FixedSizeHash<KeyT> > ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<KeyT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1422e2200
template <>
template <>
void TargetHashSet::add<ValT::NodeRef >(void* pmemAddr, const ValT::NodeRef& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);
        uint64_t mainIndex = naturalEntry->GetCachedHash(pTable->SizeMask);

        if (mainIndex == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = mainIndex;
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}
}   // namespace f4m_1422e2200

// @f4 0x1422e26e0
namespace f4m_1422e26e0 {
// Scaleform::GFx::IMEManagerBase vftable
extern const void* const DAT_142ee7fe0[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    class RefCountNTSImpl
    {
    public:
        void AddRef() const;
        void Release() const;

        void* vfptr;
        mutable int RefCount;
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    class String
    {
    public:
        String();

        void* pData;
    };

    template <class K, class V>
    class Hash
    {
    public:
        Hash() : pTable(0) {}

        void* pTable;
    };

    namespace GFx
    {
        class Movie;
        class Loader;

        class ASIMEManager : public RefCountVImpl
        {
        };

        class TextField : public RefCountNTSImpl
        {
        };

        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_IMEManager = 27
            };

            State(StateType st) : SType(st) {}
            virtual ~State();

            StateType SType;
        };

        // The game's IMEManagerBase vftable (DAT_142ee7fe0) has no symbol-map name,
        // so the ctor stores it by hand (before the members are built, like the real one).
        class __declspec(novtable) IMEManagerBase : public State
        {
        public:
            IMEManagerBase();

            Ptr<ASIMEManager> pASIMEManager;
            Movie* pMovie;
            Loader* pLoader;
            Ptr<TextField> pTextField;
            __int64 CursorPosition;
            String CandidateSwfPath;
            bool IMEDisabled;
            Hash<Movie*, Ptr<ASIMEManager> > ASIMEManagerMap;
        };

        // src: PC_PDB_2019 0x1422e26e0
        IMEManagerBase::IMEManagerBase() : State(State_IMEManager), pASIMEManager((*reinterpret_cast<const void* const**>(this) = DAT_142ee7fe0, (ASIMEManager*)0))
        {
            pASIMEManager = 0;
            IMEDisabled = false;
            pMovie = 0;
            pTextField = 0;
            CursorPosition = 0;
        }
    }
}
}   // namespace f4m_1422e26e0
