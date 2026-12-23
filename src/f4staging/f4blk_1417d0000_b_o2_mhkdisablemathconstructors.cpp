// src/f4staging/f4blk_1417d0000_b_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417dbd20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417dbd20 {
// src: Havok 2014 SDK Common/Serialize/Data/Util/hkDataObjectUtil.h (declaration), Common/Serialize/TypeManager/hkTypeManager.h:109-298; shape and layouts from PDB (PC_PDB_2019 1.10.155)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

// hkTypeManager.h:105-298
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID, SUB_TYPE_VOID, SUB_TYPE_BYTE, SUB_TYPE_REAL, SUB_TYPE_INT, SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS, SUB_TYPE_POINTER, SUB_TYPE_ARRAY, SUB_TYPE_TUPLE, SUB_TYPE_COUNT_OF
    };
    struct Type;
    Type* addClass(const char* clsName);
    Type* getSubType(SubType type) const { return m_builtInTypes[type]; }   // hkTypeManager.h:250
    Type* makePointer(Type* type);
    Type* makeArray(Type* type);
    Type* makeTuple(Type* type, int tupleSize);
    unsigned char m_pad[0x18];
    Type* m_builtInTypes[SUB_TYPE_COUNT_OF];   // 0x18
};

namespace hkDataObjectUtil
{
    hkTypeManager::Type* getBasicType(hkTypeManager& typeManager, hkClassMember::Type type, const char* typeName);
    hkTypeManager::Type* getTypeFromMemberTypeClassName(hkTypeManager& typeManager, hkClassMember::Type mtype, hkClassMember::Type stype, const char* typeName, int count);
}

namespace
{
struct TypeInfo
{
    enum
    {
        TYPE_INVALID,
        TYPE_BASIC,
        TYPE_ARRAY,
        TYPE_ENUM,
        TYPE_TUPLE,
        TYPE_POINTER,
        TYPE_CLASS,
        TYPE_VARIANT,
    };
    unsigned char m_type;
    unsigned char m_subType;
    unsigned char m_tupleSize;
    unsigned char _pad0;
};
}

extern const TypeInfo DAT_142dc9ab0[];   // the unit's file-static s_lut

hkTypeManager::Type* hkDataObjectUtil::getTypeFromMemberTypeClassName(hkTypeManager& typeManager, hkClassMember::Type mtype, hkClassMember::Type stype, const char* typeName, int count)
{
    const TypeInfo& info = DAT_142dc9ab0[mtype];

    hkTypeManager::Type* type = 0;

    switch (info.m_type)
    {
        case TypeInfo::TYPE_ENUM:
        {
            type = getBasicType(typeManager, stype, 0);
            break;
        }
        case TypeInfo::TYPE_CLASS:
        {
            type = getBasicType(typeManager, mtype, typeName);
            break;
        }
        case TypeInfo::TYPE_POINTER:
        {
            type = typeManager.makePointer(getBasicType(typeManager, stype, typeName));
            break;
        }
        case TypeInfo::TYPE_ARRAY:
        {
            if (stype == hkClassMember::TYPE_STRUCT)
            {
                type = typeManager.addClass(typeName);
            }
            else
            {
                type = getBasicType(typeManager, stype, typeName);
            }

            if (count != 0)
            {
                type = typeManager.makeTuple(type, count);
            }

            return typeManager.makeArray(type);
        }
        case TypeInfo::TYPE_BASIC:
        {
            type = typeManager.getSubType(hkTypeManager::SubType(info.m_subType));
            break;
        }
        case TypeInfo::TYPE_TUPLE:
        {
            type = typeManager.makeTuple(typeManager.getSubType(hkTypeManager::SubType(info.m_subType)), info.m_tupleSize);
            break;
        }
        case TypeInfo::TYPE_VARIANT:
        {
            type = getBasicType(typeManager, mtype, typeName);
            break;
        }
    }

    if (count != 0)
    {
        type = typeManager.makeTuple(type, count);
    }
    return type;
}
}   // namespace f4m_1417dbd20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
