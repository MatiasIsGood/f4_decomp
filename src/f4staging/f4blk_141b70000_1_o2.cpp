// src/f4staging/f4blk_141b70000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141b71040
namespace f4m_141b71040 {
extern uint32_t FUN_141b70ed0(void *stream, uint32_t origin, uint64_t distance,
                              uint64_t *transferred);

// src: reasoned stream advance with a cumulative position output.
uint32_t AdvanceCountedStream(void *stream, uint64_t distance,
                              uint64_t *position) {
  uint64_t transferred = 0;
  uint32_t result = FUN_141b70ed0(stream, 0, distance, &transferred);
  uint8_t **context = reinterpret_cast<uint8_t **>(
      static_cast<uint8_t *>(stream) + 0x18);
  *reinterpret_cast<uint32_t *>(*context + 0xAC) +=
      static_cast<uint32_t>(transferred);
  *position = *reinterpret_cast<uint32_t *>(*context + 0xAC);
  return result;
}
}   // namespace f4m_141b71040

// @f4 0x141b710a0
namespace f4m_141b710a0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b586a0(uint64_t);
void FUN_141b8eff0(uint64_t);
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0e470(uint64_t);
void FUN_141b14580(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_141b710a0(int64_t argument1)

{
  uint64_t value1;
  
  FUN_141b586a0((uint64_t)(*(uint64_t *)(argument1 + 0x18)));
  if ((*(uint32_t *)(argument1 + 0x3c) >> 10 & 1) != 0) {
    FUN_141b8eff0((uint64_t)(*(uint64_t *)(argument1 + 0x18)));
    *(uint64_t *)(argument1 + 0x18) = 0;
    return;
  }
  if ((*(uint32_t *)(argument1 + 0x3c) >> 0xb & 1) != 0) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    value1 = FUN_141b0e470((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)));
    FUN_141b14580((uint64_t)(value1),(uint64_t)(*(uint64_t *)(argument1 + 0x18)));
    *(uint64_t *)(argument1 + 0x18) = 0;
    return;
  }
  value1 = *(uint64_t *)(argument1 + 0x18);
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  *(uint64_t *)(argument1 + 0x18) = 0;
  return;
}
}   // namespace f4m_141b710a0

// @f4 0x141b714c0
namespace f4m_141b714c0 {
extern char* DAT_145c05fe8;

void* FUN_141b7b0a0(void* part, void* value);

// src: reasoned; FUN_141b7b0a0 on the +0x1c68 part of the global manager with the value. Name unknown.
void* FUN_141b714c0(void* value)
{
    return FUN_141b7b0a0(DAT_145c05fe8 + 0x1c68, value);
}
}   // namespace f4m_141b714c0

// @f4 0x141b714e0
namespace f4m_141b714e0 {
extern char* DAT_145c05fe8;

void* FUN_141b7c590(void* part, void* value);

// src: reasoned; FUN_141b7c590 on the +0x1c68 part of the global manager with the value. Name unknown.
void* FUN_141b714e0(void* value)
{
    return FUN_141b7c590(DAT_145c05fe8 + 0x1c68, value);
}
}   // namespace f4m_141b714e0

// @f4 0x141b71500
namespace f4m_141b71500 {
extern "C" {
    extern uint64_t DAT_145c05fe8;
    extern void FUN_141b7b250(uint64_t rcx, uint64_t rdx);
}

void FUN_141b71500(uint64_t rcx, uint64_t rdx) {
    uint64_t baseAddress = DAT_145c05fe8;
    uint64_t targetAddress = baseAddress + 0x1d18;

    FUN_141b7b250(targetAddress, rcx);
}
}   // namespace f4m_141b71500

// @f4 0x141b71520
namespace f4m_141b71520 {
extern "C" {
    extern uint64_t DAT_145c05fe8;
    extern void FUN_141b7c730(uint64_t rcx, uint64_t rdx);
}

void FUN_141b71520(uint64_t rcx, uint64_t rdx) {
    uint64_t baseAddress = DAT_145c05fe8;
    uint64_t targetAddress = baseAddress + 0x1d18;

    FUN_141b7c730(targetAddress, rcx);
}
}   // namespace f4m_141b71520

// @f4 0x141b71540
namespace f4m_141b71540 {
// Does nothing (an empty override or callback).
void FUN_141b71540()
{
}
}   // namespace f4m_141b71540

