// src/f4staging/f4blk_140090000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140091060
namespace f4m_140091060 {
void* FUN_1400436a0(void*, uint8_t);

uint32_t* FUN_140091060(void* self, uint32_t* out, int idx)
{
    *out = 0;
    void* p = FUN_1400436a0(self, 0x72);
    if (p) {
        uint32_t* arr = *(uint32_t**)((char*)p + 0x18);
        if (arr)
            *out = arr[idx];
    }
    return out;
}
}   // namespace f4m_140091060

// @f4 0x1400911f0
namespace f4m_1400911f0 {
void* FUN_1400436a0(void*, uint8_t);

void* FUN_1400911f0(void* arg)
{
    void* p = FUN_1400436a0(arg, 0x72);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_1400911f0

// @f4 0x140091330
namespace f4m_140091330 {
// src: reasoned name (reads the value at an index of a form's value list).

extern "C" void* FUN_1400436a0(void* form, char type);

extern "C" int32_t DAT_1438cce04;

struct ValueList
{
    uint8_t m_auPad00[0x18];
    int32_t* m_pValues;  // 0x18
};

int32_t* FUN_140091330(void* form, int32_t* result, int32_t index)
{
    ValueList* list = (ValueList*)FUN_1400436a0(form, 0x73);
    int32_t* value;
    if (list && list->m_pValues)
        value = &list->m_pValues[index];
    else
        value = &DAT_1438cce04;
    *result = *value;
    return result;
}
}   // namespace f4m_140091330

// @f4 0x140091520
namespace f4m_140091520 {
void* FUN_1400436a0(void*, uint8_t);

void* FUN_140091520(void* arg)
{
    void* p = FUN_1400436a0(arg, 0x77);
    if (p) {
        void* q = *(void**)((char*)p + 0x18);
        if (q)
            return (char*)q + 0x10;
    }
    return 0;
}
}   // namespace f4m_140091520

// @f4 0x140091680
namespace f4m_140091680 {
void* FUN_1400436a0(void*, uint8_t);

void* FUN_140091680(void* arg)
{
    void* p = FUN_1400436a0(arg, 0x77);
    if (p) {
        void* q = *(void**)((char*)p + 0x18);
        if (q)
            return q;
    }
    return 0;
}
}   // namespace f4m_140091680

// @f4 0x1400917c0
namespace f4m_1400917c0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1400917c0
{
    explicit ScopedMemoryContext_1400917c0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1400917c0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct BSExtraData
{
    char pad00[0x18];
    void* value;            // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

void FUN_1400b4530(void* value, void* target, uint64_t a, uint64_t b) throw();

void FUN_1400917c0(ExtraDataList* list, void* target)
{
    ScopedMemoryContext_1400917c0 scope(0x5e);
    BSExtraData* extra = list->GetByType(0x77);
    if (extra && extra->value)
        FUN_1400b4530(extra->value, target, 0, 0);
}
}   // namespace f4m_1400917c0

// @f4 0x140091920
namespace f4m_140091920 {
class BSExtraData;
class ExtraDataList;
uint8_t FUN_140091920(uint8_t *self,int *a2);
class ExtraDataList {
public:
    BSExtraData * GetExtraData(unsigned char) const;
};

uint8_t FUN_140091920(uint8_t *self,int *a2)
{
    uint8_t *v1;
    int *v2;

    v1 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData('w')));
    if ((v1 == (uint8_t *)0x0) || (*(int64_t *)(v1 + 0x18) == 0)) {
        return false;
    }
    v2 = (int *)(*(int64_t *)(v1 + 0x18) + 0x10);
    if (v2 != (int *)0x0) {
        do {
            if (*v2 == *a2) break;
            v2 = *(int **)(v2 + 2);
        } while (v2 != (int *)0x0);
    }
    return v2 != (int *)0x0;
}
}   // namespace f4m_140091920

// @f4 0x140091970
namespace f4m_140091970 {
void* FUN_1400436a0(void*, uint8_t);

bool FUN_140091970(void* self)
{
    void* p = FUN_1400436a0(self, 0x77);
    if (p) {
        char* q = (char*)*(void**)((char*)p + 0x18);
        if (*(uint8_t*)(q + 0x20) == 0) {
            if (*(void**)(q + 0x18) != nullptr || *(uint32_t*)(q + 0x10) != 0)
                return false;
        }
    }
    return true;
}
}   // namespace f4m_140091970

// @f4 0x1400919b0
namespace f4m_1400919b0 {
void* FUN_1400436a0(void*, uint8_t);

void FUN_1400919b0(void* self, uint8_t b)
{
    void* p = FUN_1400436a0(self, 0x77);
    if (p) {
        void* q = *(void**)((char*)p + 0x18);
        *(uint8_t*)((char*)q + 0x20) = (b != 0);
    }
}
}   // namespace f4m_1400919b0

// @f4 0x1400919e0
namespace f4m_1400919e0 {
class ObjectRefHandle {
public:
    ObjectRefHandle() : value(0) {}

