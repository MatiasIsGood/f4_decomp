// src/f4staging/f4blk_1403e0000_9_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>

// @f4 0x1403e9130
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403e9130 {
// The shared header's own switch: it declares the array base's and the heap allocator's destructors, which the game's
// code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method and parameter names, layouts)

namespace
{
class QueuedCellAttachManager;
}

// pinstanceS (src: PDB 1.10.155), the function-local static of the singleton base's QInstancePtr: the queued cell
// attach manager; the shared map does not name it
extern QueuedCellAttachManager* DAT_1459d6e70;

// src: PDB 1.10.155 (the traits, the static-buffer policy's Destroy, the singleton base with its policy as its private
// base, QInstancePtr and KillSDM, the singleton with KillSDM)
template <class T, class Op>
struct BSTSDMTraits
{
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    static void Destroy(T* apPtr) { apPtr->~T(); }
};

template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : public BSTSDMTraits<T, Op>, private Op
{
    // The function-local static of QInstancePtr, read through its placeholder because the checker binds only
    // placeholders (the template has one instance here); it is zero-initialized, so there is no guard or registration
    // to write.
    static T*& QInstancePtr() { return DAT_1459d6e70; }

    static void KillSDM()
    {
        if (QInstancePtr())
        {
            Op::Destroy(QInstancePtr());
            QInstancePtr() = 0;
        }
    }
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > >
{
    static void KillSDM();
};

// src: PDB 1.10.155 (the handle's bits); private stand-ins until include/ has them
template <int IndexBitCount, int AgeBitCount>
class BSUntypedPointerHandle
{
    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR;

// src: PDB 1.10.155 (the hash map's layering: the map traits, the map base with the map policy as its second base,
// the scatter table, its base and kernel, the kernel's first base being the table traits; the base's destructor)
template <class KeyType, class T, class KVSPolicy, class HashPolicy, class EntryAllocator, unsigned int Count>
struct BSTScatterTableTraits
{
};

struct BSTScatterTableDefaultKVStorage;

template <class KeyType>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class KeyType, class T, class KVSPolicy>
struct BSTScatterTableEntry
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Traits>
class BSTScatterTableKernel : public Traits
{
protected:
    uint64_t unknown000[0x3];
};

template <class Traits>
class BSTScatterTableBase : protected BSTScatterTableKernel<Traits>
{
protected:
    ~BSTScatterTableBase();

    uint64_t unknown018[0x2];
};

template <class KeyType, class T, class KVSPolicy, template <class> class HashPolicy,
          template <class> class EntryAllocator, unsigned int Count>
class BSTScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<KeyType, T, KVSPolicy, HashPolicy<KeyType>,
                                                       EntryAllocator<BSTScatterTableEntry<KeyType, T, KVSPolicy> >, Count> >
{
};

template <class KeyType, class T>
class BSTDefaultScatterTable : public BSTScatterTable<KeyType, T, BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

template <class KeyType, class T, class Policy>
struct BSTHashMapTraits
{
};

template <class Traits>
class BSTHashMapBase;

template <class KeyType, class T, class Policy>
class BSTHashMapBase<BSTHashMapTraits<KeyType, T, Policy> > : public BSTHashMapTraits<KeyType, T, Policy>, private Policy
{
};

template <class KeyType, class T, template <class, class> class Policy>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<KeyType, T, Policy<KeyType, T> > >
{
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types; its destructor clears it and frees the block);
// Clear's instance has no map name and is declared under its placeholder
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { FUN_1403e8550(true); }

    // BSTArray::Clear (src: PDB 1.10.155)
    void FUN_1403e8550(bool abFreeMemory);
};

namespace
{
class QueuedNodeAttaches;

// src: PDB 1.10.155 (base, members); a private stand-in until include/ has it. The destructor is the compiler's.
class QueuedCellAttachManager : public BSTSingletonSDM<QueuedCellAttachManager, BSTSingletonSDMOpStaticBuffer>
{
    BSTArray<std::unique_ptr<QueuedNodeAttaches>, BSTArrayHeapAllocator> QueuedAttaches;
    BSTHashMap<BSPointerHandle<TESObjectREFR>, unsigned int, BSTDefaultScatterTable> QueuedReferenceMap;
    uint8_t unknown050[0x8];
};
}

// src: PDB 1.10.155 (function name)
// The instance is written as its explicit specialization; the body is the template's: the base destroys the instance in
// its static buffer, if there is one, and clears the pointer.
template <>
void BSTSingletonSDM<QueuedCellAttachManager, BSTSingletonSDMOpStaticBuffer>::KillSDM()
{
    BSTSingletonSDMBase<BSTSDMTraits<QueuedCellAttachManager, BSTSingletonSDMOpStaticBuffer<QueuedCellAttachManager> > >::
        KillSDM();
}
}   // namespace f4m_1403e9130
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403e9180
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403e9180 {
// The shared header's own switch: it declares the array base's and the heap allocator's destructors, which the game's
// code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method and parameter names, layouts)

namespace
{
class QueuedCellAttachManager;
}

// pinstanceS (src: PDB 1.10.155), the function-local static of the singleton base's QInstancePtr: the queued cell
// attach manager; the shared map does not name it
extern QueuedCellAttachManager* DAT_1459d6e70;

// src: PDB 1.10.155 (the traits, the static-buffer policy's Destroy, the singleton base with its policy as its private
// base, QInstancePtr and KillSDM, the singleton with KillSDM)
template <class T, class Op>
struct BSTSDMTraits
{
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    static void Destroy(T* apPtr) { apPtr->~T(); }
};

template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : public BSTSDMTraits<T, Op>, private Op
{
    // The function-local static of QInstancePtr, read through its placeholder because the checker binds only
    // placeholders (the template has one instance here); it is zero-initialized, so there is no guard or registration
    // to write.
    static T*& QInstancePtr() { return DAT_1459d6e70; }

    static void KillSDM();
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > >
{
    static void KillSDM();
};

// src: PDB 1.10.155 (the handle's bits); private stand-ins until include/ has them
template <int IndexBitCount, int AgeBitCount>
class BSUntypedPointerHandle
{
    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR;

// src: PDB 1.10.155 (the hash map's layering: the map traits, the map base with the map policy as its second base,
// the scatter table, its base and kernel, the kernel's first base being the table traits; the base's destructor)
template <class KeyType, class T, class KVSPolicy, class HashPolicy, class EntryAllocator, unsigned int Count>
struct BSTScatterTableTraits
{
};

struct BSTScatterTableDefaultKVStorage;

template <class KeyType>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class KeyType, class T, class KVSPolicy>
struct BSTScatterTableEntry
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Traits>
class BSTScatterTableKernel : public Traits
{
protected:
    uint64_t unknown000[0x3];
};

template <class Traits>
class BSTScatterTableBase : protected BSTScatterTableKernel<Traits>
{
protected:
    ~BSTScatterTableBase();

    uint64_t unknown018[0x2];
};

template <class KeyType, class T, class KVSPolicy, template <class> class HashPolicy,
          template <class> class EntryAllocator, unsigned int Count>
class BSTScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<KeyType, T, KVSPolicy, HashPolicy<KeyType>,
                                                       EntryAllocator<BSTScatterTableEntry<KeyType, T, KVSPolicy> >, Count> >
{
};

template <class KeyType, class T>
class BSTDefaultScatterTable : public BSTScatterTable<KeyType, T, BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

template <class KeyType, class T, class Policy>
struct BSTHashMapTraits
{
};

template <class Traits>
class BSTHashMapBase;

template <class KeyType, class T, class Policy>
class BSTHashMapBase<BSTHashMapTraits<KeyType, T, Policy> > : public BSTHashMapTraits<KeyType, T, Policy>, private Policy
{
};

template <class KeyType, class T, template <class, class> class Policy>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<KeyType, T, Policy<KeyType, T> > >
{
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types; its destructor clears it and frees the block);
// Clear's instance has no map name and is declared under its placeholder
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { FUN_1403e8550(true); }

    // BSTArray::Clear (src: PDB 1.10.155)
    void FUN_1403e8550(bool abFreeMemory);
};

namespace
{
class QueuedNodeAttaches;

// src: PDB 1.10.155 (base, members); a private stand-in until include/ has it. The destructor is the compiler's.
class QueuedCellAttachManager : public BSTSingletonSDM<QueuedCellAttachManager, BSTSingletonSDMOpStaticBuffer>
{
    BSTArray<std::unique_ptr<QueuedNodeAttaches>, BSTArrayHeapAllocator> QueuedAttaches;
    BSTHashMap<BSPointerHandle<TESObjectREFR>, unsigned int, BSTDefaultScatterTable> QueuedReferenceMap;
    uint8_t unknown050[0x8];
};
}

// src: PDB 1.10.155 (function name)
// The instance is written as its explicit specialization; the body is the template's: the instance in the static
// buffer, if there is one, is destroyed through the policy and the pointer cleared.
template <>
void BSTSingletonSDMBase<BSTSDMTraits<QueuedCellAttachManager, BSTSingletonSDMOpStaticBuffer<QueuedCellAttachManager> > >::
    KillSDM()
{
    if (QInstancePtr())
    {
        BSTSingletonSDMOpStaticBuffer<QueuedCellAttachManager>::Destroy(QInstancePtr());
        QInstancePtr() = 0;
    }
}
}   // namespace f4m_1403e9180
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
