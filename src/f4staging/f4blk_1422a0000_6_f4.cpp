// src/f4staging/f4blk_1422a0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1422a6170
namespace f4m_1422a6170 {
// src: PC_PDB_2019 0x1422a6170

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

extern "C" size_t FUN_142074ea0(const void* hf, const void* val);
extern "C" void FUN_1420c6890(void* val);

namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t flagsHi;
    uint64_t Bonus;
    uint64_t val0;
    uint64_t val1;

private:
    void ReleaseWeakRef();
public:

    __forceinline KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1f);
    }
    __forceinline bool IsWeakRef() const {
        return ((Flags >> 9) & 1) != 0;
    }

    __forceinline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    struct HashFunctor {
        __forceinline size_t operator()(const Value& v) const {
            return FUN_142074ea0(this, &v);
        }
    };
};
}}}

typedef Scaleform::GFx::AS3::Value AS3Val;
typedef Scaleform::HashNode<AS3Val, AS3Val, AS3Val::HashFunctor> NodeT;
typedef NodeT::NodeHashF HashFT;
typedef Scaleform::AllocatorLH<AS3Val, 2> AllocT;
typedef Scaleform::HashsetCachedNodeEntry<NodeT, HashFT> EntryT;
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
                newHash.add<NodeT>(pheapAddr, e->Value, HashFT()(e->Value));
                e->Free();
            }
        }
        AllocT::Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace f4m_1422a6170

// @f4 0x1422a6470
namespace f4m_1422a6470 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }   // 0x1420c65c0 where not inlined

    const char*      pData;      // guessed names: Scaleform ASStringNode
    class ASStringManager* pManager;
    ASStringNode*    pLower;
    int              RefCount;   // at 0x18
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr, unsigned __int64 length);
    ASStringNode* CreateStringNode(const wchar_t* pwstr, __int64 length);
};

class ASConstString
{
public:
    explicit ASConstString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASConstString() { pNode->Release(); }

    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode) {}

    // 0x142071a30 where not inlined.
    void operator=(const ASString& src)
    {
        ASStringNode* pnode = src.pNode;
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
};

namespace AS3 {

// Guessed: the AS3 string manager holds the built-in string nodes, then the GFx string manager.
class StringManager
{
public:
    ASStringManager& GetStringManager() const { return *pStringManager; }

    ASStringNode*    Builtins[65];
    ASStringManager* pStringManager;   // at 0x208
};

// Reduced layouts: only the fields this function reads.
class VM
{
public:
    StringManager& GetStringManager() const { return *pStringManagerRef; }

    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned __int64 uiUnknown08;   // meaning unknown
    StringManager*   pStringManagerRef;   // guessed name, at 0x10
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
    unsigned __int64 uiUnknown40;
    unsigned __int64 uiUnknown48;
    unsigned __int64 uiUnknown50;
    unsigned __int64 uiUnknown58;
    unsigned __int64 uiUnknown60;
    unsigned __int64 uiUnknown68;
    unsigned __int64 uiUnknown70;
    unsigned __int64 uiUnknown78;
    VM*              pVM;   // guessed name, at 0x80
};

namespace Instances {
namespace fl {

class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    unsigned __int64 uiUnknown00;   // meaning unknown (vtable, GC links)
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    Traits*          pTraits;   // guessed name, at 0x28
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
};

}

namespace fl_utils {

template <class T>
class ArrayLH_POD
{
public:
    T*               Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

class ByteArray : public fl::Object
{
public:
    void toString(ASString& result);

    unsigned int  Encoding : 3;
    unsigned int  Endian : 2;
    unsigned long Position;
    unsigned long Length;
    ArrayLH_POD<unsigned char> Data;   // at 0x50
};

}
}
}
}
}

// src: PC_PDB_2019 0x1422a6470
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::toString(Scaleform::GFx::ASString& result)
{
    const unsigned char* pdata = Data.Data;
    unsigned __int64 size = Data.Size;

    if (size > 1)
    {
        // UTF-16 byte order mark, big endian.
        if (pdata[0] == 0xFE && pdata[1] == 0xFF)
        {
            result = ASString(GetVM().GetStringManager().GetStringManager().CreateStringNode(
                reinterpret_cast<const wchar_t*>(pdata + 2), static_cast<__int64>((size - 2) / 2)));
            return;
        }
        // UTF-16 byte order mark, little endian.
        if (pdata[0] == 0xFF && pdata[1] == 0xFE)
        {
            result = ASString(GetVM().GetStringManager().GetStringManager().CreateStringNode(
                reinterpret_cast<const wchar_t*>(pdata + 2), static_cast<__int64>((size - 2) / 2)));
            return;
        }
        // UTF-8 byte order mark.
        if (size > 2 && pdata[0] == 0xEF && pdata[1] == 0xBB && pdata[2] == 0xBF)
        {
            result = ASString(GetVM().GetStringManager().GetStringManager().CreateStringNode(
                reinterpret_cast<const char*>(pdata + 3), size - 3));
            return;
        }
    }
    result = ASString(GetVM().GetStringManager().GetStringManager().CreateStringNode(
        reinterpret_cast<const char*>(pdata), size));
}
}   // namespace f4m_1422a6470

