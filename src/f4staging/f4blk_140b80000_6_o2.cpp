// src/f4staging/f4blk_140b80000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140b86620
namespace f4m_140b86620 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct Source {
    void* data;
    void* unk08;
    void* range;
};

struct Builder {
    void FUN_140b86620(Source* source, int32_t mode);
};

void FUN_1420c74f0(void* data, void* range, uint32_t a, int32_t b);
void FUN_140b86ee0(Builder* self, Source* source, void* inner);
void FUN_140b86720(Builder* self, Source* source, void* inner);
void FUN_140b86fa0(Builder* self, Source* source, void* inner, int32_t mode);
void FUN_140b87140(Builder* self, Source* source, void* inner, int32_t mode);
void FUN_140b872d0(Builder* self, Source* source, void* inner, int32_t mode);
void FUN_140b87410(Builder* self, Source* source, void* inner, int32_t mode);

void Builder::FUN_140b86620(Source* source, int32_t mode)
{
    ContextSave context(0x44);
    FUN_1420c74f0(source->data, source->range, 0, -1);
    void* inner = ((void**)source->data)[1];
    switch (mode) {
    case 0:
        FUN_140b86720(this, source, inner);
        break;
    case 1:
        FUN_140b86ee0(this, source, inner);
        break;
    }
    FUN_140b86fa0(this, source, inner, mode);
    FUN_140b87140(this, source, inner, mode);
    FUN_140b872d0(this, source, inner, mode);
    FUN_140b87410(this, source, inner, mode);
    context.Restore();
}
}   // namespace f4m_140b86620

// @f4 0x140b86ee0
namespace f4m_140b86ee0 {
struct Entry {
    uint8_t x;
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Entry** begin() const { return empty() ? 0 : static_cast<Entry**>(data); }
    Entry** end() const { return empty() ? 0 : static_cast<Entry**>(data) + size; }
};

struct GlobalMgr {
    uint8_t pad[0x940];
    EntryArray entries;
};

extern GlobalMgr* DAT_1458d0af0;

struct Result {
    void* target;
    uint32_t flags;
    uint8_t padc[0x4];
    void* extra;
    uint8_t pad18[0x10];
};

struct Ctx {
    void** pArg3;
    Result* pRes;
    void* arg2;
};

int FUN_140b89b70(Ctx* ctx, Entry* entry);
void FUN_1420b9c80(void* target, Result* res, void* extra);

void FUN_140b86ee0(void* arg1, void* arg2, void* arg3)
{
    Result res;
    Ctx ctx;
    res.target = 0;
    res.flags = 0;

    ctx.pArg3 = &arg3;
    ctx.pRes = &res;
    ctx.arg2 = arg2;

    for (Entry* entry : DAT_1458d0af0->entries) {
        if (FUN_140b89b70(&ctx, entry) != 1)
            break;
    }

    if ((uint8_t)(res.flags >> 6) & 1) {
        FUN_1420b9c80(res.target, &res, res.extra);
    }
}
}   // namespace f4m_140b86ee0

// @f4 0x140b86fa0
namespace f4m_140b86fa0 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* apVal, void* apData) throw();
    };

    enum ValueType { VT_Undefined = 0 };

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value() throw()
    {
        if (((uint8_t)(Type >> 6)) & 1)
            pObjectInterface->ObjectRelease(this, mValue);
    }

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    unsigned int pad0;
    void* mValue;
    uint64_t DataAux;
};

class Movie;

}
}

struct MapMarker {
    enum MARKER_SCOPE { SCOPE_WORLD = 0, SCOPE_LOCAL = 1 };
};

struct MarkerEntry {
    void* key;
    void* value;
    void* next;
};

struct MarkerMap {
    MarkerEntry* entries;
    uint32_t count;
};

__forceinline bool IsEmptySlot(const MarkerEntry* cur, const MarkerEntry* end) throw() { return cur < end && cur->next == 0; }

struct MarkerData {
    char pad0[0x97c];
    uint32_t localCount;
    char pad1[0x998 - 0x980];
    MarkerEntry* localEntries;
    char pad2[0x9ac - 0x9a0];
    uint32_t worldCount;
    char pad3[0x9c8 - 0x9b0];
    MarkerEntry* worldEntries;
};

extern MarkerData* DAT_1458d0af0;

struct QuestMarkerLambda {
    Scaleform::GFx::Movie** ppMovie;
    Scaleform::GFx::Value* pQuestMarker;
    Scaleform::GFx::Value* pArray;
};

int FUN_140b89cd0(QuestMarkerLambda* self, MapMarker::MARKER_SCOPE* apScope, void* apValue) throw();

class PipboyMapMenu {
public:
    void UpdateQuestMarkers(Scaleform::GFx::Value& arMarkerArray, Scaleform::GFx::Movie* apMovie, MapMarker::MARKER_SCOPE aeScope) throw();
};

// src: PC_PDB_2019 0x140b86fa0
void PipboyMapMenu::UpdateQuestMarkers(Scaleform::GFx::Value& arMarkerArray, Scaleform::GFx::Movie* apMovie, MapMarker::MARKER_SCOPE aeScope) throw()
{
    MapMarker::MARKER_SCOPE scopeUnused;
    Scaleform::GFx::Value sfQuestMarker;
    QuestMarkerLambda fn = { &apMovie, &sfQuestMarker, &arMarkerArray };
    MarkerData* data = DAT_1458d0af0;
    switch (aeScope) {
    case MapMarker::SCOPE_LOCAL: {
        MarkerEntry* it = 0;
        MarkerEntry* limit = 0;
        if (data->localEntries) {
            it = data->localEntries;
            limit = data->localEntries + data->localCount;
            while (IsEmptySlot(it, limit))
                ++it;
        }
        MarkerEntry* end = 0;
        if (data->localEntries)
            end = data->localEntries + data->localCount;
        int result = 1;
        while (it != end && result == 1) {
            result = FUN_140b89cd0(&fn, &scopeUnused, it->value);
            do {
                ++it;
            } while (it < limit && !it->next);
        }
        break;
    }
    case MapMarker::SCOPE_WORLD: {
        MarkerEntry* it = 0;
        MarkerEntry* limit = 0;
        if (data->worldEntries) {
            it = data->worldEntries;
            limit = data->worldEntries + data->worldCount;
            while (IsEmptySlot(it, limit))
                ++it;
        }
        MarkerEntry* end = 0;
        if (data->worldEntries)
            end = data->worldEntries + data->worldCount;
        int result = 1;
        while (it != end && result == 1) {
            result = FUN_140b89cd0(&fn, &scopeUnused, it->value);
            do {
                ++it;
            } while (it < limit && !it->next);
        }
        break;
    }
    }
}
}   // namespace f4m_140b86fa0
