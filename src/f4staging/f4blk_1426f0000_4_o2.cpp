// src/f4staging/f4blk_1426f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1426f4010
namespace f4m_1426f4010 {
struct BSFixedString {
    const char* data;

    bool operator==(const BSFixedString& other) const { return data == other.data; }
};

const char* FUN_141b41fe0(const BSFixedString* string);

// Script function interface; reference count at +8.
class IFunction {
public:
    virtual void* Destroy(uint32_t flags);
    virtual const BSFixedString& GetName();
    virtual const BSFixedString& GetObjectTypeName();
    virtual const BSFixedString& GetStateName();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Unk09();

    long refCount;
};

// Intrusive strong reference to a script function.
struct FunctionPointer {
    IFunction* object;

    void Reset()
    {
        if (object) {
            IFunction* old = object;
            object = 0;
            if (_InterlockedDecrement(&old->refCount) == 0)
                old->Destroy(1);
        }
    }
    FunctionPointer& operator=(const FunctionPointer& other)
    {
        IFunction* incoming = other.object;
        IFunction* old = object;
        if (incoming != old) {
            if (incoming)
                _InterlockedIncrement(&incoming->refCount);
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Destroy(1);
        }
        return *this;
    }
    FunctionPointer& FUN_1426fa2c0(IFunction* function);
    FunctionPointer& FUN_14054b200(const FunctionPointer& other);
};

struct FunctionNode {
    FunctionNode* next;
    IFunction* function;
};

// Named state: the low 9 bits count its functions, the rest is the offset of its function array.
struct StateInfo {
    void* unk00;
    uint32_t functionCount : 9;
    uint32_t functionOffset : 23;

    uint32_t GetFunctionCount() const { return functionCount; }
    void* GetFunctions() { return reinterpret_cast<uint8_t*>(this) + functionOffset; }
};

struct ObjectTypeInfo {
    uint8_t unk00[0x40];
    uint32_t linkState : 2;
    uint32_t unk40 : 30;
    uint8_t unk44[0xc];
    FunctionNode* pendingFunctions;

