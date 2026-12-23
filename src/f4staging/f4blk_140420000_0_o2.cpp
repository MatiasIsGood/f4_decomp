// src/f4staging/f4blk_140420000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140420010
namespace f4m_140420010 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041b2f0(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041ee60(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140420010(void* arg, bool skip);
};

void Owner::FUN_140420010(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041b2f0(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041ee60(p, &tmp);
        }
    }
}
}   // namespace f4m_140420010

// @f4 0x1404200c0
namespace f4m_1404200c0 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041b710(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041eae0(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_1404200c0(void* arg, bool skip);
};

void Owner::FUN_1404200c0(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041b710(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041eae0(p, &tmp);
        }
    }
}
}   // namespace f4m_1404200c0

// @f4 0x140420170
namespace f4m_140420170 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041bb20(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041f080(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140420170(void* arg, bool skip);
};

void Owner::FUN_140420170(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041bb20(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041f080(p, &tmp);
        }
    }
}
}   // namespace f4m_140420170

// @f4 0x140420220
namespace f4m_140420220 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041bc10(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041e7e0(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140420220(void* arg, bool skip);
};

void Owner::FUN_140420220(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041bc10(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041e7e0(p, &tmp);
        }
    }
}
}   // namespace f4m_140420220

// @f4 0x1404202d0
namespace f4m_1404202d0 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041bf50(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041ef50(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_1404202d0(void* arg, bool skip);
};

void Owner::FUN_1404202d0(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041bf50(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041ef50(p, &tmp);
        }
    }
}
}   // namespace f4m_1404202d0

// @f4 0x140420380
namespace f4m_140420380 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041c1e0(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041ec10(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140420380(void* arg, bool skip);
};

void Owner::FUN_140420380(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041c1e0(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041ec10(p, &tmp);
        }
    }
}
}   // namespace f4m_140420380

// @f4 0x140420430
namespace f4m_140420430 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041c3a0(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041e040(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140420430(void* arg, bool skip);
};

void Owner::FUN_140420430(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041c3a0(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041e040(p, &tmp);
        }
    }
}
}   // namespace f4m_140420430

// @f4 0x1404204e0
namespace f4m_1404204e0 {
struct Object
{
    uint8_t pad0[0xe0]; // +0x0
    void* me0; // +0xe0
    uint8_t pade8[0x10]; // +0xe8
    void* mf8; // +0xf8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern "C" void FUN_14041c830(void*, void*);
extern "C" void* FUN_140154b60(void*, int);
void* FUN_1401a5f80() throw();
extern "C" void FUN_14041e260(void*, void*);

static inline void ProcessOriginal(void* container, void* functor)
{
    void* result = FUN_140154b60(container, 0x544e4343);
    if (result != 0)
    {
        StackObj20 tmp;
        tmp.m0 = FUN_1401a5f80();
        tmp.m8 = functor;
        FUN_14041e260(result, &tmp);
    }
}

void FUN_1404204e0(Object* apArg1, void* apArg2, bool abSkipIfOriginalContainer)
{
    void* inventoryList = apArg1->mf8;
    if (inventoryList != 0)
    {
        FUN_14041c830(inventoryList, apArg2);
    }
    else if (!abSkipIfOriginalContainer && apArg1->me0 != 0)
    {
        ProcessOriginal(apArg1->me0, apArg2);
    }
}
}   // namespace f4m_1404204e0

// @f4 0x140420560
namespace f4m_140420560 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041c8c0(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041f160(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140420560(void* arg, bool skip);
};

void Owner::FUN_140420560(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041c8c0(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041f160(p, &tmp);
        }
    }
}
}   // namespace f4m_140420560

// @f4 0x140420610
namespace f4m_140420610 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041c980(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041e0f0(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140420610(void* arg, bool skip);
};

void Owner::FUN_140420610(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041c980(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041e0f0(p, &tmp);
        }
    }
}
}   // namespace f4m_140420610

// @f4 0x1404206c0
namespace f4m_1404206c0 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041caa0(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041e1a0(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_1404206c0(void* arg, bool skip);
};

void Owner::FUN_1404206c0(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041caa0(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041e1a0(p, &tmp);
        }
    }
}
}   // namespace f4m_1404206c0

// @f4 0x140420770
namespace f4m_140420770 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041cb90(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041ecb0(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140420770(void* arg, bool skip);
};

void Owner::FUN_140420770(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041cb90(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041ecb0(p, &tmp);
        }
    }
}
}   // namespace f4m_140420770

// @f4 0x140420820
namespace f4m_140420820 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041ccb0(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041e520(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140420820(void* arg, bool skip);
};

void Owner::FUN_140420820(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041ccb0(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041e520(p, &tmp);
        }
    }
}
}   // namespace f4m_140420820

// @f4 0x1404208d0
namespace f4m_1404208d0 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041cd90(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041e2f0(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_1404208d0(void* arg, bool skip);
};

void Owner::FUN_1404208d0(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041cd90(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041e2f0(p, &tmp);
        }
    }
}
}   // namespace f4m_1404208d0

// @f4 0x140420980
namespace f4m_140420980 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041ce80(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041edc0(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140420980(void* arg, bool skip);
};

void Owner::FUN_140420980(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041ce80(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041edc0(p, &tmp);
        }
    }
}
}   // namespace f4m_140420980

// @f4 0x140420a30
namespace f4m_140420a30 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041cf50(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041e5d0(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140420a30(void* arg, bool skip);
};

void Owner::FUN_140420a30(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041cf50(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041e5d0(p, &tmp);
        }
    }
}
}   // namespace f4m_140420a30

