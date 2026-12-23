// src/f4staging/f4blk_140860000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x14086b080
namespace f4m_14086b080 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
void* FUN_14249c410(void* mem);
void FUN_14249c4f0(void* obj);
extern void* DAT_1458ceb18;
extern void* DAT_145a5c770;
}

struct _14086b080_Node {
    long refCount;
};

struct _14086b080_NodePtr {
    _14086b080_Node* ptr;
    _14086b080_NodePtr(_14086b080_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14086b080_NodePtr() {
        _14086b080_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, p, false);
        }
    }
};

struct _14086b080_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14086b080_RefPtr {
    _14086b080_Ref* ptr;
    _14086b080_RefPtr(_14086b080_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14086b080_RefPtr() {
        _14086b080_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool FUN_14248c870(void* map, const _14086b080_RefPtr& a, _14086b080_NodePtr* n);
bool FUN_1411debe0(void* map, void* k, const _14086b080_RefPtr& a, _14086b080_NodePtr* n);
}

// Allocates a tracking node and registers it in both global tables.
// src: reasoned name
bool RegisterTrackingNode_14086b080(_14086b080_Ref** self, void* arg2) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0xb0, 0, false);
    _14086b080_NodePtr node(mem ? (_14086b080_Node*)FUN_14249c410(mem) : 0);
    bool ok = FUN_14248c870(DAT_1458ceb18, *self, &node);
    return ok ? FUN_1411debe0(DAT_145a5c770, arg2, *self, &node) : false;
}
}   // namespace f4m_14086b080

// @f4 0x14086b870
namespace f4m_14086b870 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void FUN_14249c4f0(SharedObject* object);

inline void SharedObject::Destroy()
{
    FUN_14249c4f0(this);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, this, 0);
}

struct SharedPointer {
    SharedObject* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct CountedBase {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int field_08;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&field_08)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    CountedBase* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->field_08));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int FUN_140871e00();
bool FUN_1411ef000(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool FUN_14086b970(Owner* owner, const CountedPointer& holder, SharedPointer& shared)
{
    bool result;
    if (holder.object && holder.object->GetType() == FUN_140871e00()) {
        CountedPointer local(holder);
        result = FUN_1411ef000(owner->member, CountedPointer(local), shared);
    } else {
        result = false;
    }
    shared.Release();
    return result;
}
}   // namespace f4m_14086b870

// @f4 0x14086b970
namespace f4m_14086b970 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void FUN_14249c4f0(SharedObject* object);

inline void SharedObject::Destroy()
{
    FUN_14249c4f0(this);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, this, 0);
}

struct SharedPointer {
    SharedObject* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct CountedBase {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int field_08;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&field_08)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    CountedBase* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->field_08));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int FUN_140871f10();
bool FUN_1411ef000(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool FUN_14086b970(Owner* owner, const CountedPointer& holder, SharedPointer& shared)
{
    bool result;
    if (holder.object && holder.object->GetType() == FUN_140871f10()) {
        CountedPointer local(holder);
        result = FUN_1411ef000(owner->member, CountedPointer(local), shared);
    } else {
        result = false;
    }
    shared.Release();
    return result;
}
}   // namespace f4m_14086b970

// @f4 0x14086bd30
namespace f4m_14086bd30 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer(const NiPointer& arPointer)
    {
        T* pObject = arPointer.m_pObject;
        if (pObject)
            pObject->kHandleRefObject.IncRefCount();
        m_pObject = pObject;
    }
    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// An actor looked up from its handle, held while the holder lives.
class ActorPtr
{
public:
    explicit ActorPtr(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }
    Actor& operator*() const { return *pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatFlagsT<__int64>)
template <class T>
class CombatFlagsT
{
public:
    bool IsSet(unsigned int auiFlag) const { return ((unsigned __int64)Flags >> auiFlag) & 1; }

    T Flags;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

namespace CombatSharedPath
{
    bool FindPartner(Actor& arActor, CombatFlagsT<__int64> akFlags, BSTArray<BSPointerHandle<Actor> >& arPartners) throw();
}

// src: PC_PDB_2019 (CombatPath, 64 bytes: hActor at 0x10, eState at 0x14)
class CombatPath
{
public:
    enum STATE
    {
        STATE_SHARED = 6,
    };

    virtual ~CombatPath();

    ActorPtr GetActor() const { return ActorPtr(hActor); }

protected:
    virtual void BuildRequest(CombatFlagsT<__int64> akFlags);
    void SetState(STATE aeState) throw();

public:
    unsigned int uiRefCount;          // 0x08
    char cPad0C[4];
    BSPointerHandle<Actor> hActor;    // 0x10
    STATE eState;                     // 0x14
    char cPathData[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatCoveredPath, 120 bytes)
class CombatCoveredPath : public CombatPath
{
public:
    char cCoveredData[0x78 - 0x40];
};

class BSPathingSolution;
class CombatMovementRequest;

// src: PC_PDB_2019 (CombatSharedPathT<CombatCoveredPath>, 208 bytes; the smart pointers are shown as their raw pointers)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void BuildRequest(CombatFlagsT<__int64> aParameters);