    FunctionPointer* FUN_1426fb3e0(const char* name);
    StateInfo* FUN_1426fb4b0(const char* name);
    FunctionPointer* FUN_1426f84f0(void* functions, uint32_t count, const char* name);
    bool FUN_1426f4010(const BSFixedString& stateName, const BSFixedString& functionName, FunctionPointer& function,
                       bool linkedOnly);
};

extern BSFixedString DAT_14671e608;

// Looks up a function by state and name, from the linked tables or from the functions still waiting to be linked.
bool ObjectTypeInfo::FUN_1426f4010(const BSFixedString& stateName, const BSFixedString& functionName,
                                   FunctionPointer& function, bool linkedOnly)
{
    bool result = false;
    function.Reset();
    uint32_t state = linkState;
    if (state == 3 || (!linkedOnly && state == 2)) {
        if (DAT_14671e608 == stateName) {
            FunctionPointer* found = FUN_1426fb3e0(FUN_141b41fe0(&functionName));
            if (found) {
                function = *found;
                result = true;
            }
        } else {
            StateInfo* info = FUN_1426fb4b0(FUN_141b41fe0(&stateName));
            if (info) {
                const char* name = FUN_141b41fe0(&functionName);
                void* functions = info->GetFunctions();
                uint32_t count = info->GetFunctionCount();
                FunctionPointer* found = FUN_1426f84f0(functions, count, name);
                if (found) {
                    function.FUN_14054b200(*found);
                    result = true;
                }
            }
        }
    } else if (state == 0 && !linkedOnly) {
        IFunction* match = 0;
        FunctionNode* node = pendingFunctions;
        while (node && !match) {
            IFunction* candidate = node->function;
            if (candidate && candidate->GetName() == functionName && !candidate->Unk09() &&
                candidate->GetStateName() == stateName)
                match = candidate;
            else
                node = node->next;
        }
        if (match) {
            function.FUN_1426fa2c0(match);
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_1426f4010

// @f4 0x1426f41e0
namespace f4m_1426f41e0 {
// A reference-counted game object.  Its vtable's first slot destroys the object
// and slot twelve reports its flags; the reference count follows the vtable
// pointer.  src: virtual calls at [vtable] and [vtable+0x60], lock dec at +8.
class RefItem
{
public:
    virtual void Release(int);
    virtual void unused01();
    virtual void unused02();
    virtual void unused03();
    virtual void unused04();
    virtual void unused05();
    virtual void unused06();
    virtual void unused07();
    virtual void unused08();
    virtual void unused09();
    virtual void unused10();
    virtual void unused11();
    virtual int GetFlags();

    volatile long refs; // +8
};

// The handle returned by the lookup: one object pointer.
struct ItemHandle
{
    RefItem* item;
};

extern bool FUN_1426f4010(void* owner, void* key1, void* key2, ItemHandle* out, bool exact);
extern int FUN_1426f3240(void* owner, void* key, bool exact);

// Looks up the item for the two keys and reports whether the flags of the item
// include the mask computed for the caller's key.  The handle holds a reference
// until the query is done.  src: FUN_1426f41e0
bool FUN_1426f41e0(void* owner, void* key1, void* key2, void* key3, bool exact)
{
    bool found = false;
    ItemHandle handle;
    handle.item = nullptr;
    FUN_1426f4010(owner, key1, key2, &handle, true);
    RefItem* item = handle.item;
    if (item)
    {
        int flags = item->GetFlags();
        if (flags)
            found = (flags & FUN_1426f3240(owner, key3, exact)) != 0;
        if (_InterlockedDecrement(&item->refs) == 0)
            handle.item->Release(1);
        found ^= (item == nullptr);
    }
    return found;
}
}   // namespace f4m_1426f41e0

// @f4 0x1426f4290
namespace f4m_1426f4290 {
struct Node_1426f4290
{
    char pad00[0x18];
    Node_1426f4290* next;       // 0x18
    char pad20[0x40 - 0x20];
    uint32_t flags;             // 0x40
};

uint32_t FUN_1426f4290(Node_1426f4290* node)
{
    uint32_t total = 0;
    while (node && (node->flags & 3) == 3)
    {
        total += (node->flags >> 8) & 0x3ff;
        node = node->next;
    }
    return total;
}
}   // namespace f4m_1426f4290

// @f4 0x1426f42d0
namespace f4m_1426f42d0 {
extern "C" {
void FUN_1426fc410(void* target, uint32_t count);
void FUN_1426f8e30(void* self, void* info, int start);
}

// A node in the intrusive chain; the second word is the link and the
// flagged header at +0x40 carries a ten-bit weight in bits 8..17.
struct ChainNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ChainNode* next;     // +0x18
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t flags;      // +0x40
};

struct ChainInfo {
    void* owner;         // +0x00
    int weight;          // +0x08
};

// Totals the valid weights of a chain and reports them to the two helpers.
void FUN_1426f42d0(ChainNode* self, void* target, bool includeSelf)
{
    int total = 0;
    int count;
    int start;
    if (includeSelf)
    {
        count = total;
        for (ChainNode* node = self; node != nullptr; node = node->next)
        {
            uint32_t bits = node->flags;
            if ((bits & 3u) != 3u)
                break;
            count += (int)((bits >> 8) & 0x3ffu);
        }
        start = total;
    }
    else
    {
        for (ChainNode* node = self->next; node != nullptr; node = node->next)
        {
            uint32_t bits = node->flags;
            if ((bits & 3u) != 3u)
                break;
            total += (int)((bits >> 8) & 0x3ffu);
        }
        uint32_t bits = self->flags;
        count = (int)((bits >> 8) & 0x3ffu);
        start = 1;
    }
    FUN_1426fc410((char*)target + 8, (uint32_t)count);
    ChainInfo info;
    info.owner = target;
    info.weight = total;
    FUN_1426f8e30(self, &info, start);
}
}   // namespace f4m_1426f42d0

// @f4 0x1426f43a0
namespace f4m_1426f43a0 {
// src: PC_PDB_2019 0x1426f43a0

class BSFixedString {
    const void* entry;
};

class BSScrapArrayAllocator {
public:
    void* unk00;
    void* pData;
    uint32_t capacity;
};

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T* elems() const { return static_cast<T*>(pData); }
};

enum ForEachResult { kStop, kContinue };

extern "C" {
    void FUN_141b10d00(void*);
    bool FUN_141b10d50(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor*, unsigned int, unsigned int);
    void FUN_141b10fc0(void*);
    void FUN_141b114b0(void*);
    void FUN_141b41e60(void*);
    unsigned int FUN_140035720(BSScrapArray<BSFixedString>*, const BSFixedString&);
    uint32_t FUN_1426f8d20(const void*, BSScrapArray<BSFixedString>*, unsigned int);
}

extern void* DAT_142c49db8;

namespace BSScript {

class ObjectTypeInfo {
public:
    void GetVariableNameArray(BSScrapArray<BSFixedString>& arOut) const;

private:
    struct VariableInfo {
        BSFixedString name;
        uint64_t type;
        uint32_t index;
    };

    struct MemberArrayBuilderFunctor {
        BSScrapArray<BSFixedString>* names;
        ForEachResult operator()(const VariableInfo& variable, size_t) const
        {
            FUN_140035720(names, variable.name);
            return kContinue;
        }
    };

    struct BitReader {
        const uint64_t* words;
        size_t bitOffset;
        size_t consumed;
    };

    size_t ReadVariableUserFlags(BitReader& reader, unsigned int requestedWidth) const
    {
        const size_t wordIndex = reader.consumed / 64;
        const size_t oldOffset = reader.bitOffset;
        uint64_t bits = reader.words[wordIndex] >> oldOffset;
        size_t nextOffset = oldOffset;
        if (requestedWidth < 32) {
            const size_t count = uiVariableUserFlagCount;
            nextOffset += count;
            reader.consumed += count;
        } else {
            nextOffset += 32;
            reader.consumed += 32;
        }
        if (nextOffset > 64) {
            bits |= reader.words[wordIndex + 1] << (64 - oldOffset);
        }
        reader.bitOffset = nextOffset % 64;
        return requestedWidth < 32 ? static_cast<uint32_t>(bits) & ((1u << requestedWidth) - 1) : static_cast<uint32_t>(bits);
    }

    void* vtable;
    uint32_t refCount;
    BSFixedString sName;
    const ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    struct {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;
};

void ObjectTypeInfo::GetVariableNameArray(BSScrapArray<BSFixedString>& arOut) const
{
    uint32_t total = 0;
    const ObjectTypeInfo* parent = this;
    while (parent) {
        if (parent->eLinkedValid != 3)
            break;
        total += parent->uiVariableCount;
        parent = parent->pParentTypeInfo;
    }

    BSScrapArray<BSFixedString> builder;
    builder.unk00 = 0;
    builder.pData = 0;
    builder.capacity = 0;
    FUN_141b10d00(&builder.size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&builder);
    FUN_141b10d50(&builder, &functor, total, 8);

    ForEachResult result = kContinue;
    if (eLinkedValid == 3) {
        if (pParentTypeInfo)
            result = static_cast<ForEachResult>(FUN_1426f8d20(pParentTypeInfo, &builder, 0));

        VariableInfo* variable = reinterpret_cast<VariableInfo*>(static_cast<BSFixedString*>(pData) + uiUserFlagCount);
        VariableInfo* end = variable + uiVariableCount;
        BitReader reader = {reinterpret_cast<const uint64_t*>(end), 0, 0};
        MemberArrayBuilderFunctor collector = {&builder};
        for (; variable != end && result == kContinue; ++variable) {
            const unsigned int flagCount = uiVariableUserFlagCount;
            size_t flags = 0;
            if (flagCount > 0)
                flags = ReadVariableUserFlags(reader, flagCount);
            result = collector(*variable, flags);
        }
    }

    uint32_t oldSize = arOut.size;
    arOut.size = builder.size;
    builder.size = oldSize;
    void* oldUnk = (&arOut.unk00)[0];
    arOut.unk00 = builder.unk00;
    builder.unk00 = oldUnk;
    void* oldData = arOut.pData;
    arOut.pData = builder.pData;
    builder.pData = oldData;
    uint32_t oldCapacity = arOut.capacity;
    arOut.capacity = builder.capacity;
    builder.capacity = oldCapacity;

    if (builder.pData) {
        BSFixedString* item = static_cast<BSFixedString*>(builder.pData);
        if (builder.size) {
            for (size_t i = builder.size; i; --i) {
                FUN_141b41e60(item);
                ++item;
            }
        }
        FUN_141b114b0(&builder);
        builder.size = 0;
    }
    FUN_141b10fc0(&builder.size);
}

}
}   // namespace f4m_1426f43a0

// @f4 0x1426f4590
namespace f4m_1426f4590 {
uint64_t FUN_1426f78d0(uint64_t, uint32_t);
uint64_t FUN_141b41ed0(uint64_t, uint64_t);

bool FUN_1426f4590(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult161 = FUN_1426f78d0(arg1, static_cast<uint32_t>(arg3));
    if (!(callResult161 == 0)) {
        FUN_141b41ed0(arg2, callResult161);
    }
    return callResult161 != 0;
}
}   // namespace f4m_1426f4590

// @f4 0x1426f48c0
namespace f4m_1426f48c0 {
void FUN_14054e110(void*, unsigned char, int);
void FUN_1426f74e0(void*, void*, int);

void FUN_1426f48c0(void* apArg1, void* apArg2, int apArg3)
{
    FUN_14054e110(apArg2, 1, apArg3);
    FUN_1426f74e0(apArg1, apArg2, apArg3);
}
}   // namespace f4m_1426f48c0

// @f4 0x1426f4950
namespace f4m_1426f4950 {
class BSFixedString;

namespace BSScript {

class ObjectTypeInfo {
public:
    // The link state kept in the low two bits of the flags.  src: reasoned name
    enum LinkValidState {
        kNotLinked = 0,
        kCurrentlyLinking = 1,
        kLinkedInvalid = 2,
        kLinkedValid = 3
    };

    bool PropertyGroupHasUserFlag(const BSFixedString& groupName, const BSFixedString& flagName, bool checkParent) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ObjectTypeInfo* parentTypeInfo;            // src: reasoned name
    uint64_t unk20;
    BSTArrayHeapAllocator propertyGroups;      // src: reasoned name
    BSTArrayBase propertyGroupCount;           // src: reasoned name
    uint32_t unk3C;
    uint32_t linkValid : 2;                    // src: reasoned name
    uint32_t unk40Bits : 30;
};

// Looks for the named property group and reads one of its user flags.  src: reasoned name
struct PropertyGroupUserFlagFunctor {
    bool& found;
    const BSFixedString& groupName;
    bool& result;
    const ObjectTypeInfo* typeInfo;
    const BSFixedString& flagName;
    bool& checkParent;
};

}  // namespace BSScript

// Walks the property groups with the functor; true when it went through all of them.
bool FUN_1426f87b0(const BSTArrayHeapAllocator* groups, BSScript::PropertyGroupUserFlagFunctor& functor);

namespace BSScript {

// src: PC_PDB_2019 0x1426f4950
bool ObjectTypeInfo::PropertyGroupHasUserFlag(const BSFixedString& groupName, const BSFixedString& flagName, bool checkParent) const
{
    bool result = false;
    const uint32_t state = linkValid;
    if (state == kLinkedValid || (!checkParent && state == kLinkedInvalid)) {
        bool found = false;
        PropertyGroupUserFlagFunctor functor = { found, groupName, result, this, flagName, checkParent };
        if (state == kLinkedValid) {
            FUN_1426f87b0(&propertyGroups, functor);
        }
        if (!found && parentTypeInfo) {
            result = parentTypeInfo->PropertyGroupHasUserFlag(groupName, flagName, checkParent);
        }
    }
    return result;
}

}  // namespace BSScript
}   // namespace f4m_1426f4950