// @f4 0x141b71550
namespace f4m_141b71550 {
extern char* DAT_145c05fe8;

void* FUN_141b7aef0(void* part, void* value);

// src: reasoned; FUN_141b7aef0 on the +0x1d70 part of the global manager with the value. Name unknown.
void* FUN_141b71550(void* value)
{
    return FUN_141b7aef0(DAT_145c05fe8 + 0x1d70, value);
}
}   // namespace f4m_141b71550

// @f4 0x141b71570
namespace f4m_141b71570 {
extern "C" {
    extern uint64_t DAT_145c05fe8;
    extern void FUN_141b7c3f0(void* rcx, void* rdx);
}

void FUN_141b71570(void* rcx, void* rdx) {
    uint64_t baseAddress = DAT_145c05fe8;
    void* targetRcx = (void*)(baseAddress + 0x1d70);
    void* targetRdx = rcx;

    FUN_141b7c3f0(targetRcx, targetRdx);
}
}   // namespace f4m_141b71570

// @f4 0x141b71590
namespace f4m_141b71590 {
extern "C" {
    extern uint64_t DAT_145c05fe8;
    extern void FUN_141b79a80(void* rcx, void* rdx);
}

void FUN_141b71590(void* rcx, void* rdx) {
    uint64_t baseAddress = DAT_145c05fe8;
    void* targetRcx = (void*)(baseAddress + 0x1d70);
    void* targetRdx = rcx;

    FUN_141b79a80(targetRcx, targetRdx);
}
}   // namespace f4m_141b71590

// @f4 0x141b715b0
namespace f4m_141b715b0 {
// Does nothing (an empty override or callback).
void UnitTestBSResourceArchive()
{
}
}   // namespace f4m_141b715b0

// @f4 0x141b715c0
namespace f4m_141b715c0 {
// src: reasoned; takes the held pointer out, leaving null (a release). Name unknown.
void* FUN_141b715c0(void** slot)
{
    void* value = *slot;
    *slot = 0;
    return value;
}
}   // namespace f4m_141b715c0

// @f4 0x141b715e0
namespace f4m_141b715e0 {
// One 16-byte slot of the first table; only its first pointer is cleared.
// src: reasoned name
struct Slot {
    void* m_pValue;  // +0x00
    uint64_t m_pad08;
};

// The object whose two parallel tables are cleared.  src: reasoned name
struct TableOwner {
    uint8_t m_pad000[0x08];
    Slot m_slots[15];        // +0x008 .. +0x0f8
    uint8_t m_pad0f8[0x08];
    uint32_t m_flags[16];    // +0x100 .. +0x140
    uint32_t m_count140;     // +0x140
    uint8_t m_pad144[0x2c];
    void* m_field170;        // +0x170
};

// Releases the owner's bookkeeping state.  src: reasoned name
extern "C" void FUN_141b10bf0(void* object);

// Clears every used slot and flag, then releases the owner's state.
// src: reasoned name
void ClearTables(TableOwner* self)
{
    if (self == NULL)
        return;

    uint32_t count = self->m_count140;
    if (count != 0) {
        uint32_t i = count - 1;
        do {
            self->m_slots[i].m_pValue = NULL;
            self->m_flags[i] = 0;
        } while (i-- != 0);
        self->m_count140 = 0;
    }

    FUN_141b10bf0((char*)self->m_field170 + 0x1c58);
}
}   // namespace f4m_141b715e0

// @f4 0x141b71640
namespace f4m_141b71640 {
extern "C" void FUN_141b10c00(void* self);

struct Cls_141b71640 {
    uint8_t unk00[0x100];
    uint32_t unk100[0x10];
    uint32_t count140;
    uint8_t unk144[0x2c];
    void* ptr170;
};

extern "C" void FUN_141b71640(Cls_141b71640* self)
{
    if (self == nullptr) {
        return;
    }
    uint32_t count = self->count140;
    if (count != 0) {
        uint32_t i = count - 1;
        do {
            uint64_t idx = static_cast<uint64_t>(i) * 2;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + idx * 8 + 8) = 0;
            self->unk100[i] = 0;
            uint32_t prev = i;
            --i;
            if (prev == 0) {
                break;
            }
        } while (true);
        self->count140 = 0;
    }
    FUN_141b10c00(reinterpret_cast<uint8_t*>(self->ptr170) + 0x1c58);
}
}   // namespace f4m_141b71640

