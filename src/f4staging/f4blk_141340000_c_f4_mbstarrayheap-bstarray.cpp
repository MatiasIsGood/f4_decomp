// src/f4staging/f4blk_141340000_c_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14134c280
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14134c280 {
// src: PC_PDB_2019 0x14134c280
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void vfn1() const;
    virtual void vfn2() const;
    virtual void vfn3() const;
    virtual uint32_t Read(uint32_t bytes, void* out) const; // +0x20
};

struct RefCountedObj {
    virtual void DeleteThis(uint32_t freeMemory);
    long refCount; // +0x08
};

struct ScriptWithStage {
    uint8_t flag;         // +0x00
    uint32_t stage;       // +0x04
    uint32_t extra;       // +0x08
    RefCountedObj* ptr;   // +0x10
};

extern "C" bool FUN_14134b750(ScriptWithStage* self, const BSStorage& storage);

struct ScriptArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    ~ScriptArray();

    bool push_back(const ScriptWithStage& item) {
        uint32_t idx = AddUninitialized(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
            QAllocSize(),
            sizeof(ScriptWithStage));
        if (idx != (uint32_t)-1) {
            ScriptWithStage* dst = static_cast<ScriptWithStage*>(QBuffer()) + idx;
            if (dst) {
                dst->flag = item.flag;
                dst->stage = item.stage;
                dst->extra = item.extra;
                RefCountedObj* p = item.ptr;
                dst->ptr = p;
                if (!p) {
                    return false;
                }
                _InterlockedIncrement(&p->refCount);
            }
        }
        return true;
    }
};

namespace GameScript {
namespace QuestMgrInternal {

class WaitingOnQuestStartScripts {
public:
    uint64_t pad00;
    ScriptArray m_scripts; // +0x08

    ~WaitingOnQuestStartScripts();
    bool Load(const BSStorage& storage);
};

bool WaitingOnQuestStartScripts::Load(const BSStorage& storage) {
    uint32_t count = 0;
    uint32_t raw;
    uint32_t err = storage.Read(4, &raw);
    if (err == 0) {
        count = raw;
    }
    bool ok = (err == 0);

    for (uint32_t i = 0; i < count && ok; ++i) {
        ScriptWithStage item;
        item.flag = 0;
        item.stage = 0;
        item.extra = 0;
        item.ptr = 0;

        ok = FUN_14134b750(&item, storage);
        if (ok) {
            if (!m_scripts.push_back(item)) {
                continue;
            }
        }

        if (item.ptr && _InterlockedDecrement(&item.ptr->refCount) == 0) {
            item.ptr->DeleteThis(1);
        }
    }

    return ok;
}

} // namespace QuestMgrInternal
} // namespace GameScript
}   // namespace f4m_14134c280
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14134cd70
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14134cd70 {
// src: PC_PDB_2019 0x14134cd70
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void vfn1() const;
    virtual void vfn2() const;
    virtual void vfn3() const;
    virtual uint32_t Read(uint32_t bytes, void* out) const; // +0x20
};

struct RefCountedObj {
    virtual void DeleteThis(uint32_t freeMemory);
    long refCount; // +0x08
};

struct ScriptWithStage {
    uint8_t flag;         // +0x00
    uint32_t stage;       // +0x04
    uint32_t extra;       // +0x08
    RefCountedObj* ptr;   // +0x10
};

extern "C" bool FUN_14134b750(ScriptWithStage* self, const BSStorage& storage);

struct ScriptArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    ~ScriptArray();

    bool push_back(const ScriptWithStage& item) {
        uint32_t idx = AddUninitialized(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
            QAllocSize(),
            sizeof(ScriptWithStage));
        if (idx != (uint32_t)-1) {
            ScriptWithStage* dst = static_cast<ScriptWithStage*>(QBuffer()) + idx;
            if (dst) {
                dst->flag = item.flag;
                dst->stage = item.stage;
                dst->extra = item.extra;
                RefCountedObj* p = item.ptr;
                dst->ptr = p;
                if (!p) {
                    return false;
                }
                _InterlockedIncrement(&p->refCount);
            }
        }
        return true;
    }
};

namespace GameScript {
namespace QuestMgrInternal {

class WaitingOnProcessEventScripts {
public:
    uint64_t pad00;
    ScriptArray m_scripts; // +0x08

    ~WaitingOnProcessEventScripts();
    bool Load(const BSStorage& storage);
};

bool WaitingOnProcessEventScripts::Load(const BSStorage& storage) {
    uint32_t count = 0;
    uint32_t raw;
    uint32_t err = storage.Read(4, &raw);
    if (err == 0) {
        count = raw;
    }
    bool ok = (err == 0);

    for (uint32_t i = 0; i < count && ok; ++i) {
        ScriptWithStage item;
        item.flag = 0;
        item.stage = 0;
        item.extra = 0;
        item.ptr = 0;

        ok = FUN_14134b750(&item, storage);
        if (ok) {
            if (!m_scripts.push_back(item)) {
                continue;
            }
        }

        if (item.ptr && _InterlockedDecrement(&item.ptr->refCount) == 0) {
            item.ptr->DeleteThis(1);
        }
    }

    return ok;
}

} // namespace QuestMgrInternal
} // namespace GameScript
}   // namespace f4m_14134cd70
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
