// src/f4staging/f4blk_1422e0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <ctype.h>
#include <wchar.h>
#include <new>

// @f4 0x1422e74f0
namespace f4m_1422e74f0 {
// src: PC_PDB_2019 (BSFixedStringWCS, the engine's interned wide string handle; 8 bytes)
class BSFixedStringWCS {
public:
    BSFixedStringWCS();                                         // 0x141b42ac0
    ~BSFixedStringWCS();                                        // 0x141b42c00
    BSFixedStringWCS& operator<<(const wchar_t* apString);      // 0x141b42c10
    const wchar_t* QString() const;                             // 0x141b42d20
    unsigned int QLength() const;                               // 0x141b42eb0

    void* pData;
};

// src: PC_PDB_2019 (BSTranslator, the loaded translation table)
class BSTranslator {
public:
    bool GetTranslation(BSFixedStringWCS& arTranslation, const BSFixedStringWCS& arKey) const;   // 0x142418d90

    void* pUnk00;
    void* pUnk08;
    void* pUnk10;
    void* pUnk18;
    void* pUnk20;
    void* pUnk28;
};

namespace Scaleform {
class WStringBuffer;

namespace GFx {
// src: PC_PDB_2019 (Scaleform::GFx::Translator, 0x20 bytes; only what this function uses is declared)
class Translator {
public:
    // src: PC_PDB_2019 (Scaleform::GFx::Translator::TranslateInfo, 32 bytes)
    class TranslateInfo {
    public:
        void SetResult(const wchar_t* apResultText, size_t aLength = (size_t)-1);   // 0x14212f840

        const wchar_t* pKey;                // 0x00
        Scaleform::WStringBuffer* pResult;  // 0x08
        const char* pInstanceName;          // 0x10
        unsigned char Flags;                // 0x18
    };

    virtual ~Translator();
    virtual void Translate(TranslateInfo* ptranslateInfo);

    volatile int RefCount;                  // 0x08
    int StateType;                          // 0x0C
    void* pUnk10;                           // 0x10
    void* pUnk18;                           // 0x18
};
}
}

// src: PC_PDB_2019 (BSScaleformTranslator, 80 bytes)
class BSScaleformTranslator : public Scaleform::GFx::Translator {
public:
    virtual void Translate(TranslateInfo* ptranslateInfo);

    BSTranslator Translator;                // 0x20
};

// src: PC_PDB_2019 0x1422e74f0
void BSScaleformTranslator::Translate(TranslateInfo* ptranslateInfo)
{
    const wchar_t* pkey = ptranslateInfo->pKey;
    if (pkey[0] != L'$')
        return;

    BSFixedStringWCS kbuff;
    const size_t uiLength = wcslen(pkey);
    const wchar_t* pTail = 0;
    const bool bLeadingPair = pkey[1] == L'$';
    bool bHasTail = false;

    if (pkey[uiLength - 1] == L'\r' || bLeadingPair)
    {
        const size_t uiBufferLength = uiLength + 1;
        MemoryManager::AutoScrapBuffer translateBuffA(uiBufferLength * sizeof(wchar_t), 8);
        wchar_t* pbuffer = static_cast<wchar_t*>(translateBuffA.pPtr);
        if (bLeadingPair)
        {
            pTail = pkey + 1;
            while (*pTail && !isspace(*pTail))
                ++pTail;
            wcscpy_s(pbuffer, uiBufferLength, pkey + 1);
            pbuffer[pTail - (pkey + 1)] = 0;
            bHasTail = uiLength - kbuff.QLength() > 1;
        }
        else if (pkey[uiLength - 1] == L'\r')
        {
            wcscpy_s(pbuffer, uiBufferLength, pkey);
            pbuffer[uiLength - 1] = 0;
        }
        if (bLeadingPair) kbuff << pbuffer; else kbuff << pbuffer;
    }
    else
    {
        kbuff << pkey;
    }

    BSFixedStringWCS translation;
    if (kbuff.QLength() > 1 && Translator.GetTranslation(translation, kbuff))
    {
        if (bHasTail)
        {
            const size_t uiTailLength = uiLength - kbuff.QLength();
            const size_t uiSize = (size_t)translation.QLength() + 1 + uiTailLength;
            MemoryManager::AutoScrapBuffer translateBuffB(uiSize * sizeof(wchar_t), 8);
            wchar_t* pbuffer = static_cast<wchar_t*>(translateBuffB.pPtr);
            wcscpy_s(pbuffer, uiSize, translation.QString());
            wcscat_s(pbuffer, uiSize, pTail);
            ptranslateInfo->SetResult(pbuffer);
        }
        else
        {
            ptranslateInfo->SetResult(translation.QString());
        }
    }
    else
    {
        ptranslateInfo->SetResult(pkey);
    }
}
}   // namespace f4m_1422e74f0

// @f4 0x1422e7f60
namespace f4m_1422e7f60 {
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
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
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
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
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

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef HashNode<String, String, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<String, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1422e7f60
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

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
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
}   // namespace f4m_1422e7f60
