// src/f4staging/f4blk_142280000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x14228e0a0
namespace f4m_14228e0a0 {
extern const float DAT_142ee0198;  // default ascent (960)
extern const float DAT_142c4b1c4;  // default descent (64)

namespace Scaleform
{
	namespace Alg { template <class T> inline T Max(T a, T b) { return (a > b) ? a : b; } }

	namespace Render
	{
		class Font
		{
		public:
			float GetAscent() const { return Ascent != 0 ? Ascent : DAT_142ee0198; }
			float GetDescent() const { return Descent != 0 ? Descent : DAT_142c4b1c4; }
			float GetLeading() const { return Leading; }
			uint8_t unk00[0x10];
			float Ascent;   // 10
			float Descent;  // 14
			float Leading;  // 18
		};

		namespace Text
		{
			class GFxLineCursor
			{
			public:
				void TrackFontParams(Font* pfont, float scale);
				uint8_t unk00[0x64];
				float MaxFontAscent;   // 64
				float MaxFontDescent;  // 68
				float MaxFontLeading;  // 6C
			};

			// src: PC_PDB_2019 0x14228e0a0
			void GFxLineCursor::TrackFontParams(Font* pfont, float scale)
			{
				float ascent = pfont->Ascent;
				float descent = pfont->Descent;
				if (ascent == 0)
					ascent = DAT_142ee0198;
				if (descent == 0)
					descent = DAT_142c4b1c4;
				MaxFontAscent = Alg::Max(MaxFontAscent, ascent * scale);
				MaxFontDescent = Alg::Max(MaxFontDescent, descent * scale);
				MaxFontLeading = Alg::Max(MaxFontLeading, pfont->GetLeading() * scale);
			}
		}
	}
}
}   // namespace f4m_14228e0a0

// @f4 0x14228e4f0
namespace f4m_14228e4f0 {
struct Object2
{
    uint8_t pad0[0x30];
    uint8_t m30;    // +0x30
    uint8_t m31;    // +0x31
};

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;    // +0x28
    uint8_t pad30[0x11b];
    uint8_t m14b;    // +0x14b
};

void FUN_14228e4f0(Object* apArg1)
{
    Object2* obj2 = apArg1->m28;
    if (obj2 != nullptr && (apArg1->m14b & 0x40) == 0)
    {
        obj2->m30 = 0;
        obj2->m31 = 0;
    }
}
}   // namespace f4m_14228e4f0

// @f4 0x14228e510
namespace f4m_14228e510 {
namespace Scaleform {
namespace Render {
namespace Text {

// Stand-in for Scaleform::Render::Text::Highlighter (56 bytes).
// NewOverrideBase<74> is empty and Highlighters starts at offset 0.
class Highlighter {
    // Scaleform::ArrayLH<HighlightDesc,2,ArrayDefaultPolicy> Highlighters (24 bytes)
    void* HighlightersData;
    uint32_t HighlightersCount;
    uint32_t HighlightersCapacity;
    uint64_t unk10;
    uint32_t LastId;
    uint32_t unk1C;
    uint64_t CorrectionPos;
    uint64_t CorrectionLen;
public:
    bool Valid;
    char HasUnderline;