// @f4 0x1422a66e0
namespace f4m_1422a66e0 {
// src: PC_PDB_2019 0x1422a66e0

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    unsigned long m_pad[6];   // 24 bytes -> refcount at +0x18
    unsigned long m_refcount;
    void ReleaseNode();
    void Release()
    {
        if (--m_refcount == 0)
            ReleaseNode();
    }
};

namespace AS3
{
class VM
{
public:
    enum ErrorID { E_SecurityError = 0x7d6 };
    class Error
    {
    public:
        void* m_vfptr;
        ASStringNode* m_node;
        Error(ErrorID id, VM& vm);
        ~Error() throw() { m_node->Release(); }
    };
    void ThrowSecurityError(Error const& error);
};

class Value
{
public:
    unsigned long Flags;
    unsigned long Bonus;
    unsigned long long value;
};

namespace Instances
{
namespace fl_utils
{
class ByteArray
{
    char m_pad0[0x28];
    void* m_pVMHolder;
    char m_pad1[0x14];
public:
    unsigned long Position;
    unsigned long Length;
    unsigned char* Data;   // +0x50

    void writeBytes(Value const& result, ByteArray* bytes, unsigned long offset, unsigned long length);
protected:
    void Write(void const* src, unsigned long len);
};
}
}
}
}
}

using namespace Scaleform::GFx::AS3;
using Scaleform::GFx::AS3::Instances::fl_utils::ByteArray;

void ByteArray::writeBytes(Value const& result, ByteArray* bytes,
                           unsigned long offset, unsigned long length)
{
    if (!bytes)
        return;
    unsigned long len = bytes->Length;
    unsigned long pos = offset;
    if (len < pos)
        pos = len;
    unsigned long count = length;
    if (count == 0)
        count = len - pos;
    unsigned long remaining = len - pos;
    if (count > remaining)
    {
        void** holder = &m_pVMHolder;
        VM* vm = *(VM**)((char*)*holder + 0x80);
        vm->ThrowSecurityError(VM::Error(VM::E_SecurityError, *vm));
        return;
    }
    if (count == 0)
        return;
    Write(bytes->Data + pos, count);
}
}   // namespace f4m_1422a66e0

// @f4 0x1422a67b0
namespace f4m_1422a67b0 {
struct Child_1422a6320;
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct Resource_1422a67b0;
struct RefObj_1422a67b0;
struct TaggedObject_1422a67b0;
struct Provider_1422a67b0;
struct DispatchOwner_1422a67b0;
struct Arena_1422a67b0;
struct SimpleGuard_1422a67b0;
struct TaggedPtrHolder_1422a67b0;
void FUN_1421aca00(RefObject_1422a5590*);
void FUN_14210ec90(Child_1422a6320*);
void FUN_14210ead0(Arena_1422a67b0* arena);
void FUN_14235e830(Arena_1422a67b0* arena);
void* FUN_14205fb80(FindResult_1422a5590*,uint32_t,void*);
void FUN_1420d8800(Resource_1422a67b0* resource, void* result);
void FUN_1420d83f0(void*,void*);
void* FUN_142122d60(TaggedPtrHolder_1422a67b0* out, void* base, uint32_t count);
bool FUN_14235ec70(Arena_1422a67b0* arena, void* result, uint32_t first, uint32_t second);

extern void* DAT_146577eb0;

struct RefObj_1422a67b0
{
    uint32_t unk00;                 
    uint32_t unk04;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint32_t unk10;                 
    uint32_t unk14;                 
    uint32_t refCount;              
};

struct SimpleGuard_1422a67b0
{
    void* unk00;                    
    RefObj_1422a67b0* unk08;        

