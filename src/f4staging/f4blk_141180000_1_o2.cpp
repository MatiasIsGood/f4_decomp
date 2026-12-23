// src/f4staging/f4blk_141180000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x141181020
namespace f4m_141181020 {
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
    virtual void FUN_141181020(void* arg); // src: RTTI CombatPathT slot 4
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
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t sub2;
};

extern "C" {
void FUN_140878a10(CombatPathT* self, void* arg);
void FUN_141180b00(void* sub, void* arg);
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

void CombatPathT::FUN_141181020(void* arg) {
    FUN_140878a10(this, arg);
    FUN_141180b00(&sub1, arg);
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
}   // namespace f4m_141181020

// @f4 0x141181190
namespace f4m_141181190 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void FUN_14249c4f0();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        FUN_14249c4f0();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void FUN_140f3fa20(BGSLoadGameBuffer* buffer);                // constructor
    void FUN_140f3fa40();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&ucTraversalFlags, sizeof(ucTraversalFlags), sizeof(ucTraversalFlags));
    }

    NiPoint3 GoalLocation;          // 08
    uint8_t ucTraversalFlags;       // 14
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141181190
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.FUN_140f3fa20(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.FUN_140f3fa40();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_141181190

// @f4 0x141181320
namespace f4m_141181320 {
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
    virtual void FUN_141181320(void* arg); // src: RTTI CombatPathT slot 4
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
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t sub2;
};

extern "C" {
void FUN_1408abd00(CombatPathT* self, void* arg);
void FUN_141180b00(void* sub, void* arg);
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

void CombatPathT::FUN_141181320(void* arg) {
    FUN_1408abd00(this, arg);
    FUN_141180b00(&sub1, arg);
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
}   // namespace f4m_141181320

// @f4 0x141181490
namespace f4m_141181490 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void FUN_14249c4f0();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        FUN_14249c4f0();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void FUN_140f3fa20(BGSLoadGameBuffer* buffer);                // constructor
    void FUN_140f3fa40();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&ucTraversalFlags, sizeof(ucTraversalFlags), sizeof(ucTraversalFlags));
    }

    NiPoint3 GoalLocation;          // 08
    uint8_t ucTraversalFlags;       // 14
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141181490
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.FUN_140f3fa20(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.FUN_140f3fa40();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_141181490

// @f4 0x141181620
namespace f4m_141181620 {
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
    virtual void FUN_141181620(void* arg); // src: RTTI CombatPathT slot 4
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t sub2;
};

extern "C" {
void FUN_1411dae90(CombatPathT* self, void* arg);
void FUN_141180b00(void* sub, void* arg);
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

void CombatPathT::FUN_141181620(void* arg) {
    FUN_1411dae90(this, arg);
    FUN_141180b00(&sub1, arg);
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
}   // namespace f4m_141181620

// @f4 0x141181790
namespace f4m_141181790 {
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation,
// CombatPathingSearchPolicyStandard>::LoadGame  // src: PDB 1.10.155

struct BGSLoadGameBuffer;

struct CombatPathingGoal  // src: PDB 1.10.155
{
    float fLocation[3];
    uint8_t ucTraversalFlags;
    uint8_t pad[3];
};

struct CombatPathingRequestGeneric  // src: PDB 1.10.155
{
    uint8_t pad0[0x170];
    CombatPathingGoal GoalData;
    uint8_t SearchData[8];
};

extern "C" {
void FUN_1411ee4d0(CombatPathingRequestGeneric* self, BGSLoadGameBuffer* buffer);
void FUN_140d06e20(BGSLoadGameBuffer* buffer, void* data, uint32_t byteCount, uint32_t elementSize);
void FUN_1411ecfc0(void* self, BGSLoadGameBuffer* buffer);
}

void FUN_141181790(CombatPathingRequestGeneric* this_, BGSLoadGameBuffer* apLoadGameBuffer)
{
    FUN_1411ee4d0(this_, apLoadGameBuffer);
    FUN_140d06e20(apLoadGameBuffer, &this_->GoalData.fLocation, 0xC, 4);
    FUN_140d06e20(apLoadGameBuffer, &this_->GoalData.ucTraversalFlags, 1, 1);
    FUN_1411ecfc0(&this_->SearchData, apLoadGameBuffer);
}
}   // namespace f4m_141181790

// @f4 0x1411817f0
namespace f4m_1411817f0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* dest, unsigned int size, unsigned int elementSize);
};

