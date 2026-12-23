// src/f4staging/f4blk_140620000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14062f5e0
namespace f4m_14062f5e0 {
struct Finder_14062f5e0
{
    char pad0[0x10];
    uint64_t* entries;
    char pad18[8];
    uint32_t count;
    char pad24[4];
    void* sinkA;
    void* sinkB;
    int32_t lastIndex;
    uint8_t dirty;

    int FUN_14062f5e0(const uint64_t* key, void* a, void* b);
};

void FUN_141b42850(void* sink, void* value);
void FUN_141b41ed0(void* sink, void* value);

int Finder_14062f5e0::FUN_14062f5e0(const uint64_t* key, void* a, void* b)
{
    for (int32_t i = count - 1; i > lastIndex; --i)
    {
        if (entries[(uint32_t)i] == *key)
        {
            FUN_141b42850(sinkA, a);
            FUN_141b41ed0(sinkB, b);
            dirty = 1;
            lastIndex = i;
        }
    }
    return 1;
}
}   // namespace f4m_14062f5e0

// @f4 0x14062f710
namespace f4m_14062f710 {
extern uint8_t DAT_142cbe2d0[];

uint64_t * FUN_14062f710(uint64_t *argument1,uint32_t *argument2,uint32_t argument3)

{
  uint32_t value1;
  
  value1 = *argument2;
  *(uint32_t *)(argument1 + 3) = argument3;
  *(uint32_t *)(argument1 + 1) = 0;
  argument1[2] = 0;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = value1;
  argument1[4] = 0;
  *argument1 = (uint64_t)DAT_142cbe2d0;
  return argument1;
}
}   // namespace f4m_14062f710

// @f4 0x14062f740
namespace f4m_14062f740 {
extern "C" void* DAT_142cbe2d0;
extern "C" void* DAT_142cbe2a0;

struct Node_14062f740 {
    void** vtable;
    uint64_t unk08;
    Node_14062f740* next;
};

struct ZoneEntry_14062f740 {
    void* vtable;
    uint64_t unk08[3];
    Node_14062f740* head;
};

extern "C" void FUN_14062f740(ZoneEntry_14062f740* self)
{
    self->vtable = &DAT_142cbe2d0;
    Node_14062f740* node = self->head;
    if (node != nullptr) {
        do {
            void** vt = node->vtable;
            Node_14062f740* next = node->next;
            typedef void (*Fn)(Node_14062f740*, int);
            reinterpret_cast<Fn>(vt[0])(node, 1);
            node = next;
        } while (node != nullptr);
    }
    self->head = nullptr;
    self->vtable = &DAT_142cbe2a0;
}
}   // namespace f4m_14062f740

// @f4 0x14062f8c0
#pragma push_macro("BSUntypedPointerHandle_14062f8c0")
#pragma push_macro("MemoryManager_14062f8c0")
#pragma push_macro("ZoneEntry_14062f8c0")
#pragma push_macro("bhkTTNode_14062f8c0")
#pragma push_macro("hknpBodyId_14062f8c0")
namespace f4m_14062f8c0 {
// addr: 0x14062f8c0
// src: PC_PDB_2019 0x14062f8c0
// src: public symbol name, PC_PDB_2019 0x14062f8c0

#define MemoryManager_14062f8c0 MemoryManager
#define BSUntypedPointerHandle_14062f8c0 BSUntypedPointerHandle
#define hknpBodyId_14062f8c0 hknpBodyId
#define bhkTTNode_14062f8c0 bhkTTNode
#define ZoneEntry_14062f8c0 ZoneEntry

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager_14062f8c0 {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
public:
    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

    static MemoryManager_14062f8c0* Instance() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager_14062f8c0*>(DAT_1438cc980);
    }
};

class TESObjectREFR;

template <unsigned int T_BITS, unsigned int T_AGE>
class BSUntypedPointerHandle_14062f8c0 {
public:
    unsigned int uiHandle;

    BSUntypedPointerHandle_14062f8c0() : uiHandle(0) {}
    BSUntypedPointerHandle_14062f8c0(const BSUntypedPointerHandle_14062f8c0& arOther) : uiHandle(arOther.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle_14062f8c0& arOther) const {
        return uiHandle == arOther.uiHandle;
    }
};

