// src/f4staging/f4blk_141370000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x14137f910
namespace f4m_14137f910 {
class BSStringPool { public: class Entry; };
class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

namespace BSResource
{
    struct FileID { uint32_t uiFile, uiExt; };
    struct ID : FileID { uint32_t uiDir; };
    class ArchiveFoundStreamCB
    {
    public:
        virtual ~ArchiveFoundStreamCB();
        virtual void operator()(const char*, const char*, const ID&) = 0;
    };
}

extern uint32_t DAT_145add334;

template <class K, class V> struct BSTSetKeyValuePolicy;
template <class K, class V, template<class, class> class P> struct BSTScatterTableEntry;
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template<class, class> class P, class H, class A, unsigned N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef BSTScatterTableEntry<K, V, P> entry_type;
    typedef H hash_policy;
    typedef A allocator;
};

template <class T>
class BSTScatterTableKernel : public T, public T::hash_policy
{
    unsigned uiSize, uiFree, uiLastFree;
    typename T::entry_type* pTerminator;
};

template <class T>
class BSTScatterTableBase : public BSTScatterTableKernel<T>
{
protected:
    bool SetAtImpl(const typename T::key_type&, const typename T::key_type&);
    typename T::allocator allocator;
    typename T::entry_type* pTable;
};

template <class K, template<class> class Hash, template<class> class Alloc>
struct BSTSetTraits
{
    typedef K key_type;
    typedef BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, Hash<K>,
        Alloc<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> table_traits;
};

template <class T>
class BSTSetBase : public T, public BSTScatterTableBase<typename T::table_traits>
{
public:
    // The insertion helper name is inferred from RemoveElement.
    bool AddElement(const typename T::key_type& key) { return this->SetAtImpl(key, key); }
};

template <class K, template<class> class H = BSTScatterTableDefaultHashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<K, H, BSTScatterTableHeapAllocator> > {};

// Scope guard name is inferred.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

namespace
{
    class ScriptFoundCallback : public BSResource::ArchiveFoundStreamCB
    {
    public:
        virtual void operator()(const char*, const char* apName, const BSResource::ID& arID);
        BSSpinLock lock;
        BSTSet<BSFixedString> scriptNames; // member name is a guess
    };

    // src: PC_PDB_2019 0x14137f910
    void ScriptFoundCallback::operator()(const char*, const char* apName, const BSResource::ID& arID)
    {
        if (arID.uiExt != DAT_145add334)
            return;

        char sbuffer[1024]; // script filename buffer
        strcpy_s(sbuffer, sizeof(sbuffer), apName);
        unsigned int length = static_cast<unsigned int>(strlen(sbuffer));
        if (length > 4)
            length -= 4;
        sbuffer[length] = 0;

        MemoryContextScope context(18);
        BSAutoLock<BSSpinLock> guard(lock);
        scriptNames.AddElement(BSFixedString(sbuffer));
    }
}
}   // namespace f4m_14137f910
