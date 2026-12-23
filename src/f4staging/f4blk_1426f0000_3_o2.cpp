// src/f4staging/f4blk_1426f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <atomic>

// @f4 0x1426f30d0
namespace f4m_1426f30d0 {
// Shifts the slots above index up by one in both 64-bit arrays.
void FUN_1426f30d0(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_1426f30d0

// @f4 0x1426f3140
namespace f4m_1426f3140 {
struct Object;
class Type1_18;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Member28_Object
{
	char data[0x10];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	BSFixedString k10;
	Type1_18* p18;
	BSFixedString k20;
	Member28_Object k28;
	Member38_Object k38;
};

class Type1_18
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern void* DAT_143079e08[];
void FUN_1426f4a20(Object*, unsigned int);
void FUN_14054e110(void*, unsigned char);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_1426fcdc0(Object*);

void FUN_1426f3140(Object* apThis)
{
	apThis->pVtable = DAT_143079e08;
	FUN_1426f4a20(apThis, 0);
	FUN_14054e110(&apThis->k28, 1);
	FUN_141b10fc0(&apThis->k38);
	FUN_141b11250(&apThis->k28);
	apThis->k20.~BSFixedString();
	Type1_18* v0 = apThis->p18;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	apThis->k10.~BSFixedString();
	FUN_1426fcdc0(apThis);
}
}   // namespace f4m_1426f3140

// @f4 0x1426f31c0
namespace f4m_1426f31c0 {
namespace BSScript {
class ObjectTypeInfo;
class TypeInfo {
public:
    enum class RawType : uint32_t { kObject = 1, kStruct = 7 };
};

// src: RTTI and the modding community script type interface.
TypeInfo::RawType GetRawType(const ObjectTypeInfo*)
{
    return TypeInfo::RawType::kObject;
}
}
}   // namespace f4m_1426f31c0

// @f4 0x1426f31d0
namespace f4m_1426f31d0 {
namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    const char* QString() const;

private:
    BSStringPool::Entry* entry;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct BSIntrusiveRefCounted {
    mutable volatile uint32_t refCount;
};

namespace BSScript {
class TypeInfo {
public:
    enum RawType : uint32_t;

private:
    uintptr_t type;
};

class IComplexType : public BSIntrusiveRefCounted {
public:
    virtual ~IComplexType();
    virtual TypeInfo::RawType GetRawType() const = 0;
};

class PropertyGroupInfo;

class ObjectTypeInfo : public IComplexType {
public:
    bool HasUserFlag(const BSFixedString& name, bool requireValid) const;
    bool GetVariableIsConst(const BSFixedString& name, bool requireValid) const;

private:
    class UserFlagInfo {
    public:
        // The flag value occupies the low bit of the interned name pointer.
        union {
            BSFixedString name;
            bool isSet : 1;
        };
    };

    struct VariableInfo {
        BSFixedString name;
        TypeInfo type;
        bool isConst;
    };

    template <class T>
    const T* LinearSearch(const T* entries, unsigned count, const char* name) const;
    template <class T>
    const T* BinarySearch(const T* entries, unsigned count, const char* name) const;

    enum { kLinkedInvalid = 2, kLinkedValid = 3 };
    BSFixedString name;
    BSTSmartPointer<ObjectTypeInfo> parent;
    BSFixedString docString;
    BSTArray<BSTSmartPointer<PropertyGroupInfo> > propertyGroups;
    uint32_t linkState : 2;
    uint32_t isConst : 1;
    uint32_t userFlagCount : 5;
    uint32_t variableCount : 10;
    uint32_t variableUserFlagBits : 6;
    uint32_t initialValueCount : 10;
    uint32_t propertyCount : 10;
    uint32_t staticFunctionCount : 9;
    uint32_t emptyStateFunctionCount : 11;
    uint32_t namedStateCount : 7;
    uint32_t initialStateIndex : 7;
    void* data;
};

// src: PC_PDB_2019 0x1426f31d0
bool ObjectTypeInfo::HasUserFlag(const BSFixedString& name, bool requireValid) const
{
    bool result = false;
    if (linkState == kLinkedValid || (!requireValid && linkState == kLinkedInvalid)) {
        const UserFlagInfo* flag = LinearSearch(static_cast<const UserFlagInfo*>(data), userFlagCount, name.QString());
        if (flag)
            result = flag->isSet;
    }
    return result;
}
}
}   // namespace f4m_1426f31d0

// @f4 0x1426f3240
namespace f4m_1426f3240 {
struct Object;

struct Object
{
    bool pad0[0x40];
    int m40;
    char pad44[0xc];
    void* __restrict m50;
};

void* FUN_141b41fe0(void*, void*, unsigned char, int32_t);
void* FUN_1426f9110(Object*, void*, uint32_t, void*) throw();
uint32_t FUN_1426f3240(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    void* result;
    void* result2;
    if ((3 & apArg1->m40) != 3)
    {
        if (!(apArg3 == 0 && (apArg1->m40 & 3) == 2))
        {
            goto L_60;
        }
    }
    result = FUN_141b41fe0(apArg2, apArg2, apArg3, 3 & apArg1->m40);
    result2 = FUN_1426f9110(apArg1, (&apArg1->m50)[0], ((unsigned int)apArg1->m40 >> 3) & 0x1fu, result);
    if (result2)
    {
        int64_t ecx = (int32_t)result2 - (int)apArg1->m50;
        int eax = 0x1;
        eax <<= (ecx >> 3);
        return eax;
        L_60: ;
    }
    return 0;
}
}   // namespace f4m_1426f3240

// @f4 0x1426f32b0
namespace f4m_1426f32b0 {
// src: PC_PDB_2019 0x1426f32b0

class BSFixedString {
public:
    void* pData;
    char const* QString() const;
};

namespace BSScript {
    class ObjectTypeInfo {
    public:
        struct VariableInfo {
            char pad[24];
        };

        char pad00[64];

        unsigned int eLinkedValid : 2;
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
        unsigned int uiVariableUserFlagCount : 6;
        unsigned int pad40_rest : 8;

        unsigned int uiInitialValueCount : 10;
        unsigned int uiPropertyCount : 10;
        unsigned int uiStaticFunctionCount : 9;
        unsigned int pad44_rest : 3;

        unsigned int uiEmptyStateMemberFunctionCount : 11;
        unsigned int uiNamedStateCount : 7;
        unsigned int uiInitialState : 7;
        unsigned int pad48_rest : 7;

        void* pData;

        // src: PC_PDB_2019 0x1426f32b0
        bool HasVariable(BSFixedString const& asName, bool abCheckValid) const;

    private:
        template <class T>
        T const* BinarySearch(T const* a_data, unsigned int a_count, char const* a_name) const;
    };

    // src: PC_PDB_2019 0x1426f32b0
    bool ObjectTypeInfo::HasVariable(BSFixedString const& asName, bool abCheckValid) const
    {
        if (eLinkedValid == 3 || (!abCheckValid && eLinkedValid == 2)) {
            char const* name = asName.QString();
            uint64_t const* flags = (uint64_t const*)pData;
            VariableInfo const* pVars = (VariableInfo const*)(flags + uiUserFlagCount);
            if (BinarySearch(pVars, uiVariableCount, name))
                return true;
        }
        return false;
    }
}
}   // namespace f4m_1426f32b0

// @f4 0x1426f3320
namespace f4m_1426f3320 {
__int64 FUN_141b41fe0(__int64);
__int64 FUN_1426f8460(__int64, __int64, int, __int64);

bool FUN_1426f3320(__int64 a0, __int64 a1, bool a2)
{
    unsigned int v1004;
    ;
    ;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1014;
    unsigned int v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    unsigned int v1028;
    __int64 v1029;
    unsigned int v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1037;
    __int64 v1046;
    ;
    __int64 v1048;
    unsigned char v1053;
    unsigned char v1062;
    unsigned char v1068;
    __int64 t5; bool vret = true;
    v1004 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 64));
    ;
    ;
    v1007 = (unsigned int)(v1004 & (unsigned int)3);
    v1008 = (__int64)((__int64)(a0));
    if (v1007 != (unsigned int)3) {
        if ((unsigned char)(a2) != (unsigned char)0) goto L1426f3387;
        if (v1007 != (unsigned int)2) goto L1426f3387;
    }
    v1009 = (__int64)((__int64)(a1));
    v1014 = (__int64)FUN_141b41fe0((__int64)(v1009));
    v1023 = (unsigned int)(*(int*)((char*)(v1008) + 64));
    v1024 = (unsigned int)(v1023);
    v1025 = (__int64)(v1014);
    v1026 = (__int64)(*(__int64*)((char*)(v1008) + 80));
    v1027 = (__int64)((unsigned __int64)(v1024) >> (unsigned char)3);
    v1028 = (unsigned int)(v1023 >> (unsigned char)8);
    v1029 = (unsigned int)((unsigned int)(v1027) & (unsigned int)31);
    v1030 = (unsigned int)(v1028 & (unsigned int)1023);
    t5 = (__int64)(v1029 << (int)3);
    v1031 = (__int64)(v1026 + t5);
    v1032 = (__int64)(v1008);
    v1037 = (__int64)FUN_1426f8460((__int64)(v1032), (__int64)(v1031), (int)((int)(v1030)), (__int64)(v1025));
    if (v1037 != (__int64)0) goto L1426f33b2;
    L1426f3387:;
    v1046 = (__int64)(*(__int64*)((char*)(v1008) + 24));
    if (v1046 != (__int64)0) {
        ;
        v1048 = (__int64)((a1));
        v1053 = ((((unsigned char)FUN_1426f3320((__int64)(v1046), (__int64)(v1048), (int)((int)(((unsigned char)(a2)))))) != 0) != 0) != 0;
        if (v1053 != (unsigned char)0) goto L1426f33b2;
    }
    v1062 = (unsigned char)((unsigned char)0);
    vret = false; goto L_ret;
    L1426f33b2:;
    v1068 = (unsigned char)((unsigned char)1);
    L_ret:; return vret;
}
}   // namespace f4m_1426f3320