    void FUN_14228e510();
};

// src: PC_PDB_2019 0x14228e510
void Highlighter::FUN_14228e510()
{
    Valid = true;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14228e510

// @f4 0x14228e520
namespace f4m_14228e520 {
// src: PC_PDB_2019 0x14228e520
namespace Scaleform {

template <int>
class NewOverrideBase {};

namespace Render {
namespace Text {

// Scaleform::Render::Text::Highlighter, 56 bytes.
class Highlighter : public NewOverrideBase<74> {
public:
    void Validate();

    // Scaleform::ArrayLH<HighlightDesc> Highlighters; // offset 0, 24 bytes
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t LastId;        // 24
    uint32_t unk1C;         // 28
    uint64_t CorrectionPos; // 32
    uint64_t CorrectionLen; // 40
    bool Valid;             // 48
    char HasUnderline;      // 49
    uint32_t unk32;         // 52
};

void Highlighter::Validate()
{
    Valid = true;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14228e520

// @f4 0x14228e530
namespace f4m_14228e530 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

void FUN_14210ec90(void*);

void FUN_14228e530(Object* apArg1)
{
    apArg1->m10 = 0;
    apArg1->m8 = 0;
    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18);
    }
    apArg1->m18 = 0;
}
}   // namespace f4m_14228e530

// @f4 0x14228e570
namespace f4m_14228e570 {
// src: PC_PDB_2019 0x14228e570

extern "C" void FUN_14210ec90(void* p);

namespace Scaleform {
namespace Alg {
uint8_t UpperBit(size_t val);
}

struct AllocInfo {
    uint32_t StatId;
    __forceinline AllocInfo(uint32_t id) : StatId(id) {}
};

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, size_t newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeapAlign(const void* pthis, size_t size, size_t align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* pthis, size_t size, const AllocInfo* info = 0);
};

extern "C" MemoryHeap* DAT_146577eb0;

template <class T, int SID>
struct AllocatorLH {
    __forceinline static void* Alloc(const void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    __forceinline static void Free(void* ptr) {
        DAT_146577eb0->Free(ptr);
    }
};

template <class T, int SID>
struct AllocatorGH {
    __forceinline static void* Alloc(void*, size_t size) {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    __forceinline static void Free(void* ptr) {
        if (ptr) {
            DAT_146577eb0->Free(ptr);
        }
    }
};

template <class T, int SID>
struct AllocatorDH {
    __forceinline static void* Alloc(void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return static_cast<MemoryHeap*>(pheapAddr)->Alloc(size, &info);
    }
    __forceinline static void Free(void* ptr) {
        DAT_146577eb0->Free(ptr);
    }
};

template <class C>
class Ptr {
public:
    C* pObject;
    __forceinline ~Ptr() {
        if (pObject) {
            FUN_14210ec90(pObject);
        }
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline size_t operator()(const T& data) const {
        size_t size = sizeof(T);
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        size_t hash = 5381;
        while (size > 0) {
            --size;
            hash = hash * 65599 + p[size];
        }
        return hash;
    }
};

template <class T>
class IdentityHash {
public:
    __forceinline size_t operator()(const T& data) const {
        return (size_t)data;
    }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        __forceinline size_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    enum { HashMinSize = 8 };
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    __forceinline HashSetBase() : pTable(0) {}

    __forceinline Entry& E(size_t index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void Clear();

private:
    template <class CRef>
    void add(void* pheapAddr, const CRef& key, size_t hashValue);
    void setRawCapacity(void* pheapAddr, size_t newSize);
};
}

namespace Scaleform { namespace Render { namespace Text {
class TextFormat;
class FontHandle;
}}}

typedef Scaleform::HashNode<
    const Scaleform::Render::Text::TextFormat*,
    Scaleform::Ptr<Scaleform::Render::Text::FontHandle>,
    Scaleform::IdentityHash<const Scaleform::Render::Text::TextFormat*> > NodeT;
typedef NodeT::NodeHashF HashFT;
typedef Scaleform::AllocatorDH<NodeT, 74> AllocT;
typedef Scaleform::HashsetNodeEntry<NodeT, HashFT> EntryT;
typedef Scaleform::HashSetBase<NodeT, HashFT, NodeT::NodeAltHashF, AllocT, EntryT> SelfSet;

template <>
void SelfSet::setRawCapacity(void* pheapAddr, size_t newSize) {

    if (newSize == 0) {
        Clear();
        return;
    }
    if (newSize < HashMinSize) {
        newSize = HashMinSize;
    } else {
        newSize = size_t(1) << (Scaleform::Alg::UpperBit(newSize - 1) + 1);
    }
    SelfSet newHash;
    newHash.pTable = static_cast<TableType*>(
        AllocT::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (size_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }
    if (pTable) {
        for (size_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT* e = &E(i);
            if (!e->IsEmpty()) {
                size_t hv = HashFT()(e->Value);
                newHash.add<NodeT>(pheapAddr, e->Value, hv);
                e->Free();
            }
        }
        AllocT::Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace f4m_14228e570

// @f4 0x14228e6b0
namespace f4m_14228e6b0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_14228e6b0(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_14228e6b0

// @f4 0x14228e6f0
namespace f4m_14228e6f0 {
void FUN_1421281b0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_14228e6f0(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_1421281b0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_14228e6f0

// @f4 0x14228e860
namespace f4m_14228e860 {
extern uint64_t FUN_142124630(uint64_t, uint64_t, uint64_t);
extern void FUN_14228ebe0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_14228e860(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = FUN_142124630((uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  FUN_14228ebe0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace f4m_14228e860

// @f4 0x14228e900
namespace f4m_14228e900 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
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
    virtual void* vf10(int, int);
};

void FUN_142141270(void*, void*);
void FUN_1423f1a60(void*);

void FUN_14228e900(Object* apArg1)
{
    void* result = apArg1->m0->vf10(0xb0, 0);
    if (result != 0)
    {
        FUN_1423f1a60(result);
    }
    FUN_142141270(apArg1, result);
}
}   // namespace f4m_14228e900

// @f4 0x14228e950
namespace f4m_14228e950 {
namespace Scaleform { namespace GFx {

class TextField;

class DisplayObject
{
public:
    virtual void v00();
    char pad[0x90 - 8];
};

class InteractiveObject : public DisplayObject
{
public:
    template <class T> void ModifyOptimizedPlayListLocal();
    void AddToOptimizedPlayList();

    bool IsAdvanceDisabled() const { return (Flags >> 22) & 1; }
    bool IsOptAdvanceListFlagSet() const { return (Flags >> 21) & 1; }

    char pad90[0xb8 - 0x90];
    unsigned long Flags;        // 0xb8
};

class TextField : public InteractiveObject
{
public:
    virtual int CheckAdvanceStatus(bool abPlaylistContainsMe);
};

// src: PC_PDB_2019 0x14228e950
template <>
void InteractiveObject::ModifyOptimizedPlayListLocal<TextField>()
{
    TextField* pThis = static_cast<TextField*>(this);
    int status = pThis->TextField::CheckAdvanceStatus(IsOptAdvanceListFlagSet() && !IsAdvanceDisabled());
    switch (status)
    {
    case -1:
        Flags |= 0x400000;
        break;
    case 1:
        AddToOptimizedPlayList();
        break;
    }
}

}}
}   // namespace f4m_14228e950

// @f4 0x14228eb00
namespace f4m_14228eb00 {
// src: PC_PDB_2019 0x14228eb00 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; names of the library's hash table templates)
namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class ValT, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (class RefCountNTSImplCore / RefCountNTSImpl: the non-thread-safe count at 0x8; Release is out of line)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int RefCount;
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
        void Release() const;
    };

    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    public:
        virtual ~RefCountBaseStatImpl();
    };

    template <class OwnerT, int StatTag>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatTag>
    {
    public:
        virtual ~RefCountBaseNTS();
    };

    // src: PDB 1.10.155 (class template Ptr: the reference counted pointer and its assignments)
    template <class Obj>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(const Ptr<Obj>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        const Ptr<Obj>& operator=(Obj* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
            return *this;
        }
        const Ptr<Obj>& operator=(const Ptr<Obj>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }

        Obj* pObject;
    };

    namespace Render
    {
    namespace Text
    {
        // src: PDB 1.10.155 (struct ImageDesc: the reference counted base; the members this unit's function does not touch are left out)
        struct ImageDesc : public RefCountBaseNTS<ImageDesc, 74>
        {
        };
    }
    }

    // src: PDB 1.10.155 (class String: the data word, the string data header, the size, the hash function)
    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            int RefCount;
            char Data[1];

            static UPInt GetLengthFlagBit() { return UPInt(1) << 63; }
            UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
        };

        // the data pointer's low bits hold the heap type
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        typedef union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
            return u.pData;
        }
        UPInt GetSize() const { return GetData()->GetSize(); }
        operator const char*() const { return GetData()->Data; }

        void operator=(const String& src);
        bool operator==(const String& other) const { return strcmp(GetData()->Data, other.GetData()->Data) == 0; }

        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

        // src: PDB 1.10.155 (struct, the case-insensitive hash functor)
        struct NoCaseHashFunctor
        {
            UPInt operator()(const String& data) const
            {
                UPInt size = data.GetSize();
                return String::BernsteinHashFunctionCIS((const char*)data, size);
            }
        };

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class StringLH: assignment forwards to the base)
    class StringLH : public String
    {
    public:
        void operator=(const String& src) { String::operator=(src); }
    };

    // src: PDB 1.10.155 (struct template of the library's string hash node, its nested reference and functors)
    template <class ValT, class HashT>
    struct StringLH_HashNode
    {
        StringLH First;
        ValT Second;

        struct NodeRef
        {
            const String* pFirst;
            const ValT* pSecond;

            NodeRef(const String& f, const ValT& s) : pFirst(&f), pSecond(&s) {}

            UPInt GetHash() const { return HashT()(*pFirst); }
            operator const String&() const { return *pFirst; }
        };

        template <class QueryT>
        bool operator==(const QueryT& src) const { return First == src; }

        void operator=(const NodeRef& src)
        {
            First = *src.pFirst;
            Second = *src.pSecond;
        }

        template <class QueryT>
        static UPInt CalcHash(const QueryT& data) { return HashT()(data); }
        UPInt GetHash() const { return HashT()(First); }

        struct NodeHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return data.GetHash(); }
        };
        struct NodeAltHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return StringLH_HashNode<ValT, HashT>::CalcHash(data); }
        };
    };

    // src: PDB 1.10.155 (class template, the chained table entry that caches the hash)
    template <class ValT, class HashT>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }

        SPInt NextInChain;
        UPInt HashValue;
        ValT Value;
    };

    // src: PDB 1.10.155 (class template, members pTable, Set, findIndexCore, add)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        EntryT& E(UPInt index) const
        {
            return *(((EntryT*)(pTable + 1)) + index);
        }

    private:
        template <class QueryT>
        SPInt findIndexCore(const QueryT& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const EntryT* e = &E(index);

            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;

            while (1)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;

                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;

                e = &E(index);
            }
            return -1;
        }

        template <class QueryT>
        void add(void* pmemAddr, const QueryT& key, UPInt hashValue);

    public:
        template <class RefT>
        void Set(void* pmemAddr, const RefT& key)
        {
            UPInt hashValue = HashT()(key);
            SPInt index = (SPInt)-1;

            if (pTable != 0)
                index = findIndexCore(key, hashValue & pTable->SizeMask);

            if (index >= 0)
            {
                E(index).Value = key;
            }
            else
            {
                add(pmemAddr, key, hashValue);
            }
        }

        TableType* pTable;
    };

    typedef StringLH_HashNode<Ptr<Render::Text::ImageDesc>, String::NoCaseHashFunctor> NoCaseNode;
    typedef HashSetBase<NoCaseNode, NoCaseNode::NodeHashF, NoCaseNode::NodeAltHashF,
        AllocatorLH<Ptr<Render::Text::ImageDesc>, 2>, HashsetCachedNodeEntry<NoCaseNode, NoCaseNode::NodeHashF> > NoCaseSetBase;

    template void NoCaseSetBase::Set<NoCaseNode::NodeRef>(void*, const NoCaseNode::NodeRef&);
}
}   // namespace f4m_14228eb00

// @f4 0x14228ef40
namespace f4m_14228ef40 {
namespace Scaleform {
class String {
public:
    struct NoCaseHashFunctor {};
    const char* ToCStr() const { return reinterpret_cast<const char*>((HeapTypeBits & ~static_cast<uintptr_t>(3)) + 0xc); }
    bool operator==(const String& o) const { return strcmp(ToCStr(), o.ToCStr()) == 0; }
    uintptr_t HeapTypeBits;
};
template <class C> class Ptr { public: C* pObject; };
namespace Render { namespace Text { struct ImageDesc; } }
template <class T, int SID> struct AllocatorLH {};
template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };
    struct NodeHashF {};
    struct NodeAltHashF {};
    bool operator==(const NodeRef& r) const { return First == *r.pFirst; }
    String First;
    U Second;
};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    bool IsEmpty() const { return NextInChain == -2; }
    uintptr_t GetCachedHash(uintptr_t) const { return HashValue; }
    intptr_t NextInChain;
    uintptr_t HashValue;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uintptr_t EntryCount;
        uintptr_t SizeMask;
    };
    const Entry& E(uintptr_t index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }
private:
    template <class K> intptr_t findIndexCore(const K& key, uintptr_t hashValue) const;
public:
    TableType* pTable;
};
}

using namespace Scaleform;
typedef Ptr<Render::Text::ImageDesc> ImagePtr;
typedef StringLH_HashNode<ImagePtr, String::NoCaseHashFunctor> ImageNode;
typedef HashsetCachedNodeEntry<ImageNode, ImageNode::NodeHashF> ImageEntry;
typedef HashSetBase<ImageNode, ImageNode::NodeHashF, ImageNode::NodeAltHashF, AllocatorLH<ImagePtr, 2>, ImageEntry> ImageSet;

// src: PC_PDB_2019 0x14228ef40
template <>
template <>
intptr_t ImageSet::findIndexCore<ImageNode::NodeRef>(const ImageNode::NodeRef& key, uintptr_t hashValue) const {
    uintptr_t index = hashValue;
    const ImageEntry* e = &E(index);
    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
        return -1;
    while (1) {
        if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            return index;
        index = e->NextInChain;
        if (index == static_cast<uintptr_t>(-1))
            break;
        e = &E(index);
    }
    return -1;
}
}   // namespace f4m_14228ef40
