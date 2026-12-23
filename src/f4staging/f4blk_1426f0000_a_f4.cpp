// src/f4staging/f4blk_1426f0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <new>
#include "BSTArray.h"

// @f4 0x1426fa200
namespace f4m_1426fa200 {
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
    struct PropertyInfo {
        ~PropertyInfo();

        BSFixedString name;
        PropertyTypeInfo info;
    };
};

// src: PC_PDB_2019 0x1426fa200
ObjectTypeInfo::PropertyInfo::~PropertyInfo() {
}

} // namespace BSScript
}   // namespace f4m_1426fa200

// @f4 0x1426fab10
namespace f4m_1426fab10 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add();
};

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019
    BSFixedString();

    uint64_t unk00;
};

// src: PC_PDB_2019 0x1426fab10
template <>
uint32_t BSTArray<BSFixedString, BSScrapArrayAllocator>::Add()
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSFixedString));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSFixedString*>(data) + index) BSFixedString();
    }
    return index;
}
}   // namespace f4m_1426fab10
