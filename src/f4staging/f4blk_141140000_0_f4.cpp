// src/f4staging/f4blk_141140000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141140390
namespace f4m_141140390 {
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
class CombatPathingGoalPolicyFlee {};
// src: RTTI
class CombatPathingSearchPolicyStandard {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>* FUN_141140390(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(actor), data);
}
}   // namespace f4m_141140390

// @f4 0x141140480
namespace f4m_141140480 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    long refCount;  // 08
};

class CombatPathingRequest : public BSPathingRequest
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pointer) : object(pointer)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    template <class Y>
    NiPointer(NiPointer<Y>&& other) : object(other.object)
    {
        other.object = 0;
    }
    ~NiPointer()
    {
        T* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }

    T* object;
};

class CombatPathingContext;

template <class T>
class BSTSmartPointer
{
public:
    T* object;
};

void FUN_1411e5170(void* builder, const NiPointer<BSPathingRequest>& request,
                   const BSTSmartPointer<CombatPathingContext>& context);
extern const void* DAT_142d0ef58[];

class StandardPathBuilder
{
public:
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete(void* memory);

    StandardPathBuilder(const NiPointer<BSPathingRequest>& request,
                        const BSTSmartPointer<CombatPathingContext>& context)
    {
        FUN_1411e5170(this, request, context);
        vtable = DAT_142d0ef58;
    }

    const void* const* vtable;  // 000
    uint8_t data[0x1C8];        // 008
};

// Creates the standard combat path builder for a pathing request.
StandardPathBuilder* FUN_141140480(CombatPathingRequest* request, const BSTSmartPointer<CombatPathingContext>& context)
{
    return new StandardPathBuilder(NiPointer<CombatPathingRequest>(request), context);
}
}   // namespace f4m_141140480

// @f4 0x141140c60
namespace f4m_141140c60 {
struct Flags_141140c60 {
    int64_t val;
};

struct RefObj_141140c60 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct SmartPtr_141140c60 {
    RefObj_141140c60* ptr;
    SmartPtr_141140c60() : ptr(0) {}
    ~SmartPtr_141140c60() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy(1);
        }
    }
};

struct RefObj2_141140c60 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2_141140c60 {
    RefObj2_141140c60* ptr;
    SmartPtr2_141140c60(const SmartPtr2_141140c60& o) {
        RefObj2_141140c60* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
    ~SmartPtr2_141140c60() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct SearchStd_141140c60 {
    uint64_t u00;
    uint64_t u08;
    uint32_t f0;
    uint8_t f4;
    SearchStd_141140c60() : u00(0), u08(0), f0(0x10000), f4(0) {}
};

struct DestNone_141140c60 {
    DestNone_141140c60() {}
};

struct Goal_141140c60 {
    uint64_t u00;
    SmartPtr2_141140c60 sp08;
};
struct Req_141140c60 {
    SmartPtr_141140c60 sp;
    Goal_141140c60 goal;
    SearchStd_141140c60 search;
    Req_141140c60(const Goal_141140c60& g, const SearchStd_141140c60& s) : sp(), goal(g), search(s) {}
};
extern "C" void* FUN_141140570(void* actor, const Req_141140c60& req, const DestNone_141140c60& dest, Flags_141140c60 flags);
// src: PC_PDB_2019 0x141140c60
void* FUN_141140c60(void* actor, const Goal_141140c60& goal, Flags_141140c60 flags) {
    Req_141140c60 req(goal, SearchStd_141140c60());
    return FUN_141140570(actor, req, DestNone_141140c60(), flags);
}
}   // namespace f4m_141140c60
