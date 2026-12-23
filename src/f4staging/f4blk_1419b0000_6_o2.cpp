// src/f4staging/f4blk_1419b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <windows.h>
#include "havok_base.h"

// @f4 0x1419b60e0
namespace f4m_1419b60e0 {
class hkbBindable { public: char pad[0x29]; bool m_hasEnableChanged; };
struct hkbSyncVariableSetup { char pad[8]; };
struct hkbBehaviorGraph { char pad0[0xc8]; void* m_rootGenerator; char pad1[0x1ac - 0xd0]; bool m_hasChanged; bool m_changed2; };

struct hkbVariableBindingSet {
	struct Binding { char pad[0x10]; int m_memberOffset; char pad2[0x28 - 0x14]; };
	void* vptr; char pad[8];
	Binding* m_data; int m_size; int m_cap; int m_indexOfBindingToEnable;
	void copyVariablesToMembers(hkbSyncVariableSetup& syncVariableSetup, bool reverse, hkbBindable* bindable, hkbBehaviorGraph* rootBehavior) throw();
};
struct hkbVariableBindingSetUtils {
	static void copyVariablesToMembersInternal(hkbSyncVariableSetup& syncVariableSetup, const hkbVariableBindingSet::Binding& b, bool isBindingToEnable, hkbBindable* bindable, const bool reverse);
};

// src: PC_PDB_2019 0x1419b60e0
void hkbVariableBindingSet::copyVariablesToMembers(hkbSyncVariableSetup& syncVariableSetup, bool reverse, hkbBindable* __restrict bindable, hkbBehaviorGraph* rootBehavior)
{
	if (rootBehavior->m_rootGenerator != 0) {
		const int n = m_size;
		for (int i = 0; i < n; i++) {
			const Binding& b = *(m_data + i);
			if (0 < (&b.m_memberOffset)[0]) {
				hkbVariableBindingSetUtils::copyVariablesToMembersInternal(syncVariableSetup, b, i == m_indexOfBindingToEnable, bindable, reverse);
			}
		}
		bool c;
		auto t1 = rootBehavior->m_changed2;
		if (t1 || (&bindable->m_hasEnableChanged)[0]) c = true; else c = false;
		rootBehavior->m_changed2 = c;
		if ((&rootBehavior->m_hasChanged)[0] || c) c = true;
		rootBehavior->m_hasChanged = c;
	}
}
}   // namespace f4m_1419b60e0

// @f4 0x1419b61c0
namespace f4m_1419b61c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x8];
    int m20;
    unsigned char FUN_1419b61c0(void* apArg2, Object3* apArg3, Object2* apArg4);
};

struct Object2
{
    uint8_t pad0[0x1ac];
    unsigned char m1ac;
    unsigned char m1ad;
};

struct Object3
{
    uint8_t pad0[0x29];
    unsigned char m29;
};

void FUN_1418d1750(void*, void*, unsigned char, void*, unsigned char);

unsigned char Object::FUN_1419b61c0(void* apArg2, Object3* apArg3, Object2* apArg4)
{
    auto t1 = (uint8_t*)this->m10;
    FUN_1418d1750(apArg2, t1 + (__int64)this->m20 * 40, 1, apArg3, 0);
    unsigned char value;
    if (apArg4->m1ad == 0 && apArg3->m29 == 0) {
        value = 0;
    } else {
        value = 1;
    }
    (&apArg4->m1ad)[0] = value;
    if ((&apArg4->m1ac)[0] == 0 && !value)
    {
        (&apArg4->m1ac)[0] = value;
        return value;
    }
    (&apArg4->m1ac)[0] = 1;
    return value;
}
}   // namespace f4m_1419b61c0

