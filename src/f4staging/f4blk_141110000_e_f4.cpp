// src/f4staging/f4blk_141110000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14111e2d0
namespace f4m_14111e2d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void FUN_1411e6330(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderOpen {
public:
    CombatPathBuilderOpen(const NiPointer<NiRefObject>& actor, void* data) { FUN_1411e6330(this, actor, data); }
    virtual ~CombatPathBuilderOpen();
    static void* operator new(unsigned __int64 s) { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x110];
};
// src: RTTI
class CombatPathingGoalPolicyDistract {};
// src: RTTI
class CombatPathingSearchPolicyDistract {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>* FUN_14111e2d0(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>(NiPointer<Actor>(actor), data);
}
}   // namespace f4m_14111e2d0

// @f4 0x14111e3d0
namespace f4m_14111e3d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void FUN_1411e5170(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { FUN_1411e5170(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
class CombatPathingGoalPolicyFlank {};
// src: RTTI
class CombatPathingSearchPolicyFlank {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>* FUN_14111e3d0(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>(NiPointer<Actor>(actor), data);
}
}   // namespace f4m_14111e3d0

// @f4 0x14111e4d0
namespace f4m_14111e4d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void FUN_1411e6330(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderOpen {
public:
    CombatPathBuilderOpen(const NiPointer<NiRefObject>& actor, void* data) { FUN_1411e6330(this, actor, data); }
    virtual ~CombatPathBuilderOpen();
    static void* operator new(unsigned __int64 s) { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x110];
};
// src: RTTI
class CombatPathingGoalPolicyFlankDistant {};
// src: RTTI
class CombatPathingSearchPolicyStandard {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>* FUN_14111e4d0(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(actor), data);
}
}   // namespace f4m_14111e4d0

// @f4 0x14111ec70
namespace f4m_14111ec70 {
struct Flags_14111ec70 {
    int64_t val;
};

struct RefObj_14111ec70 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct SmartPtr_14111ec70 {
    RefObj_14111ec70* ptr;
    SmartPtr_14111ec70() : ptr(0) {}
    ~SmartPtr_14111ec70() {
        RefObj_14111ec70* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2_14111ec70 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2_14111ec70 {
    RefObj2_14111ec70* ptr;
    SmartPtr2_14111ec70(const SmartPtr2_14111ec70& o) : ptr(o.ptr) {
        RefObj2_14111ec70* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
    ~SmartPtr2_14111ec70() {
        RefObj2_14111ec70* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->ReleaseThis();
        }
    }
};

struct RawSmartPtr2_14111ec70 {
    RefObj2_14111ec70* ptr;
    RawSmartPtr2_14111ec70() {}
    ~RawSmartPtr2_14111ec70() {
        RefObj2_14111ec70* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->ReleaseThis();
        }
    }
};

struct SearchStdFlags_14111ec70 {
    bool b0, b1, b2, b3, b4;
    SearchStdFlags_14111ec70() : b0(false), b1(false), b2(true), b3(false), b4(false) {}
};

struct SearchStd_14111ec70 {
    uint64_t u00;
    uint64_t u08;
    SearchStdFlags_14111ec70 flags;
    SearchStd_14111ec70() : u00(0), u08(0), flags() {}
    SearchStd_14111ec70(const SearchStd_14111ec70& o) : u00(o.u00), u08(o.u08), flags(o.flags) {}
};

struct DestNone_14111ec70 {
};

struct Scatter_14111ec70;
extern "C" void FUN_140861d80(Scatter_14111ec70* self);
struct Scatter_14111ec70 {
    uint64_t d[5];
    Scatter_14111ec70() {}
    ~Scatter_14111ec70() { FUN_140861d80(this); }
};
struct SearchFlank_14111ec70;
extern "C" void FUN_141124610(SearchFlank_14111ec70* dst, const SearchFlank_14111ec70& src);
struct SearchFlank_14111ec70 {
    uint64_t u00, u08, u10;
    RawSmartPtr2_14111ec70 sp18;
    RawSmartPtr2_14111ec70 sp20;
    uint64_t u28;
    Scatter_14111ec70 tbl;
    SearchFlank_14111ec70(const SearchFlank_14111ec70& o) { FUN_141124610(this, o); }
};
struct GoalBase_14111ec70 {
    uint64_t u00, u08;
    uint16_t u10;
    GoalBase_14111ec70(const GoalBase_14111ec70& o) : u00(o.u00), u08(o.u08), u10(o.u10) {}
};
struct Goal_14111ec70 : GoalBase_14111ec70 {
    float f18, f1c, f20;
    SmartPtr2_14111ec70 sp28;
    Goal_14111ec70(const Goal_14111ec70& o) : GoalBase_14111ec70(o), f18(o.f18), f1c(o.f1c), f20(o.f20), sp28(o.sp28) {}
};
struct Req_14111ec70 {
    SmartPtr_14111ec70 sp;
    Goal_14111ec70 goal;
    SearchFlank_14111ec70 search;
    Req_14111ec70(const Goal_14111ec70& g, const SearchFlank_14111ec70& s) : sp(), goal(g), search(s) {}
};
extern "C" void* FUN_14111e5c0(void* actor, const Req_14111ec70& req, const void* dest, Flags_14111ec70 flags);
// src: PC_PDB_2019 0x14111ec70
void* FUN_14111ec70(void* actor, const Goal_14111ec70& goal, const SearchFlank_14111ec70& search, const void* dest, Flags_14111ec70 flags) {
    Req_14111ec70 req(goal, search);
    return FUN_14111e5c0(actor, req, dest, flags);
}
}   // namespace f4m_14111ec70

// @f4 0x14111ed90
namespace f4m_14111ed90 {
struct Flags_14111ed90 {
    int64_t val;
};

struct RefObj_14111ed90 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct SmartPtr_14111ed90 {
    RefObj_14111ed90* ptr;
    SmartPtr_14111ed90() : ptr(0) {}
    ~SmartPtr_14111ed90() {
        RefObj_14111ed90* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2_14111ed90 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2_14111ed90 {
    RefObj2_14111ed90* ptr;
    SmartPtr2_14111ed90(const SmartPtr2_14111ed90& o) : ptr(o.ptr) {
        RefObj2_14111ed90* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
    ~SmartPtr2_14111ed90() {
        RefObj2_14111ed90* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->ReleaseThis();
        }
    }
};

struct RawSmartPtr2_14111ed90 {
    RefObj2_14111ed90* ptr;
    RawSmartPtr2_14111ed90() {}
    ~RawSmartPtr2_14111ed90() {
        RefObj2_14111ed90* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->ReleaseThis();
        }
    }
};

struct SearchStdFlags_14111ed90 {
    bool b0, b1, b2, b3, b4;
    SearchStdFlags_14111ed90() : b0(false), b1(false), b2(true), b3(false), b4(false) {}
};

struct SearchStd_14111ed90 {
    uint64_t u00;
    uint64_t u08;
    SearchStdFlags_14111ed90 flags;
    SearchStd_14111ed90() : u00(0), u08(0), flags() {}
    SearchStd_14111ed90(const SearchStd_14111ed90& o) : u00(o.u00), u08(o.u08), flags(o.flags) {}
};

struct DestNone_14111ed90 {
};

struct Scatter_14111ed90;
extern "C" void FUN_140861d80(Scatter_14111ed90* self);
struct Scatter_14111ed90 {
    uint64_t d[5];
    Scatter_14111ed90() {}
    ~Scatter_14111ed90() { FUN_140861d80(this); }
};
struct SearchFlank_14111ed90;
extern "C" void FUN_141124610(SearchFlank_14111ed90* dst, const SearchFlank_14111ed90& src);
struct SearchFlank_14111ed90 {
    uint64_t u00, u08, u10;
    RawSmartPtr2_14111ed90 sp18;
    RawSmartPtr2_14111ed90 sp20;
    uint64_t u28;
    Scatter_14111ed90 tbl;
    SearchFlank_14111ed90(const SearchFlank_14111ed90& o) { FUN_141124610(this, o); }
};
struct GoalBase_14111ed90 {
    uint64_t u00, u08;
    uint16_t u10;
    GoalBase_14111ed90(const GoalBase_14111ed90& o) : u00(o.u00), u08(o.u08), u10(o.u10) {}
};
struct Goal_14111ed90 : GoalBase_14111ed90 {
    float f18, f1c, f20;
    SmartPtr2_14111ed90 sp28;
    SmartPtr2_14111ed90 sp30;
    Goal_14111ed90(const Goal_14111ed90& o) : GoalBase_14111ed90(o), f18(o.f18), f1c(o.f1c), f20(o.f20), sp28(o.sp28), sp30(o.sp30) {}
};
struct Req_14111ed90 {
    SmartPtr_14111ed90 sp;
    Goal_14111ed90 goal;
    SearchFlank_14111ed90 search;
    Req_14111ed90(const Goal_14111ed90& g, const SearchFlank_14111ed90& s) : sp(), goal(g), search(s) {}
};
extern "C" void* FUN_14111e7a0(void* actor, const Req_14111ed90& req, const void* dest, Flags_14111ed90 flags);
// src: PC_PDB_2019 0x14111ed90
void* FUN_14111ed90(void* actor, const Goal_14111ed90& goal, const SearchFlank_14111ed90& search, const void* dest, Flags_14111ed90 flags) {
    Req_14111ed90 req(goal, search);
    return FUN_14111e7a0(actor, req, dest, flags);
}
}   // namespace f4m_14111ed90