class CombatObject
{
public:
    virtual void Dummy0();
    virtual void DeleteThis();
    long refCount;      // 0x08
};

// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load
class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
template <class T, class M, class S, class L> class CombatObjectT
{
public:
    static T* Load(L* buffer);
};

class CombatPathingGoalPolicyReturnToCombatArea
{
public:
    char data[0x20];
};

class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* buffer);
    char data[0x18];
};

class CombatPathingRequest
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    char pad[0x190 - 8];
};

template <class Goal, class Search>
class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatObject* object;       // 0x190
    char goalData[16];         // 0x198
    Search SearchData;          // 0x1a8
};

// src: PC_PDB_2019 0x1411817f0
template <class Goal, class Search>
void CombatPathingRequestGeneric<Goal, Search>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    CombatObject* loaded = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    CombatObject* old = object;
    if (old != loaded)
    {
        if (loaded)
            _InterlockedIncrement(&loaded->refCount);
        object = loaded;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    apLoadGameBuffer->LoadDataEndian(goalData, 12, 4);
    SearchData.LoadGame(apLoadGameBuffer);
}

template class CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>;
}   // namespace f4m_1411817f0

// @f4 0x141181870
namespace f4m_141181870 {
// Does nothing (an empty override or callback).
void FUN_141181870()
{
}
}   // namespace f4m_141181870

// @f4 0x141181880
namespace f4m_141181880 {
// The combat behavior thread that runs the current actor's behavior tree.  src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread {
public:
    void Resume();  // src: PC_PDB_2019 0x1410c7de0
};

// The behavior thread of the current OS thread.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// Combat behavior flags.  src: PC_PDB_2019 (CombatFlagsT<int>)
struct Unknown141181880Flags {
    bool IsSet(int flag) const { return ((static_cast<uint32_t>(value) >> flag) & 1) != 0; }
    void Clear(int flag) { value &= ~(1 << flag); }

    int value;
};

class CombatUnreachableTargetAddedEvent;

// A behavior branch that waits for an event and resumes the behavior thread when it arrives.
// src: PC_PDB_2019 (CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<CombatUnreachableTargetAddedEvent const>, ...>)
class Unknown141181880 {
public:
    void FUN_141181880(const CombatUnreachableTargetAddedEvent& event);

    uint32_t unk00;
    Unknown141181880Flags Flags;
};

// ProcessEvent: if the branch is waiting, stops waiting and resumes the behavior thread.
// src: PC_PDB_2019 0x141181880
void Unknown141181880::FUN_141181880(const CombatUnreachableTargetAddedEvent&)
{
    if (Flags.IsSet(2)) {
        Flags.Clear(2);
        DAT_146a8c8f0->Resume();
    }
}
}   // namespace f4m_141181880