// @f4 0x141b716a0
namespace f4m_141b716a0 {
extern unsigned char DAT_145c07e60[];
extern void* DAT_145c05ff0;
void* FUN_141b74db0(void*);

void FUN_141b716a0()
{
    if (DAT_145c05ff0 == 0)
    {
        DAT_145c05ff0 = FUN_141b74db0(DAT_145c07e60);
    }
}
}   // namespace f4m_141b716a0

// @f4 0x141b716d0
namespace f4m_141b716d0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145c05ff0;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_141b716d0() {
    if (DAT_145c05ff0) {
        DAT_145c05ff0->Destroy(false);
        DAT_145c05ff0 = nullptr;
    }
}
}   // namespace f4m_141b716d0

// @f4 0x141b71700
namespace f4m_141b71700 {
extern "C" void* DAT_145c05ff0;
extern "C" void* FUN_141b78800(void* self);
extern "C" void FUN_141b10930(void* self);

extern "C" void* FUN_141b71700(void* result)
{
    void* obj = FUN_141b78800(DAT_145c05ff0);
    void* inner = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x170);
    FUN_141b10930(reinterpret_cast<uint8_t*>(inner) + 0x1C58);
    *reinterpret_cast<void**>(result) = obj;
    return result;
}
}   // namespace f4m_141b71700

// @f4 0x141b71750
namespace f4m_141b71750 {
// Global owner of the physics world.  src: reasoned name
extern "C" void* DAT_145c05ff0;

// Returns the world object of the given owner.  src: reasoned name
void* FUN_141b78800(void* owner);

// Marks a region of the world's collision data.  src: reasoned name
void FUN_141b109b0(void* region);

// World object.  src: reasoned name
struct World {
    char pad000[0x170];
    void* collision;    // +0x170
};

// Stores the world object in the caller's slot and returns it.  src: reasoned name
World** FUN_141b71750(World** out)
{
    World* world = (World*)FUN_141b78800(DAT_145c05ff0);
    FUN_141b109b0((char*)world->collision + 0x1c58);
    *out = world;
    return out;
}
}   // namespace f4m_141b71750

// @f4 0x141b71d90
namespace f4m_141b71d90 {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

namespace BSResource {
class Stream;
struct ID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
};
}

namespace BSBTreeFile {
template <class Entry, class Key, unsigned PageSize> struct PGFSEDL {
    typedef Entry EntryType;
    typedef Key KeyType;

    struct LeafNode {
        const Entry* Entries() const { return reinterpret_cast<const Entry*>(this); }

        uint32_t Count() const {
            return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + PageSize - sizeof(uint32_t)) &
                   0x7fffffffu;
        }
    };

    static bool GetAt(const LeafNode* leaf, uint32_t index, const Entry*& entry) {
        const bool inRange = index < leaf->Count();
        if (inRange)
            entry = leaf->Entries() + index;
        return inRange;
    }
};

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

    bool CursorGoto(Cursor& cursor, const typename Format::KeyType& key) const;

    bool CursorGetAt(const Cursor& cursor, typename Format::EntryType& entry) const {
        if (cursor.depth != depth)
            return false;
        const uint32_t level = depth - 1;
        const typename Format::LeafNode* leaf = static_cast<const typename Format::LeafNode*>(cursor.path[level].page);
        const typename Format::EntryType* found;
        if (Format::GetAt(leaf, cursor.indices[level], found)) {
            entry = *found;
            return true;
        }
        return false;
    }

private:
    Pager* pager;
    PageHandle root;
    uint32_t entryCount;
    uint32_t depth;
};
}

namespace BSResource {
namespace Archive2 {
class Index {
public:
    class Pager;
    class Entry {
        ID id;
        uint8_t dataFileIndex;
        uint8_t dataFlags;
        uint16_t archiveType;
        union {
            struct {
                uint64_t location;
                const char* name;
            } loose;
            struct {
                uint64_t offset;
                uint32_t compressedSize;
                uint32_t uncompressedSize;
            } packed;
        } data;
        BSFixedString name;

    public:
        const Entry& operator=(const Entry& other);
    };

    typedef BSBTreeFile::PGFSEDL<Entry, ID, 4096> PageFormat;
    typedef BSBTreeFile::BPTree<Pager, PageFormat, 16> Tree;

