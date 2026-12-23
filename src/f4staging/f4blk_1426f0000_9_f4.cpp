// src/f4staging/f4blk_1426f0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1426f9290
namespace f4m_1426f9290 {
class BSFixedString {
    const char* data;
public:
    BSFixedString(const BSFixedString&);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
};
extern char const* FUN_141b41fe0(BSFixedString const* self);
extern void FUN_1426f8120(void* at1, void* at2);

namespace BSScript {
class ObjectTypeInfo {
public:
    struct NamedStateInfo {
        BSFixedString name;
        unsigned memberFunctionCount : 9;
        unsigned memberFunctionOffset : 23;
    };
private:
    template<class T> void QuickSortRecursive(T* apBase, unsigned auiCount);
};

template<>
// src: PC_PDB_2019 0x1426f9290
void ObjectTypeInfo::QuickSortRecursive< ObjectTypeInfo::NamedStateInfo >(NamedStateInfo* apBase, unsigned auiCount)
{
    if (auiCount == 2) {
        const char* leftName = FUN_141b41fe0(&apBase[0].name);
        const char* rightName = FUN_141b41fe0(&apBase[1].name);
        if (_stricmp(leftName, rightName) > 0)
            FUN_1426f8120(apBase, apBase + 1);
        return;
    }

    NamedStateInfo* middle = apBase + static_cast<int>(auiCount / 2);
    const char* pivot = FUN_141b41fe0(&middle->name);
    FUN_1426f8120(apBase, middle);
    NamedStateInfo* left = apBase + 1;
    NamedStateInfo* right = apBase + auiCount - 1;
    for (;;) {
        while (_stricmp(pivot, FUN_141b41fe0(&right->name)) < 0)
            --right;
        while (left < right && _stricmp(pivot, FUN_141b41fe0(&left->name)) > 0)
            ++left;
        if (left >= right)
            break;
        NamedStateInfo temporary(*right);
        *right = *left;
        *left = temporary;
    }
    FUN_1426f8120(apBase, right);
    unsigned partition = static_cast<unsigned>(right - apBase);
    if (partition >= 2)
        QuickSortRecursive(apBase, partition);
    if (auiCount - partition > 2)
        QuickSortRecursive(apBase + partition + 1, auiCount - partition - 1);
}
}
}   // namespace f4m_1426f9290

// @f4 0x1426f95e0
namespace f4m_1426f95e0 {
class BSFixedString {
    const char* data;
public:
    BSFixedString(const BSFixedString&);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
};
extern char const* FUN_141b41fe0(BSFixedString const* self);
extern void FUN_1426f8270(void* at1, void* at2);

namespace BSScript {
class ObjectTypeInfo {
public:
    struct VariableInfo {
        BSFixedString name;
        unsigned __int64 type;
        bool isConst;
    };
private:
    template<class T> void QuickSortRecursive(T* apBase, unsigned auiCount);
};

template<>
// src: PC_PDB_2019 0x1426f95e0
void ObjectTypeInfo::QuickSortRecursive< ObjectTypeInfo::VariableInfo >(VariableInfo* apBase, unsigned auiCount)
{
    if (auiCount == 2) {
        const char* leftName = FUN_141b41fe0(&apBase[0].name);
        const char* rightName = FUN_141b41fe0(&apBase[1].name);
        if (_stricmp(leftName, rightName) > 0)
            FUN_1426f8270(apBase, apBase + 1);
        return;
    }

    int midpoint = auiCount / 2;
    const char* pivot = FUN_141b41fe0(&apBase[midpoint].name);
    FUN_1426f8270(apBase, &apBase[midpoint]);
    VariableInfo* left = apBase + 1;
    VariableInfo* right = apBase + auiCount - 1;
    for (;;) {
        while (_stricmp(pivot, FUN_141b41fe0(&right->name)) < 0)
            --right;
        while (left < right && _stricmp(pivot, FUN_141b41fe0(&left->name)) > 0)
            ++left;
        if (left >= right)
            break;
        VariableInfo temporary(*right);
        *right = *left;
        *left = temporary;
    }
    FUN_1426f8270(apBase, right);
    unsigned partition = static_cast<unsigned>(right - apBase);
    if (partition >= 2)
        QuickSortRecursive(apBase, partition);
    if (auiCount - partition > 2)
        QuickSortRecursive(apBase + partition + 1, auiCount - partition - 1);
}
}
}   // namespace f4m_1426f95e0
