// src/f4staging/f4blk_142710000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x14271a010
namespace f4m_14271a010 {
// src: PC_PDB_2019 0x14271a010
// BSScript/BSScriptStructTypeInfo.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& kOther);
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }
    unsigned int QLength() const;

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QBuffer() const { return (T*)this->data; }
    T& operator[](unsigned int uiIndex) const { return QBuffer()[uiIndex]; }
    const T& GetAt(unsigned int uiIndex) const { return *((T*)this->data + uiIndex); }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class ObjectTypeInfo;
    class IComplexType;

    // src: modding community (raw type values)
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNoneType,
            kObjectType,
            kStringType,
            kIntType,
            kFloatType,
            kBoolType,
            kVarType,
            kStructType
        };

        TypeInfo()
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = kNoneType;
        }

        RawType GetRawType() const;

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    class Variable
    {
    public:
        Variable& operator=(const Variable& kOther)
        {
            Assign(kOther);
            return *this;
        }

        TypeInfo VarType;
        unsigned __int64 uiValue;

    private:
        void Assign(const Variable& kOther);
    };

    class IComplexType
    {
    public:
        virtual ~IComplexType();

        unsigned int uiRefCount;
    };

    class StructTypeInfo : public IComplexType
    {
    public:
        // src: modding community (layout)
        struct StructVar
        {
            Variable kInitialValue;
            TypeInfo kVarType;
            BSFixedString sDocString;
            unsigned int uiUserFlags;
            bool bConst;
        };
        enum LinkValidState
        {
            kLinkValidState_NotLinked,
            kLinkValidState_CurrentlyLinking,
            kLinkValidState_LinkedInvalid,
            kLinkValidState_LinkedValid
        };

        bool GetVariableInitialValue(const BSFixedString& asName, Variable& arInitialValue, bool abCheckValid) const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pContainingObjTypeInfo;
        BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;
        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> VarNameIndexMap;
        LinkValidState eLinkedValid;
    };
}

bool BSScript::StructTypeInfo::GetVariableInitialValue(const BSFixedString& asName, Variable& arInitialValue, bool abCheckValid) const
{
    bool bResult = false;
    if (eLinkedValid == kLinkValidState_LinkedValid || (!abCheckValid && eLinkedValid == kLinkValidState_LinkedInvalid))
    {
        unsigned int uiIndex;
        if (VarNameIndexMap.GetValue(asName, uiIndex) && uiIndex < VariablesA.size && VariablesA[uiIndex].kInitialValue.VarType.GetRawType() != TypeInfo::kNoneType)
        {
            bResult = true;
            arInitialValue = VariablesA[uiIndex].kInitialValue;
        }
    }
    return bResult;
}
}   // namespace f4m_14271a010

// @f4 0x14271a110
namespace f4m_14271a110 {
// src: PC_PDB_2019 0x14271a110
// BSScript/BSScriptStructTypeInfo.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& kOther);
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }
    unsigned int QLength() const;

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QBuffer() const { return (T*)this->data; }
    T& operator[](unsigned int uiIndex) const { return QBuffer()[uiIndex]; }
    const T& GetAt(unsigned int uiIndex) const { return *((T*)this->data + uiIndex); }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class ObjectTypeInfo;
    class IComplexType;

    // src: modding community (raw type values)
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNoneType,
            kObjectType,
            kStringType,
            kIntType,
            kFloatType,
            kBoolType,
            kVarType,
            kStructType
        };

        TypeInfo()
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = kNoneType;
        }

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // src: modding community (layout)
    class Variable
    {
    public:
        TypeInfo kVarType;
        union
        {
            int i;
            float f;
            bool b;
            void* p;
        } kValue;
    };

    class IComplexType
    {
    public:
        virtual ~IComplexType();

        unsigned int uiRefCount;
    };

    class StructTypeInfo : public IComplexType
    {
    public:
        // src: modding community (layout)
        struct StructVar
        {
            Variable kInitialValue;
            TypeInfo kVarType;
            BSFixedString sDocString;
            unsigned int uiUserFlags;
            bool bConst;
        };
        enum LinkValidState
        {
            kLinkValidState_NotLinked,
            kLinkValidState_CurrentlyLinking,
            kLinkValidState_LinkedInvalid,
            kLinkValidState_LinkedValid
        };

        bool GetVariableDocString(const BSFixedString& asName, BSFixedString& arsDocString, bool abCheckValid) const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pContainingObjTypeInfo;
        BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;
        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> VarNameIndexMap;
        LinkValidState eLinkedValid;
    };
}