// @f4 0x1426f33d0
namespace f4m_1426f33d0 {
struct BSFixedString
{
	const void* FUN_141b41fe0() const;  // the interned string key

	const char* data;  // 00
};

namespace BSScript
{
	struct TypeInfo
	{
		TypeInfo() : raw(0) { rawType = 0; }

		union
		{
			uint64_t raw;      // 00
			uint32_t rawType;  // 00
		};
	};

	struct NamedTypeEntry
	{
		const void* name;  // 00
		uint64_t    type;  // 08
	};

	// src: reasoned - looks a member's type up by name in the type's member table.
	struct ObjectTypeInfo
	{
		NamedTypeEntry* FUN_1426f8460(void** a_first, uint32_t a_count, const void* a_key);
		TypeInfo FUN_1426f33d0(const BSFixedString& a_name, bool a_allowPartial);

		uint64_t unk00;  // 00
		uint64_t unk08;  // 08
		uint64_t unk10;  // 10
		uint64_t unk18;  // 18
		uint64_t unk20;  // 20
		uint64_t unk28;  // 28
		uint64_t unk30;  // 30
		uint64_t unk38;  // 38
		uint32_t linkState : 2;     // 40
		uint32_t unk40_2 : 1;
		uint32_t firstEntry : 5;
		uint32_t entryCount : 10;
		uint32_t unk40_18 : 14;
		uint32_t unk44;             // 44
		uint64_t unk48;             // 48
		void**   members;           // 50
	};

