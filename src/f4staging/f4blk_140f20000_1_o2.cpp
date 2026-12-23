// src/f4staging/f4blk_140f20000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140f21240
namespace f4m_140f21240 {
struct BSTSmartPointerIntrusiveRefCount {};

template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

// The pathing solution's real PDB name in this build is the container placeholder.
class Container14249c4f0 {
public:
    volatile long refCount;
    ~Container14249c4f0();
};

typedef Container14249c4f0 BSPathingSolution;

class SolutionProvider {
public:
    virtual ~SolutionProvider();
    virtual void unk08() = 0;
    virtual bool GetSolution(BSTSmartPointer<BSPathingSolution>&) = 0;
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual SolutionProvider* FindInterface(const uint8_t&) = 0;
    volatile long refCount;
    void Release();
};

class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const throw();
};

class ActorMover {
public:
    virtual ~ActorMover();
    Actor* pActor;
    bool GetCurrentSolution(BSTSmartPointer<BSPathingSolution>& arspRetPathingSolution) const;
};

extern uint8_t DAT_146594838;
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern "C" void FUN_141b0f450(uint64_t*, int*);
extern "C" void FUN_141b0f2e0(uint64_t*, void*, bool);

bool ActorMover::GetCurrentSolution(BSTSmartPointer<BSPathingSolution>& arspRetPathingSolution) const
{
    bool found = false;
    const long dec = -1;
    const BSTSmartPointer<MovementControllerNPC>& src = pActor->QMovementControllerNPC();
    MovementControllerNPC* controller = src.pPtr;
    if (src.pPtr)
        _InterlockedIncrement(&src.pPtr->refCount);
    if (controller) {

    SolutionProvider* provider = controller->FindInterface(DAT_146594838);
    if (provider)
    {
        BSTSmartPointer<BSPathingSolution> spsolution;
        spsolution.pPtr = nullptr;
        if (provider->GetSolution(spsolution))
        {
            BSPathingSolution* previous = arspRetPathingSolution.pPtr;
            if (spsolution.pPtr != previous)
            {
                BSPathingSolution* incoming = spsolution.pPtr;
                if (incoming)
                    _InterlockedIncrement(&incoming->refCount);
                arspRetPathingSolution.pPtr = incoming;

                if (previous && _InterlockedExchangeAdd(&previous->refCount, dec) + dec == 0)
                {
                    previous->~BSPathingSolution();
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, previous, false);
                }
            }
            found = true;
        }
        BSPathingSolution* solution = spsolution.pPtr;
        if (solution && _InterlockedExchangeAdd(&solution->refCount, dec) + dec == 0)
        {
            solution->~BSPathingSolution();
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, solution, false);
        }
    }
    if (_InterlockedDecrement(&controller->refCount) == 0)
        delete controller;
    }
    return found;
}
}   // namespace f4m_140f21240

// @f4 0x140f21660
namespace f4m_140f21660 {
struct LookupResult_140f21710;
struct RefObject_140f21710;

extern "C" char DAT_146594830;

struct RefObject_140f21660
{
    virtual void unk00(int flags) = 0;
    virtual bool unk08(RefObject_140f21660** arg) = 0;
    virtual void unk10() = 0;
    virtual RefObject_140f21660* unk18(void* arg) = 0;

    long refCount;               
};

struct SearchContext_140f21660
{
    uint64_t unk00;              
    void* resolver;              
};

struct LookupResult_140f21660
{
    RefObject_140f21660* current; 
};

static inline void ReleaseRef_140f21660(RefObject_140f21660* object)
{
    if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
        object->unk00(1);
}
LookupResult_140f21710* FUN_140dadbf0(void*, RefObject_140f21710**);

bool FUN_140f21660(SearchContext_140f21660* context, RefObject_140f21660** source)
{
    RefObject_140f21660* held = *source;
    if (held != 0)
        _InterlockedIncrement(&held->refCount);

    bool found = false;

    LookupResult_140f21660* result = reinterpret_cast<LookupResult_140f21660*>(FUN_140dadbf0(context->resolver, reinterpret_cast<RefObject_140f21710**>(source)));
    RefObject_140f21660* current = result->current;

    if (result->current != 0)
        _InterlockedIncrement(&current->refCount);

    if (current != 0)
    {
        RefObject_140f21660* other = current->unk18(&DAT_146594830);
        if (other != 0)
            found = other->unk08(&held);

        if (_InterlockedDecrement(&current->refCount) == 0)
            current->unk00(1);
    }

    ReleaseRef_140f21660(held);
    return found;
}
}   // namespace f4m_140f21660

// @f4 0x140f21710
namespace f4m_140f21710 {
extern "C" char DAT_146594830;

struct RefObject_140f21710
{
    virtual void unk00(int flags) = 0;
    virtual bool unk08(RefObject_140f21710** arg) = 0;
    virtual void unk10() = 0;
    virtual RefObject_140f21710* unk18(void* arg) = 0;

    long refCount;               
};

struct SearchContext_140f21710
{
    uint64_t unk00;              
    void* resolver;              
};

struct LookupResult_140f21710
{
    RefObject_140f21710* current; 
};

static inline void ReleaseRef_140f21710(RefObject_140f21710* object)
{
    if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
        object->unk00(1);
}

LookupResult_140f21710* FUN_140dadbf0(void* resolver, RefObject_140f21710** source);

bool FUN_140f21710(SearchContext_140f21710* context, RefObject_140f21710** source)
{
    RefObject_140f21710* held = *source;
    if (held != 0)
        _InterlockedIncrement(&held->refCount);

    bool found = false;

    LookupResult_140f21710* result = FUN_140dadbf0(context->resolver, source);
    RefObject_140f21710* current = result->current;

    if (result->current != 0)
        _InterlockedIncrement(&current->refCount);

    if (current != 0)
    {
        RefObject_140f21710* other = current->unk18(&DAT_146594830);
        if (other != 0)
            found = other->unk08(&held);

        if (_InterlockedDecrement(&current->refCount) == 0)
            current->unk00(1);
    }

    ReleaseRef_140f21710(held);
    return found;
}
}   // namespace f4m_140f21710