// @f4 0x1419b6250
namespace f4m_1419b6250 {
// src: PC_PDB_2019 0x1419b6250
class hkMemoryAllocator;
struct hkArrayUtil { static void _reserveMore(hkMemoryAllocator& a, void* arr, int elemSize) throw(); };
extern hkMemoryAllocator DAT_14382a4d0;
namespace hkString { int strCmp(const char* a, const char* b) throw(); }
class hkStringPtr {
public:
    hkStringPtr(const char* s) throw();
    hkStringPtr(const hkStringPtr& o) throw();
    ~hkStringPtr() throw();
    const char* m_s;
};
struct Binding {
    hkStringPtr memberPath;
    void* memberClass;
    int offsetInObjectPlusOne;
    int offsetInArrayPlusOne;
    int rootVariableIndex;
    int variableIndex;
    char bitIndex;
    char bindingType;
    char memberType;
    char variableType;
    char flags;
    Binding(const char* p) throw() : memberPath(p) {}
    void* operator new(unsigned long long, void* p) throw() { return p; }
    void operator delete(void*, void*) throw() {}
};
struct BindingArray {
    Binding* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkbVariableBindingSet {
public:
    char base[0x10];
    BindingArray m_bindings;
    int m_indexOfBindingToEnable;
    void addBinding(const char* memberPath, int variableIndex, int bindingType, int bitIndex);
};
void hkbVariableBindingSet::addBinding(const char* memberPath, int variableIndex, int bindingType, int bitIndex)
{
    if (hkString::strCmp(memberPath, "enable") == 0)
        m_indexOfBindingToEnable = m_bindings.m_size;
    Binding binding(memberPath);
    binding.memberClass = 0;
    binding.offsetInObjectPlusOne = 0;
    binding.offsetInArrayPlusOne = 0;
    binding.rootVariableIndex = -1;
    binding.variableIndex = variableIndex;
    binding.bitIndex = (char)bitIndex;
    binding.bindingType = (char)bindingType;
    binding.memberType = 0;
    binding.variableType = -1;
    binding.flags = 0;
    if (m_bindings.m_size == (m_bindings.m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, &m_bindings, sizeof(Binding));
    Binding* dst = m_bindings.m_data + m_bindings.m_size;
    if (dst)
        new (dst) Binding(binding);
    ++m_bindings.m_size;
}
}   // namespace f4m_1419b6250

// @f4 0x1419b6390
namespace f4m_1419b6390 {
class hkbVariableBindingSet : public hkReferencedObject {
public:
    struct Binding {
        enum BindingType {
            BINDING_TYPE_VARIABLE,
            BINDING_TYPE_CHARACTER_PROPERTY
        };

        hkStringPtr m_memberPath;
        hkUint8 m_memberMetadata[0x14];
        int m_variableIndex;
        hkInt8 m_bitIndex;
        hkEnum<BindingType, hkInt8> m_bindingType;
        hkUint8 m_typeMetadata[6];
    };