	TypeInfo ObjectTypeInfo::FUN_1426f33d0(const BSFixedString& a_name, bool a_allowPartial)
	{
		TypeInfo result;
		uint32_t state = linkState;
		if (state == 3 || (!a_allowPartial && state == 2)) {
			const void* key = a_name.FUN_141b41fe0();
			void** first = members + firstEntry;
			uint32_t count = entryCount;
			NamedTypeEntry* entry = FUN_1426f8460(first, count, key);
			if (entry)
				result.raw = entry->type;
		}
		return result;
	}
}
}   // namespace f4m_1426f33d0

// @f4 0x1426f3620
namespace f4m_1426f3620 {
namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    const char* QString() const;

private:
    BSStringPool::Entry* entry;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct BSIntrusiveRefCounted {
    mutable volatile uint32_t refCount;
};

namespace BSScript {
class TypeInfo {
public:
    enum RawType : uint32_t;

private:
    uintptr_t type;
};

class IComplexType : public BSIntrusiveRefCounted {
public:
    virtual ~IComplexType();
    virtual TypeInfo::RawType GetRawType() const = 0;
};

class PropertyGroupInfo;

class ObjectTypeInfo : public IComplexType {
public:
    bool HasUserFlag(const BSFixedString& name, bool requireValid) const;
    bool GetVariableIsConst(const BSFixedString& name, bool requireValid) const;

private:
    class UserFlagInfo {
    public:
        // The flag value occupies the low bit of the interned name pointer.
        union {
            BSFixedString name;
            bool isSet : 1;
        };
    };

    struct VariableInfo {
        BSFixedString name;
        TypeInfo type;
        bool isConst;
    };

    template <class T>
    const T* LinearSearch(const T* entries, unsigned count, const char* name) const;
    template <class T>
    const T* BinarySearch(const T* entries, unsigned count, const char* name) const;

    enum { kLinkedInvalid = 2, kLinkedValid = 3 };
    BSFixedString name;
    BSTSmartPointer<ObjectTypeInfo> parent;
    BSFixedString docString;
    BSTArray<BSTSmartPointer<PropertyGroupInfo> > propertyGroups;
    uint32_t linkState : 2;
    uint32_t isConst : 1;
    uint32_t userFlagCount : 5;
    uint32_t variableCount : 10;
    uint32_t variableUserFlagBits : 6;
    uint32_t initialValueCount : 10;
    uint32_t propertyCount : 10;
    uint32_t staticFunctionCount : 9;
    uint32_t emptyStateFunctionCount : 11;
    uint32_t namedStateCount : 7;
    uint32_t initialStateIndex : 7;
    void* data;
};

// src: PC_PDB_2019 0x1426f3620
bool ObjectTypeInfo::GetVariableIsConst(const BSFixedString& name, bool requireValid) const
{
    bool result = false;
    if (linkState == kLinkedValid || (!requireValid && linkState == kLinkedInvalid)) {
        // In linked data the variable records immediately follow the user flags.
        const char* key = name.QString();
        const UserFlagInfo* flags = static_cast<const UserFlagInfo*>(data);
        const VariableInfo* variables = reinterpret_cast<const VariableInfo*>(flags + userFlagCount);
        const VariableInfo* variable = BinarySearch(variables, variableCount, key);
        if (variable)
            result = variable->isConst;
    }
    return result;
}
}
}   // namespace f4m_1426f3620

// @f4 0x1426f36a0
namespace f4m_1426f36a0 {
struct Entry_1426f36a0
{
    uint8_t unk00[0x10];
    bool    value; // 0x10
};

struct Object_1426f36a0;
Entry_1426f36a0* FUN_1426f78d0(Object_1426f36a0* object, void* key, bool flag, uint32_t mode);

struct Object_1426f36a0
{
    bool FUN_1426f36a0(void* key, bool flag);

    uint8_t  unk00[0x40];
    uint32_t mode; // 0x40, low two bits
};

bool Object_1426f36a0::FUN_1426f36a0(void* key, bool flag)
{
    uint32_t m = mode & 3;
    if (m == 3 || (!flag && m == 2))
    {
        Entry_1426f36a0* entry = FUN_1426f78d0(this, key, flag, m);
        if (entry)
        {
            return entry->value;
        }
    }
    return false;
}
}   // namespace f4m_1426f36a0