bool BSScript::StructTypeInfo::GetVariableDocString(const BSFixedString& asName, BSFixedString& arsDocString, bool abCheckValid) const
{
    bool bResult = false;
    if (eLinkedValid == kLinkValidState_LinkedValid || (!abCheckValid && eLinkedValid == kLinkValidState_LinkedInvalid))
    {
        unsigned int uiIndex;
        if (VarNameIndexMap.GetValue(asName, uiIndex) && uiIndex < VariablesA.size && VariablesA[uiIndex].sDocString.QLength() != 0)
        {
            bResult = true;
            arsDocString = VariablesA[uiIndex].sDocString;
        }
    }
    return bResult;
}
}   // namespace f4m_14271a110

// @f4 0x14271a210
namespace f4m_14271a210 {
// The state a lookup visitor carries: where to report, the value to look for and the key.
struct ValueFinder {
    bool* found;
    uint32_t* value;
    const void* key;
};

void FUN_14271ab80(void* entries, ValueFinder* finder);

struct FinderOwner {
    uint8_t unk00[0x40];
    uint8_t entries[8];
};

// True when the owner's entries hold value under key.
bool FUN_14271a210(FinderOwner* owner, const void* key, uint32_t value) {
    bool found = false;
    ValueFinder finder = { &found, &value, key };
    FUN_14271ab80(owner->entries, &finder);
    return found;
}
}   // namespace f4m_14271a210

// @f4 0x14271a260
namespace f4m_14271a260 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};

void FUN_14271a910(void*);

void FUN_14271a260(Object* apArg1)
{
    FUN_14271a910(&apArg1->m38);
}
}   // namespace f4m_14271a260

// @f4 0x14271a3d0
namespace f4m_14271a3d0 {
// The engine's fixed string; only its destructor is used here.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();

    void* m_data;
};

// One element of the 0x28-byte variable array.  src: reasoned name
struct ScriptVariable {
    uint8_t m_pad00[0x18];
    BSFixedString m_string;  // +0x18
    uint8_t m_pad20[0x08];
};

// One element of the 0x18-byte property array.  src: reasoned name
struct ScriptProperty {
    BSFixedString m_name;   // +0x00
    uint8_t m_pad08[0x08];  // +0x08
    void* m_field10;        // +0x10
};

// The script type object holding both arrays.  src: reasoned name
struct ScriptType {
    uint8_t m_pad00[0x20];
    BSTArrayHeapAllocator m_alloc20;  // +0x20
    BSTArrayBase m_base30;            // +0x30
    uint8_t m_pad34[0x10];
    uint32_t m_count44;  // +0x44
    uint32_t m_field48;  // +0x48
    uint32_t m_field4c;  // +0x4c
    uint8_t m_pad50[0x10];
    ScriptProperty* m_data60;  // +0x60
};

// Destroys one script variable.  src: traced callee
extern "C" void FUN_1426f0960(ScriptVariable* variable);
// Releases the property's value pair.  src: traced callee
extern "C" void FUN_141b4c110(ScriptProperty* property, void* value);