    BSPathingSolution* spPath;                      // 0x78
    CombatPath* spMeetPartnerPath;                  // 0x80
    CombatPath* spPartnerPath;                      // 0x88
    CombatPath* spPartnerFollowPath;                // 0x90
    CombatMovementRequest* spMovementRequest;       // 0x98
    BSTArray<BSPointerHandle<Actor> > PartnerArray; // 0xa0
    CombatPath::STATE eInternalState;               // 0xb8
    int InternalFlags;                              // 0xbc CombatFlagsT<int>
    char UpdateTimer[8];                            // 0xc0 AITimer
    float fPathLength;                              // 0xc8
};

// Builds the path request; a path that finds no partner to share with (and is allowed to) waits as a shared path.
// src: PC_PDB_2019 0x14086bd30
template <class T>
void CombatSharedPathT<T>::BuildRequest(CombatFlagsT<__int64> aParameters)
{
    CombatPath::BuildRequest(aParameters);
    if (this->eState != CombatPath::STATE_SHARED && !CombatSharedPath::FindPartner(*this->GetActor(), aParameters, PartnerArray) && aParameters.IsSet(34))
    {
        this->SetState(CombatPath::STATE_SHARED);
        eInternalState = CombatPath::STATE_SHARED;
    }
}

template class CombatSharedPathT<CombatCoveredPath>;
}   // namespace f4m_14086bd30

// @f4 0x14086be20
namespace f4m_14086be20 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer(const NiPointer& arPointer)
    {
        T* pObject = arPointer.m_pObject;
        if (pObject)
            pObject->kHandleRefObject.IncRefCount();
        m_pObject = pObject;
    }
    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// An actor looked up from its handle, held while the holder lives.
class ActorPtr
{
public:
    explicit ActorPtr(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }
    Actor& operator*() const { return *pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatFlagsT<__int64>)
template <class T>
class CombatFlagsT
{
public:
    bool IsSet(unsigned int auiFlag) const { return ((unsigned __int64)Flags >> auiFlag) & 1; }

    T Flags;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

namespace CombatSharedPath
{
    bool FindPartner(Actor& arActor, CombatFlagsT<__int64> akFlags, BSTArray<BSPointerHandle<Actor> >& arPartners) throw();
}

// src: PC_PDB_2019 (CombatPath, 64 bytes: hActor at 0x10, eState at 0x14)
class CombatPath
{
public:
    enum STATE
    {
        STATE_SHARED = 6,
    };

    virtual ~CombatPath();

    ActorPtr GetActor() const { return ActorPtr(hActor); }

protected:
    virtual void BuildRequest(CombatFlagsT<__int64> akFlags);
    void SetState(STATE aeState) throw();

public:
    unsigned int uiRefCount;          // 0x08
    char cPad0C[4];
    BSPointerHandle<Actor> hActor;    // 0x10
    STATE eState;                     // 0x14
    char cPathData[0x40 - 0x18];
};

class BSPathingSolution;
class CombatMovementRequest;

// src: PC_PDB_2019 (CombatSharedPathT<CombatPath>; the smart pointers are shown as their raw pointers)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void BuildRequest(CombatFlagsT<__int64> aParameters);

    BSPathingSolution* spPath;                      // 0x40
    CombatPath* spMeetPartnerPath;                  // 0x48
    CombatPath* spPartnerPath;                      // 0x50
    CombatPath* spPartnerFollowPath;                // 0x58
    CombatMovementRequest* spMovementRequest;       // 0x60
    BSTArray<BSPointerHandle<Actor> > PartnerArray; // 0x68
    CombatPath::STATE eInternalState;               // 0x80
    int InternalFlags;                              // 0x84 CombatFlagsT<int>
    char UpdateTimer[8];                            // 0x88 AITimer
    float fPathLength;                              // 0x90
};

// Builds the path request; a path that finds no partner to share with (and is allowed to) waits as a shared path.
// src: PC_PDB_2019 0x14086be20
template <class T>
void CombatSharedPathT<T>::BuildRequest(CombatFlagsT<__int64> aParameters)
{
    CombatPath::BuildRequest(aParameters);
    if (this->eState != CombatPath::STATE_SHARED && !CombatSharedPath::FindPartner(*this->GetActor(), aParameters, PartnerArray) && aParameters.IsSet(34))
    {
        this->SetState(CombatPath::STATE_SHARED);
        eInternalState = CombatPath::STATE_SHARED;
    }
}

template class CombatSharedPathT<CombatPath>;
}   // namespace f4m_14086be20
