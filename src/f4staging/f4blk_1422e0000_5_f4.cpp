// src/f4staging/f4blk_1422e0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x1422e5180
namespace f4m_1422e5180 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontMap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422e5180
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
class String
{
protected:
    enum FlagConstants
    {
        Flag_LengthIsSizeShift   = (sizeof(UPInt)*8 - 1)
    };
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
        static UPInt GetLengthFlagBit()     { return UPInt(1) << Flag_LengthIsSizeShift; }
        UPInt       GetSize() const         { return Size & ~GetLengthFlagBit() ; }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    String(const char* data);
    String(const String& src);
    ~String()
    {
        GetData()->Release();
    }
    const char* ToCStr() const          { return GetData()->Data; }
    UPInt       GetSize() const         { return GetData()->GetSize() ; }
    static UPInt __stdcall BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
    struct NoCaseKey
    {
        const String* pStr;
        NoCaseKey(const String &str) : pStr(&str){}
    };
    struct NoCaseHashFunctor
    {
        UPInt  operator()(const NoCaseKey& data) const
        {
            UPInt  size = data.pStr->GetSize();
            return String::BernsteinHashFunctionCIS((const char*)data.pStr->ToCStr(), size);
        }
    };
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class CRef>
    void Set(void* pmemAddr, const CRef& key);
    template<class K>
    const C* GetAlt(const K& key) const
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const;
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    void Set(const CRef& key)
    {
        BaseType::Set(this, key);
    }
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
};
}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    StringLH   First;
    U          Second;
    struct NodeRef
    {
        const String*    pFirst;
        const U*         pSecond;
        NodeRef(const String& f, const U& s) : pFirst(&f), pSecond(&s) { }
    };
    template<class K>
    static UPInt __stdcall CalcHash(const K& data)   { return HashF()(data); }
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt  operator()(const K& data) const { return StringLH_HashNode<U,HashF>::CalcHash(data); }
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
public:
    typedef AllocatorLH<U, SID>                               Allocator;
    typedef typename HashNode::NodeHashF                      HashNodeF;
    typedef HashSet<HashNode, HashNodeF,
                     typename HashNode::NodeAltHashF,
                     Allocator, Entry >                       Container;
    Container   mHash;
public:
    inline void    Set(const String& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Set(e);
    }
    template<class K>
    inline const U* GetAlt(const K& key) const
    {
        const HashNode* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
    const U* GetCaseInsensitive(const String& key) const
    {
        String::NoCaseKey ikey(key);
        return GetAlt(ikey);
    }
};
}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
protected:
    StateType       SType;
};
class FontMap : public State
{
    class FontMapImpl *pImpl;
public:
    enum MapFontFlags
    {
        MFF_Original        = 0x0010,
        MFF_NoAutoFit       = 0x0020,
        MFF_Normal          = 0x0000,
        MFF_Italic          = 0x0001,
        MFF_Bold            = 0x0002,
        MFF_BoldItalic      = MFF_Italic | MFF_Bold,
        MFF_FauxItalic      = 0x0004,
        MFF_FauxBold        = 0x0008,
        MFF_FauxBoldItalic  = MFF_FauxItalic | MFF_FauxBold
    };
    class MapEntry
    {
    public:
        String         Name;
        float           ScaleFactor;
        MapFontFlags    Flags;
        MapEntry(const String& name, MapFontFlags flags, float scaleFactor = 1.0f) :
            Name(name), ScaleFactor(scaleFactor), Flags(flags) { }
    };
    bool            MapFont(const char* pfontName, const char* pnewFontName,
                            MapFontFlags mff = MFF_Original, float scaleFactor = 1.0f);
};
}}
namespace Scaleform { namespace GFx {
class FontMapImpl : public NewOverrideBase<Stat_Default_Mem>
{
public:
    StringHashLH<FontMap::MapEntry>    FontMapValue;
};
bool    FontMap::MapFont(const char* pfontName, const char* pnewFontName, MapFontFlags mff, float scaleFactor)
{
    if (!pImpl || !pfontName)
        return 0;
    String fontName(pfontName);
    if (pImpl->FontMapValue.GetCaseInsensitive(fontName))
    {
        return 0;
    }
    MapEntry  me(pnewFontName, mff, scaleFactor);
    pImpl->FontMapValue.Set(fontName, me);
    return 1;
}
}}
}   // namespace f4m_1422e5180