    const Tree& GetTree() const {
        return *reinterpret_cast<const Tree*>(reinterpret_cast<const uint8_t*>(this) + 0x1c38);
    }
};
static_assert(sizeof(Index::Entry) == 0x28, "archive index leaf entry stride");
}

namespace SDirectory2 {
class Cursor {
public:
    Archive2::Index::Tree::Cursor& TreeCursor() { return cursor; }
    Archive2::Index::Entry& CurrentEntry() { return entry; }
    const Archive2::Index& GetIndex() const { return *index; }

private:
    Archive2::Index::Tree::Cursor cursor;
    Archive2::Index::Entry entry;
    Archive2::Index* index;
};

bool Retrieve(Cursor& cursor, BSTSmartPointer<Stream>& stream);

// src: PC_PDB_2019 0x141b71d90
bool Retrieve(Cursor& cursor, const ID& id, BSTSmartPointer<Stream>& stream)
{
    bool found = cursor.GetIndex().GetTree().CursorGoto(cursor.TreeCursor(), id);
    if (found) {
        cursor.GetIndex().GetTree().CursorGetAt(cursor.TreeCursor(), cursor.CurrentEntry());
        found = Retrieve(cursor, stream);
    }
    return found;
}
}
}
}   // namespace f4m_141b71d90

// @f4 0x141b71e30
namespace f4m_141b71e30 {
// BSResource::SDirectory2::Retrieve  // src: PDB 1.10.155

namespace BSResource {

struct ID;
class AsyncStream;
template <class T> class StreamPtr;

namespace Archive2 {

namespace Index {

class Entry {
public:
    const Entry& operator=(const Entry& other);
    void* m_handle;
    unsigned char m_data[32];
};

class Pager;

} // namespace Index
} // namespace Archive2
} // namespace BSResource

namespace BSBTreeFile {

template <class TValue, class TKey, int TSize>
struct PGFSEDL;

template <class TPager, class TPage, int TMaxDepth>
struct BPTree {
    struct Cursor {};
    unsigned char m_pad[0x1c];
    unsigned int m_index;
    bool CursorGoto(Cursor& cursor, const BSResource::ID& key) const;
};

} // namespace BSBTreeFile

namespace BSResource { namespace Archive2 {

class BSBTreeFileHolder {
public:
    unsigned char m_pad[0x1c38];
    BSBTreeFile::BPTree<Index::Pager, BSBTreeFile::PGFSEDL<Index::Entry, ID, 4096>, 16> m_tree;
};

class ReaderStream : public BSBTreeFile::BPTree<Index::Pager, BSBTreeFile::PGFSEDL<Index::Entry, ID, 4096>, 16>::Cursor {
public:
    bool OpenAsyncReader(StreamPtr<AsyncStream>& stream);
};

}} // namespace BSResource::Archive2

namespace {

struct Page {
    BSResource::Archive2::Index::Entry m_entries[102];
    unsigned char m_gap[0xc];
    unsigned int m_flags;
};

struct PageRef {
    Page* m_page;
    unsigned int m_count;
    unsigned int m_pad;
};

struct Directory : BSResource::Archive2::ReaderStream {
    PageRef m_refs[16];
    unsigned int m_counts[16];
    unsigned int m_index;
    BSResource::Archive2::Index::Entry m_entry;
    BSResource::Archive2::BSBTreeFileHolder* m_file;

    bool FUN_141b71e30(const BSResource::ID& key,
                       BSResource::StreamPtr<BSResource::AsyncStream>& stream);
};

bool Directory::FUN_141b71e30(const BSResource::ID& key,
                             BSResource::StreamPtr<BSResource::AsyncStream>& stream)
{
    bool result = m_file->m_tree.CursorGoto(*this, key);
    if (result) {
        unsigned int count = m_file->m_tree.m_index;
        Page* page = 0;
        unsigned int number = 0;
        bool valid = false;
        if (m_index == count) {
            unsigned int idx = count - 1;
            page = m_refs[idx].m_page;
            number = m_counts[idx];
            valid = number < (page->m_flags & ~(1u << 31));
        }
        if (valid)
            m_entry = page->m_entries[number];
        result = OpenAsyncReader(stream);
    }
    return result;
}

} // namespace
}   // namespace f4m_141b71e30

