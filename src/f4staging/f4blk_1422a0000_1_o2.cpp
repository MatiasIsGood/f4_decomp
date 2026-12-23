// src/f4staging/f4blk_1422a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422a1020
namespace f4m_1422a1020 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class CheckResult
			{
			public:
				CheckResult(bool r) : Result(r) {}
				bool Result;
			};

			namespace Instances
			{
				namespace fl_utils
				{
					class ByteArray
					{
					public:
						CheckResult EOFError();

					protected:
						void ThrowEOFError();

					public:
						uint8_t unk00[0x44];
						uint32_t Position;  // 44
						uint8_t unk48[0x10];
						size_t Length;      // 58
					};

					// src: PC_PDB_2019 0x1422a1020
					CheckResult ByteArray::EOFError()
					{
						if (Position >= Length) {
							ThrowEOFError();
							return true;
						}
						return false;
					}
				}
			}
		}
	}
}
}   // namespace f4m_1422a1020

// @f4 0x1422a1050
namespace f4m_1422a1050 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class VM;

extern "C" void FUN_142098020(VM* self, Value const& func, Value const& _this, Value& result, unsigned int argc, Value const* argv, bool flag);
extern "C" void FUN_1420d7cb0(Value* self, Value& other);
extern "C" void FUN_1420c6b30(Value* self);
extern "C" void FUN_1420c6890(Value* self);

class Value {
public:
    int Flags;
    unsigned char _pad0[4];
    unsigned long long Bonus;
    unsigned char value[16];

    Value() : Flags(0), Bonus(0) {}
};

class VM {
public:
    void Execute(Value const& func, Value const& _this, Value& result, unsigned int argc, Value const* argv);
};

// src: PC_PDB_2019 0x1422a1050
void VM::Execute(Value const& func, Value const& _this, Value& result, unsigned int argc, Value const* argv)
{
    Value _result;
    FUN_142098020(this, func, _this, _result, argc, argv, false);
    FUN_1420d7cb0(&_result, result);
    if ((_result.Flags & 0x1f) > 9)
    {
        if (((unsigned char)((unsigned int)_result.Flags >> 9) & 1))
            FUN_1420c6b30(&_result);
        else
            FUN_1420c6890(&_result);
    }
}

} } }
}   // namespace f4m_1422a1050

// @f4 0x1422a14e0
namespace f4m_1422a14e0 {
// src: PC_PDB_2019 0x1422a14e0

namespace Scaleform {

namespace GFx { namespace AS3 {
class Value {
public:
    struct HashFunctor {
        char pad;
        unsigned __int64 operator()(const Value& key) const;
    };
};
} }

template <class T, int SID = 2>
struct AllocatorLH {};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};
};

template <class N, class HF>
class HashsetCachedNodeEntry {
public:
    __int64 NextInChain;
    unsigned __int64 Pad8;
    N Value;
};

template <
    class C,
    class U,
    class HashF,
    class Allocator,
    class Node,
    class Entry,
    class Container
>
class Hash;

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    typedef struct {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    } TableType;
    TableType* pTable;

    struct Iterator {
        HashSetBase* pContainer;
        __int64 Index;

        Iterator() : pContainer(0), Index(0) {}
        Iterator(HashSetBase* pcont, __int64 idx) : pContainer(pcont), Index(idx) {}
    };

    template <class, class, class, class, class, class, class>
    friend class Hash;

private:
    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
};

template <
    class C,
    class U,
    class HashF,
    class Allocator,
    class Node,
    class Entry,
    class Container
>
class Hash {
public:
    typedef typename Container::Iterator Iterator;
    Container mHash;

    Iterator Find(const C& key);
};

} // namespace Scaleform

extern "C" unsigned __int64 FUN_142074ea0(const void* hf, const Scaleform::GFx::AS3::Value& key);

inline unsigned __int64 Scaleform::GFx::AS3::Value::HashFunctor::operator()(const Scaleform::GFx::AS3::Value& key) const {
    return FUN_142074ea0(this, key);
}

template <
    class C,
    class U,
    class HashF,
    class Allocator,
    class Node,
    class Entry,
    class Container
>
typename Scaleform::Hash<C, U, HashF, Allocator, Node, Entry, Container>::Iterator
Scaleform::Hash<C, U, HashF, Allocator, Node, Entry, Container>::Find(const C& key)
{
    if (mHash.pTable)
    {
        __int64 index = mHash.findIndexCore(key, mHash.pTable->SizeMask & HashF()(key));
        if (index >= 0)
            return Iterator(&mHash, index);
    }
    return Iterator();
}

typedef Scaleform::GFx::AS3::Value Value_t;
typedef Value_t::HashFunctor HashFunctor_t;
typedef Scaleform::AllocatorLH<Value_t, 2> Allocator_t;
typedef Scaleform::HashNode<Value_t, Value_t, HashFunctor_t> Node_t;
typedef Node_t::NodeHashF NodeHashF_t;
typedef Node_t::NodeAltHashF NodeAltHashF_t;
typedef Scaleform::HashsetCachedNodeEntry<Node_t, NodeHashF_t> Entry_t;
typedef Scaleform::HashSet<Node_t, NodeHashF_t, NodeAltHashF_t, Allocator_t, Entry_t> Container_t;
typedef Scaleform::Hash<Value_t, Value_t, HashFunctor_t, Allocator_t, Node_t, Entry_t, Container_t> Hash_t;

