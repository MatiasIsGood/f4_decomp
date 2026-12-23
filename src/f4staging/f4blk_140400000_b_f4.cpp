// src/f4staging/f4blk_140400000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14040bb30
namespace f4m_14040bb30 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Sub20 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* vfn40();
};

struct Sub18 {
    uint8_t unk00[0x20];
    Sub20 sub20;
};

struct Entry40bb30 {
    uint8_t unk00[0x18];
    Sub18* sub18;
};

struct Obj40bb30;
struct SubE0 {
    // 0x300 / 8 = 96
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual bool vfn300(Obj40bb30* obj, void* arg2);
};

struct Obj40bb30 {
    uint8_t unk00[0xe0];
    SubE0* subE0;
    uint8_t unkE8[0x18];
    Inner100* inner100;
};

extern char DAT_142c72c24[];
extern Entry40bb30* FUN_140080680(void* sub, uint8_t key);
extern void* FUN_14040b760(Obj40bb30* self);
extern void FUN_14006e490(void* arg2, const char* fmt, void* s, void* r);

// src: PC_PDB_2019 0x14040bb30
bool fn_14040bb30(Obj40bb30* self, void* arg2) {
    Inner100* inner = self->inner100;
    Entry40bb30* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = FUN_140080680(inner->sub8, 0xc4);
    }
    if (e && e->sub18) {
        void* r = e->sub18->sub20.vfn40();
        void* s = FUN_14040b760(self);
        FUN_14006e490(arg2, DAT_142c72c24, s, r);
        return true;
    }
    return self->subE0->vfn300(self, arg2);
}
}   // namespace f4m_14040bb30
