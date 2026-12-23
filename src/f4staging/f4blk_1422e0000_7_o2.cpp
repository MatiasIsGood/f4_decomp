// src/f4staging/f4blk_1422e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1422e7070
namespace f4m_1422e7070 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1422e7070
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1422e6240(HashMap_1422e7070* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1422e6d40(HashMap_1422e7070* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1422e7070(HashMap_1422e7070* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1422e6240(map, map->entries, hash, key, value, &existed))
    {
        FUN_1422e6d40(map);
    }
}
}   // namespace f4m_1422e7070

// @f4 0x1422e7110
namespace f4m_1422e7110 {
extern "C" void FUN_14210ebf0(void* p);
extern "C" void FUN_14210ec90(void* p);

struct Cls_1422e7110 {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    uint32_t val18;
};

struct Src_1422e7110 {
    void* ptr00;
    void* ptr08;
    uint32_t val10;
};

extern "C" void FUN_1422e7110(Cls_1422e7110* self, Src_1422e7110* src)
{
    void* p = src->ptr00;
    if (p != nullptr) {
        FUN_14210ebf0(p);
    }
    void* q = self->ptr08;
    if (q != nullptr) {
        FUN_14210ec90(q);
    }
    self->ptr08 = src->ptr00;
    self->ptr10 = src->ptr08;
    self->val18 = src->val10;
}
}   // namespace f4m_1422e7110

// @f4 0x1422e7160
namespace f4m_1422e7160 {
extern "C" void FUN_14210ebf0(void* p);
extern "C" void FUN_14210ec90(void* p);

struct Cls_1422e7110 {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    uint32_t val18;
};

struct Src_1422e7110 {
    void* ptr00;
    void* ptr08;
    uint32_t val10;
};

extern "C" void FUN_1422e7160(Cls_1422e7110* self, Src_1422e7110* src)
{
    void* p = src->ptr00;
    if (p != nullptr) {
        FUN_14210ebf0(p);
    }
    void* q = self->ptr08;
    if (q != nullptr) {
        FUN_14210ec90(q);
    }
    self->ptr08 = src->ptr00;
    self->ptr10 = src->ptr08;
    self->val18 = src->val10;
}
}   // namespace f4m_1422e7160

// @f4 0x1422e71b0
namespace f4m_1422e71b0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142ee8468[];
void FUN_14233cc70(Object*, unsigned int, unsigned int, unsigned int);

Object* FUN_1422e71b0(Object* apThis)
{
	FUN_14233cc70(apThis, 0, 0, 0);
	apThis->pVtable = DAT_142ee8468;
	return apThis;
}
}   // namespace f4m_1422e71b0

// @f4 0x1422e7200
namespace f4m_1422e7200 {
// SFRenderBufferManager owns the Scaleform render buffer manager at offset 0;
// the render-mode flags live at offset 0x20.
struct SFRenderBufferManager {
    uint8_t reserved[0x20];
    uint64_t flags;
};

// Scaleform::Render::RBGenericImpl::RenderBufferManager::EndFrame
void FUN_14233d6c0(SFRenderBufferManager* self);
// UI::QUseLargeCacheRenderMode
bool FUN_142042320(const uint32_t* data);

extern uint8_t DAT_143872240;
extern void* DAT_1458d0898;

void FUN_1422e7200(SFRenderBufferManager* self)
{
    FUN_14233d6c0(self);

    // Only query the UI instance once it is initialized and present.
    int useLargeCache = DAT_143872240 != 0 && DAT_1458d0898 != nullptr
                     && FUN_142042320(static_cast<const uint32_t*>(DAT_1458d0898));
    self->flags = static_cast<uint8_t>(useLargeCache) ? 0xFD8000u : 0u;
}
}   // namespace f4m_1422e7200

// @f4 0x1422e7250
namespace f4m_1422e7250 {
struct Manager;

extern bool DAT_143872240;
extern Manager* DAT_1458d0898;

bool FUN_142042320(Manager* manager);

// True when the feature is enabled, the manager exists, and the manager's check passes.
bool FUN_1422e7250()
{
    return DAT_143872240 && DAT_1458d0898 && FUN_142042320(DAT_1458d0898);
}
}   // namespace f4m_1422e7250