template <class T, class THandle>
class BSPointerHandle : public THandle {
public:
    BSPointerHandle() : THandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : THandle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle_14062f8c0<21, 5> > ObjectRefHandle;

struct hknpBodyId_14062f8c0 {
    unsigned int m_serialAndIndex;
};

class TargetEntry;

template <class T>
class bhkTTNode_14062f8c0 {
public:
    void* pUnk00;
    unsigned int uiFlags;
    unsigned int uiPad0C;
    TargetEntry* pNext;
    unsigned int uiPad18;
    T hTarget;
};

class TargetEntry : public bhkTTNode_14062f8c0<ObjectRefHandle> {
public:
    char cPad20[0x30];

    TargetEntry* Find(ObjectRefHandle ahTarget) {
        TargetEntry* pCurr = this;
        while (pCurr) {
            if (pCurr->hTarget == ahTarget) {
                break;
            }
            pCurr = pCurr->pNext;
        }
        return pCurr;
    }
};

class TrapTargetEntry : public TargetEntry {
public:
    char cPad50[0x10];

    TrapTargetEntry(ObjectRefHandle ahTarget, hknpBodyId_14062f8c0 aBodyId) throw();

    void* operator new(size_t aSize) throw() {
        return MemoryManager_14062f8c0::Instance()->Allocate(aSize, 16, true);
    }
};

struct ZoneEntry_14062f8c0 : public bhkTTNode_14062f8c0<ObjectRefHandle> {
public:
    TargetEntry* pTargets;

    TargetEntry* FUN_14062f8c0(ObjectRefHandle ahTarget, hknpBodyId_14062f8c0 aBodyId, unsigned int aiFlags, bool& arbAdded);

};

TargetEntry* ZoneEntry_14062f8c0::FUN_14062f8c0(ObjectRefHandle ahTarget, hknpBodyId_14062f8c0 aBodyId, unsigned int aiFlags, bool& arbAdded) {
    TargetEntry* pEntry = pTargets ? pTargets->Find(ahTarget) : 0;
    arbAdded = (pEntry == 0);
    if (!pEntry) {
        TrapTargetEntry* pNew = new TrapTargetEntry(ahTarget, aBodyId);
        pNew->uiFlags |= aiFlags;
        pNew->pNext = pTargets;
        pTargets = pNew;
        return pNew;
    }
    return pEntry;
}
}   // namespace f4m_14062f8c0
#pragma pop_macro("BSUntypedPointerHandle_14062f8c0")
#pragma pop_macro("MemoryManager_14062f8c0")
#pragma pop_macro("ZoneEntry_14062f8c0")
#pragma pop_macro("bhkTTNode_14062f8c0")
#pragma pop_macro("hknpBodyId_14062f8c0")

// @f4 0x14062f9a0
namespace f4m_14062f9a0 {
struct ListNode {
    virtual void Destroy(int arg) = 0;
    void* unk08;
    ListNode* next;
};

class ListOwner {
public:
    void FUN_14062f9a0();
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ListNode* head;
};

void ListOwner::FUN_14062f9a0() {
    ListNode* p = head;
    while (p) {
        ListNode* next = p->next;
        p->Destroy(1);
        p = next;
    }
    head = 0;
}
}   // namespace f4m_14062f9a0

// @f4 0x14062fa80
namespace f4m_14062fa80 {
extern void* DAT_142cbe2f0[];

void** FUN_14062fa80(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142cbe2f0;
	return apThis;
}
}   // namespace f4m_14062fa80

// @f4 0x14062faa0
namespace f4m_14062faa0 {
extern "C" void* DAT_142cbe2f0;

struct BGSZoneTargetListener_14062faa0 {
    void* vtable;
    void* unk08;
};

struct Node_14062faa0 {
    void* vtable;
    uint64_t unk08;
    Node_14062faa0* next;
};

extern "C" void FUN_14062faa0(BGSZoneTargetListener_14062faa0* self)
{
    self->vtable = &DAT_142cbe2f0;
    Node_14062faa0* node = static_cast<Node_14062faa0*>(self->unk08);
    if (node != nullptr) {
        do {
            void** vtbl = *reinterpret_cast<void***>(node);
            Node_14062faa0* next = node->next;
            reinterpret_cast<void(*)(Node_14062faa0*, int)>(vtbl[0])(node, 1);
            node = next;
        } while (node != nullptr);
    }
    self->unk08 = nullptr;
}
}   // namespace f4m_14062faa0

// @f4 0x14062faf0
namespace f4m_14062faf0 {
// src: PC_PDB_2019 0x14062faf0
// BGSZoneTargetListener::RemoveTarget (Shared/Havok/BGSZoneTargetListener.cpp): removes the target from every zone and
// unlinks and deletes the zones that are left without targets.

class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, reduced)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    operator bool() const { return iHandle != 0; }

    uint32_t iHandle;   // 00
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