// Clears the type's variable array and property array.  src: reasoned name
void ClearScriptType(ScriptType* self)
{
    ScriptVariable* variable = (ScriptVariable*)self->m_alloc20.data;
    if (variable != 0) {
        uint32_t count = self->m_base30.size;
        for (uint32_t i = 0; i < count; ++i) {
            variable->m_string.~BSFixedString();
            FUN_1426f0960(variable);
            variable = (ScriptVariable*)((char*)variable + 0x28);
        }
        self->m_alloc20.Deallocate();
        self->m_base30.size = 0;
    }

    ScriptProperty* property = self->m_data60;
    if (property != 0) {
        uint32_t count = self->m_count44;
        while (count != 0) {
            --count;
            if (property->m_field10 != 0) {
                FUN_141b4c110(property, &property->m_pad08);
                property->m_field10 = 0;
                property->m_name.~BSFixedString();
            }
            property = (ScriptProperty*)((char*)property + 0x18);
        }
    } else {
        self->m_count44 = 0;
    }

    uint32_t count = self->m_count44;
    self->m_field48 = count;
    self->m_field4c = count;
}
}   // namespace f4m_14271a3d0

// @f4 0x14271a4a0
namespace f4m_14271a4a0 {
// Callees: array capacity grow (BSTArrayBase::SetAllocSize) and the scatter table reserve.
void FUN_141b10f40(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);
void FUN_14271b5c0(void* table, uint32_t count);

namespace BSScript {

// The variable array as laid out in StructTypeInfo: heap block, then the element count.
struct StructVarArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase count;
};

// Only the part of StructTypeInfo that ReserveVarSize touches.
class StructTypeInfo {
public:
    void ReserveVarSize(uint32_t aSize);

    uint8_t pad0[0x20];
    StructVarArray varsA;            // 0x20
    uint8_t pad1[0x8];               // 0x38
    uint8_t varNameIndexMap[0x40];   // 0x40
};

// src: PC_PDB_2019 0x14271a4a0
void StructTypeInfo::ReserveVarSize(uint32_t aSize)
{
    StructVarArray& arr = varsA;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arr.heap);
        FUN_141b10f40(&arr.count, &functor, arr.heap.capacity, aSize, 40);
    }
    return FUN_14271b5c0(varNameIndexMap, aSize);
}

}  // namespace BSScript
}   // namespace f4m_14271a4a0

// @f4 0x14271a810
namespace f4m_14271a810 {
struct Context_14271a810 {
    bool* matched;   // 00
    int32_t* key;    // 08
    void* result;    // 10
};
void FUN_141b41ed0(void* result, void* item);

// Records whether the value matches the key, copying the item into the result when it does; true while unmatched.
bool FUN_14271a810(Context_14271a810* context, void* item, int32_t value)
{
    *context->matched = value == *context->key;
    if (*context->matched) {
        FUN_141b41ed0(context->result, item);
    }
    return *context->matched == 0;
}
}   // namespace f4m_14271a810

// @f4 0x14271a870
namespace f4m_14271a870 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// BSScript: writes a default value for one parameter type into the next
// argument slot of the calling stack.

struct TypeConversionCursor;

namespace BSScript
{
	class TypeInfo;
	class Variable;
}

int FUN_14271a870(TypeConversionCursor* __restrict a_cursor, BSScript::TypeInfo* a_arg);

namespace BSScript
{
	class Variable
	{
	public:
		union Tag
		{
			uint64_t m_raw;   // 0x00
			struct
			{
				uint32_t m_type;   // 0x00
				int32_t m_pad;    // 0x04
			} m_parts;
		} m_tag;              // 0x00
		uint64_t m_value;     // 0x08

	private:
		friend int f4m_14271a870::FUN_14271a870(TypeConversionCursor*, TypeInfo*);

		void Assign(const Variable& a_rhs);
	};

	class TypeInfo : public Variable
	{
	public:
		enum RawType : uint32_t
		{
			kNone = 0,
			kObject = 1,
			kString = 2,
			kInt = 3,
			kFloat = 4,
			kBool = 5,
			kArray = 6,
			kStruct = 7,
			kFunction = 8,
			kVar = 9,
			kObjectArray = 0x0B,
			kStringArray = 0x0C,
			kIntArray = 0x0Du,
			kFloatArray = 0x0E,
			kBoolArray = 0x0F,
			kArrayArray = 0x10,
			kStructArray = 0x11,
			kVarArray = 0x12
		};