    ~SimpleGuard_1422a67b0()
    {
        RefObj_1422a67b0* obj = unk08;
        if (--obj->refCount == 0)
            FUN_1421aca00((RefObject_1422a5590*)obj);
    }
};

struct TaggedObject_1422a67b0
{
    void* unk00;                    
    long refCount;                  
};

struct DispatchTable_1422a67b0
{
    void* unk00;                    
    void* unk08;                    
    void* unk10;                    
    void* unk18;                    
    void* unk20;                    
    void* unk28;                    
    void* unk30;                    
    void* unk38;                    
    void* unk40;                    
    void* unk48;                    
    void* unk50;                    
    void* unk58;                    
    void (*unk60)(DispatchOwner_1422a67b0* self, TaggedObject_1422a67b0* obj); 
};

struct DispatchOwner_1422a67b0
{
    DispatchTable_1422a67b0* unk00; 
};

struct ProviderTable_1422a67b0
{
    void* unk00;                    
    void* unk08;                    
    void* unk10;                    
    void* unk18;                    
    void* unk20;                    
    void* unk28;                    
    void* unk30;                    
    void* unk38;                    
    void* unk40;                    
    uint32_t (*unk48)(Provider_1422a67b0* self, void* arg, uint32_t value); 
};

struct Provider_1422a67b0
{
    ProviderTable_1422a67b0* unk00; 
};

struct Arena_1422a67b0
{
    void* unk00;                    
    void* unk08;                    
    Provider_1422a67b0* unk10;      

    ~Arena_1422a67b0()
    {
        Provider_1422a67b0* provider = unk10;
        if (provider)
            FUN_14210ec90((Child_1422a6320*)provider);
        FUN_14210ead0(this);
    }
};

struct TaggedPtrHolder_1422a67b0
{
    uintptr_t unk00;                
};

struct Holder_1422a67b0
{
    void* unk00;                    
    void* unk08;                    
    void* unk10;                    
    void* unk18;                    
    void* unk20;                    
    void* unk28;                    
    void* unk30;                    
    void* unk38;                    
    void* unk40;                    
    void* unk48;                    
    void* unk50;                    
    void* unk58;                    
    void* unk60;                    
    void* unk68;                    
    void* unk70;                    
    void* unk78;                    
    Resource_1422a67b0* unk80;      
};

struct ContextContent_1422a67b0
{
    void* unk00;                    
    uint8_t* unk08;                 
    void* unk10;                    
    void* unk18;                    
    uint32_t unk20;                 
};

struct Self_1422a67b0
{
    void* unk00;                    
    void* unk08;                    
    void* unk10;                    
    void* unk18;                    
    void* unk20;                    
    Holder_1422a67b0* unk28;        
    void* unk30;                    
    void* unk38;                    
    void* unk40;                    
    uint32_t unk48;                 
    uint32_t unk4c;                 
    void* unk50;                    
};

void FUN_1422a67b0(Self_1422a67b0* self, void* unused, ContextContent_1422a67b0** context)
{
    Holder_1422a67b0* holder = self->unk28;
    ContextContent_1422a67b0* content = *context;
    Resource_1422a67b0* resource = holder->unk80;
    uint8_t* tail = content->unk08;

    if ((uint8_t*)content == tail + 0x68)
    {
        SimpleGuard_1422a67b0 guard;
        void* result = FUN_14205fb80((FindResult_1422a5590*)&guard, 0x5e3, (void*)resource);
        FUN_1420d8800(resource, result);
    }
    else
    {
        Arena_1422a67b0 arena;
        FUN_14235e830(&arena);

        ContextContent_1422a67b0* current = *context;
        uint32_t count = current->unk20;
        void* base = current->unk00;
        TaggedPtrHolder_1422a67b0 tag;
        void* result = FUN_142122d60(&tag, base, count);
        bool ok = FUN_14235ec70(&arena, result, 0xb, 0x1b6);

        TaggedObject_1422a67b0* released = (TaggedObject_1422a67b0*)(tag.unk00 & ~(uintptr_t)3);
        if (_InterlockedDecrement(&released->refCount) == 0)
        {
            DispatchOwner_1422a67b0* owner = (*reinterpret_cast<DispatchOwner_1422a67b0**>(&DAT_146577eb0));
            owner->unk00->unk60(owner, released);
        }

        if (!ok || arena.unk10->unk00->unk48(arena.unk10, self->unk50, self->unk48) != self->unk48)
        {
            SimpleGuard_1422a67b0 guard;
            void* errorResult = FUN_14205fb80((FindResult_1422a5590*)&guard, 0x5dd, (void*)resource);
            FUN_1420d83f0((void*)resource, errorResult);
        }
    }
}
}   // namespace f4m_1422a67b0