// @f4 0x1422e7290
namespace f4m_1422e7290 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void a50();
    virtual void a51();
    virtual void a52();
    virtual void a53();
    virtual void a54();
    virtual void a55();
    virtual void a56();
    virtual void a57();
    virtual void a58();
    virtual void a59();
    virtual void a60();
    virtual void target();
};
struct Obj {
    char m_pad[0x60];
    Base* m_obj;
};

void FUN_1422e7290(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_1422e7290

// @f4 0x1422e72a0
namespace f4m_1422e72a0 {
extern const void* const DAT_142ee8468[];
void FUN_14233ce20(void* object);
typedef void (*FreeObjectStorage)(void*, void*);
extern void* DAT_146577eb0;

// src: RTTI SFRenderBufferManager; REASONED; destroys the object and conditionally releases its storage.
void* DeleteSFRenderBufferManager(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142ee8468;
    FUN_14233ce20(object);
    if (flags & 1) {
        void* allocator = DAT_146577eb0;
        auto methods = *static_cast<FreeObjectStorage**>(allocator);
        methods[12](allocator, object);
    }
    return object;
}
}   // namespace f4m_1422e72a0

// @f4 0x1422e72f0
namespace f4m_1422e72f0 {
extern "C" void* DAT_142eb90a8;
extern "C" void* DAT_142eb8ff8;
extern "C" void* DAT_1421135d0;
extern "C" void FUN_142111c40(void* self, void* a, bool b);
extern "C" void FUN_14210ead0(void* self);

struct BSScaleformTranslator_1422e72f0 {
    void* vtable;
    uint8_t unk08[0x20];
};

extern "C" void FUN_1422e72f0(BSScaleformTranslator_1422e72f0* self)
{
    self->vtable = &DAT_142eb90a8;
    FUN_142111c40(reinterpret_cast<uint8_t*>(self) + 0x28, &DAT_1421135d0, true);
    self->vtable = &DAT_142eb8ff8;
    FUN_14210ead0(self);
}
}   // namespace f4m_1422e72f0

// @f4 0x1422e77a0
namespace f4m_1422e77a0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);

void FUN_1422e77a0(int64_t *argument1)
{
  int64_t value1;

  value1 = *argument1;
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
    }
    FUN_141b0f2e0((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
    *argument1 = 0;
  }
  return;
}
}   // namespace f4m_1422e77a0

// @f4 0x1422e7870
namespace f4m_1422e7870 {
class BSStream
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual uint64_t GetRemaining();    // 0x18
    virtual void v4();
    virtual uint64_t Read(void* apBuffer, uint64_t aSize);   // 0x28
    uint64_t uiBytesRead;               // 0x08
};

class BSStreamParserData
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual BSStream* GetStream();      // 0x18
};

template <class T>
class BSStreamParser
{
public:
    bool BufferStream();

    T pReadBufferA[256];
    T* pReadPosition;                   // 0x200
    BSStreamParserData* pData;          // 0x208
    uint64_t StreamSizeInBytes;         // 0x210
};

// src: PC_PDB_2019 0x1422e7870
template <>
bool BSStreamParser<wchar_t>::BufferStream()
{
    uint64_t uiCount = 0;
    BSStream* pStream = pData->GetStream();
    if (pStream)
    {
        uint64_t uiMax = 0x1fe;
        uint64_t uiLeft = StreamSizeInBytes - pStream->GetRemaining();
        uint64_t uiToRead = uiLeft > uiMax ? uiMax : uiLeft;
        uint64_t uiRead = pStream->Read(pReadBufferA, uiToRead);
        pStream->uiBytesRead += uiRead;
        uiCount = uiRead >> 1;
        pReadBufferA[uiCount] = 0;
        pReadPosition = pReadBufferA;
    }
    return uiCount != 0;
}
}   // namespace f4m_1422e7870

// @f4 0x1422e7940
namespace f4m_1422e7940 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x200];
    void* m200; // +0x200
    Object2* m208; // +0x208
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void FUN_1422e7940(Object* apArg1)
{
    apArg1->m208->vf2();
    apArg1->m200 = 0;
}
}   // namespace f4m_1422e7940