		RawType GetRawType() const;
		uint32_t GetType() const { return m_tag.m_parts.m_type; }

		uint64_t m_unk10;   // 0x10
	};
}

struct TypeConversionCursor
{
	BSScript::Variable** m_cursor;
};

int FUN_14271a870(TypeConversionCursor* __restrict a_cursor, BSScript::TypeInfo* a_arg)
{
	unsigned int raw;
	raw = a_arg->GetRawType();

	uint32_t type = a_arg->m_tag.m_parts.m_type;
	if (raw == BSScript::TypeInfo::kNone ||
		(type = a_arg->GetType(),
		 ((type >= BSScript::TypeInfo::kObjectArray &&
		   type <= BSScript::TypeInfo::kStructArray) ||
		  (type >= BSScript::TypeInfo::kVarArray &&
		   (a_arg->GetType() & 1) != 0) ||
		  raw == BSScript::TypeInfo::kObject ||
		  (raw <= BSScript::TypeInfo::kStruct && raw >= BSScript::TypeInfo::kArray)) &&
		 a_arg->m_value == 0))
	{
		BSScript::Variable* dst;
		dst = *a_cursor->m_cursor;
		if (dst)
		{
			dst->m_tag.m_raw = a_arg->m_unk10;
			dst->m_value = 0;
		}
	}
	else
	{
		BSScript::Variable* __restrict dst = *a_cursor->m_cursor;
		if (dst != 0)
		{
			dst->m_tag.m_raw = 0;
			dst->m_value = 0;
			dst->m_tag.m_parts.m_type = BSScript::TypeInfo::kNone;
			dst->Assign(*a_arg);
		}
	}

	*a_cursor->m_cursor += (int64_t)1;
	return 1;
}
}   // namespace f4m_14271a870

// @f4 0x14271a910
namespace f4m_14271a910 {
// Private stand-ins for the engine types the shared headers do not carry yet.
// The owning object holds a name table at offset 0x08.

class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// One 24-byte entry of the table.
struct NameEntry {
    BSFixedString name;   // 0x00
    uint32_t      unk08;  // 0x08
    uint32_t      unk0c;  // 0x0c
    void*         ptr10;  // 0x10
};

struct NameTable {
    uint32_t   unk08;    // 0x08
    uint32_t   count;    // 0x0c
    uint32_t   unk10;    // 0x10
    uint32_t   unk14;    // 0x14
    void*      unk18;    // 0x18
    void*      heap;     // 0x20
    NameEntry* entries;  // 0x28
};

struct NameOwner {
    uint64_t  unk00;  // 0x00
    NameTable table;  // 0x08
};

void FUN_142709680(NameEntry* entry, void* value);
void FUN_141b14580(void* heap, void* memory);
void FUN_14271aa60(NameTable* table, NameOwner** owner);

// src: FUN_14271a910
void FUN_14271a910(NameOwner* self, NameOwner* other)
{
    if (self == other)
        return;

    NameEntry* entry = other->table.entries;
    if (entry != 0) {
        uint32_t count = other->table.count;
        while (count > 0) {
            --count;
            if (entry->ptr10 != 0) {
                FUN_142709680(entry, &entry->unk08);
                entry->ptr10 = 0;
                entry->name.~BSFixedString();
            }
            ++entry;
        }
        FUN_141b14580(other->table.heap, other->table.entries);
        other->table.count = 0;
        other->table.entries = 0;
    } else {
        other->table.count = 0;
    }

    other->table.unk10 = 0;
    other->table.unk14 = 0;
    NameOwner* source = other;
    FUN_14271aa60(&self->table, &source);
}
}   // namespace f4m_14271a910

