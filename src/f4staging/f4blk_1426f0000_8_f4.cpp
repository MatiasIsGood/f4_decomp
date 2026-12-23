// src/f4staging/f4blk_1426f0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1426f81a0
namespace f4m_1426f81a0 {
// A script function object with an intrusive reference count.
class ScriptFunction
{
public:
    void** vftable;          // 0x00
    volatile long refCount;  // 0x08
};

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    const char* data;
};

class ScriptFunctionPtr
{
public:
    ScriptFunction* pPtr;

    ScriptFunctionPtr() : pPtr(nullptr) {}
    ~ScriptFunctionPtr()
    {
        ScriptFunction* ptr = pPtr;
        if (ptr != nullptr && _InterlockedDecrement(&ptr->refCount) == 0)
            ((void (__fastcall *)(ScriptFunction*, int))ptr->vftable[0])(ptr, 1);
    }
};

namespace BSScript
{
    class PropertyTypeInfo
    {
    public:
        BSFixedString sParentObjName;    // 0x00
        BSFixedString sPropertyName;     // 0x08
        uint64_t kType;                  // 0x10
        uint64_t ePermissions;           // 0x18
        ScriptFunctionPtr kGetFunction;  // 0x20
        ScriptFunctionPtr kSetFunction;  // 0x28
        uint64_t uiAutoVarIndex;         // 0x30
        BSFixedString sDocString;        // 0x38

        PropertyTypeInfo();
        PropertyTypeInfo(const PropertyTypeInfo& other);
        PropertyTypeInfo& operator=(const PropertyTypeInfo& other);
    };

    struct ObjectTypeInfo
    {
        struct PropertyInfo
        {
            BSFixedString name;
            PropertyTypeInfo info;
        };
    };
}

// src: PC_PDB_2019 0x1426f81a0
template <typename T>
void BSSwap(T& at1, T& at2)
{
    T temp(at2);
    at2 = at1;
    at1 = temp;
}

template void BSSwap<BSScript::ObjectTypeInfo::PropertyInfo>(
    BSScript::ObjectTypeInfo::PropertyInfo& at1, BSScript::ObjectTypeInfo::PropertyInfo& at2);
}   // namespace f4m_1426f81a0