template Hash_t::Iterator Hash_t::Find(const Value_t& key);
}   // namespace f4m_1422a14e0

// @f4 0x1422a1550
namespace f4m_1422a1550 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object;

namespace Instances {
namespace fl {
class Namespace;
}
}

class Multiname {
public:
    bool ContainsNamespace(const Instances::fl::Namespace& ns) const;
};

class Value {
public:
    uint32_t Flags;
    uint32_t Pad04;
    void* Bonus;
    uint64_t Data0;
    uint64_t Data1;

    Value() : Flags(0), Bonus(0) {}
    Value(Object* obj);
};

class PropRef {
public:
    union {
        const void* pSI;
        Value* pValue;
        Object* pObject;
    };
    uint64_t SlotIndex;
    Value This;

    PropRef() : pSI(0), SlotIndex(0), This() {}
    PropRef(Object* obj, Value* val)
        : pValue(reinterpret_cast<Value*>(reinterpret_cast<uintptr_t>(val) | 1))
        , This(obj)
    {
    }
};

struct DictionaryEntry {
    uint64_t NextCached;
    uint64_t CachedHash;
    Value First;
    Value Second;
};

struct DictionaryTable {
    uint64_t EntryCount;
    int64_t SizeMask;
    DictionaryEntry Entries[1];
};

struct DictionaryIterator {
    DictionaryTable** pHash;
    int64_t Index;
};

struct VM {
    uint64_t Pad00[53];
    Instances::fl::Namespace* PublicNamespace;

    const Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
};

struct Traits {
    uint64_t Pad00[16];
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

}
}
}

extern void FUN_1422a1680(const void* dict,
                          Scaleform::GFx::AS3::DictionaryIterator* outIt,
                          const Scaleform::GFx::AS3::Multiname& prop_name);
extern bool FUN_1420b5ec0(const Scaleform::GFx::AS3::Value* value);
extern void FUN_14229e8d0(Scaleform::GFx::AS3::DictionaryIterator* it,
                          Scaleform::GFx::AS3::Value* node);
extern void FUN_142065d50(Scaleform::GFx::AS3::Value* outValue,
                          Scaleform::GFx::AS3::Object* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

inline Value::Value(Object* obj)
{
    FUN_142065d50(this, obj);
}

namespace Instances {
namespace fl_utils {

class Dictionary {
public:
    uint64_t Pad08;
    uint64_t Pad10;
    uint64_t Pad18;
    uint64_t Pad20;
    Traits* pTraits;
    uint64_t Pad30;
    uint64_t Pad38;
    bool WeakKeys;

    const Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }

    virtual PropRef FindDynamicSlot(const Multiname& prop_name);
};

// src: PC_PDB_2019 0x1422a1550
PropRef Dictionary::FindDynamicSlot(const Multiname& prop_name)
{
    if (prop_name.ContainsNamespace(GetVM().GetPublicNamespace())) {
        DictionaryIterator it;
        FUN_1422a1680(this, &it, prop_name);

        DictionaryTable** pHash = it.pHash;
        if (pHash && *pHash) {
            int64_t index = it.Index;
            if (index <= (*pHash)->SizeMask) {
                if (!WeakKeys || FUN_1420b5ec0(&(*pHash)->Entries[index].First)) {
                    return PropRef(reinterpret_cast<Object*>(this),
                                   &(*pHash)->Entries[index].Second);
                }
                FUN_14229e8d0(&it, &(*pHash)->Entries[index].First);
            }
        }
    }

    return PropRef();
}

}
}
}
}
}
}   // namespace f4m_1422a1550

// @f4 0x1422a1650
namespace f4m_1422a1650 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
class SlotInfo;
class Multiname;
class Object;

class Traits {
public:
    uint8_t pad00[0x80];
    VM* pVM;
};

const SlotInfo* FindFixedSlot(VM& vm, const Traits& tr, const Multiname& name, unsigned __int64& index, Object* obj);

class Object {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;

    const SlotInfo* FindFixedSlot(const Multiname& name, unsigned __int64& index);
};

// src: PC_PDB_2019 0x1422a1650
const SlotInfo* Object::FindFixedSlot(const Multiname& name, unsigned __int64& index) {
    Traits* tr = pTraits;
    return Scaleform::GFx::AS3::FindFixedSlot(*tr->pVM, *tr, name, index, this);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422a1650

// @f4 0x1422a1ce0
namespace f4m_1422a1ce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    unsigned char m48; // +0x48
};

void FUN_14209d590(void*, void*, void*);
void FUN_1422a18f0(void*, int, void*, void*);

void FUN_1422a1ce0(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_14209d590(apArg1, apArg2, apArg3);
    FUN_1422a18f0(apArg2, apArg1->m40, &apArg1->m48, apArg3);
}
}   // namespace f4m_1422a1ce0
