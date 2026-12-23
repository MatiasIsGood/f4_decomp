// src/f4staging/f4blk_141ce0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>

// @f4 0x141cebb20
namespace f4m_141cebb20 {
extern const char DAT_142e33668[];
extern int FUN_140cf9230(const char* fmt, ...);
extern bool FUN_141cea290(const void* tree, void* cursor, const void* info);
extern bool FUN_141ceae10(const void* tree, void* cursor, void* entry);

namespace BSTextureArray {

struct Info {
    uint32_t field0;
    uint32_t field4;
    uint32_t field8;
    uint32_t fieldC;

    Info() {
        fieldC = 0;
        field8 = 0;
        field4 = 0;
        field0 = 0;
    }
};

struct MasterTexture {
    uint8_t pad[0x19c];
    uint32_t count;
};

struct MasterTextureDB {
    struct Entry {
        Info info;
        MasterTexture* master;
    };

    uint64_t pad0;
    uint8_t Cursor[144];
    Entry LocalEntry;
    uint64_t Pg;
    uint8_t Tr[32];
    uint8_t PermanentMasterA[24];
    uint8_t PendingMappingsA[24];
    BSSpinLock Lock;
    uint32_t uiTotalTextures;

    // src: PC_PDB_2019 0x141cebb20
    void DumpContents();
};

void MasterTextureDB::DumpContents() {
    Info start;
    BSAutoLock<BSSpinLock> lock(Lock);
    FUN_141cea290(Tr, Cursor, &start);
    const Info& info = LocalEntry.info;
    while (FUN_141ceae10(Tr, Cursor, &LocalEntry)) {
        FUN_140cf9230(
            DAT_142e33668,
            info.field0,
            info.field4,
            info.field8,
            info.fieldC,
            LocalEntry.master->count);
    }
}

} // namespace BSTextureArray
}   // namespace f4m_141cebb20

// @f4 0x141cebdf0
namespace f4m_141cebdf0 {
class MemoryManager {
protected:
    static void UpdateInitState(char* state, uint32_t* count);
public:
    void* Allocate(size_t size, uint32_t align, bool zero);
    static void EnsureInit(char* state, uint32_t* count) {
        if (*count != 2) {
            UpdateInitState(state, count);
        }
    }
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

namespace BSTextureArray {
struct Info {
    uint32_t a, b, c, d;
};

class MasterTexture {
public:
    MasterTexture(const Info& info);
    MasterTexture(const Info& info, uint32_t flags);
};

class PagerType;
class MasterTextureDB;
}

namespace BSBTreeFile {
template <typename E, typename K, uint32_t N>
struct PGFSEDL {
    typedef E EntryType;
};

template <typename P, typename S, uint32_t N>
class BPTree {
public:
    struct Cursor {
        uint64_t m00[18];
    };
    bool CursorGoto(Cursor& c, const BSTextureArray::Info& info) const;
    bool CursorGetAt(const Cursor& c, typename S::EntryType& out) const;
    bool CursorInsertAt(Cursor& c, const typename S::EntryType& in, typename S::EntryType& out, bool flag);
};
}

namespace BSTextureArray {
class MasterTextureDB {
public:
    struct Entry {
        Info info;
        MasterTexture* tex;
    };

    typedef BSBTreeFile::BPTree<PagerType, BSBTreeFile::PGFSEDL<Entry, Info, 2048>, 7> TreeType;

    uint64_t m00;
    TreeType::Cursor cursor;
    Entry entry;
    uint64_t mB0;
    TreeType tree;
    uint64_t mB9_pad[9];
    BSSpinLock lock;
    uint32_t count;

    MasterTexture* GetOrCreate(const Info& info, uint32_t flags);
};

MasterTexture* MasterTextureDB::GetOrCreate(const Info& info, uint32_t flags) {
    BSAutoLock<BSSpinLock> guard(lock);
    if (tree.CursorGoto(cursor, info) && tree.CursorGetAt(cursor, entry)) {
        return entry.tex;
    }
    MasterTexture* tex;
    if (flags != 0) {
        MemoryManager::EnsureInit((char*)&DAT_1438cc980, &DAT_1438cce00);
        void* mem = DAT_1438cc980.Allocate(0x1a8, 0, false);
        tex = mem ? new (mem) MasterTexture(info, flags) : 0;
    } else {
        MemoryManager::EnsureInit((char*)&DAT_1438cc980, &DAT_1438cce00);
        void* mem = DAT_1438cc980.Allocate(0x1a8, 0, false);
        tex = mem ? new (mem) MasterTexture(info) : 0;
    }
    Entry newEntry;
    newEntry.info = info;
    newEntry.tex = tex;
    tree.CursorInsertAt(cursor, newEntry, entry, false);
    ++count;
    return tex;
}
}
}   // namespace f4m_141cebdf0
