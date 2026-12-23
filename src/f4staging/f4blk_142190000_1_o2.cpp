// src/f4staging/f4blk_142190000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142191100
namespace f4m_142191100 {
extern "C" int32_t DAT_14657ddf8;
extern "C" void (*DAT_14657ddf0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_142191100(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657ddf0(DAT_14657ddf8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142191100

// @f4 0x142191120
namespace f4m_142191120 {
extern "C" int32_t DAT_14657de48;
extern "C" void (*DAT_14657de40)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_142191120(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657de40(DAT_14657de48 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142191120

// @f4 0x1421913f0
namespace f4m_1421913f0 {
extern "C" int32_t DAT_14657dd58;
extern "C" void (*DAT_14657dd50)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1421913f0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657dd50(DAT_14657dd58 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1421913f0

// @f4 0x142191410
namespace f4m_142191410 {
extern "C" int32_t DAT_14657dfa8;
extern "C" void (*DAT_14657dfa0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_142191410(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657dfa0(DAT_14657dfa8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142191410

// @f4 0x142191430
namespace f4m_142191430 {
extern "C" int32_t DAT_14657e098;
extern "C" void (*DAT_14657e090)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_142191430(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657e090(DAT_14657e098 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142191430

// @f4 0x142191450
namespace f4m_142191450 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
inline void addRef(const Value* value);

class Value {
public:
    unsigned long Flags;
    unsigned char gap[4];
    unsigned long long Bonus;
    union {
        unsigned long long words[2];
        unsigned char bytes[16];
    } value;

    Value() {}
    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value.words[0] = other.value.words[0];
        value.words[1] = other.value.words[1];
        addRef(&other);
    }
    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        addRef(&other);
        return *this;
    }
};

extern "C" void FUN_14207dae0(const Value* value);
extern "C" void FUN_14207db50(const Value* value);
extern "C" void FUN_1420c6890(Value* value);
extern "C" void FUN_1420c6b30(Value* value);
extern "C" const Value& FUN_1420ae1d0();

inline void addRef(const Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            FUN_14207db50(value);
        else
            FUN_14207dae0(value);
    }
}

inline void releaseValue(Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            FUN_1420c6b30(value);
        else
            FUN_1420c6890(value);
    }
}

struct ThunkInfo {
    unsigned char reserved[48];
};

struct VM {
    unsigned char reserved[0xa8];
    bool HandleException;
};

extern "C" int DAT_14657e108;
extern "C" void (*DAT_14657e100)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142191450
void FUN_142191450(Scaleform::GFx::AS3::ThunkInfo const& ti,
                   Scaleform::GFx::AS3::VM& vm,
                   Scaleform::GFx::AS3::Value const& obj,
                   Scaleform::GFx::AS3::Value& result,
                   unsigned int argc,
                   Scaleform::GFx::AS3::Value const* argv)
{
    using namespace Scaleform::GFx::AS3;

    (void)ti;
    void* objValue = reinterpret_cast<void*>(obj.value.words[0]);

    Value firstValue = FUN_1420ae1d0();
    Value undefinedValue = FUN_1420ae1d0();

    Value def_ags[2];
    def_ags[0] = undefinedValue;
    def_ags[1] = firstValue;

    releaseValue(&undefinedValue);
    releaseValue(&firstValue);

    const Value* arg1 = (argc > 0) ? argv : &def_ags[0];
    const Value* arg2 = (argc > 1) ? argv + 1 : &def_ags[1];

    if (!vm.HandleException)
        DAT_14657e100((unsigned char*)objValue + DAT_14657e108, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace f4m_142191450

// @f4 0x142191660
namespace f4m_142191660 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
inline void addRef(const Value* value);

class Value {
public:
    unsigned long Flags;
    unsigned char gap[4];
    unsigned long long Bonus;
    union {
        unsigned long long words[2];
        unsigned char bytes[16];
    } value;

    Value() {}
    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value.words[0] = other.value.words[0];
        value.words[1] = other.value.words[1];
        addRef(&other);
    }
    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        addRef(&other);
        return *this;
    }
};

extern "C" void FUN_14207dae0(const Value* value);
extern "C" void FUN_14207db50(const Value* value);
extern "C" void FUN_1420c6890(Value* value);
extern "C" void FUN_1420c6b30(Value* value);
extern "C" const Value& FUN_1420ae1d0();

inline void addRef(const Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            FUN_14207db50(value);
        else
            FUN_14207dae0(value);
    }
}

inline void releaseValue(Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            FUN_1420c6b30(value);
        else
            FUN_1420c6890(value);
    }
}

struct ThunkInfo {
    unsigned char reserved[48];
};

struct VM {
    unsigned char reserved[0xa8];
    bool HandleException;
};

extern "C" int DAT_14657e118;
extern "C" void (*DAT_14657e110)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142191660
void FUN_142191660(Scaleform::GFx::AS3::ThunkInfo const& ti,
                   Scaleform::GFx::AS3::VM& vm,
                   Scaleform::GFx::AS3::Value const& obj,
                   Scaleform::GFx::AS3::Value& result,
                   unsigned int argc,
                   Scaleform::GFx::AS3::Value const* argv)
{
    using namespace Scaleform::GFx::AS3;

    (void)ti;
    void* objValue = reinterpret_cast<void*>(obj.value.words[0]);

    Value firstValue = FUN_1420ae1d0();
    Value undefinedValue = FUN_1420ae1d0();

    Value def_ags[2];
    def_ags[0] = undefinedValue;
    def_ags[1] = firstValue;

    releaseValue(&undefinedValue);
    releaseValue(&firstValue);

    const Value* arg1 = (argc > 0) ? argv : &def_ags[0];
    const Value* arg2 = (argc > 1) ? argv + 1 : &def_ags[1];

    if (!vm.HandleException)
        DAT_14657e110((unsigned char*)objValue + DAT_14657e118, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace f4m_142191660

// @f4 0x142191870
namespace f4m_142191870 {
extern "C" int32_t DAT_14657e138;
extern "C" void (*DAT_14657e130)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_142191870(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657e130(DAT_14657e138 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142191870

// @f4 0x142191b40
namespace f4m_142191b40 {
extern "C" int32_t DAT_14657e028;
extern "C" void (*DAT_14657e020)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_142191b40(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657e020(DAT_14657e028 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142191b40

// @f4 0x142191b60
namespace f4m_142191b60 {
extern "C" int32_t DAT_14657e038;
extern "C" void (*DAT_14657e030)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_142191b60(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657e030(DAT_14657e038 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142191b60

// @f4 0x142191b80
namespace f4m_142191b80 {
struct Result_142191b80
{
    uint64_t unk00;
    uint64_t value;
};

Result_142191b80* FUN_14215dc20(void* a, void* b);

bool FUN_142191b80(void* a, void* b, uint64_t* out)
{
    Result_142191b80* result = FUN_14215dc20(a, b);
    if (result)
    {
        if (out)
            *out = result->value;
        return true;
    }
    return false;
}
}   // namespace f4m_142191b80

// @f4 0x142191bb0
namespace f4m_142191bb0 {
namespace Scaleform {

template <class T, int SID>
struct AllocatorLH {};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    template <class K>
    const C* GetAlt(const K& key) const;

    void* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
};

template <class C, class U, class HashF, class Allocator, class NodeType, class SetEntry, class Container>
class Hash {
public:
    const U* Get(const C& key) const;

    Container mHash;
};

// src: Scaleform GFx (Kernel/SF_Hash.h)
template <class C, class U, class HashF, class Allocator, class NodeType, class SetEntry, class Container>
const U* Hash<C, U, HashF, Allocator, NodeType, SetEntry, Container>::Get(const C& key) const {
    const NodeType* p = mHash.GetAlt(key);
    if (p)
        return &p->Second;
    return 0;
}

class ASString {
public:
    void* pNode;
};

namespace GFx {
namespace AS3 {

class Value {
public:
    uint32_t Flags;
    void* Bonus;
    void* value;
};

class Object {
public:
    struct DynAttrsKey {
        struct HashFunctor {};

        unsigned long Flags;
        ASString Name;
    };
};

}  // namespace AS3
}  // namespace GFx

typedef GFx::AS3::Object::DynAttrsKey DynKey;
typedef GFx::AS3::Value AS3Value;
typedef HashNode<DynKey, AS3Value, DynKey::HashFunctor> DynNode;
typedef AllocatorLH<DynKey, 2> DynAlloc;
typedef HashsetCachedNodeEntry<DynNode, DynNode::NodeHashF> DynEntry;
typedef HashSet<DynNode, DynNode::NodeHashF, DynNode::NodeAltHashF, DynAlloc, DynEntry> DynSet;

// src: PC_PDB_2019 0x142191bb0
template class Hash<DynKey, AS3Value, DynKey::HashFunctor, DynAlloc, DynNode, DynEntry, DynSet>;

}  // namespace Scaleform
}   // namespace f4m_142191bb0

// @f4 0x142191bd0
namespace f4m_142191bd0 {
extern uint64_t FUN_142161fd0(void);

int64_t FUN_142191bd0(int64_t *argument1)
{
  int64_t value1;

  value1 = FUN_142161fd0();
  if ((value1 < 0) || (value1 = value1 * 0x38 + *argument1 + 0x20, value1 == 0)) {
    return 0;
  }
  return value1 + 8;
}
}   // namespace f4m_142191bd0

// @f4 0x142191c10
namespace f4m_142191c10 {
namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    Value& operator=(const Value& o) { Assign(o); return *this; }
    void Assign(const Value& o);
    uint32_t Flags;
    uint64_t Bonus;
    uint64_t V1, V2;
};
}}
template <class C> class FixedSizeHash {};
template <class C, int SID> struct AllocatorDH {};
template <class C, class U, class HashF>
struct HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};
    C First;    // 00
    U Second;   // 08
};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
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
    Entry& E(intptr_t index) const { return reinterpret_cast<Entry*>(pTable + 1)[index]; }
    template <class K>
    const C* GetAlt(const K& key) const {
        intptr_t index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template <class K> intptr_t findIndexAlt(const K& key) const;
    TableType* pTable;
};
template <class C, class HashF, class AltHashF, int SID, class Entry>
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> {
};
template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry, class Container>
class Hash {
public:
    bool Get(const C& key, U* pvalue) const;
    Container mHash;
};
}

using namespace Scaleform;
using Scaleform::GFx::AS3::Value;
typedef HashNode<uint64_t, Value, FixedSizeHash<uint64_t> > ValueNode;
typedef HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> ValueEntry;
typedef HashSetDH<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF, 2, ValueEntry> ValueSet;
typedef Hash<uint64_t, Value, FixedSizeHash<uint64_t>, AllocatorDH<uint64_t, 2>, ValueNode, ValueEntry, ValueSet> ValueHash;

// src: PC_PDB_2019 0x142191c10
template <>
bool ValueHash::Get(const uint64_t& key, Value* pvalue) const {
    const ValueNode* p = mHash.GetAlt(key);
    if (p) {
        if (pvalue)
            *pvalue = p->Second;
        return true;
    }
    return false;
}
}   // namespace f4m_142191c10

// @f4 0x142191c90
namespace f4m_142191c90 {
// Empty stub: returns immediately without touching any state.
void FUN_142191c90() {
}
}   // namespace f4m_142191c90

// @f4 0x142191e90
namespace f4m_142191e90 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct CheckResult { bool Result; };

namespace Instances { namespace fl {

class XML {
public:
    CheckResult* GetChildIndex(unsigned char& out) const;
};

// src: PC_PDB_2019 0x142191e90
CheckResult* XML::GetChildIndex(unsigned char& out) const {
    out = 0;
    return (CheckResult*)&out;
}

}}}}}
}   // namespace f4m_142191e90

// @f4 0x142191ea0
namespace f4m_142191ea0 {
struct Container_142191ea0
{
    uint8_t unk00[0x48];
    void* owner;                 
};

struct Owner_142191ea0
{
    uint8_t unk00[0x88];
    void** items;                
    uint64_t count;              
};

bool* FUN_142191ea0(Container_142191ea0* container, bool* result, uint64_t* index)
{
    Owner_142191ea0* owner = (Owner_142191ea0*)container->owner;
    if (owner != 0)
    {
        uint64_t count = owner->count;
        *index = 0;
        if (count != 0)
        {
            do
            {
                uint64_t i = *index;
                if (owner->items[i] == container)
                {
                    *result = true;
                    return result;
                }
                uint64_t next = i + 1;
                *index = next;
            } while (*index < count);
        }
    }
    *result = false;
    return result;
}
}   // namespace f4m_142191ea0

// @f4 0x142191ef0
namespace f4m_142191ef0 {
// Empty stub: returns immediately without touching any state.
void FUN_142191ef0() {
}
}   // namespace f4m_142191ef0

// @f4 0x142191f00
namespace f4m_142191f00 {
// Empty stub: returns immediately without touching any state.
void FUN_142191f00() {
}
}   // namespace f4m_142191f00

// @f4 0x142191f10
namespace f4m_142191f10 {
// vtable of the GetChildren child collector (not in the symbol map)
extern const void* const DAT_142ec2818[];

namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;

    // src: Scaleform SDK (ArrayLH<T>: data, size, capacity)
    template <class T>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Size; }
        T& operator[](UPInt i) { return Data[i]; }

        T* Data;        // 00
        UPInt Size;     // 08
        UPInt Policy;   // 10
    };

namespace GFx
{
namespace AS3
{
    // src: Scaleform SDK (CheckResult: a returned success flag)
    class CheckResult
    {
    public:
        CheckResult(bool v) : Result(v) {}
        operator bool() const { return Result; }

        bool Result;
    };

    // src: Scaleform SDK (AS3::SPtr<T>)
    template <class T>
    class SPtr
    {
    public:
        T& operator*() const { return *pObject; }

        T* pObject;
    };

    class Multiname;

    CheckResult GetVectorInd(const Multiname& prop_name, UInt32& ind);

namespace Instances
{
namespace fl
{
    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XML, reduced)
    class XML
    {
    public:
        virtual void GetChildren(class XMLList& list, const Multiname& prop_name);

        char XMLData[0x48];
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XMLList, reduced)
    class XMLList
    {
    public:
        void Apppend(XML& v);
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XMLElement, reduced)
    class XMLElement : public XML
    {
    public:
        // src: Scaleform SDK (XMLElement::CallBack: called for each matching child)
        class CallBack
        {
        public:
            CallBack(const void* const* vt) : vtable(vt) {}

            const void* const* vtable;
        };

        virtual void GetChildren(XMLList& list, const Multiname& prop_name);

        UInt32 ForEachChild(const Multiname& prop_name, CallBack& cb);

        char XMLElementData[0x38];
        ArrayLH<SPtr<XML> > Children;   // 88
    };

    // src: PC_PDB_2019 0x142191f10
    void XMLElement::GetChildren(XMLList& list, const Multiname& prop_name)
    {
        UInt32 ind;
        if (GetVectorInd(prop_name, ind))
        {
            if (ind <= Children.GetSize())
                list.Apppend(*Children[ind]);
        }
        else
        {
            // src: Scaleform SDK (appends every child that matches the name to the list)
            struct ChildCollector : public CallBack
            {
                ChildCollector(XMLElement& e, XMLList& l) : CallBack(DAT_142ec2818), Elem(e), List(l) {}

                XMLElement& Elem;
                XMLList& List;
            };

            ChildCollector cb(*this, list);
            ForEachChild(prop_name, cb);
        }
    }
}
}
}
}
}
}   // namespace f4m_142191f10

// @f4 0x142191fb0
namespace f4m_142191fb0 {
// src: PC_PDB_2019 0x142191fb0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, enum values, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (SFstrcmp)
    inline int SFstrcmp(const char* dest, const char* src)
    {
        return strcmp(dest, src);
    }

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, operator=, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        const ArrayBase& operator=(const ArrayBase& other);

        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members)
        struct ASStringNode
        {
            const char* pData;
            uint8_t unknown008[0x18];
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetBuffer, GetSize, IsEmpty)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* GetBuffer() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
        };

        // src: PDB 1.10.155 (base, operator==, operator!=)
        class ASString : public ASConstString
        {
        public:
            bool operator==(const char* str) const { return SFstrcmp(GetBuffer(), str) == 0; }
            bool operator!=(const ASString& other) const { return pNode != other.pNode; }
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (slots, layout)
            class Object
            {
            public:
                virtual void unknown000();
                virtual ~Object();
                virtual void unknown010();
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual void unknownVirtual040();
                virtual void unknown048();
                virtual void unknownVirtual050();
                virtual void unknown058();
                virtual void unknown060();
                virtual void unknown068();
                virtual void unknown070();
                virtual void unknown078();
                virtual void unknown080();
                virtual void unknown088();
                virtual void unknown090();
                virtual void unknown098();

                uint8_t unknown008[0x38];
            };

            class Instance : public Object
            {
            };

            template <class T> class SPtr;

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;

                    class Object : public Instance
                    {
                    };

                    // src: PDB 1.10.155 (Kind, slots, layout)
                    class XML : public Object
                    {
                    public:
                        enum Kind
                        {
                            kNone = 0,
                            kElement = 1,
                            kText = 2,
                            kComment = 3,
                            kInstruction = 4,
                            kAttr = 5
                        };

                        virtual void unknown0a0();
                        virtual void unknown0a8();
                        virtual void unknown0b0();
                        virtual void unknown0b8();
                        virtual void unknown0c0();
                        virtual void unknown0c8();
                        virtual Kind GetKind() const;
                        virtual void unknown0d8();
                        virtual void unknown0e0();
                        virtual void unknown0e8();
                        virtual const ASString& GetName() const;
                        virtual void unknown0f8();
                        virtual void unknown100();
                        virtual void unknown108();
                        virtual void unknown110();
                        virtual void unknown118();
                        virtual void GetChildren(XMLList& list, Kind k, const ASString* name);

                        uint8_t unknown040[0x10];
                    };

                    class XMLProcInstr : public XML
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator T*)
            template <>
            class SPtr<Instances::fl::XML>
            {
            public:
                operator Instances::fl::XML*() const { return pObject; }

                Instances::fl::XML* pObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, member, Apppend)
                    class XMLList : public Object
                    {
                    public:
                        void Apppend(XML& node);

                        uint8_t unknown040[0x18];
                        ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> List;
                    };

                    // src: PDB 1.10.155 (base, member, GetChildren)
                    class XMLElement : public XML
                    {
                    public:
                        virtual void GetChildren(XMLList& list, Kind k, const ASString* name);

                        uint8_t unknown050[0x38];
                        ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
                    };

                    void XMLElement::GetChildren(XMLList& list, Kind k, const ASString* name)
                    {
                        if (k == kNone)
                        {
                            list.List = Children;
                        }
                        else
                        {
                            bool all = !name || name->IsEmpty() || (*name == "*");

                            const unsigned __int64 count = Children.GetSize();
                            for (unsigned __int64 i = 0; i < count; ++i)
                            {
                                XML* child = Children[i];
                                const Kind childKind = child->GetKind();

                                if (childKind == k)
                                {
                                    if (childKind == kInstruction && name)
                                    {
                                        XMLProcInstr* instruction = static_cast<XMLProcInstr*>(child);

                                        if (!all && instruction->GetName() != *name)
                                        {
                                            continue;
                                        }
                                    }

                                    list.Apppend(*child);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142191fb0