    void removeBinding(const char* memberPath, int variableIndex, Binding::BindingType bindingType, int bitIndex);

private:
    hkArray<Binding> m_bindings;
    int m_indexOfBindingToEnable;
};

// src: PC_PDB_2019 0x1419b6390
void hkbVariableBindingSet::removeBinding(const char* memberPath, int variableIndex,
                                          Binding::BindingType bindingType, int bitIndex)
{
    for (int i = 0; i < m_bindings.getSize(); ++i) {
        const Binding& binding = m_bindings[i];
        if (hkString::strCmp(binding.m_memberPath.cString(), memberPath) == 0 &&
            binding.m_variableIndex == variableIndex && binding.m_bitIndex == bitIndex &&
            binding.m_bindingType == bindingType) {
            m_bindings.removeAt(i);
            if (i == m_indexOfBindingToEnable)
                m_indexOfBindingToEnable = -1;
            else if (m_indexOfBindingToEnable == m_bindings.getSize())
                m_indexOfBindingToEnable = i;
            break;
        }
    }
}
}   // namespace f4m_1419b6390

// @f4 0x1419b64a0
namespace f4m_1419b64a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkStringPtr
{
    uint8_t unknown000[8];
    ~hkStringPtr();
};

struct Binding
{
    hkStringPtr unknown000;
    uint8_t unknown008[0x20];
};

struct hkbVariableBindingSet
{
    uint8_t unknown000[0x10];
    Binding* bindings;
    int count;
    uint8_t unknown01c[0x4];
    int unknown020;
};

void FUN_1419b64a0(hkbVariableBindingSet* object)
{
    Binding* bindings = object->bindings;
    int count = object->count;
    for (int index = count - 1; index >= 0; --index)
        bindings[index].unknown000.~hkStringPtr();
    object->unknown020 = -1;
    object->count = 0;
}
}   // namespace f4m_1419b64a0

// @f4 0x1419b6500
namespace f4m_1419b6500 {
class hkStringPtr
{
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

class hkReferencedObject
{
public:
    void* vftable;
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding
    {
        enum BindingType
        {
            BINDING_TYPE_VARIABLE = 0,
            BINDING_TYPE_CHARACTER_PROPERTY = 1
        };

        hkStringPtr m_memberPath;
        void* m_memberClass;
        int32_t m_offsetInObjectPlusOne;
        int32_t m_offsetInArrayPlusOne;
        int32_t m_rootVariableIndex;
        int32_t m_variableIndex;
        int8_t m_bitIndex;
        int8_t m_bindingType;
        uint8_t m_memberType;
        int8_t m_variableType;
        int8_t m_flags;
        uint8_t pad25[3];
    };

    struct BindingArray
    {
        Binding* m_data;
        int32_t m_size;
        int32_t m_capacityAndFlags;

        void removeAt(int32_t index)
        {
            m_data[index].~Binding();
            m_size--;
            if (m_size != index)
            {
                const uint64_t* src = reinterpret_cast<const uint64_t*>(&m_data[m_size]);
                uint64_t* dst = reinterpret_cast<uint64_t*>(&m_data[index]);
                int32_t k = 0;
                do
                {
                    dst[k] = src[k];
                    ++k;
                } while (k < 5);
            }
        }
    };

    BindingArray m_bindings;
    int32_t m_indexOfBindingToEnable;
    uint8_t m_hasOutputBinding;
    uint8_t m_initializedOffsets;