    uint32_t value;
};

struct ExtraRefChainData {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t headHandle;
    uint32_t pad14;
    void* nextNode;
    uint8_t isTerminal;
};

struct ExtraRefChain {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ExtraRefChainData* data;
};

struct ScrapBTreeNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* firstChild;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t keyCount;
    uint32_t unk6C;
    uint64_t unk70;
    uint64_t unk78;
};

struct ScrapHandleSet {
    void* scrapHeap;
    uint32_t size;
    uint32_t capacity;
    ScrapBTreeNode* root;
    void* freeList;
};

class ExtraDataList {
public:
    // src: reasoned name
    ObjectRefHandle FindTerminalRefHandle();
};

extern ExtraRefChain* FUN_1400436a0(ExtraDataList* list, uint8_t type);
extern void FUN_141b13830(ScrapHandleSet* set);
extern ScrapBTreeNode* FUN_141b138a0(ScrapHandleSet* set, uint32_t bytes);
extern ObjectRefHandle FUN_1400a2630(ExtraDataList* list, ScrapHandleSet* visited);
extern void FUN_1400ab100(ScrapHandleSet* set);

// Walks the extra-data 0x77 reference chain with a scrap-allocated visited set
// and returns the first terminal reference handle, or an empty handle if none.
// src: reasoned name
ObjectRefHandle ExtraDataList::FindTerminalRefHandle() {
    ObjectRefHandle result;
    ExtraRefChain* extra = FUN_1400436a0(this, 0x77);
    if (extra) {
        ExtraRefChainData* data = extra->data;
        if (!data->isTerminal && (data->nextNode != nullptr || data->headHandle != 0)) {
            ScrapHandleSet visited;
            FUN_141b13830(&visited);
            visited.size = 0;
            visited.capacity = 8;
            visited.root = nullptr;
            visited.freeList = nullptr;
            ScrapBTreeNode* rootNode = FUN_141b138a0(&visited, 0x80);
            rootNode->keyCount = 0;
            rootNode->firstChild = nullptr;
            visited.root = rootNode;
            result = FUN_1400a2630(this, &visited);
            FUN_1400ab100(&visited);
        }
    }
    return result;
}
}   // namespace f4m_1400919e0

// @f4 0x140091a90
namespace f4m_140091a90 {
void* FUN_1400436a0(void*, uint8_t);
void* FUN_140091a90(void* self)
{
    void* p = FUN_1400436a0(self, 0x77);
    if (p) {
        void* q = *(void**)((char*)p + 0x18);
        if (q)
            return *(void**)((char*)q + 0x28);
    }
    return nullptr;
}
}   // namespace f4m_140091a90

// @f4 0x140091ac0
namespace f4m_140091ac0 {
void* FUN_1400436a0(void*, uint8_t);
void* FUN_140091ac0(void* self)
{
    void* p = FUN_1400436a0(self, 0x77);
    if (p) {
        void* q = *(void**)((char*)p + 0x18);
        if (q)
            return *(void**)((char*)q + 0x30);
    }
    return nullptr;
}
}   // namespace f4m_140091ac0

// @f4 0x140091d70
namespace f4m_140091d70 {
void* FUN_1400436a0(void*, uint8_t);

void* FUN_140091d70(void* self)
{
    void* p = FUN_1400436a0(self, 0x73);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_140091d70

// @f4 0x140091eb0
namespace f4m_140091eb0 {
void* FUN_1400436a0(void*, uint8_t);
void* FUN_140091eb0(void* self)
{
    void* p = FUN_1400436a0(self, 0x77);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_140091eb0

// @f4 0x140091fe0
namespace f4m_140091fe0 {
void* FUN_1400436a0(void*, uint8_t);
void* FUN_140091fe0(void* self)
{
    void* p = FUN_1400436a0(self, 0x6e);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_140091fe0