// @f4 0x140420ae0
namespace f4m_140420ae0 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041d010(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041ea50(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140420ae0(void* arg, bool skip);
};

void Owner::FUN_140420ae0(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041d010(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041ea50(p, &tmp);
        }
    }
}
}   // namespace f4m_140420ae0

// @f4 0x140420b90
namespace f4m_140420b90 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041d0d0(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041f220(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140420b90(void* arg, bool skip);
};

void Owner::FUN_140420b90(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041d0d0(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041f220(p, &tmp);
        }
    }
}
}   // namespace f4m_140420b90

// @f4 0x140420c40
namespace f4m_140420c40 {
// BSReadWriteLock (write side used here).
struct BSReadWriteLock_140420c40
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Holds the write lock for its scope.
struct BSAutoWriteLock_140420c40
{
    explicit BSAutoWriteLock_140420c40(BSReadWriteLock_140420c40* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_140420c40() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_140420c40* lock;
};

struct Item_140420c40;

struct ItemList_140420c40
{
    void FUN_14041d190(Item_140420c40* item) throw();
};

struct RuntimeData_140420c40
{
    char pad00[0x58];
    ItemList_140420c40 items;           // 0x58
    char pad59[0x78 - 0x59];
    BSReadWriteLock_140420c40 lock;     // 0x78
};

struct PendingItem_140420c40
{
    void* owner;
    Item_140420c40* item;
};

struct Component_140420c40
{
    void FUN_14041e750(PendingItem_140420c40* pending);
};

Component_140420c40* FUN_140154b60(void* form, uint32_t type);    // finds a component by type
void* FUN_1401a5f80();

class Reference_140420c40
{
public:
    void FUN_140420c40(Item_140420c40* item, bool runtimeOnly);

    char pad00[0xE0];
    void* baseForm;                     // 0xE0
    char padE8[0xF8 - 0xE8];
    RuntimeData_140420c40* runtime;     // 0xF8
};

// Adds the item to the runtime list under its lock; without runtime data, queues it on the base form's 'CCNT' component.
void Reference_140420c40::FUN_140420c40(Item_140420c40* item, bool runtimeOnly)
{
    RuntimeData_140420c40* data = runtime;
    if (data)
    {
        BSAutoWriteLock_140420c40 guard(&data->lock);
        data->items.FUN_14041d190(item);
    }
    else if (!runtimeOnly && baseForm)
    {
        Component_140420c40* component = FUN_140154b60(baseForm, 'TNCC');
        if (component)
        {
            PendingItem_140420c40 pending = { FUN_1401a5f80(), item };
            component->FUN_14041e750(&pending);
        }
    }
}
}   // namespace f4m_140420c40

// @f4 0x140420cf0
namespace f4m_140420cf0 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041d250(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041dfb0(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140420cf0(void* arg, bool skip);
};

void Owner::FUN_140420cf0(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041d250(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041dfb0(p, &tmp);
        }
    }
}
}   // namespace f4m_140420cf0

// @f4 0x140420da0
namespace f4m_140420da0 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041d310(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041e450(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140420da0(void* arg, bool skip);
};

void Owner::FUN_140420da0(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041d310(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041e450(p, &tmp);
        }
    }
}
}   // namespace f4m_140420da0

// @f4 0x140420e50
namespace f4m_140420e50 {
// BSReadWriteLock (write side used here).
struct BSReadWriteLock_140420e50
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Holds the write lock for its scope.
struct BSAutoWriteLock_140420e50
{
    explicit BSAutoWriteLock_140420e50(BSReadWriteLock_140420e50* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_140420e50() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_140420e50* lock;
};

struct Item_140420e50;

struct ItemList_140420e50
{
    void FUN_14041d460(Item_140420e50* item) throw();
};

struct RuntimeData_140420e50
{
    char pad00[0x58];
    ItemList_140420e50 items;           // 0x58
    char pad59[0x78 - 0x59];
    BSReadWriteLock_140420e50 lock;     // 0x78
};

struct PendingItem_140420e50
{
    void* owner;
    Item_140420e50* item;
};

struct Component_140420e50
{
    void FUN_14041e3a0(PendingItem_140420e50* pending);
};

Component_140420e50* FUN_140154b60(void* form, uint32_t type);    // finds a component by type
void* FUN_1401a5f80();

class Reference_140420e50
{
public:
    void FUN_140420e50(Item_140420e50* item, bool runtimeOnly);

    char pad00[0xE0];
    void* baseForm;                     // 0xE0
    char padE8[0xF8 - 0xE8];
    RuntimeData_140420e50* runtime;     // 0xF8
};

// Adds the item to the runtime list under its lock; without runtime data, queues it on the base form's 'CCNT' component.
void Reference_140420e50::FUN_140420e50(Item_140420e50* item, bool runtimeOnly)
{
    RuntimeData_140420e50* data = runtime;
    if (data)
    {
        BSAutoWriteLock_140420e50 guard(&data->lock);
        data->items.FUN_14041d460(item);
    }
    else if (!runtimeOnly && baseForm)
    {
        Component_140420e50* component = FUN_140154b60(baseForm, 'TNCC');
        if (component)
        {
            PendingItem_140420e50 pending = { FUN_1401a5f80(), item };
            component->FUN_14041e3a0(&pending);
        }
    }
}
}   // namespace f4m_140420e50

// @f4 0x140420f00
namespace f4m_140420f00 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041d550(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041e660(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140420f00(void* arg, bool skip);
};

void Owner::FUN_140420f00(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041d550(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041e660(p, &tmp);
        }
    }
}
}   // namespace f4m_140420f00

// @f4 0x140420fb0
namespace f4m_140420fb0 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041d660(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041e950(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140420fb0(void* arg, bool skip);
};

void Owner::FUN_140420fb0(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041d660(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041e950(p, &tmp);
        }
    }
}
}   // namespace f4m_140420fb0