// src: PC_PDB_2019 (ZoneEntry, reduced)
class ZoneEntry
{
public:
    virtual ~ZoneEntry();

    void RemoveTarget(BSPointerHandle<TESObjectREFR> ahTarget);

    void* pZone;          // 08
    ZoneEntry* pNext;     // 10
    void* pOwner;         // 18
    void* pTargets;       // 20
};

// src: PC_PDB_2019 (BGSZoneTargetListener)
class BGSZoneTargetListener
{
public:
    virtual ~BGSZoneTargetListener();

    void RemoveTarget(BSPointerHandle<TESObjectREFR> ahTarget);

    ZoneEntry* pZones;   // 08
};

void BGSZoneTargetListener::RemoveTarget(BSPointerHandle<TESObjectREFR> ahTarget)
{
    if (ahTarget) {
        ZoneEntry* pEntry = pZones;
        while (pEntry) {
            ZoneEntry* pNext = pEntry->pNext;
            if (ahTarget) {
                if (pEntry->pTargets) {
                    pEntry->RemoveTarget(ahTarget);
                }
                if (!pEntry->pTargets) {
                    ZoneEntry* pHead = pZones;
                    if (pEntry == pHead) {
                        pHead = pEntry->pNext;
                    } else {
                        ZoneEntry* pPrev = pHead;
                        while (pPrev) {
                            ZoneEntry* pCur = pPrev->pNext;
                            if (pEntry == pCur) {
                                pPrev->pNext = pCur->pNext;
                                break;
                            }
                            pPrev = pCur;
                        }
                    }
                    pZones = pHead;
                    delete pEntry;
                }
            }
            pEntry = pNext;
        }
    }
}
}   // namespace f4m_14062faf0

// @f4 0x14062fbc0
namespace f4m_14062fbc0 {
struct Node_14062fbc0 {
    void** vtable;
    uint64_t unk08;
    Node_14062fbc0* next;
};

struct List_14062fbc0 {
    uint64_t unk00;
    Node_14062fbc0* head;
};

extern "C" void FUN_14062fbc0(List_14062fbc0* self)
{
    Node_14062fbc0* node = self->head;
    if (node != nullptr) {
        do {
            void** vtbl = node->vtable;
            Node_14062fbc0* next = node->next;
            reinterpret_cast<void(__fastcall*)(Node_14062fbc0*, int)>(vtbl[0])(node, 1);
            node = next;
        } while (node != nullptr);
    }
    self->head = nullptr;
}
}   // namespace f4m_14062fbc0

// @f4 0x14062ffa0
namespace f4m_14062ffa0 {
struct KeyListNode58 {
    void* unk00;
    void* unk08;
    KeyListNode58* next;  // +0x10
    int key;              // +0x18
};

struct KeyList58 {
    void* unk00;
    KeyListNode58* head;  // +0x08
};

void FUN_1406300a0(KeyList58* self, KeyListNode58* node, int* value);
KeyListNode58* FUN_14062ffa0(KeyList58* self, int key, int* value) {
    KeyListNode58* node = self->head;
    while (node) {
        if (node->key == key) {
            break;
        }
        node = node->next;
    }
    KeyListNode58* found = node;
    if (!node)
        return 0;
    int copy = *value;
    FUN_1406300a0(self, found, &copy);
    return found;
}
}   // namespace f4m_14062ffa0

// @f4 0x14062fff0
namespace f4m_14062fff0 {
uint8_t * FUN_14062fff0(uint8_t *self,uint32_t *a2,int a3)
{
    uint8_t *v1;
    uint32_t home_8;

    v1 = *(uint8_t **)(self + 8);
    if (v1 != (uint8_t *)0x0) {
        do {
            if (*(int *)(v1 + 0x18) == a3) break;
            v1 = *(uint8_t **)(v1 + 0x10);
        } while (v1 > 0);
        if (v1 != (uint8_t *)0x0) {
            return v1;
        }
    }
    home_8 = *a2;
    v1 = (uint8_t *)(*(uint64_t (**)(uint8_t *, uint32_t *))(*(int64_t *)self + 8))(self,&home_8);
    *(uint64_t *)(v1 + 0x10) = *(uint64_t *)(self + 8);
    *(uint8_t **)(self + 8) = v1;
    return v1;
}
}   // namespace f4m_14062fff0
