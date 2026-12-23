// src/f4staging/f4blk_142220000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422213c0
namespace f4m_1422213c0 {
namespace Scaleform {
namespace GFx {

struct DisplayObject {
    unsigned char pad0[8];
    unsigned int RefCount;
    unsigned char pad1[0x7c];
    unsigned short Flags;
};

namespace AS3 {
namespace Instances {
namespace fl_events {

struct Event {
    unsigned char pad0[0x58];
    unsigned int Phase;
    unsigned char Flags;
    unsigned char pad1[3];
};

struct EventDispatcher {
    unsigned char pad0[0x20];
    unsigned int RefCount;
    unsigned char pad1[4];
    void* pTraitsObj;
protected:
    void DoDispatchEvent(Event* evt, DisplayObject* dispObject);  // src: PC_PDB_2019 0x1422213c0
};

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

namespace {

struct SPtr {
    void* pObject;
};

struct StaticBuff {
    void* pHeap;
    unsigned __int64 Size;
    unsigned __int64 Reserved;
    SPtr Static[32];
    SPtr* Data;
};

struct TraitsObj {
    unsigned char pad0[0x80];
    void* pVM;
};

struct VmObj {
    unsigned char pad0[0x30];
    void* MHeap;
};

struct RefCounted {
    unsigned char pad0[0x20];
    unsigned int RefCount;
};

struct DispObjHolder {
    unsigned char pad0[0x60];
    SPtr pDispObj;
};

} // namespace

extern "C" {
void FUN_1420c6790(void* p);
void FUN_14210ecb0(void* p);
void FUN_14221dbe0(void* pThis, Scaleform::GFx::DisplayObject* pObj, StaticBuff* pBuff);
void FUN_14221dcf0(StaticBuff* pBuff);
bool FUN_142220bc0(void* pTarget, Scaleform::GFx::AS3::Instances::fl_events::Event* pEvent, bool bCapture);
bool FUN_1422231e0(Scaleform::GFx::AS3::Instances::fl_events::Event* pEvent);

__forceinline void MarkDirty(DispObjHolder* obj)
{
    Scaleform::GFx::DisplayObject* po = (Scaleform::GFx::DisplayObject*)obj->pDispObj.pObject;
    if (po != nullptr)
        po->Flags |= 0x20;
}
}

void Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::DoDispatchEvent(Event* evt, DisplayObject* dispObject)
{
    evt->Flags |= 0x20;
    if (dispObject != nullptr) {
    if (this != nullptr)
        this->RefCount = (this->RefCount + 1) & 0x8fbfffff;
    ++dispObject->RefCount;

    TraitsObj* traitsObj = (TraitsObj*)this->pTraitsObj;
    VmObj* vm = (VmObj*)traitsObj->pVM;
    void* mheap = vm->MHeap;

    StaticBuff cap;
    cap.Size = 0;
    cap.Reserved = 32;
    cap.pHeap = mheap;
    for (unsigned n = 0; n < 32; ++n)
        cap.Static[n].pObject = nullptr;
    cap.Data = cap.Static;

    FUN_14221dbe0(this, dispObject, &cap);

    unsigned __int64 size = cap.Size;
    evt->Phase = 1;
    __int64 i = (__int64)size - 1;
    if (i >= 0) {
        do {
            void* target = cap.Data[i].pObject;
            if (FUN_142220bc0(target, evt, true) == 0) {
                MarkDirty((DispObjHolder*)cap.Data[i].pObject);
                goto done;
            }
            if (FUN_1422231e0(evt) != 0)
                goto done;
        } while (--i >= 0);
    }
    evt->Phase = 2;
    if (FUN_142220bc0(this, evt, false) == 0) {
        dispObject->Flags |= 0x20;
        goto done;
    }
    if ((evt->Flags & 8) == 0 && (evt->Flags & 0x10) == 0 && (evt->Flags & 1) != 0) {
        unsigned __int64 count = cap.Size;
        evt->Phase = 3;
        if (count != 0) {
            unsigned __int64 j = 0;
            do {
                void* target = cap.Data[j].pObject;
                if (FUN_142220bc0(target, evt, false) == 0) {
                    MarkDirty((DispObjHolder*)cap.Data[j].pObject);
                    goto done;
                }
                if (FUN_1422231e0(evt) != 0)
                    goto done;
            } while (++j < count);
        }
    }
    goto done;
done:
    FUN_14221dcf0(&cap);
    SPtr* slot = (SPtr*)&cap.Data;
    for (int k = 31; k >= 0; --k) {
        SPtr* item = --slot;
        void* obj = item->pObject;
        if (obj == nullptr)
            continue;
        if (((uintptr_t)obj & 1) != 0) {
            item->pObject = (void*)((char*)obj - 1);
        } else {
            RefCounted* rc = (RefCounted*)obj;
            unsigned int ref = rc->RefCount;
            if (ref & 0x3fffff) {
                rc->RefCount = ref - 1;
                FUN_1420c6790(obj);
            }
        }
    }
    FUN_14210ecb0(dispObject);
    if (((uintptr_t)this & 1) == 0) {
        RefCounted* rc = (RefCounted*)this;
        unsigned int ref = rc->RefCount;
        if (ref & 0x3fffff) {
            rc->RefCount = ref - 1;
            FUN_1420c6790(this);
        }
    }
    } else {
        FUN_142220bc0(this, evt, false);
    }
}
}   // namespace f4m_1422213c0
