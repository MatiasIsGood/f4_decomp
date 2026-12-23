// src/f4staging/f4blk_142080000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142083650
namespace f4m_142083650 {
namespace Scaleform { namespace GFx {
class ASStringManager;
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount, HashFlags, Size;
    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASConstString {
protected:
    ASStringNode* pNode;
};
class ASString : public ASConstString {
public:
    ~ASString() { pNode->Release(); }
};

namespace AS3 {
struct TypeInfo;
extern "C" const TypeInfo DAT_142ebdf70;

class Value {
    unsigned long Flags;
    void* Bonus;
    union { void* VObject; uint64_t raw[2]; } value;
public:
    enum KindType { kUndefined = 0, kString = 10, kObject = 12, kLastObject = 15 };
    KindType GetKind() const { return KindType(Flags & 31); }
    bool IsNull() const {
        KindType kind = GetKind();
        return ((kind >= kObject && kind <= kLastObject) || kind == kString) && !value.VObject;
    }
    bool IsNullOrUndefined() const { return GetKind() == kUndefined || IsNull(); }
};

class VM {
public:
    enum ErrorID { eConvertNullToObjectError = 1009, eConvertUndefinedToObjectError = 1010 };
    class Error {
        ErrorID ID;
        ASString Message;
    public:
        Error(ErrorID id, VM& vm);
    };
    bool CheckObject(const Value& v);
    void ThrowTypeError(const Error& error) { ThrowErrorInternal(error, DAT_142ebdf70); }
private:
    void ThrowErrorInternal(const Error&, const TypeInfo&);
};

// src: PC_PDB_2019 0x142083650
bool VM::CheckObject(const Value& v) {
    // Q14: Keep one result for both paths.
    bool ok = true;
    if (v.IsNullOrUndefined()) {
        ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
        ok = false;
    }
    return ok;
}
}}}
}   // namespace f4m_142083650

// @f4 0x142083ff0
namespace f4m_142083ff0 {
// src: PC_PDB_2019 0x142083ff0
// Scaleform HashSetBase<HashNode<MultinameHash<ClassTraits::Traits*>::Key, ClassTraits::Traits*>>::Clear: drops the namespaces and names
// of all used entries, marks them empty, frees the table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

struct ASStringHashFunctor
{
};

namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

namespace ClassTraits
{
class Traits;
}

namespace Instances
{
namespace fl
{
class Namespace : public RefCountBaseGC<328>
{
};
}
}

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

template <class T, int SID>
class MultinameHash
{
public:
    struct Key
    {
        struct HashFunctor
        {
        };

        ASString Name;
        SPtr<Instances::fl::Namespace> pNs;
    };
};
}
}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorDH
{
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    void Clear();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef GFx::AS3::MultinameHash<GFx::AS3::ClassTraits::Traits*, 329> BoolHash;
typedef HashNode<BoolHash::Key, GFx::AS3::ClassTraits::Traits*, BoolHash::Key::HashFunctor> SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorDH<SetC, 329> SetAllocator;
typedef HashsetCachedNodeEntry<SetC, SetHashF> SetEntry;

template <>
void HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::Clear()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_142083ff0