// @f4 0x1422a6bc0
namespace f4m_1422a6bc0 {
namespace Scaleform { namespace GFx {
class ASStringNode { public: void Release() { if (--RefCount == 0) ReleaseNode(); } void ReleaseNode(); uint8_t pad[0x18]; int RefCount; };
class ASString {
public:
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};
namespace AS3 {
class Value;
class VM {
public:
    enum ErrorID { eNotImplementedYet = 1001 };
    class Error {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void FUN_1420d83f0(const Error& e);   // ThrowError
};
class Traits { public: uint8_t pad[0x80]; VM* pVM; };
namespace Instances { namespace fl_utils {
class ByteArray {
public:
    virtual ~ByteArray();
    VM& GetVM() const { return *pTraits->pVM; }
    void writeObject(const Value& result, const Value& value);
    uint64_t unk08, unk10, unk18, unk20;
    Traits* pTraits;   // 28
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422a6bc0
void Instances::fl_utils::ByteArray::writeObject(const Value&, const Value&) {
    VM& vm = GetVM();
    vm.FUN_1420d83f0(VM::Error(VM::eNotImplementedYet, vm));
}
}   // namespace f4m_1422a6bc0

// @f4 0x1422a6d80
namespace f4m_1422a6d80 {
// src: PC_PDB_2019 0x1422a6d80
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    const char* pData;        // +0x00
    void* pManager;           // +0x08
    ASStringNode* pNextAlloc; // +0x10
    int RefCount;             // +0x18
    unsigned int HashFlags;   // +0x1c
    unsigned int Size;        // +0x20
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    const char* ToCStr() const { return pNode->pData; }
    unsigned int GetSize() const { return pNode->Size; }
    ASStringNode* pNode;
};

class ASStringManager
{
public:
    char pad[0x40];
    ASStringNode EmptyStringNode; // +0x40
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class Value
{
public:
    enum KindType { kUndefined = 0, kClass = 10, kObject = 12, kVTableInd = 15 };
    KindType GetKind() const { return (KindType)(Flags & 0x1f); }
    bool IsNullOrUndefined() const
    {
        KindType k = GetKind();
        if (k == kUndefined)
            return true;
        return ((k >= kObject && k <= kVTableInd) || k == kClass) && pObject == 0;
    }
    CheckResult Convert2String(ASString& result) const;
    unsigned long Flags;      // +0x00
    void* Bonus;              // +0x08
    void* pObject;            // +0x10
    void* pad18;
};

class StringManager
{
public:
    __forceinline ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }
    char pad[0x208];
    ASStringManager* pStringManager; // +0x208
};

class VM
{
public:
    enum ErrorID { eNullArgumentError = 1507 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
    StringManager& GetStringManager() const { return *pStringManager; }
    char pad[0x10];
    StringManager* pStringManager; // +0x10
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM; // +0x80
};

namespace Instances { namespace fl_utils {

class ByteArray
{
public:
    void writeUTFBytes(const Value& result, const Value& value);
protected:
    void Write(const void* src, unsigned long size);
public:
    VM& GetVM() const { return *pTraits->pVM; }
    char pad[0x28];
    Traits* pTraits; // +0x28
};

void ByteArray::writeUTFBytes(const Value& result, const Value& value)
{
    if (value.IsNullOrUndefined())
    {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eNullArgumentError, vm));
        return;
    }
    ASString str = GetVM().GetStringManager().CreateEmptyString();
    if (value.Convert2String(str))
        Write(str.ToCStr(), str.GetSize());
}

} }

} } }
}   // namespace f4m_1422a6d80

// @f4 0x1422a6ea0
namespace f4m_1422a6ea0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void FUN_142081560(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.FUN_142081560(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_system { 
class ApplicationDomain : public AS3::Instances::fl::Object
{
};
}}

namespace Classes { namespace fl_system { 
class ApplicationDomain : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::ApplicationDomain::*DAT_146580fe0)(SPtr<Instances::fl_system::ApplicationDomain>& result);

// src: PC_PDB_2019 0x1422a6ea0
template <>
void ThunkFunc0<Classes::fl_system::ApplicationDomain, 0, SPtr<Instances::fl_system::ApplicationDomain> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Classes::fl_system::ApplicationDomain* obj = static_cast<Classes::fl_system::ApplicationDomain*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_system::ApplicationDomain> args(vm, result);
    (obj->*DAT_146580fe0)(args.r);
}
}   // namespace f4m_1422a6ea0

// @f4 0x1422a6f50
namespace f4m_1422a6f50 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void FUN_142081560(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.FUN_142081560(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_system { 
class SecurityDomain : public AS3::Instances::fl::Object
{
};
}}

namespace Classes { namespace fl_system { 
class SecurityDomain : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::SecurityDomain::*DAT_146581200)(SPtr<Instances::fl_system::SecurityDomain>& result);

// src: PC_PDB_2019 0x1422a6f50
template <>
void ThunkFunc0<Classes::fl_system::SecurityDomain, 0, SPtr<Instances::fl_system::SecurityDomain> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Classes::fl_system::SecurityDomain* obj = static_cast<Classes::fl_system::SecurityDomain*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_system::SecurityDomain> args(vm, result);
    (obj->*DAT_146581200)(args.r);
}
}   // namespace f4m_1422a6f50