// @f4 0x14271a9e0
namespace f4m_14271a9e0 {
struct Element
{
    uint8_t unknown000[0x28];
};

class Visitor
{
public:
    uint32_t FUN_14271a870(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_14271a9e0(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_14271a9e0(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->FUN_14271a870(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14271a9e0

// @f4 0x14271aa60
namespace f4m_14271aa60 {
struct HashKey {
    uint32_t value;
};

struct HashEntry {
    uint64_t key;
    uint64_t value;
    uint64_t link;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    HashEntry* entries;
};

struct VisitState {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

struct VisitOwner {
    uint64_t field_00;
    VisitState state;
};

void FUN_141b10830(HashKey* hash, uint64_t key, uint32_t flags);
bool FUN_1426f9a50(VisitState* state, void* context, uint32_t hash, HashEntry* entry, uint64_t* value, void* out);
void FUN_1426fc330(VisitState* state);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end) {
    return current < end && current->link == 0;
}

static inline void VisitEntry(VisitState* state, HashEntry* current, uint64_t* value) {
    HashKey hash;
    FUN_141b10830(&hash, current->key, 0);
    uint32_t hashValue = hash.value;
    uint8_t discarded;
    if (!FUN_1426f9a50(state, state->field_20, hashValue, current, value, &discarded)) {
        do {
            FUN_1426fc330(state);
        } while (!FUN_1426f9a50(state, state->field_20, hashValue, current, value, &discarded));
    }
}

// Walks the occupied entries of a table, visiting each one.
void FUN_14271aa60(HashTable* table, VisitOwner** ownerRef) {
    HashEntry* last = 0;
    HashEntry* current = 0;
    HashEntry* end = 0;
    if (table->entries != 0) {
        current = table->entries;
        end = table->entries + table->capacity;
        while (IsEmpty(current, end)) {
            ++current;
        }
    }
    if (table->entries != 0) {
        last = table->entries + table->capacity;
    }
    while (current != last) {
        VisitEntry(&(*ownerRef)->state, current, &current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
}
}   // namespace f4m_14271aa60

// @f4 0x14271ab80
namespace f4m_14271ab80 {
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
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A string from the global string pool.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    // BSFixedString::QString  // src: modding community (Buffout 4 PDB)
    const char* FUN_141b41fe0();
    // BSFixedString::operator=  // src: modding community (Buffout 4 PDB)
    BSFixedString& FUN_141b41ed0(BSFixedString& other);

    const char* data;
};

// A hash table: names to indexes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class IndexTable {
public:
    struct Entry {
        BSFixedString key;
        uint32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_a6bb97b051858c242da228720124fdcb_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_14271ab80(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_a6bb97b051858c242da228720124fdcb_: finds the name that has the wanted index (its type has no name in C++).
struct FindName {
    BSContainer::ForEachResult operator()(BSFixedString& key, uint32_t& index)
    {
        found = index == wanted;
        if (found) {
            name.FUN_141b41ed0(key);
        }
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool& found;
    uint32_t& wanted;
    BSFixedString& name;
};

// Calls the functor on each used entry until it says to stop.
template <>
void IndexTable::FUN_14271ab80<FindName>(FindName& functor)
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
}   // namespace f4m_14271ab80

// @f4 0x14271ac40
namespace f4m_14271ac40 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_14271ac40
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_14271ac40(HashTableHeader_14271ac40* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_14271ac40

// @f4 0x14271acb0
namespace f4m_14271acb0 {
struct FixedStr_14271acb0 {
    void* pData;
};

extern "C" {
void FUN_141b41d70(FixedStr_14271acb0* dst, const FixedStr_14271acb0* src);
}

struct ScatterEntry_14271acb0;
extern "C" void FUN_141b4ae90(ScatterEntry_14271acb0* dst, ScatterEntry_14271acb0* next, const FixedStr_14271acb0* key, const uint32_t* value);

struct ScatterEntry_14271acb0 {
    FixedStr_14271acb0 key;
    uint32_t value;
    ScatterEntry_14271acb0* next;

    ScatterEntry_14271acb0(ScatterEntry_14271acb0* nextEntry, const FixedStr_14271acb0& newKey, const uint32_t& newValue) {
        FUN_141b41d70(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_14271acb0;
extern ScatterEntry_14271acb0* FUN_141b4baa0(ScatterTable_14271acb0* table, ScatterEntry_14271acb0* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_14271acb0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14271acb0* sentinel;
    bool SetAt(ScatterEntry_14271acb0* entries, uint32_t hash, const FixedStr_14271acb0* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x14271acb0
bool ScatterTable_14271acb0::SetAt(ScatterEntry_14271acb0* entries, uint32_t hash, const FixedStr_14271acb0* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14271acb0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14271acb0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14271acb0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14271acb0* freeEntry = FUN_141b4baa0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_14271acb0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_141b4ae90(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14271acb0), entry, sizeof(ScatterEntry_14271acb0));
                        home->next = freeEntry;
                        FUN_141b4ae90(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14271acb0

// @f4 0x14271ae20
namespace f4m_14271ae20 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141b4c7d0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14271acb0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14271ae20(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14271acb0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141b4c7d0(table);
    }
}
}   // namespace f4m_14271ae20

// @f4 0x14271aee0
namespace f4m_14271aee0 {
extern "C" void FUN_1426f0fb0(void* self);
extern "C" void FUN_141b41d70(void* dst, void* src);

struct Cls_14271aee0 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

extern "C" Cls_14271aee0* FUN_14271aee0(Cls_14271aee0* self, Cls_14271aee0* src)
{
    uint64_t zero = 0;
    *(uint64_t*)self = zero;
    self->unk00 = 0;
    self->unk08 = zero;
    FUN_1426f0fb0(self);
    self->unk10 = src->unk10;
    FUN_141b41d70(&self->unk18, &src->unk18);
    self->unk20 = src->unk20;
    self->unk24 = src->unk24;
    return self;
}
}   // namespace f4m_14271aee0

// @f4 0x14271af30
namespace f4m_14271af30 {
class BSFixedString;

void FUN_141b41d70(void* string, const BSFixedString& other); // copy constructor

// A value's type: a small type code, or a pointer to a complex type.
union TypeInfo_14271af30
{
    TypeInfo_14271af30() {}
    TypeInfo_14271af30(uint32_t code)
    {
        raw = 0;
        this->code = code;
    }

    uint32_t code;
    uint64_t raw;
};

struct Variable_14271af30
{
    void FUN_1426f0fb0(const Variable_14271af30* other); // assignment
    void FUN_1426f0960();                                // destructor

    TypeInfo_14271af30 type;  // 0x00
    uint64_t           value; // 0x08
};

struct Record_14271af30
{
    Record_14271af30* FUN_14271af30(void* const& owner, uint32_t index, bool flag, Variable_14271af30* value, const BSFixedString& name);

    Variable_14271af30 value; // 0x00
    void*              owner; // 0x10
    void*              name;  // 0x18, a BSFixedString
    uint32_t           index; // 0x20
    bool               flag;  // 0x24
};

// Constructor, written out by hand; the value is passed by value and destroyed here.
Record_14271af30* Record_14271af30::FUN_14271af30(void* const& owner, uint32_t index, bool flag, Variable_14271af30* value, const BSFixedString& name)
{
    this->value.type.TypeInfo_14271af30::TypeInfo_14271af30(0);
    this->value.value = 0;
    this->value.FUN_1426f0fb0(value);
    this->owner = owner;
    FUN_141b41d70(&this->name, name);
    this->index = index;
    this->flag = flag;
    value->FUN_1426f0960();
    return this;
}
}   // namespace f4m_14271af30

// @f4 0x14271afb0
namespace f4m_14271afb0 {
// The name member of an entry (released by its own helper).
struct EntryName
{
    void* data;
};

// One 0x28-byte entry: a value at the start and a name at +0x18.
struct ValueEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    EntryName name;
    uint64_t unk20;
};

void FUN_141b41e60(EntryName* name);
void FUN_1426f0960(ValueEntry* entry);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A heap array of value entries.
struct ValueEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void FUN_14271afb0();
};

// Destroys every entry, frees the block, then runs the base destructors.
void ValueEntryArray::FUN_14271afb0()
{
    ValueEntry* items = static_cast<ValueEntry*>(data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            FUN_141b41e60(&items[i].name);
            FUN_1426f0960(&items[i]);
        }
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14271afb0
