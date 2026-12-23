// src/f4staging/f4blk_142040000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142043cf0
namespace f4m_142043cf0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContext {
public:
    explicit MemoryContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    unsigned int writerThread;
    unsigned int lockState;
};

extern BSReadWriteLock DAT_1465774b8;

class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    const void* GetEntry() const { return entry; }

private:
    const void* entry;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t data, unsigned int seed);
}

namespace Scaleform {
class RefCountVImpl {
public:
    void Release();
};

template <class T> class Ptr {
public:
    Ptr() : object(nullptr) {}
    ~Ptr()
    {
        if (object)
            object->Release();
    }

private:
    T* object;
};
}

class IMenu : public Scaleform::RefCountVImpl {};
class UIMessage;
typedef IMenu* (*CreateMenu)(const UIMessage&);
typedef void (*UpdateMenu)();

struct UIMenuEntry {
    Scaleform::Ptr<IMenu> menu;
    CreateMenu create;
    UpdateMenu update;
};

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& key)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.GetEntry()), 0);
        return crc;
    }
};

template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, protected Traits::HashPolicy {
protected:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor {};

public:
    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value,
               PreviousValueFunctor& previousValue);

private:
    unsigned int size;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* terminator;
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicy HashPolicy;

public:
    void SetAt(const Key& key, const Value& value)
    {
        typename Kernel::NoOpPreviousValueFunctor previousValue;
        const unsigned int hash = HashPolicy::Hash(key);
        while (!Kernel::SetAt(entries, hash, key, value, previousValue))
            Rehash();
    }

private:
    void Rehash();

    uint64_t allocatorState;
    Entry* entries;
};

typedef BSTScatterTableEntry<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage> MenuEntry;
typedef BSTScatterTableTraits<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<MenuEntry>, 8> MenuTableTraits;

class UI {
public:
    void RegisterMenu(const char* name, CreateMenu create, UpdateMenu update);

private:
    unsigned char uiState[0x1b0];
    BSTScatterTableBase<MenuTableTraits> menuTable;
};

// src: PC_PDB_2019 0x142043cf0
void UI::RegisterMenu(const char* name, CreateMenu create, UpdateMenu update)
{
    enum { kUIMemoryContext = 0x42 };
    MemoryContext context(kUIMemoryContext);
    UIMenuEntry entry = {Scaleform::Ptr<IMenu>(), create, update};
    DAT_1465774b8.LockForWrite();
    menuTable.SetAt(BSFixedString(name), entry);
    DAT_1465774b8.UnlockWrite();
}
}   // namespace f4m_142043cf0