// @f4 0x140f217c0
namespace f4m_140f217c0 {
// src: PC_PDB_2019 0x140f217c0
class MovementControllerNPC { public: void** vtbl; };
class PathingRequestLOS { public: void** vtbl; };
struct BSTSmartPointerIntrusiveRefCount {};
struct RefCountedBase { void** vtbl; volatile long refCount; };

template<class T, class P> class BSTSmartPointer { public:
    T* ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    BSTSmartPointer(BSTSmartPointer const& o) throw() : ptr(o.ptr)
    { if (o.ptr) _InterlockedIncrement(&((RefCountedBase*)ptr)->refCount); }
    ~BSTSmartPointer() throw()
    {
        T* old = ptr;
        if (old && _InterlockedDecrement(&((RefCountedBase*)old)->refCount) == 0)
            ((void(*)(RefCountedBase*,int))((RefCountedBase*)old)->vtbl[0])((RefCountedBase*)old, 1);
    }
    operator bool() const throw() { return ptr != 0; }
};

class Actor { public:
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> const& QMovementControllerNPC() const throw();
};
struct ActorMover { void* vtbl; Actor* pActor;
    bool SetGoalFromLOSRequest(BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> const& aspRequest) throw();
};
extern "C" { extern char DAT_146594830[]; }

bool ActorMover::SetGoalFromLOSRequest(BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> const& aspRequest) throw()
{
    BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> request(aspRequest);
    bool result = false;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> controller(pActor->QMovementControllerNPC());
    if (controller)
    {
        RefCountedBase* p = ((RefCountedBase* (*)(MovementControllerNPC*, const void*))controller.ptr->vtbl[3])(controller.ptr, DAT_146594830);
        if (p)
            result = ((bool (*)(RefCountedBase*, BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> const&))p->vtbl[1])(p, request);
    }
    return result;
}
}   // namespace f4m_140f217c0

// @f4 0x140f21870
namespace f4m_140f21870 {
// src: PC_PDB_2019 0x140f21870

class MovementControllerNPC;
class PathingRequestSafeStraightLine;
struct BSTSmartPointerIntrusiveRefCount {};

struct RefBase {
    void** vtable; // +0
    volatile long refCount; // +8
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr; // +0
    BSTSmartPointer() throw() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& o) throw() : ptr(o.ptr)
    {
        if (o.ptr) _InterlockedIncrement(&((RefBase*)o.ptr)->refCount);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& o) throw()
    {
        T* p = o.ptr;
        if (p) _InterlockedIncrement(&((RefBase*)p)->refCount);
        T* old = ptr;
        ptr = p;
        if (old && _InterlockedDecrement(&((RefBase*)old)->refCount) == 0) ((void (**)(void*, int))*(void***)old)[0](old, 1);
        return *this;
    }
    ~BSTSmartPointer() throw()
    {
        T* old = ptr;
        if (old && _InterlockedDecrement(&((RefBase*)old)->refCount) == 0) ((void (**)(void*, int))*(void***)old)[0](old, 1);
    }
};

class Actor {
public:
    char pad[8];
    void* pActorData; // +8
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

extern "C" char DAT_146594830[];

class ActorMover {
public:
    char pad[8];
    Actor* pActor; // +8
    bool SetSafeStraightLine(const BSTSmartPointer<PathingRequestSafeStraightLine, BSTSmartPointerIntrusiveRefCount>& aspRequest) throw();
};

bool ActorMover::SetSafeStraightLine(const BSTSmartPointer<PathingRequestSafeStraightLine, BSTSmartPointerIntrusiveRefCount>& aspRequest) throw()
{
    BSTSmartPointer<PathingRequestSafeStraightLine, BSTSmartPointerIntrusiveRefCount> request(aspRequest);
    bool ret = false;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> ctrl(pActor->QMovementControllerNPC());
    if (!!ctrl.ptr)
    {
        void** vt = *(void***)ctrl.ptr;
        void* result = ((void* (__fastcall *)(void*, const void*))vt[3])(ctrl.ptr, DAT_146594830);
        if (result)
        {
            void** rvt = *(void***)result;
            ret = ((bool (__fastcall *)(void*, void*))rvt[1])(result, &request);
        }
    }
    return ret;
}
}   // namespace f4m_140f21870

// @f4 0x140f21920
namespace f4m_140f21920 {
struct Localm38;

struct Localm38
{
	char pad00[0x30];
};

extern unsigned __int64 DAT_1458cd038;
void FUN_140768860(unsigned __int64, void*, unsigned __int64, unsigned __int64, unsigned __int64);
void FUN_140f219a0(unsigned __int64, unsigned __int64, void*, float, unsigned __int64, unsigned char);
void FUN_1424891c0(void*);

void FUN_140f21920(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, float afArg5, unsigned __int64 auiArg6)
{
	Localm38 kLocalm38;
	FUN_140768860(DAT_1458cd038, &kLocalm38, auiArg2, auiArg3, auiArg4);
	FUN_140f219a0(auiArg0, auiArg1, &kLocalm38, afArg5, auiArg6, 0);
	FUN_1424891c0(&kLocalm38);
}
}   // namespace f4m_140f21920
