// src/f4staging/f4blk_1405d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1405dce70
namespace f4m_1405dce70 {
// A handle to a reference.
struct ReferenceHandle {
    uint32_t value;
};

// The handle that refers to nothing.
extern ReferenceHandle DAT_1438cce04;

// A list of handles that holds two of them in place.
struct HandleList {
    const ReferenceHandle* GetData() const throw() { return local ? items : heap; }
    const ReferenceHandle& Get(uint32_t index) const throw()
    {
        return size > index ? GetData()[index] : DAT_1438cce04;
    }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        ReferenceHandle* heap;
        ReferenceHandle items[2];
    };
    uint32_t size;
};

struct HandleTable;
uint32_t FUN_1405e2ba0(HandleTable* table, uint32_t key) throw();

struct HandleTable {
    ReferenceHandle FUN_1405dce70(uint32_t key, uint32_t index) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    HandleList* lists;
};

// The handle at the given position of the key's list; the null handle when the key or the position is not there.
ReferenceHandle HandleTable::FUN_1405dce70(uint32_t key, uint32_t index) throw()
{
    uint32_t slot = FUN_1405e2ba0(this, key);
    ReferenceHandle result = DAT_1438cce04;
    if (slot != 0xFFFFFFFF) {
        result = lists[slot].Get(index);
    }
    return result;
}
}   // namespace f4m_1405dce70

// @f4 0x1405dcf00
namespace f4m_1405dcf00 {
// A 32-bit handle with its own copy constructor, so it travels through memory when passed by value.
struct ObjectHandle {
    ObjectHandle(const ObjectHandle& other) : value(other.value) {}

    uint32_t value;
};

struct Registry {
    void FUN_1405dcf00(void* key, const ObjectHandle& first, const ObjectHandle& second);
    int32_t FUN_1405e2c50(void* key);
    void FUN_1405f81a0(int32_t index, ObjectHandle first, ObjectHandle second);
};

// Looks the key up and, when it is there, passes copies of the two handles on for the entry at its index.
void Registry::FUN_1405dcf00(void* key, const ObjectHandle& first, const ObjectHandle& second)
{
    int32_t index = FUN_1405e2c50(key);
    if (index != -1) {
        FUN_1405f81a0(index, first, second);
    }
}
}   // namespace f4m_1405dcf00

// @f4 0x1405dcfd0
namespace f4m_1405dcfd0 {
extern "C" {
void FUN_141b10930(void*);
void FUN_141b10bf0(void*);
uint32_t FUN_1405e2ba0(const void*, uint32_t);
}

struct BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lock;
};

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { FUN_141b10930(lock); }
    ~BSAutoReadLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct SmallFormArray {
    uint32_t capacity;
    uint32_t pad04;
    union {
        uint32_t* heapData;
        uint32_t inlineData[2];
    };
    uint32_t size;
    uint32_t pad14;

    uint32_t* data() { return (capacity & 0x80000000u) ? inlineData : heapData; }
};

struct TESQuest {
    uint64_t m00[23];
    SmallFormArray* aliasesB8;
    uint64_t mC0[2];
    BSReadWriteLock lockD0;
};

// src: PC_PDB_2019 0x1405dcfd0
bool fn_1405dcfd0(const TESQuest* self, uint32_t aliasID, const uint32_t* pFormID) {
    BSAutoReadLock guard((BSReadWriteLock*)&self->lockD0);
    uint32_t idx = FUN_1405e2ba0(self, aliasID);
    if (idx != 0xFFFFFFFFu) {
        SmallFormArray& arr = self->aliasesB8[idx];
        int32_t found = -1;
        uint32_t sz = arr.size;
        for (uint32_t i = 0; i < sz && found == -1; ++i) {
            const uint32_t* p = (arr.capacity & 0x80000000u) ? arr.inlineData : arr.heapData;
            if (p[i] == *pFormID) {
                found = (int32_t)i;
            }
        }
        if (found != -1) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1405dcfd0
