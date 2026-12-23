// src/f4staging/f4blk_141b70000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x141b72a50
namespace f4m_141b72a50 {
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();

    void* data;
};

struct NameRegistry {
    void FUN_140551010(const BSFixedString& key, const BSFixedString& value);
};

struct RegistryOwner {
    uint8_t unk0000[0x1dd0];
    NameRegistry registry;
};

extern RegistryOwner* DAT_145c05fe8;

__forceinline void Register(NameRegistry& registry, const BSFixedString& string) {
    registry.FUN_140551010(string, string);
}

struct NameRegistrar {
    void FUN_141b72a50(const char* name);
};

// Registers the name with itself.
void NameRegistrar::FUN_141b72a50(const char* name) {
    RegistryOwner* owner = DAT_145c05fe8;
    Register(owner->registry, BSFixedString(name));
}
}   // namespace f4m_141b72a50

// @f4 0x141b72b60
namespace f4m_141b72b60 {
namespace BSStringPool { struct Entry; }
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned* fence);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* memory, bool aligned);
};

namespace BSBTreeFile {
template <class Pager, class Format, unsigned MaxDepth> class BPTree {
public:
    struct PageHandle {
        void* page;
        uintptr_t id;
    };
    struct Cursor {
        PageHandle path[MaxDepth];
        uint32_t indices[MaxDepth];
        uint32_t depth;
    };
};
template <class Entry, class Key, unsigned PageSize> struct PGFSEDL;
}

namespace BSResource {
struct ID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
};

namespace Archive2 {
class Index {
public:
    class Pager;
    class Entry {
    public:
        ~Entry()
        {
            if (archiveType == 0)
                reinterpret_cast<Loose&>(data.loose).~Loose();
        }

    private:
        ID id;
        uint8_t dataFileIndex;
        uint8_t dataFlags;
        uint16_t archiveType;
        struct Loose {
            uint64_t location;
            BSFixedString name;
        };
        union Data {
            std::aligned_storage<sizeof(Loose), __alignof(Loose)>::type loose;
            struct Packed {
                uint64_t offset;
                uint32_t compressedSize;
                uint32_t uncompressedSize;
            } packed;
        } data;
        BSFixedString name;
    };

    typedef BSBTreeFile::PGFSEDL<Entry, ID, 4096> PageFormat;
    typedef BSBTreeFile::BPTree<Pager, PageFormat, 16> Tree;
};
static_assert(sizeof(Index::Entry) == 0x28, "archive index leaf entry stride");
}

namespace SDirectory2 {
class Cursor {
public:
    static void operator delete(void* memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }

private:
    Archive2::Index::Tree::Cursor cursor;
    Archive2::Index::Entry entry;
    Archive2::Index* index;
};
}
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        explicit iterator(T* item) : current(item) {}
        T& operator*() const { return *current; }
        bool operator!=(const iterator& other) const { return current != other.current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }

    private:
        T* current;
    };

    iterator begin()
    {
        return iterator(!size ? nullptr : static_cast<T*>(this->data));
    }

    iterator end()
    {
        return iterator(!size ? nullptr : static_cast<T*>(this->data) + size);
    }
    void Clear(bool releaseStorage)
    {
        if (this->data) {
            if (releaseStorage)
                this->Deallocate();
            size = 0;
        }
    }
};

template <class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>& array, bool releaseStorage);

// src: PC_PDB_2019 0x141b72b60
template <>
void ClearArray(BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>& array, bool releaseStorage)
{
    auto it = array.begin();
    const auto end = array.end();
    for (; it != end; ++it)
        delete *it;
    array.Clear(releaseStorage);
}
}   // namespace f4m_141b72b60
