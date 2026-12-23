// src/f4staging/f4blk_141c10000_8_f4_mbsfixedstring-nirefobjectdecref.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>

// @f4 0x141c18270
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
namespace f4m_141c18270 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS

// src: fnv_decomp (CC0) nicontrollersequence.cpp:2297 (NiControllerSequence::ResolveTransformInterpolators, structure)
// src: PC_PDB_2019 0x141c18270 (names, layouts); src: Gamebryo 2.2 structure per fnv_decomp (CC0)

template <class T>
class NiPtr {
public:
    NiPtr() : m_p(0) {}
    NiPtr(T* a_p) : m_p(a_p) { if (m_p) m_p->IncRefCount(); }
    ~NiPtr() { if (m_p) Release(m_p); }
    static void Release(T* a_p) { a_p->DecRefCount(); }
    NiPtr& operator=(T* a_p)
    {
        if (m_p != a_p) {
            T* old = m_p;
            if (a_p)
                a_p->IncRefCount();
            m_p = a_p;
            if (old)
                Release(old);
        }
        return *this;
    }
    NiPtr& operator=(const NiPtr& a_o) { return *this = a_o.m_p; }
    operator T*() const { return m_p; }
    T* operator->() const { return m_p; }
    T* m_p;
};

class NiRTTI {
public:
    const char* name;
    NiRTTI* base;
};

extern NiRTTI DAT_145c0a860;   // NiMultiTargetTransformController
extern NiRTTI DAT_145c0a818;   // BSMultiTargetTreadTransfController
extern NiRTTI DAT_145c0a268;   // NiDefaultAVObjectPalette
extern NiRTTI DAT_145c0a960;   // interpolator controller on a transform node
extern unsigned short DAT_142e1cc04;
extern BSFixedString DAT_145c0a800;
extern unsigned int DAT_145c0a808;
extern void DAT_142bfe1e0();

class NiAVObject;
class NiTimeController;

class NiObjectNET : public NiRefObject {
public:
    NiTimeController* GetController(const NiRTTI* a_rtti) const;
    void RemoveController(NiTimeController* a_ctrl);
    unsigned char pad_10[0xf8];
    unsigned long long flags;   // 0x108
};

class NiTimeController : public NiRefObject {
public:
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void SetTarget(NiObjectNET* a_target);   // 0x158

    unsigned short m_usFlags;   // 0x10
    unsigned char pad_12[0x2e];
    NiPtr<NiTimeController> m_spNext;   // 0x40
};

struct BlendInterp {
    unsigned char pad[0x18];
    unsigned char flags;   // 0x18
    unsigned char pad2[0x2f];
};

class NiInterpController : public NiTimeController {
protected:
    NiInterpController();
};

class NiMultiTargetTransformController : public NiInterpController {
public:
    NiMultiTargetTransformController(unsigned short a_count)
    {
        blends = 0;
        targets = 0;
        count = 0;
        AllocateStorage(a_count);
    }
    void AllocateStorage(unsigned short a_count);
    BlendInterp* blends;   // 0x48 (72-byte elements)
    NiAVObject** targets;   // 0x50
    unsigned short count;   // 0x58
};

class BSTreadTransfInterpolator {
public:
    struct LinkInfo;
};
typedef BSTreadTransfInterpolator::LinkInfo LinkInfo;

class BSMultiTargetTreadTransfController : public NiTimeController {
public:
    BSMultiTargetTreadTransfController(unsigned short a_a, unsigned short a_b);
    unsigned short GetInterpolatorTargetIndex(NiAVObject* a_obj);
    unsigned short AddInterpolatorTarget(NiAVObject* a_obj, unsigned short a_idx, LinkInfo* a_info);
    void SetInterpolatorTarget(unsigned short a_slot, NiAVObject* a_obj, unsigned short a_idx, LinkInfo* a_info);
};
BlendInterp* FUN_141c1aac0(BSMultiTargetTreadTransfController* a_ctrl, unsigned short a_idx);