// @f4 0x141b71ed0
namespace f4m_141b71ed0 {
void* FUN_141b77a90(void* part, void* object, void* value);

struct Object_141b71ed0 {
    char unk000[0x170];
    char* manager;  // 170
};

// src: reasoned; FUN_141b77a90 on the manager +0x1c38 part with this object and the value. Name unknown.
void* FUN_141b71ed0(Object_141b71ed0* object, void* value)
{
    return FUN_141b77a90(object->manager + 0x1c38, object, value);
}
}   // namespace f4m_141b71ed0

// @f4 0x141b71f00
namespace f4m_141b71f00 {
// src: PC_PDB_2019 0x141b71f00
// Next-entry step of a directory cursor: advance the B-tree cursor, then copy the found key into arID.

struct ArchKey {
    uint32_t lo;
    uint32_t hi;
    uint32_t uiDir;
};

struct ArchCursor {
    uint8_t pad0[0x148];
    ArchKey entry;                                  // 0x148
    uint8_t pad1[0x170 - 0x148 - sizeof(ArchKey)];
    uint8_t* pIndex;                                // 0x170
};

bool FUN_141b780c0(uint8_t* pager, ArchCursor& arCursor, ArchKey* pEntry);

bool FUN_141b71f00(ArchCursor& arCursor, ArchKey& arID)
{
    uint8_t* pager = arCursor.pIndex + 0x1c38;
    ArchKey* pEntry = &arCursor.entry;
    bool found = FUN_141b780c0(pager, arCursor, pEntry);
    if (found) {
        arID.uiDir = pEntry->uiDir;
        uint64_t key = (static_cast<uint64_t>(pEntry->hi) << 32) | pEntry->lo;
        arID.lo = static_cast<uint32_t>(key);
        arID.hi = static_cast<uint32_t>(key >> 32);
    }
    return found;
}
}   // namespace f4m_141b71f00

// @f4 0x141b71f60
namespace f4m_141b71f60 {
// src: PC_PDB_2019 0x141b71f60
// Advances an Archive2 SDirectory2 cursor, copies the resulting BSResource::ID, and retrieves its stream.

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class P>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSBTreeFile
{
    template <class EntryT, class KeyT, int PageSize>
    struct PGFSEDL
    {
        typedef EntryT EntryType;
    };

    template <class PagerT, class PageT, int Depth>
    class BPTree
    {
    public:
        struct Cursor
        {
            uint8_t pad00[0x148];
        };

        bool CursorNext(Cursor& arCursor, typename PageT::EntryType& arEntry) const;
    };
}

namespace BSResource
{
    class Stream;

    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;

        FileID& operator=(const FileID& other)
        {
            uint64_t packed = (static_cast<uint64_t>(other.uiExt) << 32) | other.uiFile;
            uiFile = static_cast<uint32_t>(packed);
            uiExt = static_cast<uint32_t>(packed >> 32);
            return *this;
        }
    };

    struct ID : FileID
    {
        uint32_t uiDir;

        ID& operator=(const ID& other)
        {
            uiDir = other.uiDir;
            FileID::operator=(other);
            return *this;
        }
    };

    namespace Archive2
    {
        class Index
        {
        public:
            class Pager;

            class Entry
            {
            public:
                ID kName;
                uint8_t pad0c[0x1c];
            };

            typedef BSBTreeFile::PGFSEDL<Entry, ID, 4096> PageType;
            typedef BSBTreeFile::BPTree<Pager, PageType, 16> TreeType;

            class CursorWithEntry : public TreeType::Cursor
            {
            public:
                Entry kEntry;
            };

            uint8_t pad00[0x1c38];
            TreeType kTree;

            bool CursorNext(CursorWithEntry& arCursor) const
            {
                return kTree.CursorNext(arCursor, arCursor.kEntry);
            }
        };
    }

    namespace SDirectory2
    {
        class Cursor : public Archive2::Index::CursorWithEntry
        {
        public:
            Archive2::Index* pIndex;
        };

        bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspStream);
        bool Next(Cursor& arCursor, ID& arID, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspStream);
    }
}

namespace BSResource
{
    namespace SDirectory2
    {
        bool Next(Cursor& arCursor, ID& arID, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspStream)
        {
            bool ok = arCursor.pIndex->CursorNext(arCursor);
            if (ok)
            {
                arID = arCursor.kEntry.kName;
                Retrieve(arCursor, arspStream);
            }
            return ok;
        }
    }
}
}   // namespace f4m_141b71f60