// @f4 0x1422e79d0
namespace f4m_1422e79d0 {
// src: PC_PDB_2019 0x1422e79d0 (function name, the parameters arToken and apDelimiters)
// src: PDB 1.10.155 (class, member, method and template names, layouts and template arguments of the stand-in types;
// the parameter name auiCharValue)

// The parsers' thread-local delimiter bit table (the PDB's uiMatchTableG, src: PDB 1.10.155): one bit per character
// value, at offset 0x1570 of the thread's TLS block. The shared map does not name it, so it is bound by its address.
extern __declspec(thread) unsigned int DAT_146a8d570[2048];

class BSStreamParserData;

// src: PDB 1.10.155 (class template)
template <class T, int MAXLEN>
class DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155 (class template, its base, members, Set, QLength and operator+=)
template <class T, int MAXLEN, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<T, MAXLEN>
{
public:
    bool Set(const T* apString, unsigned __int64 auiMaxLen);
    unsigned __int64 QLength() const;
    BSStringT& operator+=(const T* apString);

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PDB 1.10.155 (class template, its constants, members and methods)
template <class T>
class BSStreamParser
{
public:
    static const T NullValueC;
    // the table's size in words for this character type (one bit per character value; our own expression)
    static const unsigned int uiDelimiterTableSizeC = (1 << (sizeof(T) * 8)) / 32;

    bool GetToken(BSStringT<T, -1, DynamicMemoryManagementPol>& arToken, const T* apDelimiters);

private:
    static const unsigned int uiMatchIndexMaskC;

    bool BufferStream();

    unsigned int GetDelimiterBit(unsigned int auiCharValue)
    {
        return DAT_146a8d570[(auiCharValue >> 5) & uiMatchIndexMaskC] & (1 << (auiCharValue & 31));
    }
    void ClearDelimiterBit(unsigned int auiCharValue)
    {
        DAT_146a8d570[(auiCharValue >> 5) & uiMatchIndexMaskC] &= ~(1 << (auiCharValue & 31));
    }
    void SetDelimiterBit(unsigned int auiCharValue)
    {
        DAT_146a8d570[(auiCharValue >> 5) & uiMatchIndexMaskC] |= 1 << (auiCharValue & 31);
    }

public:
    T pReadBufferA[256];
    T* pReadPosition;
    BSStreamParserData* pData;
    unsigned __int64 StreamSizeInBytes;
};

template <class T>
const T BSStreamParser<T>::NullValueC = 0;

template <class T>
const unsigned int BSStreamParser<T>::uiMatchIndexMaskC = BSStreamParser<T>::uiDelimiterTableSizeC - 1;

template <class T>
bool BSStreamParser<T>::GetToken(BSStringT<T, -1, DynamicMemoryManagementPol>& arToken, const T* apDelimiters)
{
    bool bFound = false;
    T cChar;

    if (pReadPosition)
    {
        // mark the delimiters in the thread's table
        const T* pMark = apDelimiters;
        if (apDelimiters)
        {
            while ((cChar = *pMark) != NullValueC)
            {
                SetDelimiterBit(cChar);
                ++pMark;
            }
        }

        while (*pReadPosition != NullValueC || BufferStream())
        {
            // skip the delimiters before a token (not inside a token carried over from the last buffer)
            while ((cChar = *pReadPosition) != NullValueC && !bFound && GetDelimiterBit(cChar))
                ++pReadPosition;

            if (cChar != NullValueC)
            {
                T* pStart = pReadPosition;
                while ((cChar = *pReadPosition) != NullValueC && !GetDelimiterBit(cChar))
                    ++pReadPosition;

                if (cChar != NullValueC)
                {
                    // the token ends at a delimiter in this buffer
                    *pReadPosition = NullValueC;
                    ++pReadPosition;
                    if (!bFound)
                        arToken.Set(pStart, 0);
                    else
                        arToken += pStart;
                    bFound = true;
                    break;
                }

                // the buffer ends inside the token: keep what was read and buffer the rest
                if (!bFound)
                    arToken.Set(pStart, 0);
                else
                    arToken += pStart;
                bFound = arToken.QLength() != 0;
            }
        }

        // clear the marks again
        if (apDelimiters)
        {
            pMark = apDelimiters;
            while ((cChar = *pMark) != NullValueC)
            {
                ClearDelimiterBit(cChar);
                ++pMark;
            }
        }
    }
    return bFound;
}

// the wide parser's instance (the translation file is read as wide text)
template bool BSStreamParser<wchar_t>::GetToken(BSStringT<wchar_t, -1, DynamicMemoryManagementPol>& arToken,
                                                const wchar_t* apDelimiters);
}   // namespace f4m_1422e79d0

// @f4 0x1422e7d30
namespace f4m_1422e7d30 {
extern uint64_t FUN_142124630(uint64_t, uint64_t, uint64_t);
extern void FUN_1422e7f60(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1422e7d30(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = FUN_142124630((uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  FUN_1422e7f60((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1422e7d30

// @f4 0x1422e7da0
namespace f4m_1422e7da0 {
// src: PC_PDB_2019 0x1422e7da0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; names of the library's hash table templates)
namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    //     class String;

    template <class ElemT, int StatTag>
    struct AllocatorGH
    {
    };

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

        DataDesc* GetData() const
        {
            union DataWord
            {
                DataDesc* pData;
                UPInt HeapTypeBits;
            } word;
            word.pData = pData;
            word.HeapTypeBits = word.HeapTypeBits & ~(UPInt)3;
            return word.pData;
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

    // src: PDB 1.10.155 (struct template of the library's hash node, its nested reference and functors)
    template <class KeyT, class ValT, class HashT>
    struct HashNode
    {
        KeyT First;
        ValT Second;

        struct NodeRef
        {
            const KeyT* pFirst;
            const ValT* pSecond;

            NodeRef(const KeyT& f, const ValT& s) : pFirst(&f), pSecond(&s) {}

            UPInt GetHash() const { return HashT()(*pFirst); }
            operator const KeyT&() const { return *pFirst; }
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
            UPInt operator()(const QueryT& data) const { return HashNode<KeyT, ValT, HashT>::CalcHash(data); }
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

    typedef HashNode<String, String, String::NoCaseHashFunctor> NoCaseNode;
    typedef HashSetBase<NoCaseNode, NoCaseNode::NodeHashF, NoCaseNode::NodeAltHashF,
        AllocatorGH<String, 2>, HashsetCachedNodeEntry<NoCaseNode, NoCaseNode::NodeHashF> > NoCaseSetBase;

    template void NoCaseSetBase::Set<NoCaseNode::NodeRef>(void*, const NoCaseNode::NodeRef&);
}
}   // namespace f4m_1422e7da0

// @f4 0x1422e7e70
namespace f4m_1422e7e70 {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

namespace Render {
class Font;
}
}

void FUN_14210ebf0(Scaleform::Render::Font* p) throw();   // RefCountVImpl::AddRef
void FUN_14210ec90(Scaleform::Render::Font* p) throw();   // RefCountVImpl::Release

namespace Scaleform {

template <class C>
class Ptr
{
public:
    C* pObject;

    Ptr<C>& operator=(const Ptr<C>& src)
    {
        C* p = src.pObject;
        if (p)
            FUN_14210ebf0(p);
        if (pObject)
            FUN_14210ec90(pObject);
        pObject = src.pObject;
        return *this;
    }
};

inline UPInt SDBM_Hash(const void* dataIn, UPInt size, UPInt seed = 5381)
{
    const uint8_t* data = (const uint8_t*)dataIn;
    UPInt h = seed;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (UPInt)data[size];
    }
    return h;
}

template <class C>
class FixedSizeHash
{
public:
    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class T, int Align>
struct AllocatorGH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C Value;

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt) const { return HashValue; }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    template <class CRef>
    void Set(void* pmemAddr, const CRef& key);

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }
    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    SPInt FindIndex(const C& key, UPInt hashValue) const
    {
        UPInt index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != index)
            return -1;
        for (;;)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value.pObject == key.pObject)
                return index;
            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

typedef HashSetBase<Ptr<Render::Font>, FixedSizeHash<Ptr<Render::Font> >, FixedSizeHash<Ptr<Render::Font> >, AllocatorGH<Ptr<Render::Font>, 2>, HashsetCachedEntry<Ptr<Render::Font>, FixedSizeHash<Ptr<Render::Font> > > > FontSet;

// src: PC_PDB_2019 0x1422e7e70
template <>
template <>
void FontSet::Set<Ptr<Render::Font> >(void* pmemAddr, const Ptr<Render::Font>& key)
{
    UPInt hashValue = FixedSizeHash<Ptr<Render::Font> >()(key);
    if (pTable)
    {
        SPInt index = FindIndex(key, hashValue & pTable->SizeMask);
        if (index >= 0)
        {
            E(index).Value = key;
            return;
        }
    }
    add(pmemAddr, key, hashValue);
}

}
}   // namespace f4m_1422e7e70
