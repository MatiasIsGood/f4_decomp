// src/f4staging/f4blk_140130000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x14013c2e0
namespace f4m_14013c2e0 {
struct NiNode;

extern BSFixedString DAT_1458d4e90;
extern BSFixedString DAT_1458d4e88;

const char* FUN_141b41fe0(const BSFixedString* string);

// Scene-graph object.
struct NiAVObject
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual NiNode* GetAsNiNode();  // slot 4
};

// Scene-graph node with a name and children.
struct NiNode : NiAVObject
{
    uint8_t pad08[0x10 - 0x08];
    BSFixedString name;             // 0x10
    uint8_t pad18[0x128 - 0x18];
    NiAVObject** children;          // 0x128
    uint16_t childCapacity;         // 0x130
    uint16_t childCount;            // 0x132
};

// BSTArray<NiNode*>: the shared heap block followed by the element count.
struct NodeArray : BSTArrayHeapAllocator, BSTArrayBase
{
    NiNode** items() const { return static_cast<NiNode**>(data); }

};

// Walks a scene graph collecting nodes with a given name.
struct NodeCollector
{
    void FUN_14013c2e0(NiAVObject* object, NodeArray& nodes);
};

// Collects every node under object named DAT_1458d4e88, skipping subtrees named DAT_1458d4e90.
void NodeCollector::FUN_14013c2e0(NiAVObject* object, NodeArray& nodes)
{
    if (!object)
        return;
    NiNode* node = object->GetAsNiNode();
    if (node && node->name.pData != DAT_1458d4e90.pData)
    {
        if (FUN_141b41fe0(&node->name) && node->name.pData == DAT_1458d4e88.pData)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&nodes);
            uint32_t index = nodes.AddUninitialized(allocator, nodes.capacity, sizeof(NiNode*));
            if (index != (uint32_t)-1)
                new (&nodes.items()[index]) NiNode*(node);
        }
        for (uint32_t i = 0; i < node->childCount; ++i)
            FUN_14013c2e0(node->children[i], nodes);
    }
}
}   // namespace f4m_14013c2e0

// @f4 0x14013c560
namespace f4m_14013c560 {
extern "C" uint32_t DAT_1438cce04;
extern "C" void FUN_14000a8a0(void* out, void* obj);
extern "C" void* FUN_14013d650();
extern "C" void FUN_14013ef20(void* self, void* arg);

struct Obj_14013c560 {
    uint8_t unk00[0x28];
    uint32_t flags;
};

extern "C" void FUN_14013c560(Obj_14013c560* obj)
{
    uint32_t value;
    if (obj != nullptr && (obj->flags & 0x3FF) == 0) {
        value = DAT_1438cce04;
    } else {
        FUN_14000a8a0(&value, obj);
    }
    void* mgr = FUN_14013d650();
    FUN_14013ef20(mgr, &value);
}
}   // namespace f4m_14013c560

// @f4 0x14013c6d0
namespace f4m_14013c6d0 {
void FUN_14013df60(void* apThis, bool** appResult);

bool FUN_14013c6d0(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	FUN_14013df60(apThis, &pResult);
	return bResult;
}
}   // namespace f4m_14013c6d0