// @f4 0x1422e5310
namespace f4m_1422e5310 {
namespace Scaleform
{
// src: PC_PDB_2019
struct AllocInfo;
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(size_t limit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info) = 0;
    virtual void* Realloc(void* allocation, size_t size) = 0;
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info) = 0;
    virtual void* AllocAutoHeap(const void* owner, size_t size, size_t alignment, const AllocInfo* info) = 0;
    virtual void SetReleaseOnFree(void* allocation) = 0;
    virtual void Free(void* allocation) = 0;
};

extern MemoryHeap* DAT_146577eb0;

// src: PC_PDB_2019, with names for the tagged descriptor and its contents inferred from their use.
class String
{
    struct DataDesc
    {
        size_t Size;
        long RefCount;
        char Data[1];

        void Release()
        {
            if (_InterlockedExchangeAdd(&RefCount, -1) - 1 == 0)
                DAT_146577eb0->Free(this);
        }
    };

    uintptr_t HeapTypeBits;

    DataDesc* GetData() const
    {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

public:
    explicit String(const wchar_t* text);
    String(const String& other);

    ~String()
    {
        GetData()->Release();
    }

    const char* ToCStr() const
    {
        return GetData()->Data;
    }

    size_t GetSize() const
    {
        return GetData()->Size & (size_t(-1) >> 1);
    }

    struct NoCaseKey
    {
        const String* pString;
    };

    static size_t BernsteinHashFunctionCIS(const void* data, size_t size, size_t seed);
};

namespace GFx
{
// src: PC_PDB_2019. The reference count and state type follow the base object's layout.
class State
{
public:
    virtual ~State();

private:
    long RefCount;
    uint64_t StateType;
};

class FontMapImpl;

// src: PC_PDB_2019 0x1422e5310
class FontMap : public State
{
public:
    enum MapFontFlags : int;

    class MapEntry
    {
    public:
        MapEntry(const String& name, MapFontFlags flags, float scale)
            : Name(name), ScaleFactor(scale), Flags(flags)
        {
        }

    private:
        String Name;
        float ScaleFactor;
        MapFontFlags Flags;
    };

    bool MapFont(const wchar_t* pfontName, const wchar_t* pnewFontName,
                 MapFontFlags mff, float scaleFactor);

private:
    FontMapImpl* pImpl;
};

// src: The hash table header stores the size mask, followed by cached bucket entries.
struct FontMapNode
{
    String Key;
    FontMap::MapEntry Value;
};

struct FontMapBucket
{
    intptr_t NextInChain;
    size_t Hash;
    FontMapNode Node;
};

struct FontMapTable
{
    size_t EntryCount;
    size_t SizeMask;
    FontMapBucket Entries[1];
};

struct FontMapNodeRef
{
    const String* Key;
    const FontMap::MapEntry* Value;
};

intptr_t FUN_1422e45d0(const FontMapImpl* map, const String::NoCaseKey& key, size_t bucket);
void FUN_1422e4140(FontMapImpl* map, void* heapOwner, const FontMapNodeRef& node);

class FontMapImpl
{
    FontMapTable* pTable;

    FontMapNode* GetAlt(const String::NoCaseKey& key)
    {
        if (pTable)
        {
            const size_t hash =
                String::BernsteinHashFunctionCIS(key.pString->ToCStr(), key.pString->GetSize(), 5381);
            const intptr_t index = FUN_1422e45d0(this, key, hash & pTable->SizeMask);
            if (index >= 0)
                return &pTable->Entries[index].Node;
        }
        return nullptr;
    }

public:
    FontMap::MapEntry* GetCaseInsensitive(const String& key)
    {
        const String::NoCaseKey noCaseKey = {&key};
        FontMapNode* node = GetAlt(noCaseKey);
        return node ? &node->Value : nullptr;
    }

