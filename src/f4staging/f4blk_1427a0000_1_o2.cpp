// src/f4staging/f4blk_1427a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1427a1130
namespace f4m_1427a1130 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash map kept on a scrap heap.  src: modding community (Buffout 4 PDB, name)
template <class K, class V>
class BSTScrapHashMap;

namespace BSScript {
namespace UnlinkedTypes {
// A script function before linking.  src: modding community (Buffout 4 PDB, name)
struct Function;
// A script object type before linking.  src: modding community (Buffout 4 PDB, name)
class Object;
}

namespace Internal {
// A script type after linking.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a flag at +0x224)
class LinkedType {
public:
    uint8_t pad000[0x224];
    bool flag224;
};
}

// Links the scripts that were loaded.  src: modding community (Buffout 4 PDB, name)
class LinkerProcessor {
public:
    // BSScript::LinkerProcessor::ConvertState  // src: modding community (Buffout 4 PDB)
    bool FUN_14279adf0(UnlinkedTypes::Object& object, BSFixedString& stateName, Internal::LinkedType& linked);
};
}

// A hash table: state names to their functions.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class StateTable {
public:
    struct Entry {
        BSFixedString key;
        BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function*>* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_5e79cd6789a791a08dcc9e1705dd2b3b_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1427a1130(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_5e79cd6789a791a08dcc9e1705dd2b3b_: converts each state, and clears the flag of the linked type when one fails (its type has no name in C++).
struct ConvertStates {
    BSContainer::ForEachResult operator()(BSFixedString& stateName, BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function*>*& functions)
    {
        if (!processor->FUN_14279adf0(object, stateName, linked)) {
            linked.flag224 = false;
        }
        return BSContainer::kContinue;
    }

    BSScript::LinkerProcessor* processor;
    BSScript::UnlinkedTypes::Object& object;
    BSScript::Internal::LinkedType& linked;
};

// Calls the functor on each used entry until it says to stop.
template <>
void StateTable::FUN_1427a1130<ConvertStates>(ConvertStates& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1427a1130

// @f4 0x1427a11e0
namespace f4m_1427a11e0 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int FUN_14279d610(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void FUN_1427a11e0(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = FUN_14279d610(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_1427a11e0

// @f4 0x1427a1280
namespace f4m_1427a1280 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int FUN_14279e660(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void FUN_1427a1280(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = FUN_14279e660(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_1427a1280

// @f4 0x1427a1320
namespace f4m_1427a1320 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int FUN_14279cd10(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void FUN_1427a1320(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = FUN_14279cd10(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_1427a1320

// @f4 0x1427a13c0
namespace f4m_1427a13c0 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int FUN_14279e3c0(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void FUN_1427a13c0(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = FUN_14279e3c0(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_1427a13c0

// @f4 0x1427a1460
namespace f4m_1427a1460 {
struct HashEntry_1408c2910_1427a1460 {
    uint64_t key;
    uint64_t value[2];
    HashEntry_1408c2910_1427a1460* next;
};

struct HashIterator_1408c2910_1427a1460 {
    typedef HashEntry_1408c2910_1427a1460 Entry;

    HashIterator_1408c2910_1427a1460(Entry* entries, uint32_t capacity) : current(0), end(0)
    {
        if (entries) {
            current = entries;
            end = entries + capacity;
            while (OnFreeSlot()) {
                ++current;
            }
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }

    HashIterator_1408c2910_1427a1460& operator++()
    {
        do {
            ++current;
        } while (current < end && !current->next);
        return *this;
    }

    bool operator!=(const Entry* other) const { return current != other; }

    Entry* current;
    Entry* end;
};

struct HashTable_1408c2910_1427a1460 {
    typedef HashEntry_1408c2910_1427a1460 Entry;
    typedef HashIterator_1408c2910_1427a1460 Iterator;

    Iterator begin() const { return Iterator(entries, capacity); }
    Entry* end() const
    {
        if (entries) {
            return entries + capacity;
        }
        return 0;
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    uint64_t unk18;
    Entry* entries;
};

int FUN_14279c7a0(void* visitor, HashEntry_1408c2910_1427a1460* entry, uint64_t* value);

// Hands every occupied entry to the visitor until it stops returning 1.
void FUN_1427a1460(HashTable_1408c2910_1427a1460* table, void* visitor)
{
    HashTable_1408c2910_1427a1460::Iterator it = table->begin();
    HashEntry_1408c2910_1427a1460* last = table->end();
    int result = 1;
    for (; it != last && result == 1; ++it) {
        result = FUN_14279c7a0(visitor, it.current, it.current->value);
    }
}
}   // namespace f4m_1427a1460

// @f4 0x1427a1510
namespace f4m_1427a1510 {
namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

namespace BSScript
{
    class IComplexType
    {
    public:
        virtual ~IComplexType();

    private:
        unsigned int uiRefCount;
    };

    class PropertyTypeInfo
    {
        __declspec(align(8)) unsigned char TypeData[64];
    };

    class LinkPropertyFunctor;

    class ObjectTypeInfo : public IComplexType
    {
    public:
        enum ParentTraversalOrder { kParentFirst, kThisTypeOnly, kParentLast };
        enum { kLinkedValid = 3 };

        struct PropertyInfo
        {
            BSFixedString sName;
            PropertyTypeInfo TypeInfo;
        };

        BSFixedString sName;
        ObjectTypeInfo* pParentTypeInfo;
        BSFixedString sDocString;
        struct PropertyGroupArray : BSTArrayHeapAllocator, BSTArrayBase {} kPropertyGroups;
        unsigned int eLinkedValid : 2;
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
        unsigned int uiVariableUserFlagCount : 6;
        unsigned int : 8;
        unsigned int uiInitialValueCount : 10;
        unsigned int uiPropertyCount : 10;
        unsigned int uiStaticFunctionCount : 9;
        unsigned int : 3;
        unsigned int uiEmptyStateMemberFunctionCount : 11;
        unsigned int uiNamedStateCount : 7;
        unsigned int uiInitialState : 7;
        void* pData;
    };
}

BSContainer::ForEachResult FUN_14279f2d0(BSScript::LinkPropertyFunctor& arFunctor,
    const BSFixedString& arName, const BSScript::PropertyTypeInfo& arTypeInfo);

// src: PC_PDB_2019 0x1427a1510
BSContainer::ForEachResult FUN_1427a1510(const BSScript::ObjectTypeInfo* apType,
    BSScript::LinkPropertyFunctor& arFunctor, BSScript::ObjectTypeInfo::ParentTraversalOrder aeTraverseParents)
{
    using namespace BSScript;
    using namespace BSContainer;

    ForEachResult result = kContinue;
    if (apType->eLinkedValid != ObjectTypeInfo::kLinkedValid)
        return result;

    if (aeTraverseParents == ObjectTypeInfo::kParentFirst && apType->pParentTypeInfo)
        result = FUN_1427a1510(apType->pParentTypeInfo, arFunctor, aeTraverseParents);

    // Variable and initial-value records occupy three words each. User flags occupy one.
    const size_t propertyOffset =
        (static_cast<size_t>(apType->uiVariableCount) + apType->uiInitialValueCount) * 3 + apType->uiUserFlagCount;
    const ObjectTypeInfo::PropertyInfo* entry = reinterpret_cast<const ObjectTypeInfo::PropertyInfo*>(
        static_cast<const uintptr_t*>(apType->pData) + propertyOffset);
    const ObjectTypeInfo::PropertyInfo* end = entry + apType->uiPropertyCount;
    for (; entry != end && result == kContinue; ++entry)
        result = FUN_14279f2d0(arFunctor, entry->sName, entry->TypeInfo);

    if (aeTraverseParents == ObjectTypeInfo::kParentLast && apType->pParentTypeInfo && result == kContinue)
    {
        // Q14: Keep the recursive return in its own scope.
        const ForEachResult parentResult = FUN_1427a1510(apType->pParentTypeInfo, arFunctor, aeTraverseParents);
        return parentResult;
    }

    return result;
}
}   // namespace f4m_1427a1510

// @f4 0x1427a1630
namespace f4m_1427a1630 {
struct Source_1427a1630
{
    void* value;                     
};

struct Node_1427a1630
{
    uint8_t unk00[0x18];             
    Node_1427a1630* pParentTypeInfo;          
    uint8_t unk20[0x20];             
    uint32_t unk40;                  
    uint32_t unk44;                  
    uint32_t unk48;                  
    uint8_t unk4c[0x04];             
    uint8_t* pData;                
};

extern uint8_t DAT_14671eb98;

int FUN_1427a1970(Node_1427a1630* apThis, void* target, void* value, int aeTraverseParents);

// Q14: the game's final call re-enters this function through its full entry (a tail jump, prologue run again),
// not the loop the compiler makes from a call it can see is to itself; the same function declared once more under
// another scope gives that call. It is this function, at this address.
namespace reenter { int FUN_1427a1630(Node_1427a1630* apThis, Source_1427a1630* arFunctor, int aeTraverseParents); }

// src: PC_PDB_2019 0x1427a1630
// BSScript::ObjectTypeInfo::ForEachState<lambda>(lambda& arFunctor, ParentTraversalOrder aeTraverseParents) const
int FUN_1427a1630(Node_1427a1630* apThis, Source_1427a1630* arFunctor, int aeTraverseParents)
{
    if ((apThis->unk40 & 3) == 3)
    {
        if (aeTraverseParents == 0 && apThis->pParentTypeInfo != 0)
            FUN_1427a1630(apThis->pParentTypeInfo, arFunctor, aeTraverseParents);

        int result = FUN_1427a1970(apThis, &DAT_14671eb98, arFunctor->value, 1);

        uint64_t f44 = apThis->unk44;
        uint64_t f40 = apThis->unk40;
        uint64_t f48 = apThis->unk48;

        uint64_t a = (f44 >> 10) & 0x3ff;
        uint64_t e = (f40 >> 3) & 0x1f;
        uint64_t b = (f40 >> 8) & 0x3ff;
        uint64_t low = a * 3 + b;
        uint64_t c = f44 & 0x3ff;
        uint64_t d = (f44 >> 20) & 0x1ff;
        low += c;
        uint64_t f = f48 & 0x7ff;
        uint64_t count = (f48 >> 11) & 0x7f;
        uint64_t index = low * 3 + d + e + f;

        uint8_t* current = apThis->pData + index * 8;
        uint8_t* end = current + count * 16;

        while (current != end && result == 1)
        {
            result = FUN_1427a1970(apThis, current, arFunctor->value, result);
            current += 16;
        }

        if (aeTraverseParents != 2 || apThis->pParentTypeInfo == 0 || result != 1)
            return result;

        return reenter::FUN_1427a1630(apThis->pParentTypeInfo, arFunctor, result + 1);
    }
    return 1;
}
}   // namespace f4m_1427a1630

// @f4 0x1427a1790
namespace f4m_1427a1790 {
// A script function entry (one pointer each in the type's packed table).
struct ScriptFunctionEntry_1427a1790;

// Interned string handle: one pointer to the pool entry.
struct ScriptString_1427a1790
{
	void* m_entry;
};

// A named state of a script type: its member functions sit at an offset from the state itself.
struct ScriptNamedState_1427a1790
{
	ScriptString_1427a1790 m_name;
	unsigned int m_memberFunctionCount : 9;
	unsigned int m_memberFunctionOffset : 23;

	ScriptFunctionEntry_1427a1790** MemberFunctionsBegin()
	{
		return reinterpret_cast<ScriptFunctionEntry_1427a1790**>(reinterpret_cast<char*>(this) + m_memberFunctionOffset);
	}
	ScriptFunctionEntry_1427a1790** MemberFunctionsEnd() { return MemberFunctionsBegin() + m_memberFunctionCount; }
};

struct ScriptFunctionVisitor_1427a1790;

const char* FUN_141b41fe0(const ScriptString_1427a1790* a_string);
int FUN_14279f960(ScriptFunctionVisitor_1427a1790* a_visitor, ScriptFunctionEntry_1427a1790* a_function);

extern void* DAT_14671eb98;

struct ScriptVariableEntry_1427a1790 { void* m_name; void* m_type; void* m_extra; };
struct ScriptInitialValueEntry_1427a1790 { void* m_index; void* m_type; void* m_value; };
struct ScriptPropertyEntry_1427a1790 { void* m_0; void* m_8; void* m_10; void* m_18; void* m_20; void* m_28; void* m_30; void* m_38; void* m_40; };
struct ScriptUserFlagEntry_1427a1790 { void* m_name; };
struct ScriptStaticFunctionEntry_1427a1790 { void* m_function; };

// A script type's link information: counts packed in bitfields, one table holding every kind of entry in turn.
struct ScriptTypeInfo_1427a1790
{
	void* m_vtable;
	void* m_refCount;
	ScriptString_1427a1790 m_name;
	ScriptTypeInfo_1427a1790* m_parent;
	void* m_20;
	void* m_28;
	void* m_30;
	void* m_38;
	unsigned int m_linkState : 2;
	unsigned int m_isConst : 1;
	unsigned int m_userFlagCount : 5;
	unsigned int m_variableCount : 10;
	unsigned int m_variableUserFlagCount : 10;
	unsigned int m_initialValueCount : 10;
	unsigned int m_propertyCount : 10;
	unsigned int m_staticFunctionCount : 9;
	unsigned int m_memberFunctionCount : 11;
	unsigned int m_namedStateCount : 7;
	unsigned int m_initialState : 7;
	void* m_data;

	ScriptUserFlagEntry_1427a1790* UserFlags() { return static_cast<ScriptUserFlagEntry_1427a1790*>(m_data); }
	ScriptVariableEntry_1427a1790* Variables() { return reinterpret_cast<ScriptVariableEntry_1427a1790*>(UserFlags() + m_userFlagCount); }
	ScriptInitialValueEntry_1427a1790* InitialValues() { return reinterpret_cast<ScriptInitialValueEntry_1427a1790*>(Variables() + m_variableCount); }
	ScriptPropertyEntry_1427a1790* Properties() { return reinterpret_cast<ScriptPropertyEntry_1427a1790*>(InitialValues() + m_initialValueCount); }
	ScriptStaticFunctionEntry_1427a1790* StaticFunctions() { return reinterpret_cast<ScriptStaticFunctionEntry_1427a1790*>(Properties() + m_propertyCount); }
	ScriptFunctionEntry_1427a1790** MemberFunctionsBegin() { return reinterpret_cast<ScriptFunctionEntry_1427a1790**>(StaticFunctions() + m_staticFunctionCount); }
	ScriptFunctionEntry_1427a1790** MemberFunctionsEnd() { return MemberFunctionsBegin() + m_memberFunctionCount; }

	ScriptNamedState_1427a1790* FUN_1426fb4b0(const char* a_stateName);
	int FUN_1427a1790(const ScriptString_1427a1790* a_stateName, ScriptFunctionVisitor_1427a1790* a_visitor, int a_order);
};

// Visits the member functions of one state of this script type (the empty state when the name is the empty string),
// stopping once the visitor returns anything but 1; parents are visited first for order 0 and after for order 2.
int ScriptTypeInfo_1427a1790::FUN_1427a1790(const ScriptString_1427a1790* a_stateName, ScriptFunctionVisitor_1427a1790* a_visitor, int a_order)
{
	int result = 1;
	if (m_linkState == 3) {
		if (a_order == 0 && m_parent) {
			result = m_parent->FUN_1427a1790(a_stateName, a_visitor, a_order);
		}
		if (a_stateName->m_entry == DAT_14671eb98) {
			ScriptFunctionEntry_1427a1790** it = MemberFunctionsBegin();
			ScriptFunctionEntry_1427a1790** end = it + m_memberFunctionCount;
			for (; it != end && result == 1; ++it) {
				result = FUN_14279f960(a_visitor, *it);
			}
		} else {
			ScriptNamedState_1427a1790* state = FUN_1426fb4b0(FUN_141b41fe0(a_stateName));
			if (state) {
				ScriptFunctionEntry_1427a1790** it = state->MemberFunctionsBegin();
				ScriptFunctionEntry_1427a1790** end = it + state->m_memberFunctionCount;
				for (; it != end && result == 1; ++it) {
					result = FUN_14279f960(a_visitor, *it);
				}
			}
		}
		if (a_order == 2 && m_parent && result == 1) {
			result = m_parent->FUN_1427a1790(a_stateName, a_visitor, 2);
		}
	}
	return result;
}
}   // namespace f4m_1427a1790

// @f4 0x1427a1930
namespace f4m_1427a1930 {
// Second argument points at an 8-byte value the callee reads.
void FUN_1427a1630(void* owner, void* value);

void FUN_1427a1930(void* owner, void* value)
{
    void* saved = value;
    FUN_1427a1630(owner, &saved);
}
}   // namespace f4m_1427a1930

// @f4 0x1427a1950
namespace f4m_1427a1950 {
// Second argument points at an 8-byte value the callee reads.
void FUN_1427a1630(void* owner, void* value);

void FUN_1427a1950(void* owner, void* value)
{
    void* saved = value;
    FUN_1427a1630(owner, &saved);
}
}   // namespace f4m_1427a1950

// @f4 0x1427a1970
namespace f4m_1427a1970 {
// A script function entry (one pointer each in the type's packed table).
struct ScriptFunctionEntry_1427a1970;

// Interned string handle: one pointer to the pool entry.
struct ScriptString_1427a1970
{
	void* m_entry;
};

// A named state of a script type: its member functions sit at an offset from the state itself.
struct ScriptNamedState_1427a1970
{
	ScriptString_1427a1970 m_name;
	unsigned int m_memberFunctionCount : 9;
	unsigned int m_memberFunctionOffset : 23;

	ScriptFunctionEntry_1427a1970** MemberFunctionsBegin()
	{
		return reinterpret_cast<ScriptFunctionEntry_1427a1970**>(reinterpret_cast<char*>(this) + m_memberFunctionOffset);
	}
	ScriptFunctionEntry_1427a1970** MemberFunctionsEnd() { return MemberFunctionsBegin() + m_memberFunctionCount; }
};

struct ScriptFunctionVisitor_1427a1970;

const char* FUN_141b41fe0(const ScriptString_1427a1970* a_string);
int FUN_14279fb20(ScriptFunctionVisitor_1427a1970* a_visitor, ScriptFunctionEntry_1427a1970* a_function);

extern void* DAT_14671eb98;

struct ScriptVariableEntry_1427a1970 { void* m_name; void* m_type; void* m_extra; };
struct ScriptInitialValueEntry_1427a1970 { void* m_index; void* m_type; void* m_value; };
struct ScriptPropertyEntry_1427a1970 { void* m_0; void* m_8; void* m_10; void* m_18; void* m_20; void* m_28; void* m_30; void* m_38; void* m_40; };
struct ScriptUserFlagEntry_1427a1970 { void* m_name; };
struct ScriptStaticFunctionEntry_1427a1970 { void* m_function; };

// A script type's link information: counts packed in bitfields, one table holding every kind of entry in turn.
struct ScriptTypeInfo_1427a1970
{
	void* m_vtable;
	void* m_refCount;
	ScriptString_1427a1970 m_name;
	ScriptTypeInfo_1427a1970* m_parent;
	void* m_20;
	void* m_28;
	void* m_30;
	void* m_38;
	unsigned int m_linkState : 2;
	unsigned int m_isConst : 1;
	unsigned int m_userFlagCount : 5;
	unsigned int m_variableCount : 10;
	unsigned int m_variableUserFlagCount : 10;
	unsigned int m_initialValueCount : 10;
	unsigned int m_propertyCount : 10;
	unsigned int m_staticFunctionCount : 9;
	unsigned int m_memberFunctionCount : 11;
	unsigned int m_namedStateCount : 7;
	unsigned int m_initialState : 7;
	void* m_data;

	ScriptUserFlagEntry_1427a1970* UserFlags() { return static_cast<ScriptUserFlagEntry_1427a1970*>(m_data); }
	ScriptVariableEntry_1427a1970* Variables() { return reinterpret_cast<ScriptVariableEntry_1427a1970*>(UserFlags() + m_userFlagCount); }
	ScriptInitialValueEntry_1427a1970* InitialValues() { return reinterpret_cast<ScriptInitialValueEntry_1427a1970*>(Variables() + m_variableCount); }
	ScriptPropertyEntry_1427a1970* Properties() { return reinterpret_cast<ScriptPropertyEntry_1427a1970*>(InitialValues() + m_initialValueCount); }
	ScriptStaticFunctionEntry_1427a1970* StaticFunctions() { return reinterpret_cast<ScriptStaticFunctionEntry_1427a1970*>(Properties() + m_propertyCount); }
	ScriptFunctionEntry_1427a1970** MemberFunctionsBegin() { return reinterpret_cast<ScriptFunctionEntry_1427a1970**>(StaticFunctions() + m_staticFunctionCount); }
	ScriptFunctionEntry_1427a1970** MemberFunctionsEnd() { return MemberFunctionsBegin() + m_memberFunctionCount; }

	ScriptNamedState_1427a1970* FUN_1426fb4b0(const char* a_stateName);
	int FUN_1427a1970(const ScriptString_1427a1970* a_stateName, ScriptFunctionVisitor_1427a1970* a_visitor, int a_order);
};

// Visits the member functions of one state of this script type (the empty state when the name is the empty string),
// stopping once the visitor returns anything but 1; parents are visited first for order 0 and after for order 2.
int ScriptTypeInfo_1427a1970::FUN_1427a1970(const ScriptString_1427a1970* a_stateName, ScriptFunctionVisitor_1427a1970* a_visitor, int a_order)
{
	int result = 1;
	if (m_linkState == 3) {
		if (a_order == 0 && m_parent) {
			result = m_parent->FUN_1427a1970(a_stateName, a_visitor, a_order);
		}
		if (a_stateName->m_entry == DAT_14671eb98) {
			ScriptFunctionEntry_1427a1970** it = MemberFunctionsBegin();
			ScriptFunctionEntry_1427a1970** end = it + m_memberFunctionCount;
			for (; it != end && result == 1; ++it) {
				result = FUN_14279fb20(a_visitor, *it);
			}
		} else {
			ScriptNamedState_1427a1970* state = FUN_1426fb4b0(FUN_141b41fe0(a_stateName));
			if (state) {
				ScriptFunctionEntry_1427a1970** it = state->MemberFunctionsBegin();
				ScriptFunctionEntry_1427a1970** end = it + state->m_memberFunctionCount;
				for (; it != end && result == 1; ++it) {
					result = FUN_14279fb20(a_visitor, *it);
				}
			}
		}
		if (a_order == 2 && m_parent && result == 1) {
			result = m_parent->FUN_1427a1970(a_stateName, a_visitor, 2);
		}
	}
	return result;
}
}   // namespace f4m_1427a1970

// @f4 0x1427a1b00
namespace f4m_1427a1b00 {
struct Entry
{
    const char* key;
    uintptr_t valueStorage[8];
    Entry* next;
};

struct EntryTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    Entry* entries;
    Entry* chainEnd;

    Entry* Find(Entry* buckets, uint32_t hash, const char* const& key) const
    {
        Entry* found = 0;
        if (buckets)
        {
            Entry* entry = buckets + (size_t(capacity - 1) & hash);
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                }
                while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool FUN_1427a1b00(const EntryTable* table, Entry* buckets, uint32_t hash, const char* const& key)
{
    return table->Find(buckets, hash, key) ? true : false;
}
}   // namespace f4m_1427a1b00

// @f4 0x1427a1b70
namespace f4m_1427a1b70 {
struct FixedString
{
	FixedString& FUN_141b41ed0(const FixedString& a_rhs);  // assign

	const char* data;  // 00
};

struct LookupValue
{
	LookupValue& operator=(const LookupValue& a_rhs)
	{
		name.FUN_141b41ed0(a_rhs.name);
		number = a_rhs.number;
		flag = a_rhs.flag;
		return *this;
	}

	FixedString name;    // 00
	uint32_t    number;  // 08
	uint8_t     flag;    // 0C
};

struct LookupEntry
{
	uint64_t     key;    // 00
	LookupValue  value;  // 08
	LookupEntry* next;   // 18
};

class LookupTable
{
public:
	bool FUN_1427a1b70(LookupEntry* a_entries, uint32_t a_hash, const uint64_t& a_key, LookupValue& a_value);

	uint32_t     pad00;     // 00
	uint32_t     capacity;  // 04
	uint32_t     free;      // 08
	uint32_t     good;      // 0C
	LookupEntry* sentinel;  // 10
};

bool LookupTable::FUN_1427a1b70(LookupEntry* a_entries, uint32_t a_hash, const uint64_t& a_key, LookupValue& a_value)
{
	LookupEntry* found = 0;
	if (a_entries) {
		LookupEntry* probe = &a_entries[a_hash & (capacity - 1)];
		if (probe && probe->next) {
			do {
				if (probe->key == a_key) {
					found = probe;
					break;
				}
				probe = probe->next;
			} while (probe && probe != sentinel);
		}
	}
	bool result = found != 0;
	if (result)
		a_value = found->value;
	return result;
}
}   // namespace f4m_1427a1b70

// @f4 0x1427a1c00
namespace f4m_1427a1c00 {
struct Resource
{
    void** dispatch;
    long references;
};

struct ResourcePointer
{
    Resource* resource;

    void Assign(Resource* replacement)
    {
        Resource* previous = resource;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            resource = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
                reinterpret_cast<void (*)(Resource*, unsigned)>(previous->dispatch[0])(previous, 1);
        }
    }
};

struct ResourceKey;

struct ResourceEntry
{
    const ResourceKey* key;
    ResourcePointer resource;
    ResourceEntry* next;
};

struct ResourceTable
{
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const ResourceEntry* chainEnd;

    bool FUN_1427a1c00(ResourceEntry* entries, uint32_t hash, const ResourceKey* const& key, ResourcePointer& result);
};

bool ResourceTable::FUN_1427a1c00(ResourceEntry* entries, uint32_t hash, const ResourceKey* const& key, ResourcePointer& result)
{
    ResourceEntry* found = 0;
    if (entries)
    {
        size_t bucket = size_t(capacity - 1) & size_t(hash);
        ResourceEntry* entry = entries + bucket;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }

    bool present = found != 0;
    if (present)
        result.Assign(found->resource.resource);
    return present;
}
}   // namespace f4m_1427a1c00

// @f4 0x1427a1ca0
namespace f4m_1427a1ca0 {
// BSTScatterTableKernel<...>::GetAt<BSScript::ByteCode::Argument>  // src: PDB 1.10.155

struct ScriptArgument {
    char data[16];
};

struct StringKey {
    const char* pData;
};

struct ArgumentEntry {
    StringKey Key;          // 0x00
    ScriptArgument Value;   // 0x08
    ArgumentEntry* pNext;   // 0x18
};

struct ScatterTableKernel {
    char gap0;
    uint32_t uiSize;             // 0x04
    uint32_t uiFree;
    uint32_t uiLastFree;
    ArgumentEntry* pTerminator;  // 0x10
};

// BSScript::ByteCode::Argument::operator=  // src: PDB 1.10.155
void FUN_142788cb0(ScriptArgument* destination, const ScriptArgument* source);

bool FUN_1427a1ca0(ScatterTableKernel* table, const ArgumentEntry* apTable,
                   uint32_t auiHashValue, const StringKey* aKey,
                   ScriptArgument* aValue)
{
    const ArgumentEntry* found = nullptr;
    if (apTable != nullptr)
    {
        const ArgumentEntry* entry = &apTable[auiHashValue & (table->uiSize - 1)];
        if (entry != nullptr && entry->pNext != nullptr)
        {
        checkEntry:
            if (entry->Key.pData == aKey->pData)
                goto foundEntry;
            entry = entry->pNext;
            if (entry == nullptr)
                goto done;
            if (entry != table->pTerminator)
                goto checkEntry;
            goto done;
        foundEntry:
            found = entry;
        }
    }
done:

    const bool result = found != nullptr;
    if (result)
        FUN_142788cb0(aValue, &found->Value);
    return result;
}
}   // namespace f4m_1427a1ca0

// @f4 0x1427a1d10
namespace f4m_1427a1d10 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_1427a1d10(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_1427a1d10(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1427a1d10

// @f4 0x1427a1d80
namespace f4m_1427a1d80 {
struct Visitor_1427a1d80 {
    void* context;
};

struct Node_1427a1d80 {
    int FUN_1427a1d80(Visitor_1427a1d80* visitor);

    uint64_t keys[6];
    Node_1427a1d80* children[7];
    uint32_t count;
};

int FUN_14279df40(void* context, uint64_t* key);

int Node_1427a1d80::FUN_1427a1d80(Visitor_1427a1d80* visitor)
{
    uint32_t n = count;
    if (n != 0) {
        int result;
        Node_1427a1d80** it = children;
        uint64_t* key = keys;
        do {
            if (*it) {
                result = (*it)->FUN_1427a1d80(visitor);
                if (result != 1)
                    return result;
            }
            result = FUN_14279df40(visitor->context, key);
            if (result != 1)
                return result;
            ++it;
            ++key;
            --n;
        } while (n != 0);
        result = 1;
        if (*it)
            result = (*it)->FUN_1427a1d80(visitor);
        return result;
    }
    return 1;
}
}   // namespace f4m_1427a1d80

// @f4 0x1427a1e10
namespace f4m_1427a1e10 {
struct BlockHeap;

// Returns a block to the heap it came from.
void FUN_141b14580(BlockHeap* heap, void* block);
// Releases a pooled string reference.
void FUN_141b41e60(void* string);

// One slot of the scatter table: a string key, its value and the chain link (null when the slot is free).
struct ScatterTableEntry
{
    void* key;                 // 00
    void* value;               // 08
    ScatterTableEntry* next;   // 10
};

typedef void (*ScatterTableEntryVisitor)(void* key, void** value);

// A hash table keyed by pooled strings whose slots live in a block heap.
struct StringScatterTable
{
    uint32_t unk00;              // 00
    uint32_t capacity;           // 04
    uint32_t freeCount;          // 08
    uint32_t freeOffset;         // 0C
    ScatterTableEntry* eolPtr;   // 10
    BlockHeap* heap;             // 18
    ScatterTableEntry* entries;  // 20

    void FUN_1427a1e10(ScatterTableEntryVisitor visit, bool releaseMemory);
};

// Calls visit on every used slot, frees each key and optionally returns the slot block to the heap.
void StringScatterTable::FUN_1427a1e10(ScatterTableEntryVisitor visit, bool releaseMemory)
{
    ScatterTableEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                visit(&entry->key, &entry->value);
                entry->next = 0;
                FUN_141b41e60(&entry->key);
            }
            ++entry;
        }
        if (releaseMemory) {
            FUN_141b14580(heap, entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    freeOffset = capacity;
}
}   // namespace f4m_1427a1e10

// @f4 0x1427a1eb0
namespace f4m_1427a1eb0 {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// A shared object released by reference count.  src: reasoned name
struct SharedObject_1427a1eb0
{
    virtual ~SharedObject_1427a1eb0();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry_1427a1eb0
{
    BSFixedString key;              // 0x00
    SharedObject_1427a1eb0* value;  // 0x08
    MapEntry_1427a1eb0* next;       // 0x10
};

// src: reasoned name
struct HashMap_1427a1eb0
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_1427a1eb0* buckets;    // 0x20
};

typedef void (*EntryCallback_1427a1eb0)(MapEntry_1427a1eb0* entry, SharedObject_1427a1eb0** value);

void FUN_141b14580(void* allocator, void* memory);

void FUN_1427a1eb0(HashMap_1427a1eb0* map, EntryCallback_1427a1eb0 callback, bool freeBuckets)
{
    MapEntry_1427a1eb0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    SharedObject_1427a1eb0* object = entry->value;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            FUN_141b14580(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_1427a1eb0

// @f4 0x1427a1f80
namespace f4m_1427a1f80 {
// Reference-counted object: virtual destructor first, then the count.
struct RefCountedObject {
    virtual ~RefCountedObject();
    long refCount;
};

struct StringKey {
    const char* data;
};

void FUN_141b41e60(StringKey* key);
void FUN_141b14580(void* allocator, void* block);

// Releases one reference and deletes the object when it was the last.
inline void ReleaseRef(RefCountedObject* object)
{
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
}

struct EntryValue {
    StringKey name;
    StringKey path;
    char pad18[0x10];
    RefCountedObject* first;
    RefCountedObject* second;
    char pad38[8];
    StringKey extra;
};

// One slot of the scatter table: key, value, chain link (null = slot free).
struct ScatterEntry {
    StringKey key;
    EntryValue value;
    ScatterEntry* next;
};

typedef void (*EntryVisitor)(StringKey* key, EntryValue* value);

struct ScatterTable {
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    ScatterEntry* sentinel;
    void* allocator;
    ScatterEntry* entries;

    void FUN_1427a1f80(EntryVisitor visit, bool freeMemory);
};

// Visits and destroys every used slot, optionally frees the slot array, then marks all slots free.
void ScatterTable::FUN_1427a1f80(EntryVisitor visit, bool freeMemory)
{
    ScatterEntry* entry = entries;
    if (entry) {
        unsigned int count = capacity;
        while (count) {
            --count;
            EntryValue& value = entry->value;
            if (entry->next) {
                visit(&entry->key, &value);
                entry->next = 0;
                FUN_141b41e60(&value.extra);
                ReleaseRef(value.second);
                ReleaseRef(value.first);
                FUN_141b41e60(&value.path);
                FUN_141b41e60(&value.name);
                FUN_141b41e60(&entry->key);
            }
            ++entry;
        }
        if (freeMemory) {
            FUN_141b14580(allocator, entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFree = capacity;
}
}   // namespace f4m_1427a1f80