// @f4 0x1411818c0
namespace f4m_1411818c0 {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* FUN_1411818c0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1411818c0

// @f4 0x1411818d0
namespace f4m_1411818d0 {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* FUN_1411818d0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1411818d0

// @f4 0x1411818e0
namespace f4m_1411818e0 {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* FUN_1411818e0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1411818e0

// @f4 0x1411818f0
namespace f4m_1411818f0 {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* FUN_1411818f0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1411818f0

// @f4 0x141181900
namespace f4m_141181900 {
struct Record_141181900
{
    unsigned int unk00;
    unsigned int unk04;
};
bool FUN_141181900(const Record_141181900* record, unsigned int mask)
{
    return (record->unk04 & mask) != 0;
}
}   // namespace f4m_141181900

// @f4 0x141181910
namespace f4m_141181910 {
struct Object_141181910
{
    char pad[0x1d0];
    char member;        // 0x1d0
};

void* FUN_141181910(Object_141181910* object)
{
    return object ? &object->member : 0;
}
}   // namespace f4m_141181910

// @f4 0x141181920
namespace f4m_141181920 {
struct Obj {
    char m_pad[1];
};
Obj* FUN_141181920(Obj* self) { return self ? (Obj*)((char*)self + 0x1d0) : 0; }
}   // namespace f4m_141181920

// @f4 0x141181930
namespace f4m_141181930 {
struct Obj {
    char m_pad[1];
};
Obj* FUN_141181930(Obj* self) { return self ? (Obj*)((char*)self + 0x1d0) : 0; }
}   // namespace f4m_141181930

// @f4 0x141181940
namespace f4m_141181940 {
struct Obj {
    char m_pad[1];
};
Obj* FUN_141181940(Obj* self) { return self ? (Obj*)((char*)self + 0x1d0) : 0; }
}   // namespace f4m_141181940

// @f4 0x141181950
namespace f4m_141181950 {
struct Obj { char m_pad[1]; };
Obj* FUN_141181950(Obj* self) { return (Obj*)((char*)self + 0x168); }
}   // namespace f4m_141181950

// @f4 0x141181960
namespace f4m_141181960 {
struct Obj { char m_pad[1]; };
Obj* FUN_141181960(Obj* self) { return (Obj*)((char*)self + 0x168); }
}   // namespace f4m_141181960

// @f4 0x141181970
namespace f4m_141181970 {
// Copies the 32-bit value pointed to by src into the 32-bit value pointed to
// by dst and returns dst.
void* FUN_141181970(const void* src, void* dst)
{
    *static_cast<int*>(dst) = *static_cast<const int*>(src);
    return dst;
}
}   // namespace f4m_141181970

// @f4 0x141181980
namespace f4m_141181980 {
// FUN_141181980: copies the 32-bit value the first pointer refers to into the
// one the second pointer refers to, and returns the destination pointer.
int *FUN_141181980(int *pSrc, int *pDst)
{
    *pDst = *pSrc;
    return pDst;
}
}   // namespace f4m_141181980

// @f4 0x141181990
namespace f4m_141181990 {
struct Obj {
    char m_pad[1];
};
Obj* FUN_141181990(Obj* self) { return self ? (Obj*)((char*)self + 0x1e8) : 0; }
}   // namespace f4m_141181990

// @f4 0x1411819a0
namespace f4m_1411819a0 {
struct Obj {
    char m_pad[1];
};
Obj* FUN_1411819a0(Obj* self) { return self ? (Obj*)((char*)self + 0x1e8) : 0; }
}   // namespace f4m_1411819a0

// @f4 0x1411819b0
namespace f4m_1411819b0 {
struct Obj {
    char m_pad[1];
};
Obj* FUN_1411819b0(Obj* self) { return self ? (Obj*)((char*)self + 0x210) : 0; }
}   // namespace f4m_1411819b0

// @f4 0x1411819c0
namespace f4m_1411819c0 {
struct Obj {
    char m_pad[1];
};
Obj* FUN_1411819c0(Obj* self) { return self ? (Obj*)((char*)self + 0x210) : 0; }
}   // namespace f4m_1411819c0

// @f4 0x1411819d0
namespace f4m_1411819d0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1411819d0(Obj* self) { return (Obj*)((char*)self + 0x180); }
}   // namespace f4m_1411819d0

// @f4 0x1411819e0
namespace f4m_1411819e0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1411819e0(Obj* self) { return (Obj*)((char*)self + 0x1a8); }
}   // namespace f4m_1411819e0

// @f4 0x1411819f0
namespace f4m_1411819f0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_1411819f0(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_1411819f0

// @f4 0x141181a00
namespace f4m_141181a00 {
struct Record_141181a00
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_141181a00(const Record_141181a00* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_141181a00

// @f4 0x141181a10
namespace f4m_141181a10 {
extern char DAT_1437dff54;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141181a10() const;
};

const void* BGSProcedureRangeExecState::FUN_141181a10() const
{
    return &DAT_1437dff54;
}
}   // namespace f4m_141181a10

// @f4 0x141181a20
namespace f4m_141181a20 {
// src: reasoned layout from this function: a 40-byte array element
struct IndexedEntry40 {
    uint8_t unk00[0x28];
};

// src: reasoned layout from this function: an array (its data first)
struct IndexedEntryArray {
    IndexedEntry40* data;   // 00
};

// src: the function's name is not known. Returns the address of the element at the index.
IndexedEntry40* FUN_141181a20(IndexedEntryArray* array, uint32_t index)
{
    return &array->data[index];
}
}   // namespace f4m_141181a20

// @f4 0x141181a30
namespace f4m_141181a30 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int FUN_141181a30(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace f4m_141181a30

// @f4 0x141181a40
namespace f4m_141181a40 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_141181a40(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_141181a40

// @f4 0x141181a50
namespace f4m_141181a50 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_141181a50(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_141181a50

// @f4 0x141181a60
namespace f4m_141181a60 {
class NiRefObject
{
public: // members
    virtual void DeleteThis(uint32_t flags); // the scalar deleting destructor

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }

    volatile long refCount;
};

template <class T>
class NiPointer
{
public: // members
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            object->IncRefCount();
    }

    T* object;
};

struct QueuedObjectManager;

extern QueuedObjectManager* DAT_145a5c770;
bool FUN_1411de900(QueuedObjectManager* manager, void* key, NiPointer<NiRefObject>& object);

// src: reasoned name (hands a reference-counted copy of the object to the global manager)
bool FUN_141181a60(const NiPointer<NiRefObject>& object, void* key)
{
    NiPointer<NiRefObject> copy(object);
    bool result = FUN_1411de900(DAT_145a5c770, key, copy);
    if (copy.object)
        copy.object->DecRefCount();
    return result;
}
}   // namespace f4m_141181a60

// @f4 0x141181ab0
namespace f4m_141181ab0 {
class NiRefObject
{
public: // members
    virtual void DeleteThis(uint32_t flags); // the scalar deleting destructor

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }

    volatile long refCount;
};

template <class T>
class NiPointer
{
public: // members
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            object->IncRefCount();
    }

    T* object;
};

struct QueuedObjectManager;

extern QueuedObjectManager* DAT_145a5c770;
bool FUN_1411de900(QueuedObjectManager* manager, void* key, NiPointer<NiRefObject>& object);

// src: reasoned name (hands a reference-counted copy of the object to the global manager)
bool FUN_141181ab0(const NiPointer<NiRefObject>& object, void* key)
{
    NiPointer<NiRefObject> copy(object);
    bool result = FUN_1411de900(DAT_145a5c770, key, copy);
    if (copy.object)
        copy.object->DecRefCount();
    return result;
}
}   // namespace f4m_141181ab0

// @f4 0x141181b00
namespace f4m_141181b00 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0xd0.
struct CountedArgumentOwnerd0 {
    char unk00[0xd0];                // 00
    CountedCallArgument* argument;  // d0
};

extern RefCallManager* DAT_145a5c770;  // the manager the call goes to

bool FUN_1411de900(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0xd0 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool FUN_141181b00(CountedArgumentOwnerd0* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = FUN_1411de900(DAT_145a5c770, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace f4m_141181b00

// @f4 0x141181b60
namespace f4m_141181b60 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0xd0.
struct CountedArgumentOwnerd0 {
    char unk00[0xd0];                // 00
    CountedCallArgument* argument;  // d0
};

extern RefCallManager* DAT_145a5c770;  // the manager the call goes to

bool FUN_1411de900(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0xd0 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool FUN_141181b60(CountedArgumentOwnerd0* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = FUN_1411de900(DAT_145a5c770, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace f4m_141181b60

// @f4 0x141181bc0
namespace f4m_141181bc0 {
// Reference-counted path request object.
class CombatPathRequest
{
public: // members
    virtual ~CombatPathRequest();

    long refCount;
};

// Intrusive smart pointer to a path request.
class CombatPathRequestPtr
{
public: // members
    explicit CombatPathRequestPtr(CombatPathRequest* object) : ptr(object)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~CombatPathRequestPtr()
    {
        CombatPathRequest* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    CombatPathRequest* ptr;
};

struct CombatPath {
    const void* const* vtable;
    uint8_t unknown08[0x90];
    CombatPathRequest* request;
};

extern void* DAT_145a5c770;

bool FUN_1411de900(void* manager, CombatPath* path, CombatPathRequestPtr* request) throw();

// src: reasoned name (hands the path and its current request to the global pathing manager)
bool FUN_141181bc0(CombatPath* path)
{
    CombatPathRequestPtr request(path->request);
    return FUN_1411de900(DAT_145a5c770, path, &request);
}
}   // namespace f4m_141181bc0

// @f4 0x141181c20
namespace f4m_141181c20 {
// Reference-counted path request object.
class CombatPathRequest
{
public: // members
    virtual ~CombatPathRequest();

    long refCount;
};

// Intrusive smart pointer to a path request.
class CombatPathRequestPtr
{
public: // members
    explicit CombatPathRequestPtr(CombatPathRequest* object) : ptr(object)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~CombatPathRequestPtr()
    {
        CombatPathRequest* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    CombatPathRequest* ptr;
};

struct CombatPath {
    const void* const* vtable;
    uint8_t unknown08[0x90];
    CombatPathRequest* request;
};

extern void* DAT_145a5c770;

bool FUN_1411de900(void* manager, CombatPath* path, CombatPathRequestPtr* request) throw();

// src: reasoned name (hands the path and its current request to the global pathing manager)
bool FUN_141181c20(CombatPath* path)
{
    CombatPathRequestPtr request(path->request);
    return FUN_1411de900(DAT_145a5c770, path, &request);
}
}   // namespace f4m_141181c20

// @f4 0x141181c80
namespace f4m_141181c80 {
class PathData
{
public:
    virtual ~PathData();

    long refCount;
};

struct PathDataPointer
{
    PathData* object;

    PathDataPointer(PathData* value) : object(value)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    void Release()
    {
        PathData* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

class CombatPath;

class CombatPathManager
{
public:
    bool FUN_1411de900(CombatPath* path, const PathDataPointer& request);
};

extern CombatPathManager* DAT_145a5c770;

class CombatPath
{
public:
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    PathData* data;

    bool FUN_141181c80();
};

// Passes a counted reference to the path data at +0x78 to the path manager.
bool CombatPath::FUN_141181c80()
{
    PathDataPointer current(data);
    bool result = DAT_145a5c770->FUN_1411de900(this, current);
    current.Release();
    return result;
}
}   // namespace f4m_141181c80

// @f4 0x141181ce0
namespace f4m_141181ce0 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x78.
struct CountedArgumentOwner78 {
    char unk00[0x78];                // 00
    CountedCallArgument* argument;  // 78
};

extern RefCallManager* DAT_145a5c770;  // the manager the call goes to

bool FUN_1411de900(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x78 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool FUN_141181ce0(CountedArgumentOwner78* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = FUN_1411de900(DAT_145a5c770, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace f4m_141181ce0

// @f4 0x141181d40
namespace f4m_141181d40 {
// A reference-counted object; slot 0 deletes it.  src: reasoned name
struct RefCounted {
    virtual void DeleteThis(uint32_t freeMemory);
    volatile long refCount;   // +0x08

    inline void IncRef() { _InterlockedIncrement(&refCount); }

    inline void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

// The combat path that owns a counted destination record.  src: RTTI
// (?$CombatPathT@... virtual function slot 26)
struct CombatPath {
    char pad00[0x40];         // +0x00
    RefCounted* destination;  // +0x40
};

extern "C" void* DAT_145a5c770;
extern "C" bool FUN_1411de900(void* manager, CombatPath* self, RefCounted** destination);

// Finds a valid destination and stores it in the path.  src: reasoned name
bool FindDestination(CombatPath* self)
{
    RefCounted* destination = self->destination;
    if (destination != NULL)
        destination->IncRef();

    bool found = FUN_1411de900(DAT_145a5c770, self, &destination);

    if (destination != NULL)
        destination->DecRef();

    return found;
}
}   // namespace f4m_141181d40

// @f4 0x141181da0
namespace f4m_141181da0 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x40.
struct CountedArgumentOwner40 {
    char unk00[0x40];                // 00
    CountedCallArgument* argument;  // 40
};

extern RefCallManager* DAT_145a5c770;  // the manager the call goes to

bool FUN_1411de900(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x40 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool FUN_141181da0(CountedArgumentOwner40* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = FUN_1411de900(DAT_145a5c770, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace f4m_141181da0

// @f4 0x141181e00
namespace f4m_141181e00 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141181e00
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_141181e00* next;
};

struct Table_FUN_141181e00
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141181e00* entries;
};

void FUN_141183900(Table_FUN_141181e00* table, Entry_FUN_141181e00* entries, unsigned int hash, Entry_FUN_141181e00* source);

void FUN_141181e00(Table_FUN_141181e00* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141181e00* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141181e00* entries = (Entry_FUN_141181e00*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141181e00), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141181e00* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_141183900(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141181e00

// @f4 0x141181f50
namespace f4m_141181f50 {
// A 40-byte array element.
struct ArrayEntry40
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
};

// A BSTArray of 40-byte elements: the heap block, then the count.
struct ArrayEntry40Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	void FUN_141181f50(uint32_t a_index);
};

// Removes the element at a_index, moving the ones after it down.
void ArrayEntry40Array::FUN_141181f50(uint32_t a_index)
{
	if (base.size == 1) {
		if (allocator.data)
			base.size = 0;
	} else {
		base.MoveItems(allocator.data, a_index, a_index + 1, base.size - a_index - 1, sizeof(ArrayEntry40));
		--base.size;
	}
}
}   // namespace f4m_141181f50

// @f4 0x141181fa0
namespace f4m_141181fa0 {
struct FrameValueStack {
    uint8_t* data;          // 00
    uint8_t unk08[0x118];
    uint32_t frame;         // 120
};

class FrameValueArgument;
void FUN_1408ab100(void* value, FrameValueArgument* argument);   // works on the frame's value at +4

// src: the function's name is not known. Passes the current frame's +4 value and the third argument to FUN_1408ab100.
void FUN_141181fa0(void* owner, FrameValueStack* stack, FrameValueArgument* argument)
{
    FUN_1408ab100(stack->data + (static_cast<uint64_t>(stack->frame) + 4), argument);
}
}   // namespace f4m_141181fa0

// @f4 0x141181fc0
namespace f4m_141181fc0 {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void FUN_14116e420(void* element, void* arg);

// Resolves the source's element and forwards it.
void FUN_141181fc0(void* unused, LookupSource* source, void* arg)
{
    FUN_14116e420(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_141181fc0

// @f4 0x141181fe0
namespace f4m_141181fe0 {
void FUN_14108bbf0(void* apA, void* apB);

void FUN_141181fe0(void* apUnused, char* apThis, void* apArg)
{
	FUN_14108bbf0(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_141181fe0