// @f4 0x1426f36e0
namespace f4m_1426f36e0 {
struct Node_1426f36e0;

struct Container_1426f36e0 {
    uint8_t unk00[0x40];
    uint32_t flags;          
    uint8_t unk44[0xc];
    void* base;              
};

void* FUN_141b41fe0(void* arg);
void* FUN_1426f9110(Container_1426f36e0* container, void* base, uint32_t index, void* arg);
uint32_t FUN_1426f3450(Container_1426f36e0* container, Node_1426f36e0* node, uint8_t flag);

bool FUN_1426f36e0(Container_1426f36e0* container, Node_1426f36e0* node, void* arg, bool flag)
{
    uint32_t mode = container->flags & 3;
    uint32_t mask = 0;

    if (mode == 3 || (!flag && mode == 2)) {
        void* result = FUN_141b41fe0(arg);
        uint32_t index = (container->flags >> 3) & 0x1f;
        void* found = FUN_1426f9110(container, container->base, index, result);
        if (found != 0) {
            int64_t diff = (int64_t)((uintptr_t)found - (uintptr_t)container->base);
            int shift = (int)(diff >> 3);
            mask = 1u << shift;
        }
    }

    uint32_t result = FUN_1426f3450(container, node, flag);
    return (mask & result) != 0;
}
}   // namespace f4m_1426f36e0

// @f4 0x1426f3790
namespace f4m_1426f3790 {
uint32_t FUN_1426f4780(void* object, void* key);
void FUN_1426f37e0(void* object, uint32_t index, void* value, bool flag);

// Looks up the key's index (FUN_1426f4780) and runs FUN_1426f37e0 with it.
void FUN_1426f3790(void* object, void* key, void* value, bool flag)
{
    FUN_1426f37e0(object, FUN_1426f4780(object, key), value, flag);
}
}   // namespace f4m_1426f3790

// @f4 0x1426f37e0
namespace f4m_1426f37e0 {
// Linked state of a script type inside its type hierarchy.  src: PDB 1.10.155
enum LinkValidState
{
    kNotLinked = 0,
    kCurrentlyLinking = 1,
    kLinkedInvalid = 2,
    kLinkedValid = 3
};

// Reference count of an object several owners may share.  src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    uint32_t uiRefCount;  // 0x00
};

// A counted string handle.  src: PDB 1.10.155
struct BSFixedString
{
    const char* pStr;  // 0x00
};

// Refcount policy of a smart pointer that counts through the object.  src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
};

// A pointer that keeps the object it points at alive.  src: PDB 1.10.155
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;  // 0x00
};

// A dynamic array: the allocator's block, and the element count.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

namespace BSScript
{
    class IComplexType;
    class ObjectTypeInfo;
    class PropertyGroupInfo;
    class Variable;

    // The type of a script value.  src: PDB 1.10.155
    class TypeInfo
    {
    public:
        union
        {
            uint32_t eRawType;             // 0x00
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // A script value: its type and its payload.  src: PDB 1.10.155
    class Variable
    {
        friend class ObjectTypeInfo;

    private:
        void Assign(const Variable& arOther);

        TypeInfo VarType;    // 0x00
        uint64_t uiValue;    // 0x08
    };

    // One member variable of a script type.  src: PDB 1.10.155
    struct VariableInfo
    {
        BSFixedString name;  // 0x00
        TypeInfo type;       // 0x08
        bool isConst;        // 0x10
    };

    // One user flag word of a script type.  src: PDB 1.10.155
    struct UserFlagInfo
    {
        uint64_t uiData;  // 0x00
    };

    // The initial value of one member variable.  src: PDB 1.10.155
    struct InitialValueInfo
    {
        uint32_t uiVariableIndex;  // 0x00
        Variable initialValue;     // 0x08
    };
}

namespace BSScript
{
    // Base of every script type object.  src: PDB 1.10.155
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
    };

    // A script object type: its variables, properties and parent type.  src: PDB 1.10.155
    class ObjectTypeInfo : public IComplexType
    {
    public:
        // Finds the initial value the type (or one of its parents) gives a member variable.
        bool GetVariableInitialValue(uint32_t auiVarIndex, Variable& arInitialValue, bool abCheckValid) const;