class NiAVObject : public NiObjectNET {
};

struct TagEntry {
    unsigned char pad[0x10];
    BSFixedString name;   // 0x10
    unsigned char pad2[0x10];
};

struct InterpItem {
    unsigned char pad[0x40];
    unsigned char name[8];   // 0x40 (passed by address)
};

struct InterpData : public NiRefObject {
    unsigned char pad[0x8];
    InterpItem* items;   // 0x18
    unsigned int itemCount;   // 0x20
};

struct SeqEntry {
    InterpData* interp;   // 0x0
    NiPtr<NiTimeController> ctrl;   // 0x8
    BlendInterp* blend;   // 0x10
    void* pad;
};

class NiDefaultAVObjectPalette {
public:
    unsigned int GetObjectCount();
};

class NiAVObjectPalette {
public:
    virtual void v0();
    virtual void v1();
    virtual const NiRTTI* GetRTTI();   // 0x10
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual NiAVObject* FindObject(TagEntry* a_tag);   // 0x140
};

struct Manager {
    unsigned char pad[0x38];
    NiAVObject* root;   // 0x38
    NiPtr<NiTimeController> controller;   // 0x40
    unsigned char pad2[0x60];
    bool skipAccum;   // 0xa8
};

class NiControllerSequence : public NiRefObject {
public:
    bool ResolveTransformInterpolators(NiObjectNET* a_target, NiAVObjectPalette* a_palette, int a_count);

    unsigned char pad_10[0x8];
    unsigned int numBlocks;   // 0x18
    SeqEntry* entries;   // 0x20
    TagEntry* tags;   // 0x28
    unsigned char pad_30[0x30];
    Manager* manager;   // 0x60
    unsigned char pad_68[0x28];
    NiAVObject* accumRoot;   // 0x90
};

static inline const BSFixedString& TreadName()
{
    if (!(DAT_145c0a808 & 1)) {
        DAT_145c0a808 |= 1;
        new (&DAT_145c0a800) BSFixedString("BSTreadTransfController");
        atexit(DAT_142bfe1e0);
    }
    return DAT_145c0a800;
}

static inline bool IsTransformTag(const BSFixedString& a_name)
{
    const char* s;
    return a_name.QString() && (s = a_name.QString()) && s[2] == 'T' && s[7] == 'f';
}

static inline bool IsTreadTag(const BSFixedString& a_name)
{
    return a_name.QString() && TreadName().pData == a_name.pData;
}

inline bool IsPaletteKind(NiAVObjectPalette* a_palette)
{
    for (const NiRTTI* r = a_palette->GetRTTI(); r; r = r->base) {
        if (r == &DAT_145c0a268)
            return true;
    }
    return false;
}

inline unsigned short FindTarget(NiMultiTargetTransformController* a_ctrl, NiAVObject* a_obj)
{
    for (unsigned short i = 0; i < a_ctrl->count; i++) {
        if (a_ctrl->targets[i] == a_obj)
            return i;
    }
    return DAT_142e1cc04;
}

inline unsigned short AddTarget(NiMultiTargetTransformController* a_ctrl, NiAVObject* a_obj)
{
    for (unsigned short i = 0; i < a_ctrl->count; i++) {
        if (!a_ctrl->targets[i]) {
            a_ctrl->targets[i] = a_obj;
            a_obj->flags |= 0x80;
            return i;
        }
    }
    return DAT_142e1cc04;
}

