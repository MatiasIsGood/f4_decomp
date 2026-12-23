// src/f4staging/f4blk_1417d0000_2_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417d2be0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417d2be0 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1417d2be0, hkDataObjectDict::assign(handle, const float*, nreal), hkDataObjectDict.cpp:1204-1227); layout via Geiger-1 hklayout, trimmed to the types used.
// FUN_1417cbf70 is hkRealArrayImplementation_getReals (13 bytes), ported from its listing: the game compiles it as a static helper in this unit.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct _hkDataObject_MemberHandle;
class hkDataObjectImpl;
class hkDataWorldDict;
class hkDataArrayImpl;

namespace hkString
{
    void __cdecl memCpy(void* dst, const void* src, int nbytes);   // callee 0x1417cb... (the game's folded memcpy body)
}

// Havok 2014 SDK Common/Serialize/Data/hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();   // slot 0 (+0x0)
    void addReference() const { ++m_count; }
    mutable unsigned int m_memSizeAndExternalCount;   // 0x8
    mutable int m_count;   // 0xc
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
};

// Havok 2014 SDK hkDataObjectImpl.h hkDataArrayImpl virtual order: getType, clear, reserve, setSize (slot 4, +0x20)
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual int getType() const = 0;   // slot 1
    virtual void clear() = 0;   // slot 2
    virtual void reserve(int n) = 0;   // slot 3
    virtual void setSize(int size) = 0;   // slot 4
};

// Havok 2014 SDK Common/Serialize/TypeManager/hkTypeManager.h:109-175
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID, SUB_TYPE_VOID, SUB_TYPE_BYTE, SUB_TYPE_REAL, SUB_TYPE_INT, SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS, SUB_TYPE_POINTER, SUB_TYPE_ARRAY, SUB_TYPE_TUPLE, SUB_TYPE_COUNT_OF
    };
    struct Type
    {
        __forceinline hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }   // SDK hkTypeManager.h:132
        __forceinline hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }   // :154
        __forceinline Type* getParent() const { return m_parent; }   // SDK hkTypeManager.h:169 HK_FORCE_INLINE
        int getTupleSize() const;   // callee 0x141935b60
        hkTypeManager::SubType m_subType;   // 0x0
        hkTypeManager::Type* m_parent;   // 0x8
        __declspec(align(8)) unsigned char m_extra[0x8];   // 0x10
    };
};

class hkDataWorldDict
{
public:
    unsigned char m_pad[0x120];
};

class hkDataClassDict
{
public:
    struct MemberInfo
    {
        __declspec(align(8)) unsigned char m_name[0x8];   // 0x0
        __declspec(align(8)) unsigned char m_default[0x8];   // 0x8
        hkTypeManager::Type* m_type;   // 0x10
        const void* m_valuePtr;   // 0x18
    };
    unsigned char m_pad[0x10];
    hkDataWorldDict* m_world;   // 0x10
};

// the game's RealArrayImplementation: hkDataArrayImpl base then m_data (data pointer 0x10, size 0x18)
struct RealArrayImplementation : public hkDataArrayImpl
{
    hkArray<float,hkContainerHeapAllocator> m_data;   // 0x10
};

hkDataArrayImpl* FUN_1417cbb50(hkDataWorldDict* world, hkTypeManager::Type* t, int size);   // hkDataArrayDict_create (0x1417cbb50)
int FUN_141935b60(hkTypeManager::Type* t);   // hkTypeManager::Type::getTupleSize (0x141935b60)
void FUN_1416550a0(void* dst, const void* src, int nbytes);   // the game's folded memcpy body (0x1416550a0)

// the trailing ... only keeps the compiler from inlining this one-use helper (the game calls it out of line)
static float* FUN_1417cbf70(hkDataArrayImpl* arrayIn, int numReals, ...)
{
    RealArrayImplementation* array = static_cast<RealArrayImplementation*>(arrayIn);

    if (array->m_data.getSize() >= numReals)
    {
        return array->m_data.begin();
    }
    return 0;
}

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberAccess
    {
        const hkDataClassDict::MemberInfo* info;
        int index;
    };
    struct MemberData
    {
        __declspec(align(8)) unsigned char m_memberName[0x8];   // 0x0
        hkDataArrayImpl* m_value;   // 0x8: the game's Union (array pointer member used here)
    };
    virtual void assign(const _hkDataObject_MemberHandle* handle, const float* r, int nreal);
    hkDataObjectDict::MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType);   // callee 0x1417d1840
    const hkDataClassDict* m_class;   // 0x10
    hkArrayBase<hkDataObjectDict::MemberData> m_memberData;   // 0x18
    unsigned int m_createdDuringPatching;   // 0x28
};

void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, const float* r, int nreal)
{
    MemberAccess mem = _writeAccess(handle, hkTypeManager::SUB_TYPE_VOID);

    hkTypeManager::Type* type = mem.info->m_type;
    if (type->isTuple() && type->getParent()->isReal())
    {
        hkDataArrayImpl*& u = m_memberData[mem.index].m_value;
        if (u == 0)
        {
            u = FUN_1417cbb50(m_class->m_world, type->getParent(), 0);
            u->setSize(FUN_141935b60(type));
            u->addReference();
        }

        float* dst = FUN_1417cbf70(u, nreal);
        FUN_1416550a0(dst, r, sizeof(float) * nreal);
    }
}


}   // namespace f4m_1417d2be0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