        BSFixedString sName;                                                       // 0x10
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;  // 0x18
        BSFixedString sDocString;                                                  // 0x20
        BSTArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kPropertyGroups;  // 0x28
        uint32_t eLinkedValid : 2;             // 0x40: LinkValidState
        uint32_t bConst : 1;
        uint32_t uiUserFlagCount : 5;
        uint32_t uiVariableCount : 10;
        uint32_t uiVariableUserFlagCount : 6;
        uint32_t uiInitialValueCount : 10;     // 0x44
        uint32_t uiPropertyCount : 10;
        uint32_t uiStaticFunctionCount : 9;
        uint32_t uiEmptyStateMemberFunctionCount : 11;  // 0x48
        uint32_t uiNamedStateCount : 7;
        uint32_t uiInitialState : 7;
        void* pData;                           // 0x50: the user flags, then the variables, then the initial values
    };
}

// src: PC_PDB_2019 0x1426f37e0
bool BSScript::ObjectTypeInfo::GetVariableInitialValue(uint32_t auiVarIndex, BSScript::Variable& arInitialValue, bool abCheckValid) const
{
    bool bFound = false;
    if (eLinkedValid == kLinkedValid || (!abCheckValid && eLinkedValid == kLinkedInvalid))
    {
        const BSScript::InitialValueInfo* pInfo = reinterpret_cast<const BSScript::InitialValueInfo*>(
            reinterpret_cast<const char*>(pData) + uiVariableCount * sizeof(BSScript::VariableInfo) + uiUserFlagCount * sizeof(BSScript::UserFlagInfo));
        const BSScript::InitialValueInfo* pEnd = pInfo + uiInitialValueCount;

        while (pInfo != pEnd && !bFound)
        {
            if (pInfo->uiVariableIndex == auiVarIndex)
            {
                bFound = true;
                arInitialValue.Assign(pInfo->initialValue);
            }
            ++pInfo;
        }

        if (!bFound && pParentTypeInfo.pPtr != nullptr)
            bFound = pParentTypeInfo.pPtr->GetVariableInitialValue(auiVarIndex, arInitialValue, abCheckValid);
    }
    return bFound;
}
}   // namespace f4m_1426f37e0

// @f4 0x1426f38d0
namespace f4m_1426f38d0 {
// src: PC_PDB_2019 0x1426f38d0
struct PropertyInfoX;
void* FUN_1426f83d0(const void* self, void* base, unsigned int count, const char* name);
class BSFixedString {
public:
    const char* QString() const;
    void* pData;
};
namespace BSScript {
class IComplexType { public: virtual ~IComplexType(); int pad; };
class ObjectTypeInfo : public IComplexType {
public:
    struct PropertyInfo { char pad[0x18]; };
    bool HasProperty(const BSFixedString& asName, bool abCheckValid) const;
    BSFixedString sName; void* pParent; BSFixedString sDoc; void* kPG[3];
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int pad2;
    void* pData;
};
bool ObjectTypeInfo::HasProperty(const BSFixedString& asName, bool abCheckValid) const {
    if (eLinkedValid == 3 || (!abCheckValid && eLinkedValid == 2)) {
        const char* n = asName.QString();
        size_t idx = (size_t)uiInitialValueCount + (size_t)uiVariableCount;
        PropertyInfo* base = (PropertyInfo*)((char*)pData + 8 * (idx * 3 + (size_t)uiUserFlagCount));
        if (FUN_1426f83d0(this, base, uiPropertyCount, n)) return true;
    }
    return false;
}
}
}   // namespace f4m_1426f38d0

// @f4 0x1426f3970
namespace f4m_1426f3970 {
struct Result_FUN_1426f3970 {
	void* unk00;
};

struct Entry_FUN_1426f3970 {
	uint64_t unk00;
	uint64_t value;
};

struct Grid_FUN_1426f3970 {
	uint8_t unk00[0x40];
	uint32_t packedA;
	uint32_t packedB;
	uint8_t unk48[8];
	uint64_t* cells;

	Entry_FUN_1426f3970* FUN_1426f83d0(uint64_t* cell, uint32_t level, void* extra);
	Result_FUN_1426f3970* FUN_1426f3970(Result_FUN_1426f3970* out, void* key, bool strict);
};

void FUN_1405498a0(Result_FUN_1426f3970* out);
void* FUN_141b41fe0(void* key);
void FUN_14054b350(Result_FUN_1426f3970* out, void* value);

Result_FUN_1426f3970* Grid_FUN_1426f3970::FUN_1426f3970(Result_FUN_1426f3970* out, void* key, bool strict)
{
	FUN_1405498a0(out);
	uint32_t kind = packedA & 3;
	if (kind == 3 || (!strict && kind == 2)) {
		void* extra = FUN_141b41fe0(key);
		size_t index = ((packedB & 0x3ff) + (((uint64_t)packedA >> 8) & 0x3ff)) * 3;
		index += ((uint64_t)packedA >> 3) & 0x1f;
		Entry_FUN_1426f3970* found = FUN_1426f83d0(&cells[index], (packedB >> 10) & 0x3ff, extra);
		if (found)
			FUN_14054b350(out, &found->value);
	}
	return out;
}
}   // namespace f4m_1426f3970

// @f4 0x1426f3a40
namespace f4m_1426f3a40 {
// src: PC_PDB_2019 0x1426f3a40

class BSFixedString {
public:
    const char* QString() const;
    void* pData;
};

namespace BSScript {

class ObjectTypeInfo {
private:
    struct UserFlagInfo {
        uint64_t padding;
    };

    struct VariableInfo {
        uint64_t padding[3];
    };

    struct InitialValueInfo {
        uint64_t padding[3];
    };

public:
    struct PropertyInfo {
        uint8_t padding[0x3c];
        uint32_t uiUserFlags;
    };

private:
    uint8_t pad00[0x40];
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

    template <class T>
    const T* BinarySearch(const T* apArray, unsigned int auiCount, const char* apName) const;

    const UserFlagInfo* GetUserFlagIter() const {
        return reinterpret_cast<const UserFlagInfo*>(pData);
    }

    const VariableInfo* GetVariableIter() const {
        return reinterpret_cast<const VariableInfo*>(GetUserFlagIter() + uiUserFlagCount);
    }

