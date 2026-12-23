// src/f4staging/f4blk_140220000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSSpinLock.h"

// @f4 0x140227de0
namespace f4m_140227de0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct ActorValueInfo;
struct ActorValue;

extern "C" ActorValue* FUN_14006b1f0();

struct ActorValue {
    uint64_t unk00[0x400 / 8];
    ActorValueInfo* avInfo400;

    static ActorValue* QInstance() {
        return FUN_14006b1f0();
    }
};

struct TESBoundObject;

struct ActorValueOwner {
    virtual ~ActorValueOwner();
    virtual float GetActorValue(ActorValueInfo* a_info);
};

struct ExtraDataList {
    virtual ~ExtraDataList();
    virtual bool HasType(void* a_type, uint32_t a_unk);
};

struct TESObjectREFR {
    virtual ~TESObjectREFR();
    uint8_t unk08[0x50 - 0x08];
    ExtraDataList extraList;
    ActorValueOwner avOwner;

    TESBoundObject* GetBaseObject() {
        typedef TESBoundObject* (*Fn)(TESObjectREFR*);
        void** vtbl = *reinterpret_cast<void***>(this);
        return reinterpret_cast<Fn>(vtbl[0x460 / 8])(this);
    }
};

struct RefArray {
    TESObjectREFR** data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

struct RefHolder {
    TESObjectREFR* ref;
};

extern "C" bool FUN_140214e10(TESObjectREFR* a_other, TESObjectREFR* a_ref);
extern "C" void FUN_1401fc6f0(TESBoundObject* a_obj);
extern "C" void* DAT_1458df8e0;

inline bool CheckRef(TESObjectREFR* a_other, TESObjectREFR* a_ref) {
    return FUN_140214e10(a_other, a_ref);
}

inline void DoSomething(TESBoundObject* a_obj) {
    FUN_1401fc6f0(a_obj);
}

inline void* GetMagicType() {
    return DAT_1458df8e0;
}

struct WorkshopData {
    uint64_t unk00[0x70 / 8];
    RefArray refs;
    uint64_t unk88[(0xC0 - 0x84) / 8];
    BSSpinLock m_lock;

    uint32_t ProcessRefs(RefHolder** a_holder);
};

uint32_t WorkshopData::ProcessRefs(RefHolder** a_holder) {
    LockGuard guard(&m_lock);
    for (int64_t i = static_cast<int32_t>(refs.size) - 1; i >= 0; --i) {
        TESObjectREFR* ref = refs.data[i];
        if (!ref) {
            continue;
        }
        ActorValue* av = ActorValue::QInstance();
        if (ref->avOwner.GetActorValue(av->avInfo400) == 0.0f &&
            !ref->extraList.HasType(GetMagicType(), 0)) {
            continue;
        }
        TESBoundObject* base = ref->GetBaseObject();
        if (!base) {
            continue;
        }
        TESObjectREFR* other = (*a_holder)->ref;
        if (other == ref) {
            continue;
        }
        if (other && !CheckRef(other, ref)) {
            continue;
        }
        DoSomething(ref->GetBaseObject());
    }
    return 1;
}
}   // namespace f4m_140227de0