bool NiControllerSequence::ResolveTransformInterpolators(NiObjectNET* a_target, NiAVObjectPalette* a_palette, int a_count)
{
    bool bAdded = false;
    NiPtr<NiMultiTargetTransformController> spCtlr((NiMultiTargetTransformController*)a_target->GetController(&DAT_145c0a860));
    NiPtr<BSMultiTargetTreadTransfController> spTread((BSMultiTargetTreadTransfController*)a_target->GetController(&DAT_145c0a818));

    unsigned short treadEntries = 0;
    unsigned short treadTargets = 0;
    for (unsigned int i = 0; i < numBlocks; i++) {
        if (IsTreadTag(tags[i].name)) {
            treadTargets += (unsigned short)entries[i].interp->itemCount;
            treadEntries++;
        }
    }

    if (!spCtlr || (!spTread && treadEntries)) {
        unsigned short xformCount = 0;
        NiDefaultAVObjectPalette* pal = 0;
        if (a_palette)
            pal = IsPaletteKind(a_palette) ? (NiDefaultAVObjectPalette*)a_palette : 0;
        if (pal) {
            xformCount = (unsigned short)(pal->GetObjectCount() - treadTargets);
        } else {
            for (unsigned int i = 0; i < numBlocks; i++) {
                if (IsTransformTag(tags[i].name))
                    xformCount++;
            }
        }
        if (!xformCount && !treadEntries) {
            return false;
        }
        if (xformCount && !spCtlr) {
            void* mem = MemoryManager::Instance().Allocate(0x60, 0, false);
            if (mem) {
                NiMultiTargetTransformController* p = new (mem) NiMultiTargetTransformController(xformCount);
                spCtlr = p;
            }
            spCtlr->SetTarget(a_target);
            spCtlr->m_usFlags |= 0x20;
            bAdded = true;
            if (a_target == manager->root) {
                a_target->RemoveController(spCtlr);
                spCtlr->m_spNext = manager->controller;
                manager->controller = spCtlr;
            }
        }
        if (treadEntries && !spTread) {
            void* mem = MemoryManager::Instance().Allocate(0x68, 0, false);
            BSMultiTargetTreadTransfController* p = 0;
            if (mem)
                p = new (mem) BSMultiTargetTreadTransfController(treadEntries, treadTargets);
            if (p) {
                spTread = p;
            }
            spTread->SetTarget(a_target);
            spTread->m_usFlags |= 0x20;
            bAdded = true;
            if (a_target == manager->root) {
                a_target->RemoveController(spTread);
                spTread->m_spNext = manager->controller;
                manager->controller = spTread;
            }
        }
    }

    unsigned short idx = 0;
    for (unsigned int i = 0; i < numBlocks; i++) {
        SeqEntry& entry = entries[i];
        TagEntry& tag = tags[i];
        if (IsTransformTag(tag.name)) {
            NiAVObject* obj = a_palette->FindObject(&tag);
            if (!obj || (accumRoot == obj && manager->skipAccum))
                continue;
            NiTimeController* z = obj->GetController(&DAT_145c0a960);
            unsigned short s = FindTarget(spCtlr, obj);
            if (s == DAT_142e1cc04) {
                s = AddTarget(spCtlr, obj);
                if (s == DAT_142e1cc04)
                    continue;
            } else {
                spCtlr->targets[s] = obj;
                obj->flags |= 0x80;
            }
            obj->RemoveController(z);
            entry.ctrl = spCtlr;
            entry.blend = &spCtlr->blends[s];
            entry.blend->flags |= 1;
        } else if (IsTreadTag(tag.name)) {
            InterpData* interp = entry.interp;
            for (unsigned int j = 0; j < interp->itemCount; j++) {
                InterpItem* item = &interp->items[j];
                NiAVObject* obj = a_palette->FindObject((TagEntry*)item->name);
                unsigned short slot = spTread->GetInterpolatorTargetIndex(obj);
                if (slot == DAT_142e1cc04)
                    spTread->AddInterpolatorTarget(obj, idx, (LinkInfo*)item);
                else
                    spTread->SetInterpolatorTarget(slot, obj, idx, (LinkInfo*)item);
            }
            entry.ctrl = spTread;
            entry.blend = FUN_141c1aac0(spTread, idx);
            idx++;
            entry.blend->flags |= 1;
        }
    }

    return bAdded;
}
}   // namespace f4m_141c18270
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