    const InitialValueInfo* GetInitialValueIter() const {
        return reinterpret_cast<const InitialValueInfo*>(GetVariableIter() + uiVariableCount);
    }

    const PropertyInfo* GetPropertyIter() const {
        return reinterpret_cast<const PropertyInfo*>(GetInitialValueIter() + uiInitialValueCount);
    }

public:
    unsigned int GetUserFlagValue(const BSFixedString& asFlagName, bool abCheckValid) const;
    bool PropertyHasUserFlag(const BSFixedString& asName, const BSFixedString& asFlagName, bool abCheckValid) const;
};

bool ObjectTypeInfo::PropertyHasUserFlag(
    const BSFixedString& asName,
    const BSFixedString& asFlagName,
    bool abCheckValid) const {
    bool bRet = false;
    if (eLinkedValid == 3 || (!abCheckValid && eLinkedValid == 2)) {
        const char* pName = asName.QString();
        const PropertyInfo* pProp = BinarySearch<PropertyInfo>(GetPropertyIter(), uiPropertyCount, pName);
        if (pProp) {
            uint32_t uiFlags = pProp->uiUserFlags;
            if (uiFlags != 0) {
                bRet = (uiFlags & GetUserFlagValue(asFlagName, abCheckValid)) != 0;
            }
        }
    }
    return bRet;
}

}
}   // namespace f4m_1426f3a40

// @f4 0x1426f3b30
namespace f4m_1426f3b30 {
namespace BSStringPool { struct Entry; }
class BSFixedString {
public:
    BSStringPool::Entry* pData;
    const char* QString() const;
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer;

namespace BSScript {
class IFunction {
public:
    virtual ~IFunction();
    virtual const BSFixedString& GetName() const = 0;
    virtual const BSFixedString& GetObjectTypeName() const = 0;
    virtual const BSFixedString& GetStateName() const = 0;
    virtual void GetReturnType() const = 0;
    virtual void GetParamCount() const = 0;
    virtual void GetParam() const = 0;
    virtual void GetStackFrameSize() const = 0;
    virtual bool IsNative() const = 0;
    virtual bool IsStatic() const = 0;
};

class ObjectTypeInfo {
    struct FunctionNode { FunctionNode* next; IFunction* function; };
    char typeInfoAndMetadata[64];
    unsigned eLinkedValid : 2;
    unsigned counts[2];
    void* pData;
    const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* FindLinkedStaticFunction(const char*) const;
    IFunction* FindUnlinkedFunction(bool wantStatic, const BSFixedString& state, const BSFixedString& name) const {
        IFunction* found = 0;
        FunctionNode* node = static_cast<FunctionNode*>(pData);
        while (node && !found) {
            IFunction* fn = node->function;
            if (fn && fn->GetName() == name &&
                (wantStatic ? fn->IsStatic() : !fn->IsStatic() && fn->GetStateName() == state))
                found = fn;
            else
                node = node->next;
        }
        return found;
    }
public:
    bool HasStaticFunction(const BSFixedString& asName, bool abCheckValid) const;
};

// src: PC_PDB_2019 0x1426f3b30
bool ObjectTypeInfo::HasStaticFunction(const BSFixedString& asName, bool abCheckValid) const {
    // Q14: The shared result local preserves the original register allocation.
    bool hasFunction = false;
    if (eLinkedValid == 3 || (!abCheckValid && eLinkedValid == 2))
        hasFunction = FindLinkedStaticFunction(asName.QString()) != 0;
    else if (eLinkedValid == 0 && !abCheckValid)
        hasFunction = FindUnlinkedFunction(true, asName, asName) != 0;
    return hasFunction;
}
}
}   // namespace f4m_1426f3b30

// @f4 0x1426f3c20
namespace f4m_1426f3c20 {
class BSFixedString {public: const void* pData;const char* QString() const; inline bool operator==(const BSFixedString& other) const {return pData==other.pData;}};
struct BSTSmartPointerIntrusiveRefCount {};
namespace BSScript {class IFunction;}
template<class T,class P> class BSTSmartPointer {
public:T* pPtr;
 inline BSTSmartPointer& operator=(const BSTSmartPointer& other) {
  T* incoming=other.pPtr;T* previous=pPtr;
  if(incoming!=previous) {
   if(incoming) _InterlockedIncrement(&incoming->m_refCount);
   pPtr=incoming;
   if(previous && _InterlockedDecrement(&previous->m_refCount)==0) previous->vtable->Destroy(previous,1);
  }
  return *this;
 }
};
typedef BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount> FunctionPointer;
extern void FUN_1426fa2c0(FunctionPointer*,BSScript::IFunction*);
namespace BSScript {
struct FunctionVTable {
 void (*Destroy)(IFunction*,unsigned int);
 const BSFixedString& (*GetName)(const IFunction*);
 void* reserved[7];
 bool (*GetIsStatic)(const IFunction*);
};
class IFunction {public:FunctionVTable* vtable;volatile long m_refCount;};
struct StaticFunctionMatcher {
 const BSFixedString& name;
 inline int operator()(IFunction* function) const {
  if(function && function->vtable->GetName(function)==name)
   return function->vtable->GetIsStatic(function);
  return 0;
 }
};
struct UnlinkedFunctionNode {UnlinkedFunctionNode* next;IFunction* function;};
class ObjectTypeInfo {
 unsigned char base[0x40];
 unsigned int eLinkedValid;
 unsigned char packedCounts[12];
 void* pData;
 const FunctionPointer* FindLinkedStaticFunction(const char*) const;
public:bool GetStaticFunction(const BSFixedString&,FunctionPointer&,bool) const;
};
// src: PC_PDB_2019 0x1426f3c20
bool ObjectTypeInfo::GetStaticFunction(const BSFixedString& name,FunctionPointer& output,bool checkValid) const
{
 unsigned int state=eLinkedValid&3;
 bool result=false;
 if(state==3 || (!checkValid && state==2)) {
  const FunctionPointer* linked=FindLinkedStaticFunction(name.QString());
  if(linked) { output=*linked; result=true; }
 }
 else if(state==0 && !checkValid) {
  UnlinkedFunctionNode* node=static_cast<UnlinkedFunctionNode*>(pData);
  IFunction* found=0;
  StaticFunctionMatcher matches={name};
  while(node) {
   if(found) break;
   IFunction* function=node->function;
   if(matches(function)) found=function;
   else node=node->next;
  }
  if(found) {FUN_1426fa2c0(&output,found);result=true;}
 }
 return result;
}
}
}   // namespace f4m_1426f3c20

// @f4 0x1426f3d70
namespace f4m_1426f3d70 {
// src: PC_PDB_2019 0x1426f3d70

class BSFixedString {
public:
    const char* QString() const;
    void* pData;
};

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct SmartPtrSlot {
    T* pObject;
};

namespace BSScript {

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual void Destroy(uint32_t aFlags) = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf0A() = 0;
    virtual void vf0B() = 0;
    virtual uint32_t GetUserFlags() const = 0;
};

class ObjectTypeInfo {
public:
    struct UserFlagInfo {
        BSFixedString sName;
    };

