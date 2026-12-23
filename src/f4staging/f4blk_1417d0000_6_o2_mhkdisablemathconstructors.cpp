// src/f4staging/f4blk_1417d0000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417d61a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417d61a0 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1417d61a0, hkDataObjectDict::removeMember(name, destroyStructs), hkDataObjectDict.cpp:820-830); hkArrayBase::removeAt is the kit prelude port of SDK Common/Base/Container/Array/hkArray.inl:195-205 (HK_FORCE_INLINE)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkTypeManager
{
public:
    struct Type
    {
        int m_subType;   // 0x0
        hkTypeManager::Type* m_parent;   // 0x8
        __declspec(align(8)) unsigned char m_extra[0x8];   // 0x10
    };
};

namespace
{
    struct InternedString
    {
        const void* m_handle;
        bool operator==(const InternedString& o) const { return m_handle == o.m_handle; }
    };
    // The callee's mangled name (?clearArray@Union@...@SAXPEAUType@hkTypeManager@@PEAT12@HI@Z) records Union as a union (T), not a struct.
    union Union
    {
        void* m_object;
        static void clearArray(hkTypeManager::Type* type, Union* u, int n, unsigned int destroyStructs);
    };
}

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();   // vptr at 0x0
    mutable unsigned int m_memSizeAndExternalCount;   // 0x8
    mutable int m_count;   // 0xc
};

class hkDataClassDict : public hkDataRefCounted
{
public:
    struct MemberInfo
    {
        InternedString m_name;   // 0x0
        __declspec(align(8)) unsigned char m_default[0x8];   // 0x8
        hkTypeManager::Type* m_type;   // 0x10
        const void* m_valuePtr;   // 0x18
    };

    const MemberInfo* findMember(InternedString name) const
    {
        for (const hkDataClassDict* c = this; c; c = c->m_parent)
        {
            for (int i = 0; i < c->m_memberInfo.getSize(); i++)
            {
                if (c->m_memberInfo[i].m_name == name)
                {
                    return &c->m_memberInfo[i];
                }
            }
        }
        return 0;
    }

    void* m_world;   // 0x10
    InternedString m_name;   // 0x18
    int m_version;   // 0x20
    const hkDataClassDict* m_parent;   // 0x28
    hkArrayBase<void*> m_enums;   // 0x30
    hkArrayBase<hkDataClassDict::MemberInfo> m_memberInfo;   // 0x40
};

class hkDataObjectDict : public hkDataRefCounted
{
public:
    struct MemberData
    {
        InternedString m_memberName;   // 0x0
        Union m_value;   // 0x8
    };
    void removeMember(InternedString name, bool destroyStructs);
    const hkDataClassDict* m_class;   // 0x10
    hkArrayBase<hkDataObjectDict::MemberData> m_memberData;   // 0x18
};

void hkDataObjectDict::removeMember(InternedString name, bool destroyStructs)
{
    for (int i = 0; i < m_memberData.getSize(); i++)
    {
        if (m_memberData[i].m_memberName == name)
        {
            const hkDataClassDict::MemberInfo* info = m_class->findMember(m_memberData[i].m_memberName);
            if (info)
            {
                Union::clearArray(info->m_type, &m_memberData[i].m_value, 1, destroyStructs);
            }
            m_memberData.removeAt(i);
            return;
        }
    }
}
}   // namespace f4m_1417d61a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