    void Set(const String& key, const FontMap::MapEntry& value)
    {
        const FontMapNodeRef node = {&key, &value};
        FUN_1422e4140(this, this, node);
    }
};

// src: PC_PDB_2019 0x1422e5310
bool FontMap::MapFont(const wchar_t* pfontName, const wchar_t* pnewFontName,
                      MapFontFlags mff, float scaleFactor)
{
    if (pImpl && pfontName)
    {
        const String fontName(pfontName);
        if (pImpl->GetCaseInsensitive(fontName))
            return false;

        const MapEntry me(String(pnewFontName), mff, scaleFactor);
        pImpl->Set(fontName, me);
        return true;
    }
    return false;
}
}
}
}   // namespace f4m_1422e5310

// @f4 0x1422e54d0
namespace f4m_1422e54d0 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            DAT_146577eb0->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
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
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

template <class T, int SID>
struct AllocatorDH {};

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
};

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace GFx {
class FontMap {
public:
    class MapEntry {
    public:
        String Name;
        uint64_t unk08;
    };
};
}

typedef StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::FontMap::MapEntry, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1422e54d0
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(DAT_146577eb0->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        DAT_146577eb0->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_1422e54d0

// @f4 0x1422e5680
namespace f4m_1422e5680 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
    class File
    {
    };

    namespace GFx
    {
        class ZLibFile : public Scaleform::File
        {
        public:
            ZLibFile(Scaleform::File* file);
        };

        class ZlibSupport
        {
        };
    }
}

class Allocator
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
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void* unknown070(void* object, uint32_t size, uint32_t* flags);
};

extern Allocator* DAT_146577eb0;

Scaleform::File* FUN_1422e5680(Scaleform::GFx::ZlibSupport* object, Scaleform::File* file)
{
    uint32_t flags = 2;
    void* memory = DAT_146577eb0->unknown070(object, 0x18, &flags);
    if (memory != nullptr)
        return new (memory) Scaleform::GFx::ZLibFile(file);
    return nullptr;
}
}   // namespace f4m_1422e5680

// @f4 0x1422e58f0
namespace f4m_1422e58f0 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
enum ForceCaseMode {
    kNoForce,
    kForceLower,
};

void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
unsigned int GenerateCRC(unsigned int& crc, const char* __restrict str, ForceCaseMode mode, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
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
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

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
                    if (!entry)
                        break;
                } while (entry != sentinel);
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
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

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

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace Scaleform {

class MemoryHeap {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void* Alloc(size_t size, const void* info);
    virtual void Unk0B();
    virtual void Free(void* memory);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class RefCountVImpl {
public:
    void AddRef();
    void Release();

    virtual ~RefCountVImpl();
    volatile int RefCount;
};

template <class C>
class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    C* pObject;
};

class String {
public:
    struct DataDesc {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                DAT_146577eb0->Free(this);
        }

        size_t Size;
        volatile long RefCount;
        char Data[1];
    };

    String(const String& src);
    ~String() { GetData()->Release(); }

    String& StripProtocol();
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3)); }
    const char* ToCStr() const { return GetData()->Data; }

    union {
        DataDesc* pData;
        size_t HeapTypeBits;
    };
};

namespace Render {

enum ImageFormat {
    Image_None,
};

template <class T>
class Size {
public:
    Size(T w, T h) : Width(w), Height(h) {}
    Size(const Size& sz) : Width(sz.Width), Height(sz.Height) {}

    T Width;
    T Height;
};

typedef Size<unsigned long> ImageSize;

class ImageUpdateSync {
public:
    virtual ~ImageUpdateSync();
};

class TextureManagerBase {
public:
    virtual ~TextureManagerBase();

    uint64_t unk08;
};

class TextureManager : public TextureManagerBase, public ImageUpdateSync {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual bool CanCreateTextureCurrentThread();
};

class Texture : public RefCountVImpl {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual ImageFormat GetFormat() const;

    ImageSize GetSize() const { return ImgSize; }

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ImageSize ImgSize;
};

class Image : public RefCountVImpl {
};

class TextureImage : public Image {
public:
    TextureImage(ImageFormat format, const ImageSize& size, unsigned int use, Texture* ptexture, ImageUpdateSync* pupdateSync);