    void removeBindingsByType(Binding::BindingType bindingType);
};

// src: PC_PDB_2019 0x1419b6500
void hkbVariableBindingSet::removeBindingsByType(Binding::BindingType bindingType)
{
    for (int32_t i = 0; i < m_bindings.m_size; ++i)
    {
        if (m_bindings.m_data[i].m_bindingType == static_cast<int8_t>(bindingType) && i == m_indexOfBindingToEnable)
        {
            m_indexOfBindingToEnable = -1;
        }
    }

    for (int32_t i = 0; i < m_bindings.m_size; ++i)
    {
        if (m_bindings.m_data[i].m_bindingType == static_cast<int8_t>(bindingType))
        {
            m_bindings.removeAt(i);
        }
    }
}
}   // namespace f4m_1419b6500

// @f4 0x1419b65e0
namespace f4m_1419b65e0 {
extern uint64_t FUN_141654840(uint64_t, uint64_t);

uint64_t * FUN_1419b65e0(int64_t argument1,uint64_t argument2)
{
  int value1;
  int value2;
  int64_t value3;
  uint64_t *value4;

  value2 = 0;
  if (0 < *(int *)(argument1 + 0x18)) {
    value3 = 0;
    do {
      value4 = (uint64_t *)(*(int64_t *)(argument1 + 0x10) + value3);
      value1 = (int)FUN_141654840((uint64_t)(*value4 & 0xfffffffffffffffe), (uint64_t)(argument2));
      if (value1 == 0) {
        return value4;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x28;
    } while (value2 < *(int *)(argument1 + 0x18));
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_1419b65e0

// @f4 0x1419b6660
namespace f4m_1419b6660 {
struct hkClass;
struct hkClassMember;
struct hkbBindable;

struct hkVariant
{
    const unsigned char* m_object; // src: PDB 1.10.155
    const hkClass* m_class;        // src: PDB 1.10.155
};

struct hkArrayChar
{
    char* m_data;  // src: PDB 1.10.155
    int m_size;    // src: PDB 1.10.155
    int m_capacity;// src: PDB 1.10.155
};

struct hkbVariableBindingSet
{
    struct Binding
    {
        const char* m_memberPath;              // src: PDB 1.10.155
        const hkClass* m_memberClass;          // src: PDB 1.10.155
        int m_offsetInObjectPlusOne;           // src: PDB 1.10.155
        int m_offsetInArrayPlusOne;            // src: PDB 1.10.155
        int m_rootVariableIndex;               // src: PDB 1.10.155
        int m_variableIndex;                   // src: PDB 1.10.155
        char m_bitIndex;                       // src: PDB 1.10.155
        char m_bindingType;                    // src: PDB 1.10.155
        unsigned char m_memberType;            // src: PDB 1.10.155
        char m_variableType;                   // src: PDB 1.10.155
        char m_flags;                          // src: PDB 1.10.155
    };

    char m_beforeHasOutput[0x24];
    char m_hasOutputBinding;   // src: PDB 1.10.155
    char m_initializedOffsets; // src: PDB 1.10.155

    void initMemberOffsetsInternal(Binding& binding, hkbBindable* bindable); // src: PC_PDB_2019 0x1419b6660
};

extern "C"
{
extern const char DAT_142dd0c50[]; // "hkb.RoleAttribute"
void* FUN_141882810(hkbBindable* bindable, const char* path, unsigned char* type, const hkClass** memberClass, const hkClassMember** classMember, hkArrayChar** arrayPtr);
const hkVariant* FUN_1417c4d40(const hkClassMember* member, const char* attributeName);
}

void hkbVariableBindingSet::initMemberOffsetsInternal(Binding& binding, hkbBindable* bindable)
{
    const char* memberPath = binding.m_memberPath;
    unsigned char type;
    const hkClassMember* classMember = nullptr;
    hkArrayChar* arrayPtr = nullptr;

    void* member = FUN_141882810(
        bindable,
        (const char*)((uintptr_t)memberPath & ~(uintptr_t)1),
        &type,
        &binding.m_memberClass,
        &classMember,
        &arrayPtr);

    if (member == nullptr)
    {
        binding.m_offsetInObjectPlusOne = -1;
        return;
    }

    if (arrayPtr == nullptr)
    {
        binding.m_offsetInObjectPlusOne = (int)(uintptr_t)member - (int)(uintptr_t)bindable + 1;
    }
    else
    {
        binding.m_offsetInObjectPlusOne = (int)(uintptr_t)arrayPtr - (int)(uintptr_t)bindable + 1;
        binding.m_offsetInArrayPlusOne = (int)(uintptr_t)member - (int)(uintptr_t)arrayPtr->m_data + 1;
    }

    binding.m_memberType = type;
    binding.m_flags = 0;

    const hkVariant* attribute = FUN_1417c4d40(classMember, DAT_142dd0c50);
    if (attribute != nullptr && (attribute->m_object[2] & 0x10) != 0)
    {
        binding.m_flags = 1;
        this->m_hasOutputBinding = 1;
    }
}
}   // namespace f4m_1419b6660

// @f4 0x1419b6730
namespace f4m_1419b6730 {
// src: PC_PDB_2019 0x1419b6730
class hkStringPtr
{
public:
	hkStringPtr(const hkStringPtr& arOther) throw();

	void* m_ptr;
};

struct Elem_1419b6730
{
	hkStringPtr m_str;
	__int64 m_q08;
	int m_i10;
	int m_i14;
	int m_i18;
	int m_i1C;
	unsigned __int8 m_b20;
	unsigned __int8 m_b21;
	unsigned __int8 m_b22;
	unsigned __int8 m_b23;
	unsigned __int8 m_b24;
};

// src: PC_PDB_2019 0x1419b6730
void Copy_1419b6730(Elem_1419b6730* pDst, int n, const Elem_1419b6730* pSrc)
{
	for (int i = 0; i < n; ++i)
		new (&pDst[i]) Elem_1419b6730(*pSrc);
}
}   // namespace f4m_1419b6730

// @f4 0x1419b67c0
namespace f4m_1419b67c0 {
class hkStringPtr
{
public:
    ~hkStringPtr();

private:
    const char* m_string;
};

class hkClass;

class hkbVariableBindingSet
{
public:
    struct Binding
    {
        hkStringPtr m_memberPath;
        const hkClass* m_memberClass;
        int m_offsetInObjectPlusOne;
        int m_offsetInArrayPlusOne;
        int m_rootVariableIndex;
        int m_variableIndex;
        char m_bitIndex;
        signed char m_bindingType;
        unsigned char m_memberType;
        char m_variableType;
        signed char m_flags;
    };
};

namespace hkTrait
{
template <bool Value>
struct TraitBool
{
};
}

class hkArrayUtil
{
public:
    template <class Element>
    static void destruct(Element* elements, int count, hkTrait::TraitBool<false>);
};

// src: PC_PDB_2019 0x1419b67c0
template <>
void hkArrayUtil::destruct<hkbVariableBindingSet::Binding>(
    hkbVariableBindingSet::Binding* elements, int count, hkTrait::TraitBool<false>)
{
    for (int index = count - 1; index >= 0; --index)
        elements[index].~Binding();
}
}   // namespace f4m_1419b67c0

// @f4 0x1419b6860
namespace f4m_1419b6860 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
    unsigned char m21; // +0x21
    unsigned char m22; // +0x22
    unsigned char m23; // +0x23
    unsigned char m24; // +0x24
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
    unsigned char m21; // +0x21
    unsigned char m22; // +0x22
    unsigned char m23; // +0x23
    unsigned char m24; // +0x24
};

void FUN_1414b0180(void*, void*);

void* FUN_1419b6860(Object2* apArg1, Object* apArg2)
{
    FUN_1414b0180(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    apArg1->m1c = apArg2->m1c;
    apArg1->m20 = apArg2->m20;
    apArg1->m21 = apArg2->m21;
    apArg1->m22 = apArg2->m22;
    apArg1->m23 = apArg2->m23;
    apArg1->m24 = apArg2->m24;
    return apArg1;
}
}   // namespace f4m_1419b6860

// @f4 0x1419b68d0
namespace f4m_1419b68d0 {
// src: PC_PDB_2019 0x1419b68d0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkClass;

class hkStringPtr
{
public:
    hkStringPtr(char const*);
    ~hkStringPtr();

    uint8_t data[0x8];
};

struct hkEnum_enum_hkbVariableBindingSet_Binding_Bindin_40c9
{
    hkEnum_enum_hkbVariableBindingSet_Binding_Bindin_40c9(uint8_t aunk00) : unk00(aunk00) {}

    uint8_t unk00;   // 00
};

struct hkEnum_enum_hkClassMember_Type_unsigned_char
{
    hkEnum_enum_hkClassMember_Type_unsigned_char() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkFlags_enum_hkbVariableBindingSet_Binding_Inter_478d
{
    hkFlags_enum_hkbVariableBindingSet_Binding_Inter_478d() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x3];
};

namespace hkbVariableBindingSet {
class Binding
{
public:
    enum BindingType {};
    Binding(char const*, int, hkbVariableBindingSet::Binding::BindingType, signed char);

    hkStringPtr m_memberPath;   // 00
    const hkClass* m_memberClass;   // 08
    int m_offsetInObjectPlusOne;   // 10
    int m_offsetInArrayPlusOne;   // 14
    int m_rootVariableIndex;   // 18
    int m_variableIndex;   // 1C
    char m_bitIndex;   // 20
    hkEnum_enum_hkbVariableBindingSet_Binding_Bindin_40c9 m_bindingType;   // 21 hkEnum<enum hkbVariableBindingSet::Binding::BindingType,signed char>
    hkEnum_enum_hkClassMember_Type_unsigned_char m_memberType;   // 22 hkEnum<enum hkClassMember::Type,unsigned char>
    char m_variableType;   // 23
    hkFlags_enum_hkbVariableBindingSet_Binding_Inter_478d m_flags;   // 24 hkFlags<enum hkbVariableBindingSet::Binding::InternalBindingFlags,signed char>
};
}


hkbVariableBindingSet::Binding::Binding(char const* memberPath, int variableIndex, hkbVariableBindingSet::Binding::BindingType bindingType, signed char bitIndex)
    : m_memberPath(memberPath), m_memberClass(0), m_offsetInObjectPlusOne(0), m_offsetInArrayPlusOne(0), m_rootVariableIndex((int)0xffffffff), m_variableIndex((int)variableIndex), m_bitIndex((char)bitIndex), m_bindingType((uint8_t)bindingType), m_memberType(), m_variableType((char)0xff), m_flags()
{
}
}   // namespace f4m_1419b68d0

// @f4 0x1419b6930
namespace f4m_1419b6930 {
// src: PC_PDB_2019 0x1419b6930
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

namespace hkbVariableBindingSet
{
	class Binding
	{
	public:
		hkStringPtr m_name;
		char m_pad[32];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1419b6930
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1419b6930
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkbVariableBindingSet::Binding, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1419b6930

// @f4 0x1419b69d0
namespace f4m_1419b69d0 {
extern uint32_t DAT_145b02960;

struct ThreadData_1419b69d0
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_1419b69d0
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void FUN_1419b69d0(void* object)
{
    if (object != 0)
    {
        ThreadData_1419b69d0* threadData = (ThreadData_1419b69d0*)TlsGetValue(DAT_145b02960);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_1419b69d0*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_1419b69d0

// @f4 0x1419b6a10
namespace f4m_1419b6a10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419b6a10(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419b6a10

// @f4 0x1419b6a70
namespace f4m_1419b6a70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1414b01c0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1419b6a70(void* self, uint32_t flags) {
    FUN_1414b01c0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_1419b6a70

// @f4 0x1419b6ac0
namespace f4m_1419b6ac0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419b5fa0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419b6ac0(hkObj* self, uint32_t flags) {
    FUN_1419b5fa0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419b6ac0

// @f4 0x1419b6b20
namespace f4m_1419b6b20 {
// src: PC_PDB_2019 0x1419b6b20
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkbVariableBindingSet
{
	struct Binding
	{
		hkStringPtr m_memberPath;
		char m_pad[32];

		~Binding() {}
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1419b6b20
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkbVariableBindingSet::Binding>;
}   // namespace f4m_1419b6b20

// @f4 0x1419b6bb0
namespace f4m_1419b6bb0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
    unsigned char m21; // +0x21
    unsigned char m22; // +0x22
    unsigned char m23; // +0x23
    unsigned char m24; // +0x24
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
    unsigned char m21; // +0x21
    unsigned char m22; // +0x22
    unsigned char m23; // +0x23
    unsigned char m24; // +0x24
};

void FUN_1414b0180(void*, void*);
void FUN_1414d7200(void*, Object*, int);

void FUN_1419b6bb0(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(apArg2, apArg1, 0x28);
    }
    void* value4 = (uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40;
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* value2 = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        FUN_1414b0180((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40, apArg3);
        value2->m8 = apArg3->m8;
        value2->m10 = apArg3->m10;
        value2->m14 = apArg3->m14;
        value2->m18 = apArg3->m18;
        value2->m1c = apArg3->m1c;
        value2->m20 = apArg3->m20;
        value2->m21 = apArg3->m21;
        value2->m22 = apArg3->m22;
        value2->m23 = apArg3->m23;
        value2->m24 = apArg3->m24;
        value4 = value2;
    }
    ++apArg1->m8;
}
}   // namespace f4m_1419b6bb0

// @f4 0x1419b6c60
namespace f4m_1419b6c60 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x1419b6c60
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkbVariableBindingSet { struct Binding
{
    hkStringPtr m_name;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};
} 

template void hkArrayBase<hkbVariableBindingSet::Binding>::clear();
}   // namespace f4m_1419b6c60

// @f4 0x1419b6cb0
namespace f4m_1419b6cb0 {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl
{
    void* slots[4];
    void (*bufFree)(hkMemoryAllocator* self, void* p, int numBytes);   // 0x20
};

struct hkMemoryAllocator
{
    hkMemoryAllocatorVtbl* vtbl;
    void bufFree(void* p, int numBytes) { vtbl->bufFree(this, p, numBytes); }
};

extern hkMemoryAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

struct hkbVariableBindingSet_Binding
{
    hkStringPtr m_memberPath;   // 0x00
    char pad08[0x20];
};

struct hkArray_Binding
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void FUN_1419b6cb0();

    hkbVariableBindingSet_Binding* m_data;  // 0x00
    int m_size;                             // 0x08
    int m_capacityAndFlags;                 // 0x0C
};

void hkArray_Binding::FUN_1419b6cb0()
{
    hkbVariableBindingSet_Binding* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].m_memberPath.~hkStringPtr();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        DAT_14382a4d0.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkbVariableBindingSet_Binding));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1419b6cb0

// @f4 0x1419b6e00
namespace f4m_1419b6e00 {
class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

class hkbVariableBindingSet
{
public:
    struct Binding
    {
        hkStringPtr m_memberPath;
        uint64_t rest[4];
    };
};

namespace hkMemUtil
{
    template <unsigned int ELEMENT_SIZE, unsigned int ALIGNMENT>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        const uint64_t* s = static_cast<const uint64_t*>(src);
        uint64_t* d = static_cast<uint64_t*>(dst);
        int i = 0;
        do { d[i] = s[i]; ++i; } while (i < int(ELEMENT_SIZE / sizeof(uint64_t)));
    }
}

namespace hkArrayUtil
{
    template <typename T>
    inline void destruct(T* t, int numElements)
    {
        for (int i = numElements - 1; i >= 0; i--)
            t[i].~T();
    }
}

template <class T>
class hkArrayBase
{
public:
    void removeAt(int index);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419b6e00
template <>
void hkArrayBase<hkbVariableBindingSet::Binding>::removeAt(int index)
{
    hkArrayUtil::destruct<hkbVariableBindingSet::Binding>(m_data + index, 1);
    m_size--;
    if (m_size != index)
        hkMemUtil::memCpyOneAligned<sizeof(hkbVariableBindingSet::Binding), 8>(m_data + index, m_data + m_size);
}
}   // namespace f4m_1419b6e00

// @f4 0x1419b6e80
namespace f4m_1419b6e80 {
class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint64_t m_memSizeAndFlags;
};

namespace hkMemUtil
{
    template <unsigned int ELEMENT_SIZE, unsigned int ALIGNMENT>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        const uint64_t* s = static_cast<const uint64_t*>(src);
        uint64_t* d = static_cast<uint64_t*>(dst);
        int i = 0;
        do { d[i] = s[i]; ++i; } while (i < int(ELEMENT_SIZE / sizeof(uint64_t)));
    }
}

namespace hkArrayUtil
{
    template <typename T>
    inline void destruct(T* t, int numElements)
    {
        for (int i = numElements - 1; i >= 0; i--)
            t[i].~T();
    }
}

template <class T>
class hkArray
{
public:
    void removeAt(int index)
    {
        hkArrayUtil::destruct<T>(m_data + index, 1);
        m_size--;
        if (m_size != index)
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding
    {
        hkStringPtr m_memberPath;
        uint64_t rest[4];
    };

    void removeBinding(int index);

    hkArray<Binding> m_bindings;        // 0x10
    int m_indexOfBindingToEnable;       // 0x20
};

// src: PC_PDB_2019 0x1419b6e80
void hkbVariableBindingSet::removeBinding(int index)
{
    hkArrayUtil::destruct<Binding>(m_bindings.m_data + index, 1);
    m_bindings.m_size--;
    if (m_bindings.m_size != index)
        hkMemUtil::memCpyOneAligned<sizeof(Binding), 8>(m_bindings.m_data + index, m_bindings.m_data + m_bindings.m_size);
    if (index == m_indexOfBindingToEnable)
        m_indexOfBindingToEnable = -1;
    else if (m_indexOfBindingToEnable == m_bindings.m_size)
        m_indexOfBindingToEnable = index;
}
}   // namespace f4m_1419b6e80

// @f4 0x1419b6f70
namespace f4m_1419b6f70 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dc2318;

void FUN_1419b6f70(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dc2318;
    }
}
}   // namespace f4m_1419b6f70

// @f4 0x1419b6f90
namespace f4m_1419b6f90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1419b6f90(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b6f90

// @f4 0x1419b6fa0
namespace f4m_1419b6fa0 {
extern unsigned char DAT_142dc2318[];

void* FUN_1419b6fa0()
{
    return DAT_142dc2318;
}
}   // namespace f4m_1419b6fa0

// @f4 0x1419b6fb0
namespace f4m_1419b6fb0 {
// src: PC_PDB_2019 0x1419b6fb0  static void* hkbStateListener::operator new(unsigned __int64, void* p)
void* FUN_1419b6fb0(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419b6fb0

// @f4 0x1419b6fc0
namespace f4m_1419b6fc0 {
struct CriticalSection;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection*);

class hkbNode;
class hkbEventPayload;
class hkbCharacter;

class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
  hkbEvent() : m_id(-1), m_payload(0), m_sender(0) {}
  hkbEvent(const hkbEvent &o) : m_id(o.m_id), m_payload(o.m_payload), m_sender(o.m_sender) {}
};

template <typename T> class hkQueue {
public:
  void setCapacity(int n);
  __forceinline void increaseCapacity() {
    if (m_capacity == 0) {
      setCapacity(8);
    } else {
      setCapacity(m_capacity * 2);
    }
  }
  __forceinline void enqueue(const T &element) {
    if (m_elementsInUse >= m_capacity) {
      increaseCapacity();
    }
    if (m_tail == m_capacity) {
      m_tail = 0;
    }
    m_data[m_tail++] = element;
    m_elementsInUse++;
  }
  T *m_data;
  int m_capacity;
  int m_head;
  int m_tail;
  int m_elementsInUse;
};

struct hkbEventQueueMap { char pad[0x10]; };

extern unsigned __int64 FUN_1416dc990(const void *self, unsigned __int64 key, unsigned __int64 def);

class hkbSharedEventQueue {
public:
  struct QueueEntry {
    hkbEvent m_event;
    const hkbCharacter *m_character;
    int m_order;
    int m_pad;
  };
  void transferEvents(const hkbEventQueueMap &queues);

  hkArray<QueueEntry> m_entries;
  CriticalSection *m_cs[1];
};

// src: PC_PDB_2019 0x1419b6fc0
void hkbSharedEventQueue::transferEvents(const hkbEventQueueMap &queues) {
  EnterCriticalSection((CriticalSection *)&m_cs);
  const int n = m_entries.getSize();
  for (int i = 0; i < n; i++) {
    hkQueue<hkbEvent> *q = (hkQueue<hkbEvent> *)FUN_1416dc990(
        &queues, (unsigned __int64)m_entries[i].m_character, 0);
    if (q) {
      hkbEvent e = m_entries[i].m_event;
      q->enqueue(e);
    }
  }
  m_entries.setSize(0);
  LeaveCriticalSection((CriticalSection *)&m_cs);
}
}   // namespace f4m_1419b6fc0