    bool StaticFunctionHasUserFlag(BSFixedString const& asName, BSFixedString const& asFlagName, bool abCheckValid) const;

    uint8_t pad00[0x40];
    uint32_t eLinkedValid : 2;
    uint32_t bConst : 1;
    uint32_t uiUserFlagCount : 5;
    uint32_t uiVariableCount : 10;
    uint32_t uiVariableUserFlagCount : 6;
    uint32_t uiInitialValueCount : 10;
    uint32_t uiPropertyCount : 10;
    uint32_t uiStaticFunctionCount : 9;
    uint32_t uiEmptyStateMemberFunctionCount : 11;
    uint32_t uiNamedStateCount : 7;
    uint32_t uiInitialState : 7;
    uint8_t pad4C[4];
    void* pData;
};

} // namespace BSScript

extern "C" {
bool FUN_1426f3c20(const BSScript::ObjectTypeInfo* apThis, const BSFixedString& asName, SmartPtrSlot<BSScript::IFunction>& arFunction, bool abCheckValid);
const char* FUN_141b41fe0(const BSFixedString* apStr);
const BSScript::ObjectTypeInfo::UserFlagInfo* FUN_1426f9110(const BSScript::ObjectTypeInfo* apThis, const BSScript::ObjectTypeInfo::UserFlagInfo* apBase, uint32_t auiCount, const char* apName);
}

// src: PC_PDB_2019 0x1426f3d70
bool BSScript::ObjectTypeInfo::StaticFunctionHasUserFlag(BSFixedString const& asName, BSFixedString const& asFlagName, bool abCheckValid) const {
    bool bResult = false;
    SmartPtrSlot<IFunction> spfunc;
    spfunc.pObject = nullptr;
    bool bFound = FUN_1426f3c20(this, asName, spfunc, abCheckValid);
    IFunction* pFunc = spfunc.pObject;
    if (bFound) {
        uint32_t uiFlags = pFunc->GetUserFlags();
        if (uiFlags != 0) {
            uint32_t uiFlagMask = 0;
            if (eLinkedValid == 3) {
                const char* pFlagName = FUN_141b41fe0(&asFlagName);
                const UserFlagInfo* pFound = FUN_1426f9110(this, static_cast<const UserFlagInfo*>(pData), uiUserFlagCount, pFlagName);
                if (pFound != nullptr) {
                    uiFlagMask = 1 << (pFound - static_cast<const UserFlagInfo*>(pData));
                }
            }
            bResult = (uiFlags & uiFlagMask) != 0;
        }
    }
    if (pFunc) {
        if (_InterlockedDecrement(&pFunc->uiRefCount) == 0) {
            spfunc.pObject->Destroy(1);
        }
    }
    return bResult;
}
}   // namespace f4m_1426f3d70

// @f4 0x1426f3e50
namespace f4m_1426f3e50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    int m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
};

extern void* DAT_14671e608;
void* FUN_141b41fe0(Object2*, Object2*, unsigned char, int);
void* FUN_1426fb4b0(Object*, void*);

bool FUN_1426f3e50(Object* apArg1, Object2* apArg2, unsigned char apArg3)
{
    if ((apArg1->m40 & 3) != 3)
    {
        if (apArg3 != 0 || (apArg1->m40 & 3) != 2)
        {
            return false;
        }
    }
    if ((void*)DAT_14671e608 == (void*)apArg2->m0)
    {
        return true;
    }
    void* result = FUN_141b41fe0(apArg2, apArg2, apArg3, apArg1->m40 & 3);
    void* result2 = FUN_1426fb4b0(apArg1, result);
    return (result2 != 0);
}
}   // namespace f4m_1426f3e50

