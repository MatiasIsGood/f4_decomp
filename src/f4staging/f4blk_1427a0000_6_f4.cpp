// src/f4staging/f4blk_1427a0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1427a6a00
namespace f4m_1427a6a00 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

namespace BSScript {

class IFunction {
public:
    virtual ~IFunction();
    volatile long refCount;
};

template <class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* ptr = pPtr;
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }

    T* pPtr;
};

struct PropertyTypeInfo {
    BSFixedString parentObjName;
    BSFixedString propertyName;
    uint64_t type;
    uint64_t pad18;
    BSTSmartPointer<IFunction> getFunction;
    BSTSmartPointer<IFunction> setFunction;
    uint64_t autoVarIndex;
    BSFixedString docString;
};

class ObjectTypeInfo {
public:
    struct PropertyInfo_1427a6a00 {
        ~PropertyInfo_1427a6a00();

        BSFixedString name;
        PropertyTypeInfo info;
    };
};

// src: PC_PDB_2019 0x1427a6a00
ObjectTypeInfo::PropertyInfo_1427a6a00::~PropertyInfo_1427a6a00() {
}

} // namespace BSScript
}   // namespace f4m_1427a6a00