    static void* operator new(size_t size) { return DAT_146577eb0->Alloc(size, 0); }
    static void operator delete(void* memory) { DAT_146577eb0->Free(memory); }

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

}

namespace GFx {

class ImageCreateInfo {
public:
    uint64_t unk00;
    uint64_t unk08;
    unsigned int Use;
};

class ImageCreator {
public:
    virtual ~ImageCreator();

    volatile int RefCount;
    uint64_t unk10;
    Render::TextureManager* pTextureManager;
};

}

}

class BSScaleformImageLoader : public Scaleform::GFx::ImageCreator {
public:
    class TextureEntry {
    public:
        TextureEntry() : unk08(0), uiRefCount(0) {}

        Scaleform::Ptr<Scaleform::Render::Texture> spTexture;
        uint64_t unk08;
        unsigned int uiRefCount;
    };

    virtual Scaleform::Render::Image* LoadProtocolImage(const Scaleform::GFx::ImageCreateInfo& info, const Scaleform::String& url);

    BSTHashMap<unsigned int, TextureEntry, BSTDefaultScatterTable> TextureDataMap;
    uint64_t unk48;
};

// src: PC_PDB_2019 0x1422e58f0
Scaleform::Render::Image* BSScaleformImageLoader::LoadProtocolImage(const Scaleform::GFx::ImageCreateInfo& info, const Scaleform::String& url)
{
    Scaleform::Render::Image* pimage = 0;
    if (pTextureManager && pTextureManager->CanCreateTextureCurrentThread()) {
        Scaleform::String path(url);
        unsigned int uicrc = 0;
        path.StripProtocol();
        BSCRC32::GenerateCRC(uicrc, path.ToCStr(), BSCRC32::kForceLower, 0);
        TextureEntry textureData;
        if (TextureDataMap.GetAt(uicrc, textureData)) {
            Scaleform::Render::Texture* ptexture = textureData.spTexture.pObject;
            pimage = new Scaleform::Render::TextureImage(ptexture->GetFormat(), ptexture->GetSize(), info.Use | 0x100, ptexture, pTextureManager);
        }
    }
    return pimage;
}
}   // namespace f4m_1422e58f0

// @f4 0x1422e5de0
namespace f4m_1422e5de0 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
enum ForceCaseMode {
    kNoForce,
    kForceLower,
};

void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
unsigned int GenerateCRC(unsigned int& crc, const char* __restrict str, ForceCaseMode mode, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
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
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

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
                    if (!entry)
                        break;
                } while (entry != sentinel);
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
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1422e6240
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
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
        } while (current != sentinel);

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
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace Scaleform {

class RefCountVImpl {
public:
    void AddRef();
    void Release();
};

template <class C>
class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    C* pObject;
};

namespace Render {
class Image : public RefCountVImpl {
};
}

namespace GFx {
class ImageCreator {
public:
    virtual ~ImageCreator();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};
}

}

class NiTexture;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class BSScaleformExternalTexture {
public:
    const char* GetTextureName() const;

    NiPointer<NiTexture> spGamebryoTexture;
    unsigned int uiRenderTarget;
    BSFixedString TexturePath;
};

class BSScaleformImageLoader : public Scaleform::GFx::ImageCreator {
public:
    class TextureEntry {
    public:
        TextureEntry() : unk08(0), uiRefCount(0) {}
        Scaleform::Ptr<Scaleform::Render::Image> spImage;
        uint64_t unk08;
        unsigned int uiRefCount;
    };

    void RemoveTexture(BSScaleformExternalTexture& arTexture);

    BSTHashMap<unsigned int, TextureEntry, BSTDefaultScatterTable> TextureDataMap;
    uint64_t unk48;
};

// src: PC_PDB_2019 0x1422e5de0
void BSScaleformImageLoader::RemoveTexture(BSScaleformExternalTexture& arTexture)
{
    const char* pname = arTexture.GetTextureName();
    if (pname) {
        unsigned int uicrc = 0;
        BSCRC32::GenerateCRC(uicrc, pname, BSCRC32::kForceLower, 0);
        TextureEntry textureData;
        if (TextureDataMap.GetAt(uicrc, textureData)) {
            if (--textureData.uiRefCount == 0)
                TextureDataMap.RemoveAt(uicrc);
            else
                TextureDataMap.SetAt(uicrc, textureData);
        }
    }
}
}   // namespace f4m_1422e5de0
