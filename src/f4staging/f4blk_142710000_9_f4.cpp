// src/f4staging/f4blk_142710000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <utility>

// @f4 0x142719620
namespace f4m_142719620 {
namespace BSScript {
    class IComplexType;

    // The type of a script value: a basic type code or a pointer to a complex type.
    class TypeInfo {
    public:
        enum RawType {
            kNone = 0
        };

        union TypeData {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        };

        TypeInfo() { uData.pComplexTypeInfo = 0; }

        void SetNone() { uData.eRawType = kNone; }
        void Swap(TypeInfo& arOther) { std::swap(arOther.uData, uData); }

        TypeData uData;
    };

    // A script value.
    class Variable {
    public:
        // Starts as an empty value, then takes the other value's type and data and leaves it empty.
        Variable(Variable&& arOther)
        {
            VarType.SetNone();
            uiValue = 0;
            VarType.Swap(arOther.VarType);
            std::swap(arOther.uiValue, uiValue);
        }

        TypeInfo VarType;
        uint64_t uiValue;
    };
}

extern const void* const DAT_142c496c8[];

// The allocator functor for the length of one call. When it goes out of scope the functor's destructor
// leaves the table of its base class (BSTArrayBase::IAllocatorFunctor, at DAT_142c496c8) in the object.
template <class Allocator>
struct BSTArrayAllocatorFunctorScope {
    BSTArrayAllocatorFunctorScope(Allocator* allocator) : functor(allocator) {}
    ~BSTArrayAllocatorFunctorScope() { *reinterpret_cast<const void* const**>(&functor) = DAT_142c496c8; }

    BSTArrayAllocatorFunctor<Allocator> functor;
};

// The engine's dynamic array.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(T&& amValue);

    T* GetData() { return static_cast<T*>(data); }

    // Makes room for one more element and returns its index.
    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctorScope<Allocator> scope(this);
        unsigned int uiIndex = capacity;
        uiIndex = BSTArrayBase::AddUninitialized(scope.functor, uiIndex, sizeof(T));
        return uiIndex;
    }
};

// src: PC_PDB_2019 0x142719620
template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::Add(T&& amValue)
{
    const unsigned int uiIndex = AddUninitialized();
    new (GetData() + uiIndex) T(std::move(amValue));
    return uiIndex;
}

template unsigned int BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::Add(BSScript::Variable&&);
}   // namespace f4m_142719620
