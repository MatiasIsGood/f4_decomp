// src/f4staging/f4blk_141230000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141232080
namespace f4m_141232080 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_141232080(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
    uint64_t sub2;
};

extern "C" {
void FUN_1411dae90(CombatPathT* self, void* arg);
void FUN_14122c880(void* sub, void* arg);
void FUN_1411dd5b0(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_141232080(void* arg) {
    FUN_1411dae90(this, arg);
    FUN_14122c880(&sub1, arg);
    FUN_1411dd5b0(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_141232080

// @f4 0x1412321e0
namespace f4m_1412321e0 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_1412321e0(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub2;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t sub1;
};

extern "C" {
void FUN_1411dae90(CombatPathT* self, void* arg);
void FUN_14122c880(void* sub, void* arg);
void FUN_1411de390(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_1412321e0(void* arg) {
    FUN_1411dae90(this, arg);
    FUN_14122c880(&sub1, arg);
    FUN_1411de390(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_1412321e0

// @f4 0x141232350
namespace f4m_141232350 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_141232350(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
    uint64_t sub2;
};

extern "C" {
void FUN_1411dae90(CombatPathT* self, void* arg);
void FUN_14122c880(void* sub, void* arg);
void FUN_1411dd5b0(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_141232350(void* arg) {
    FUN_1411dae90(this, arg);
    FUN_14122c880(&sub1, arg);
    FUN_1411dd5b0(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_141232350

// @f4 0x1412324b0
namespace f4m_1412324b0 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_1412324b0(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub2;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
};

extern "C" {
void FUN_1411dae90(CombatPathT* self, void* arg);
void FUN_14122c880(void* sub, void* arg);
void FUN_1411ddbc0(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_1412324b0(void* arg) {
    FUN_1411dae90(this, arg);
    FUN_14122c880(&sub1, arg);
    FUN_1411ddbc0(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_1412324b0

// @f4 0x141232610
namespace f4m_141232610 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_141232610(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
    uint64_t sub2;
};

extern "C" {
void FUN_1411dae90(CombatPathT* self, void* arg);
void FUN_14122c880(void* sub, void* arg);
void FUN_1411dd5b0(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_141232610(void* arg) {
    FUN_1411dae90(this, arg);
    FUN_14122c880(&sub1, arg);
    FUN_1411dd5b0(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_141232610

// @f4 0x141232770
namespace f4m_141232770 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_141232770(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t sub2;
};

extern "C" {
void FUN_1411dae90(CombatPathT* self, void* arg);
void FUN_1411dc7e0(void* sub, void* arg);
void FUN_1411dd7a0(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_141232770(void* arg) {
    FUN_1411dae90(this, arg);
    FUN_1411dc7e0(&sub1, arg);
    FUN_1411dd7a0(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_141232770

// @f4 0x1412328d0
namespace f4m_1412328d0 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_1412328d0(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub2;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t sub1;
};

extern "C" {
void FUN_1411dae90(CombatPathT* self, void* arg);
void FUN_1411dc7e0(void* sub, void* arg);
void FUN_1411de1e0(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_1412328d0(void* arg) {
    FUN_1411dae90(this, arg);
    FUN_1411dc7e0(&sub1, arg);
    FUN_1411de1e0(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_1412328d0

// @f4 0x141232a40
namespace f4m_141232a40 {
void FUN_1411ecfc0(char*, void*);
void FUN_1411ee4d0(char*);
void FUN_1411fbd40(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_141232a40(char* p0, void* p1)
{
    FUN_1411ee4d0(p0);
    FUN_1411fbd40((p0 + 0x168), p1);
    FUN_1411ecfc0((p0 + 0x1D0), p1);
}
}   // namespace f4m_141232a40

// @f4 0x141232b70
namespace f4m_141232b70 {
struct Ref {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    Ref* ptr;
    SmartPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        Ref* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* DAT_145a5c770;
extern "C" bool FUN_1411de900(void*, void*, const SmartPtr& p);
bool FUN_141232b70(Ref** self, void* arg2) {
    return FUN_1411de900(DAT_145a5c770, arg2, SmartPtr(*self));
}
}   // namespace f4m_141232b70

// @f4 0x141232bc0
namespace f4m_141232bc0 {
struct Ref {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    Ref* ptr;
    SmartPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        Ref* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* DAT_145a5c770;
extern "C" bool FUN_1411de900(void*, void*, const SmartPtr& p);
bool FUN_141232bc0(Ref** self, void* arg2) {
    return FUN_1411de900(DAT_145a5c770, arg2, SmartPtr(*self));
}
}   // namespace f4m_141232bc0

// @f4 0x141232c10
namespace f4m_141232c10 {
struct Ref {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    Ref* ptr;
    SmartPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        Ref* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* DAT_145a5c770;
extern "C" bool FUN_1411de900(void*, void*, const SmartPtr& p);
bool FUN_141232c10(Ref** self, void* arg2) {
    return FUN_1411de900(DAT_145a5c770, arg2, SmartPtr(*self));
}
}   // namespace f4m_141232c10

// @f4 0x141232c60
namespace f4m_141232c60 {
extern "C" void FUN_1424c22b0(void* self, void* ptr);
extern "C" bool FUN_1411de900(void* self, void* a, void* b);
extern "C" void* DAT_145a5c770;

struct Cls_141232c60 {
    void* vtable;
};

struct Ref_141232c60 {
    void* vtable;
    volatile long refCount;
};

extern "C" bool FUN_141232c60(Cls_141232c60* self, void* arg)
{
    Ref_141232c60* rbx = *reinterpret_cast<Ref_141232c60**>(
        reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + 0x168);
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    FUN_1424c22b0(*reinterpret_cast<void**>(self), rbx);
    Ref_141232c60* local = rbx;
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    bool result = FUN_1411de900(DAT_145a5c770, arg, &local);
    Ref_141232c60* rcx = local;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rcx, 1);
        }
    }
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rbx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rbx, 1);
        }
    }
    return result;
}
}   // namespace f4m_141232c60

// @f4 0x141232d00
namespace f4m_141232d00 {
extern "C" void FUN_1424c22b0(void* self, void* ptr);
extern "C" bool FUN_1411de900(void* self, void* a, void* b);
extern "C" void* DAT_145a5c770;

struct Cls_141232c60 {
    void* vtable;
};

struct Ref_141232c60 {
    void* vtable;
    volatile long refCount;
};

extern "C" bool FUN_141232d00(Cls_141232c60* self, void* arg)
{
    Ref_141232c60* rbx = *reinterpret_cast<Ref_141232c60**>(
        reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + 0x168);
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    FUN_1424c22b0(*reinterpret_cast<void**>(self), rbx);
    Ref_141232c60* local = rbx;
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    bool result = FUN_1411de900(DAT_145a5c770, arg, &local);
    Ref_141232c60* rcx = local;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rcx, 1);
        }
    }
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rbx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rbx, 1);
        }
    }
    return result;
}
}   // namespace f4m_141232d00

// @f4 0x141232da0
namespace f4m_141232da0 {
extern "C" void FUN_1424c22b0(void* self, void* ptr);
extern "C" bool FUN_1411de900(void* self, void* a, void* b);
extern "C" void* DAT_145a5c770;

struct Cls_141232c60 {
    void* vtable;
};

struct Ref_141232c60 {
    void* vtable;
    volatile long refCount;
};

extern "C" bool FUN_141232da0(Cls_141232c60* self, void* arg)
{
    Ref_141232c60* rbx = *reinterpret_cast<Ref_141232c60**>(
        reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + 0x168);
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    FUN_1424c22b0(*reinterpret_cast<void**>(self), rbx);
    Ref_141232c60* local = rbx;
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    bool result = FUN_1411de900(DAT_145a5c770, arg, &local);
    Ref_141232c60* rcx = local;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rcx, 1);
        }
    }
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rbx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rbx, 1);
        }
    }
    return result;
}
}   // namespace f4m_141232da0

// @f4 0x141232e40
namespace f4m_141232e40 {
extern "C" void FUN_1424c22b0(void* self, void* ptr);
extern "C" bool FUN_1411de900(void* self, void* a, void* b);
extern "C" void* DAT_145a5c770;

struct Cls_141232c60 {
    void* vtable;
};

struct Ref_141232c60 {
    void* vtable;
    volatile long refCount;
};

extern "C" bool FUN_141232e40(Cls_141232c60* self, void* arg)
{
    Ref_141232c60* rbx = *reinterpret_cast<Ref_141232c60**>(
        reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + 0x168);
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    FUN_1424c22b0(*reinterpret_cast<void**>(self), rbx);
    Ref_141232c60* local = rbx;
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    bool result = FUN_1411de900(DAT_145a5c770, arg, &local);
    Ref_141232c60* rcx = local;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rcx, 1);
        }
    }
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rbx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rbx, 1);
        }
    }
    return result;
}
}   // namespace f4m_141232e40

// @f4 0x141232ee0
namespace f4m_141232ee0 {
extern "C" void FUN_1424c22b0(void* self, void* ptr);
extern "C" bool FUN_1411de900(void* self, void* a, void* b);
extern "C" void* DAT_145a5c770;

struct Cls_141232c60 {
    void* vtable;
};

struct Ref_141232c60 {
    void* vtable;
    volatile long refCount;
};

extern "C" bool FUN_141232ee0(Cls_141232c60* self, void* arg)
{
    Ref_141232c60* rbx = *reinterpret_cast<Ref_141232c60**>(
        reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + 0x168);
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    FUN_1424c22b0(*reinterpret_cast<void**>(self), rbx);
    Ref_141232c60* local = rbx;
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    bool result = FUN_1411de900(DAT_145a5c770, arg, &local);
    Ref_141232c60* rcx = local;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rcx, 1);
        }
    }
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rbx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rbx, 1);
        }
    }
    return result;
}
}   // namespace f4m_141232ee0

// @f4 0x141232f90
namespace f4m_141232f90 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141232f90(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 280);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141232f90

// @f4 0x141232ff0
namespace f4m_141232ff0 {
// src: reasoned name

void* FUN_141232c60(void*, void*);

void* FUN_141232ff0(char* rcx)
{
    return FUN_141232c60(rcx + 272, rcx);
}
}   // namespace f4m_141232ff0