// @f4 0x14013c950
namespace f4m_14013c950 {
struct BGSDestructibleObjectForm;
struct Object2;
struct Object3;
struct Object4;

struct BGSDestructibleObjectForm
{
    uint8_t pad0[0x8];
    Object2* pData; // +0x8
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    Object4* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};

struct Object4
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1458d3408[];
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
void* FUN_14013c700(BGSDestructibleObjectForm*, void*, int, void*);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
Object3* FUN_141ca7bd0(void*, int, int, unsigned char);
int FUN_141ca7d00(void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);

void FUN_14013c950(BGSDestructibleObjectForm* apThis, void* apObject)
{
    if (apThis->pData != 0)
    {
        EnterCriticalSection(DAT_1458d3408);
        if (apThis->pData->m20 == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            void* result3 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x60, 0, 0);
            Object3* value5 = (Object3*)result3;
            if (result3 != 0)
            {
                Object3* result4 = (Object3*)(FUN_141ca7bd0(result3, 0 + 5, 0, 1));
                value5 = result4;
            }
            if ((void*)apThis->pData->m20 != (void*)value5)
            {
                Object2* value8 = apThis->pData;
                Object4* value9 = apThis->pData->m20;
                if (value5 != 0)
                {
                    void* value6 = apThis->pData;
                    void* value7 = apThis->pData->m20;
                    _InterlockedIncrement((long*)&value5->m30);
                    value8 = (Object2*)value6;
                    value9 = (Object4*)value7;
                }
                value8->m20 = (Object4*)value5;
                if (value9 != 0)
                {
                    long count0 = _InterlockedDecrement((long*)&value9->m30);
                    if (count0 == 0)
                    {
                        value9->vf0(1);
                    }
                }
            }
            FUN_14013c700(apThis, apObject, 5, apThis->pData->m20);
            if (apThis->pData->m20 != 0)
            {
                int result7 = FUN_141ca7d00(apThis->pData->m20);
                if (result7 == 0 && apThis->pData->m20 != 0)
                {
                    Object4* value14 = apThis->pData->m20;
                    apThis->pData->m20 = 0;
                    if (_InterlockedDecrement((long*)&value14->m30) == 0)
                    {
                        value14->vf0(1);
                    }
                }
            }
        }
        if (apThis->pData->m20 != 0)
        {
            _InterlockedIncrement((long*)&apThis->pData->m18);
        }
        LeaveCriticalSection(DAT_1458d3408);
    }
}
}   // namespace f4m_14013c950

// @f4 0x14013ca90
namespace f4m_14013ca90 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" void* DAT_142c17538;
extern "C" void* DAT_142c17530;
extern "C" char DAT_1458d3408;

struct Cls_14013ca90 {
    uint8_t unk00[8];
    uint8_t* unk08;
};

struct Inner_14013ca90 {
    uint8_t unk00[0x18];
    volatile long refCount18;
    uint8_t unk1c[4];
    void* ptr20;
};

struct Ref_14013ca90 {
    void** vtable;
    uint8_t unk08[0x28];
    volatile long refCount30;
};

extern "C" void FUN_14013ca90(Cls_14013ca90* self)
{
    if (self->unk08 == nullptr) {
        return;
    }
    EnterCriticalSection(&DAT_1458d3408);
    Inner_14013ca90* inner = reinterpret_cast<Inner_14013ca90*>(self->unk08);
    if (inner->ptr20 != nullptr) {
        _InterlockedDecrement(&inner->refCount18);
        Inner_14013ca90* inner2 = reinterpret_cast<Inner_14013ca90*>(self->unk08);
        if (inner2->refCount18 <= 0) {
            Inner_14013ca90* inner3 = reinterpret_cast<Inner_14013ca90*>(self->unk08);
            Ref_14013ca90* ref = static_cast<Ref_14013ca90*>(inner3->ptr20);
            if (ref != nullptr) {
                inner3->ptr20 = nullptr;
                if (_InterlockedDecrement(&ref->refCount30) == 0) {
                    void** vtbl = ref->vtable;
                    reinterpret_cast<void(*)(void*, int)>(vtbl[0])(ref, 1);
                }
            }
        }
    }
    LeaveCriticalSection(&DAT_1458d3408);
}
}   // namespace f4m_14013ca90

// @f4 0x14013ccc0
namespace f4m_14013ccc0 {
extern const float DAT_142c48d68;
extern const float DAT_142c4b198;

struct Item {
    uint8_t pad0[0x120];
    float minValue;
    uint8_t pad124[0x4];
    float maxValue;
};

struct Slot {
    uint8_t pad0;
    uint8_t level;
    uint8_t pad2[0x6];
    Item* item;
};

struct Table {
    uint32_t base;
    uint8_t count;
    uint8_t pad5[0x3];
    Slot** entries;
};

struct Holder {
    uint64_t unk0;
    Table* table;
};

float FUN_14013ccc0(Holder* holder, uint8_t level, float maxV, float minV, void** outItem)
{
    Table* table = holder->table;
    float result = DAT_142c48d68;
    uint32_t i = 0;
    uint32_t count = table->count;
    if (count != 0) {
        Slot** p = table->entries;
        do {
            Slot* slot = *p;
            if (slot->level < level) {
                Item* item = slot->item;
                if (item && !(maxV > item->maxValue) && !(minV > item->minValue)) {
                    result = (float)(int)(level - slot->level) * DAT_142c4b198 * (float)table->base;
                    if (outItem)
                        *outItem = slot->item;
                    break;
                }
            }
            i++;
            p++;
        } while (i < count);
    }
    return result;
}
}   // namespace f4m_14013ccc0