// @f4 0x1426f3ec0
namespace f4m_1426f3ec0 {
// src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;  // 00
};

// src: PDB 1.10.155
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    const char* QString() const;
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

    BSStringPool::Entry* pData;
};

// BSTArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct PropertyGroupArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

extern const BSFixedString DAT_14671e608;  // src: PDB 1.10.155 (the empty state's name)

namespace BSScript
{
class PropertyGroupInfo;

// src: CommonLibF4 (vtable order: destructor, GetName, GetObjectTypeName, GetStateName, ...)
class IFunction
{
public:
    virtual ~IFunction();                                                               // 00
    virtual const BSFixedString& GetName() const = 0;                                             // 01
    virtual const BSFixedString& GetObjectTypeName() const = 0;                                   // 02
    virtual const BSFixedString& GetStateName() const = 0;                                        // 03
    virtual unsigned int GetReturnType() const = 0;                                               // 04
    virtual unsigned int GetParamCount() const = 0;                                               // 05
    virtual void GetParam(unsigned int auiParam, BSFixedString& arName, void* apType) const = 0;  // 06
    virtual unsigned int GetStackFrameSize() const = 0;                                           // 07
    virtual bool GetIsNative() const = 0;                                                         // 08
    virtual bool GetIsStatic() const = 0;                                                         // 09
};

// src: PDB 1.10.155
class IComplexType
{
public:
    virtual ~IComplexType();  // 00

    unsigned int uiRefCount;  // 08
};

// src: PDB 1.10.155
class ObjectTypeInfo : public IComplexType
{
public:
    typedef BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> FunctionPtr;

    // src: PDB 1.10.155
    struct NamedStateInfo
    {
        BSFixedString name;                      // 00
        unsigned int uiMemberFunctionCount : 9;  // 08
        unsigned int uiMemberFunctionOffset : 23;

        unsigned int GetMemberFunctions(const FunctionPtr*& functions) const
        {
            functions = reinterpret_cast<const FunctionPtr*>(
                reinterpret_cast<const char*>(this) + uiMemberFunctionOffset);
            return uiMemberFunctionCount;
        }
    };

    // src: PDB 1.10.155
    struct UnlinkedNativeFunction
    {
        UnlinkedNativeFunction* pNext;                                        // 00
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> spFunc;  // 08
    };

    // src: PDB 1.10.155
    enum LinkValidState
    {
        NOT_LINKED = 0x0,
        CURRENTLY_LINKING = 0x1,
        LINKED_INVALID = 0x2,
        LINKED_VALID = 0x3
    };

    // src: PC_PDB_2019 0x1426f3ec0
    bool HasStateFunction(const BSFixedString& asStateName, const BSFixedString& asFunctionName, bool abCheckValid) const;

private:
    const FunctionPtr* FindLinkedEmptyStateMemberFunction(const char* apcFunctionName) const;
    const NamedStateInfo* FindLinkedState(const char* apcStateName) const;

    template <class T>
    const T* BinarySearch(const T* apEntries, unsigned int auiCount, const char* apcName) const;

public:
    BSFixedString sName;                                                                // 10
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;   // 18
    BSFixedString sDocString;                                                           // 20
    PropertyGroupArray kPropertyGroups;                                                 // 28
    unsigned int eLinkedValid : 2;                                                      // 40
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;                                              // 44
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;                                  // 48
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;                                                                        // 50
};

// src: PC_PDB_2019 0x1426f3ec0
bool ObjectTypeInfo::HasStateFunction(const BSFixedString& asStateName, const BSFixedString& asFunctionName, bool abCheckValid) const
{
    const unsigned int linkedValid = eLinkedValid;
    bool result = false;

    if (linkedValid == LINKED_VALID || (!abCheckValid && linkedValid == LINKED_INVALID)) {
        if (DAT_14671e608.pData == asStateName.pData) {
            result = FindLinkedEmptyStateMemberFunction(asFunctionName.QString()) != 0;
        } else {
            const NamedStateInfo* pLinkedState = FindLinkedState(asStateName.QString());
            if (pLinkedState) {
                const char* pcFunctionName = asFunctionName.QString();
                const FunctionPtr* functions;
                const unsigned int count = pLinkedState->GetMemberFunctions(functions);
                result = BinarySearch(functions, count, pcFunctionName) != 0;
            }
        }
    } else if (linkedValid == NOT_LINKED && !abCheckValid) {
        const UnlinkedNativeFunction* pNode = static_cast<const UnlinkedNativeFunction*>(pData);
        const IFunction* pFound = 0;
        while (pNode && !pFound) {
            const IFunction* pFunc = pNode->spFunc.pPtr;
            if (pFunc && pFunc->GetName() == asFunctionName && !pFunc->GetIsStatic()
                && pFunc->GetStateName() == asStateName) {
                pFound = pFunc;
            } else {
                pNode = pNode->pNext;
            }
        }
        result = pFound != 0;
    }

    return result;
}
}
}   // namespace f4m_1426f3ec0
