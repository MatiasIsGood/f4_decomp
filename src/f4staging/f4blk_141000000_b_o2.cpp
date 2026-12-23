// src/f4staging/f4blk_141000000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14100b060
namespace f4m_14100b060 {
class Actor;
class CombatAimController;

enum COVER_TYPE {
    COVER_NONE = 0,
    COVER_LEDGE = 1,
    COVER_CROUCH = 2,
    COVER_VERY_LOW = 3,
    COVER_LOW = 4,
    COVER_MID = 5,
    COVER_HIGH = 6
};

class CombatCoverEdge {
public:
    unsigned int GetDirection(float afOffset, const NiPoint3& arLocation) const; // src: PC_PDB_2019 0x14101e670

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    NiPoint3 LeftPoint;
    NiPoint3 RightPoint;
    NiPoint3 Normal;
    NiPoint3 Direction;
    float fLength;
    unsigned int uiKey;
    unsigned short usTriangle;
    unsigned short usEdge;
    uint32_t unk54;
};

class CombatCoverEdgeSegment {
public:
    COVER_TYPE eCoverType;
    unsigned char ucMinCoverHeight;
    unsigned char ucMaxCoverHeight;
    short sFlags;
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

class CombatCoverEdgeLocation {
public:
    unsigned short usCoverEdgeIndex;
    unsigned short usCoverEdgeSegmentIndex;
    float fCoverOffset;
};

class CombatCoverSearch : public NiRefObject {
public:
    unsigned int CalculateCoverRank(const CombatCoverEdgeLocation& arCoverEdgeLocation) const;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    int iSearchFlags;
    float fOptimalMinRange;
    float fOptimalMaxRange;
    float fMaximumMinRange;
    float fMaximumMaxRange;
    float fActorRadius;
    float fActorHighAttackOffset;
    float fActorLowAttackOffset;
    float fActorSpeed;
    unsigned char ucActorMinCoverHeight;
    unsigned char ucActorVeryLowCoverHeight;
    unsigned char ucActorLowCoverHeight;
    unsigned char ucActorLowNarrowCoverHeight;
    unsigned char ucActorMidCoverHeight;
    unsigned char ucActorHighCoverHeight;
    unsigned char ucActorStandCoverHeight;
    unsigned char ucActorCrouchCoverHeight;
    NiPoint3 ActorLocation;
    NiPoint3 ThreatLocation;
    NiPoint3 ThreatAimLocation;
    uint32_t unk64;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> SecondaryThreatArray;
    CombatAimController* spAimController;
    BSTArray<CombatCoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;
    BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator> CoverEdgeSegmentArray;
    BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator> CoverEdgeLocationArray;
};

extern const unsigned int DAT_142d5a290[]; // uiCoverRankTypeArrayC
extern unsigned int DAT_145ad7500;         // CombatCoverUtilities::GetCoverOffsetDirection uioffset
extern unsigned int DAT_145ad7504;         // CombatCoverUtilities::GetCoverOffsetDirection $S28 guard
extern unsigned int DAT_145ad7508;         // CombatCoverUtilities::GetCoverOffsetEdge uioffset
extern unsigned int DAT_145ad750c;         // CombatCoverUtilities::GetCoverOffsetEdge $S29 guard

// Q14: explicit guard check against DAT_145ad750c/DAT_145ad7508 because the shared map does not bind GetCoverOffsetEdge's local static.
static inline bool GetCoverOffsetEdge(float afCoverOffset)
{
    if ((DAT_145ad750c & 1) == 0) {
        DAT_145ad750c |= 1;
        DAT_145ad7508 = 0;
    }
    return (reinterpret_cast<const unsigned char*>(&afCoverOffset)[DAT_145ad7508] & 2) != 0;
}

// Q14: explicit guard check against DAT_145ad7504/DAT_145ad7500 because the shared map does not bind GetCoverOffsetDirection's local static.
static inline unsigned int GetCoverOffsetDirectionByteIndex()
{
    if ((DAT_145ad7504 & 1) == 0) {
        DAT_145ad7504 |= 1;
        DAT_145ad7500 = 0;
    }
    return DAT_145ad7500;
}

// Q14: split index lookup from byte read so GetCoverOffsetDirection's uioffset loads before GetDirection and the byte test runs after.
static inline bool MatchesCoverOffsetDirection(const CombatCoverEdge& arCoverEdge, float afCoverOffset, const NiPoint3& arThreatLocation)
{
    unsigned int uiOffset = GetCoverOffsetDirectionByteIndex();
    return arCoverEdge.GetDirection(afCoverOffset, arThreatLocation) == (reinterpret_cast<const unsigned char*>(&afCoverOffset)[uiOffset] & 1u);
}

// src: PC_PDB_2019 0x14100b060
unsigned int CombatCoverSearch::CalculateCoverRank(const CombatCoverEdgeLocation& arCoverEdgeLocation) const
{
    const CombatCoverEdge& rCoverEdge = static_cast<const CombatCoverEdge*>(CoverEdgeArray.data)[arCoverEdgeLocation.usCoverEdgeIndex];
    const CombatCoverEdgeSegment& rCoverEdgeSegment = static_cast<const CombatCoverEdgeSegment*>(CoverEdgeSegmentArray.data)[arCoverEdgeLocation.usCoverEdgeSegmentIndex];
    unsigned int uiRank = DAT_142d5a290[rCoverEdgeSegment.eCoverType];
    if (rCoverEdgeSegment.eCoverType >= COVER_MID) {
        float fCoverOffset = arCoverEdgeLocation.fCoverOffset;
        if (GetCoverOffsetEdge(fCoverOffset)) {
            uiRank += ((rCoverEdgeSegment.sFlags & 3) != 3 ||
                       MatchesCoverOffsetDirection(rCoverEdge, fCoverOffset, ThreatLocation)) ? 3u : 0u;
        }
    }
    return uiRank;
}
}   // namespace f4m_14100b060

// @f4 0x14100b170
namespace f4m_14100b170 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_14100b170
{
    explicit BSAutoLock_14100b170(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_14100b170() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Owner_14100b170
{
    char pad00[0x130];
    void* current;              // 0x130
    char pad138[0x16c - 0x138];
    BSSpinLock lock;            // 0x16c

    void FUN_14100b170();
};

void Owner_14100b170::FUN_14100b170()
{
    BSAutoLock_14100b170 guard(&lock);
    current = 0;
}
}   // namespace f4m_14100b170

// @f4 0x14100b1d0
namespace f4m_14100b1d0 {
// FUN_14100b1d0: qword setter at far offset 0x138.
// src: reasoned â€” store via byte arithmetic (Q4).
void FUN_14100b1d0(void* self, long long v) { *(long long*)((char*)self + 0x138) = v; }
}   // namespace f4m_14100b1d0

// @f4 0x14100b1e0
namespace f4m_14100b1e0 {
// An intrusive-refcounted object: vtable pointer at +0x00, refcount at +0x08.
struct RefObj {
    void** vtable;
    volatile long refCount;
};

// Owner whose smart-pointer field lives at +0x140.
struct RefObjOwner {
    unsigned char padding[0x140];
    RefObj* ptr;
};

// FUN_14100b1e0: replace the owner's referenced object, retaining the new one
// and releasing the old one (disposing it through vtable slot 1 at zero refs).
void FUN_14100b1e0(RefObjOwner* self, RefObj* newPtr)
{
    RefObj* oldPtr = self->ptr;
    if (oldPtr == newPtr)
        return;

    if (newPtr)
        _InterlockedIncrement(&newPtr->refCount);

    self->ptr = newPtr;

    if (oldPtr)
    {
        if (_InterlockedDecrement(&oldPtr->refCount) == 0)
            ((void (**)(RefObj*))oldPtr->vtable)[1](oldPtr);
    }
}
}   // namespace f4m_14100b1e0

// @f4 0x14100b220
namespace f4m_14100b220 {
struct Tag {};

struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x138];
    Object4* m138;
    Object3* m140;
    char FUN_14100b220(Object2* apArg2, Tag);
};

struct Object2
{
    float m0;
    float m4;
    float m8;
};

struct Object3
{
    int8_t pad0[16];
    unsigned char m10;
};

struct Object4
{
    uint8_t pad0[0xc0];
    float mc0;
    uint8_t padc4[0x94];
    void* m158;
};

struct StackObj20
{
    unsigned short m0;
    uint8_t m2;
    unsigned char m3;
    float m4;
    float m8;
    float mc;
};

extern unsigned char DAT_145a5cfb0;
extern "C" unsigned char FUN_14086c1f0(void*, Object2*, float) throw();
extern "C" int FUN_141015b60(void*, void*);

char Object::FUN_14100b220(Object2* apArg2, Tag)
{
    Object3* searchArea = this->m140;
    if (searchArea != 0)
    {
        StackObj20 tmp;
        void* tmp2;
        float value2 = apArg2->m0;
        float value3 = apArg2->m4;
        tmp.m0 = 0;
        float value4 = apArg2->m8;
        tmp.m4 = value2;
        tmp.m8 = value3;
        tmp.m2 = DAT_145a5cfb0;
        tmp2 = &tmp;
        tmp.mc = value4;
        tmp.m3 = 0;
        return FUN_141015b60(((uint8_t*)searchArea) + 0x10, &tmp2) == 1;
    }
    Object4* request = this->m138;
    if (request != 0)
    {
        void* area = request->m158;
        if (area != 0)
        {
            if (FUN_14086c1f0(area, apArg2, request->mc0) == 0)
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_14100b220

// @f4 0x14100b2d0
namespace f4m_14100b2d0 {
extern "C" void FUN_14108be50(void* self);
extern "C" void FUN_14100a310(void* self, void* arg);
extern "C" void FUN_14108bbf0(void* self, void* arg);
extern "C" void FUN_140d09eb0(void* self, void* src, uint32_t a, uint32_t b, uint32_t c);
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Cls_14100b2d0 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x120];
    void* unk130;
    uint8_t unk138[8];
    void* unk140;
    uint8_t unk148[4];
    float unk14c;
    float unk150;
    float unk154;
};

struct Dst_14100b2d0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_14100b2d0(Cls_14100b2d0* self, Dst_14100b2d0* dst)
{
    FUN_14108be50(self);
    FUN_14100a310(&self->unk10, dst);
    FUN_14108bbf0(dst, self->unk130);
    FUN_14108bbf0(dst, self->unk140);
    FUN_140d09eb0(dst, &self->unk148, 4, 4, 0);

    float f0 = self->unk14c;
    float f1 = self->unk150;
    float f2 = self->unk154;

    uint32_t idx = dst->size + 0xc;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    uint8_t* p = dst->data + dst->size;
    *reinterpret_cast<float*>(p) = f0;
    *reinterpret_cast<float*>(p + 4) = f1;
    *reinterpret_cast<float*>(p + 8) = f2;
    dst->size = idx;

    FUN_14108bbf0(dst, nullptr);
}
}   // namespace f4m_14100b2d0

// @f4 0x14100b3b0
namespace f4m_14100b3b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x11f];
    void* m130; // +0x130
    void* m138; // +0x138
    Object3* m140; // +0x140
    unsigned char m148; // +0x148
    uint8_t pad149[0x3];
    unsigned char m14c; // +0x14c
    uint8_t pad14d[0xb];
    float m158; // +0x158
    float m15c; // +0x15c
    float m160; // +0x160
    int m164; // +0x164
    unsigned int m168; // +0x168
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void* FUN_140d06e20(void*, void*, int, int);
void* FUN_14100a6d0(void*, void*);
Object2* FUN_14108b190(void*);
void* FUN_14108b4c0(void*, void*);

void FUN_14100b3b0(Object* apArg1, void* apArg2)
{
    FUN_14108b4c0(apArg1, apArg2);
    FUN_14100a6d0(&apArg1->m10, apArg2);
    Object2* result3 = (Object2*)FUN_14108b190(apArg2);
    apArg1->m130 = result3;
    Object2* result4 = (Object2*)FUN_14108b190(apArg2);
    if ((void*)apArg1->m140 != (void*)result4)
    {
        Object3* value6 = apArg1->m140;
        if (result4 != 0)
        {
            void* value5 = apArg1->m140;
            _InterlockedIncrement((long*)&result4->m8);
            value6 = (Object3*)value5;
        }
        apArg1->m140 = (Object3*)result4;
        if (value6 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value6->m8);
            if (count0 == 0)
            {
                value6->vf1();
            }
        }
    }
    FUN_140d06e20(apArg2, &apArg1->m148, 4, 4);
    FUN_140d06e20(apArg2, &apArg1->m14c, 4 + 8, 4);
    apArg1->m158 = DAT_145c08da0;
    apArg1->m15c = DAT_145c08da4;
    (&apArg1->m160)[0] = DAT_145c08da8;
    apArg1->m164 = 0;
    apArg1->m168 = 0xff7fffff;
    apArg1->m138 = 0;
    Object2* result8 = (Object2*)FUN_14108b190(apArg2);
    if (result8 != 0)
    {
        _InterlockedIncrement((long*)&result8->m8);
        if (_InterlockedDecrement((long*)&result8->m8) == 0)
        {
            result8->vf1();
        }
    }
}
}   // namespace f4m_14100b3b0

// @f4 0x14100b4d0
namespace f4m_14100b4d0 {
extern uint32_t DAT_145ad74c4;
extern const char DAT_142d5a420[];
extern uint32_t DAT_145ad74c0;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_14100b4d0()
{
    if ((DAT_145ad74c4 & 1) == 0) {
        DAT_145ad74c4 |= 1;
        DAT_145ad74c0 = FUN_14108a550(DAT_142d5a420);
    }
    return DAT_145ad74c0;
}
}   // namespace f4m_14100b4d0

// @f4 0x14100b510
namespace f4m_14100b510 {
extern long DAT_145c08e70;

class NiRefObject {
public:
    virtual ~NiRefObject();
    long refCount;
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
};

class CombatCoverSearchResult;

class CombatCoverSearch : public NiRefObject {
public:
    uint8_t pad[0x120];
    CombatCoverSearchResult* result;
    virtual ~CombatCoverSearch();
};
struct SearchRef {
    CombatCoverSearch* p;
    SearchRef(CombatCoverSearch* s) : p(s) { if (s) _InterlockedIncrement(&s->refCount); }
    CombatCoverSearch* operator->() const { return p; }
};
struct Sel { void* p; Sel() : p(0) {} };
class CombatCoverSearchResult : public NiRefObject {
public:
    SearchRef search;
    Sel selected;
    CombatCoverSearchResult(CombatCoverSearch* s);
    virtual ~CombatCoverSearchResult();
};
CombatCoverSearchResult::CombatCoverSearchResult(CombatCoverSearch* s) : search(s) { search->result = this; }
}   // namespace f4m_14100b510

// @f4 0x14100b600
namespace f4m_14100b600 {
typedef volatile long InterlockedLong;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    InterlockedLong m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        T* oldObject = m_pObject;
        if (oldObject != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (oldObject)
                oldObject->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& other)
    {
        T* oldObject = m_pObject;
        T* object = other.m_pObject;
        if (oldObject != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (oldObject)
                oldObject->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class CombatCoverLocation : public NiRefObject
{
};

class CombatCoverSearch : public NiRefObject
{
public:
    uint8_t pad10[0x15c];
    BSSpinLock ResultLock;
};

class CombatObject : public NiRefObject
{
};

class CombatCoverSearchResult : public CombatObject
{
public:
    bool GetResult(NiPointer<CombatCoverLocation>& arspCoverLocation);

    NiPointer<CombatCoverSearch> spCoverSearch;
    NiPointer<CombatCoverLocation> spCoverLocation;
};

// src: PC_PDB_2019 0x14100b600
bool CombatCoverSearchResult::GetResult(NiPointer<CombatCoverLocation>& arspCoverLocation)
{
    arspCoverLocation = nullptr;
    if (spCoverLocation.m_pObject != nullptr) {
        BSSpinLock* p_ResultLock = &spCoverSearch.m_pObject->ResultLock;
        p_ResultLock->Lock();
        arspCoverLocation = spCoverLocation;
        spCoverLocation = nullptr;
        if (p_ResultLock != nullptr)
            p_ResultLock->Unlock();
    }
    return arspCoverLocation.m_pObject != nullptr;
}
}   // namespace f4m_14100b600

// @f4 0x14100b6e0
namespace f4m_14100b6e0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
};

void FUN_14108bbf0(unsigned __int64, unsigned __int64);

void FUN_14100b6e0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14108bbf0(auiArg1, apThis->u10);
	FUN_14108bbf0(auiArg1, apThis->u18);
}
}   // namespace f4m_14100b6e0

// @f4 0x14100b720
namespace f4m_14100b720 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    virtual void LoadGame(LoadBuffer* apLoadGameBuffer);

    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// src: PC_PDB_2019 (CombatCoverSearch)
class CombatCoverSearch : public CombatObject {
};

// src: PC_PDB_2019 (CombatCoverLocation)
class CombatCoverLocation : public CombatObject {
};

// The result of a cover search.  src: PC_PDB_2019 CombatCoverSearchResult
class CombatCoverSearchResult : public CombatObject {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatCoverSearch> spCoverSearch;
    NiPointer<CombatCoverLocation> spCoverLocation;
};

// Reads the cover search and the cover location from a save game.  src: PC_PDB_2019 0x14100b720
void CombatCoverSearchResult::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    spCoverSearch = static_cast<CombatCoverSearch*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spCoverLocation = static_cast<CombatCoverLocation*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
}
}   // namespace f4m_14100b720

// @f4 0x14100b7b0
namespace f4m_14100b7b0 {
extern uint32_t DAT_145ad74cc;
extern const char DAT_142d5a468[];
extern uint32_t DAT_145ad74c8;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_14100b7b0()
{
    if ((DAT_145ad74cc & 1) == 0) {
        DAT_145ad74cc |= 1;
        DAT_145ad74c8 = FUN_14108a550(DAT_142d5a468);
    }
    return DAT_145ad74c8;
}
}   // namespace f4m_14100b7b0

// @f4 0x14100bb50
namespace f4m_14100bb50 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0xa4];
	unsigned int uac;
};

extern unsigned __int64 DAT_145ad73f0;
extern void* DAT_142d5a488[];
void FUN_1410052a0(unsigned __int64, Object*);
void FUN_14108a530(Object*);

void FUN_14100bb50(Object* apThis)
{
	apThis->pVtable = DAT_142d5a488;
	if (((unsigned char)(apThis->uac >> 0xc) & 1))
	{
	FUN_1410052a0(DAT_145ad73f0, apThis);
	apThis->uac = apThis->uac & 0xffffefff;
	}
	FUN_14108a530(apThis);
}
}   // namespace f4m_14100bb50

// @f4 0x14100bda0
namespace f4m_14100bda0 {
bool FUN_14100cc40(void* object);

struct FlaggedObject_14100bda0
{
    uint8_t unk00[0xac];
    uint32_t flags;      
};

struct FlaggedObjectWithSub_14100bda0
{
    uint8_t unk00[0x10];
    uint8_t sub[0x9c];   
    uint32_t flags;      
};

bool FUN_14100bda0(FlaggedObjectWithSub_14100bda0* object)
{
    uint32_t flags = object->flags;

    if ((uint8_t)(flags >> 12) & 1)
    {
        if (!((uint8_t)(flags >> 15) & 1))
        {
            if ((uint8_t)(flags >> 9) & 1)
            {
                if (!FUN_14100cc40(&object->sub))
                    return false;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14100bda0

// @f4 0x14100bdf0
namespace f4m_14100bdf0 {
struct CachedObject
{
    uint8_t objectState[0x5c];
    uint32_t objectId;
    uint8_t lookupState[0x4c];
    uint32_t flags;

    bool FUN_14100bdf0();
};

struct ObjectRegistry;
extern ObjectRegistry* DAT_145ad73f0;
bool FUN_141005410(ObjectRegistry* registry, CachedObject* object);

bool CachedObject::FUN_14100bdf0()
{
    const uint32_t registeredFlag = 0x1000;
    if ((static_cast<uint8_t>(flags >> 12) & 1) == 0)
    {
        bool registered = FUN_141005410(DAT_145ad73f0, this);
        if (registered)
            flags |= registeredFlag;
        else
            flags &= ~registeredFlag;
        return registered;
    }
    return true;
}
}   // namespace f4m_14100bdf0

// @f4 0x14100be50
namespace f4m_14100be50 {
extern "C" void* DAT_145ad73f0;
extern "C" void FUN_1410052a0(void* self, void* obj);

extern "C" void FUN_14100be50(void* self)
{
    uint32_t flags = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0xAC);
    uint32_t bit = (flags >> 0xC) & 1;
    if (static_cast<uint8_t>(bit) != 0) {
        FUN_1410052a0(DAT_145ad73f0, self);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0xAC) &= 0xFFFFEFFF;
    }
}
}   // namespace f4m_14100be50

// @f4 0x14100be90
namespace f4m_14100be90 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool FUN_140023740(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    FUN_140023740(handle, actor.m_pointer);
    return actor;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 (CombatCoverEdge)
class CombatCoverEdge
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x58];
};

// src: PC_PDB_2019 (CombatCoverData)
class CombatCoverData
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (NiPoint2)
struct NiPoint2
{
    float x, y;
};

// src: PC_PDB_2019 (CombatCoverEdgeSegment)
class CombatCoverEdgeSegment
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
    {
        Data.SaveGame(apSaveGameBuffer);
        apSaveGameBuffer->SaveDataEndian(&Start, sizeof(Start), sizeof(float), 0);
        apSaveGameBuffer->SaveDataEndian(&End, sizeof(End), sizeof(float), 0);
    }

    CombatCoverData Data;       // 00
    NiPoint2 Start;             // 08
    NiPoint2 End;               // 10
};

// src: symbol map (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T iFlags;
};

enum ACTOR_STANCE
{
};

// src: PC_PDB_2019 (CombatCoverLocation)
class CombatCoverLocation : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    CombatCoverEdge CoverEdge;                  // 10
    CombatCoverEdgeSegment CoverEdgeSegment;    // 68
    NiPoint3 CoverLocation;                     // 80
    NiPoint3 AttackLocation;                    // 8c
    NiPoint3 ThreatLocation;                    // 98
    ActorHandle hActor;                         // a4
    ACTOR_STANCE eActorStance;                  // a8
    CombatFlagsT<int> Flags;                    // ac
    float fCoverOffset;                         // b0
    float fAttackOffset;                        // b4
    uint8_t ucMinHeight;                        // b8
    uint8_t ucMaxHeight;                        // b9
};

// src: PC_PDB_2019 0x14100be90
void CombatCoverLocation::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    CoverEdge.SaveGame(apSaveGameBuffer);
    CoverEdgeSegment.SaveGame(apSaveGameBuffer);
    SaveActor(apSaveGameBuffer, hActor);
    apSaveGameBuffer->Write(CoverLocation);
    apSaveGameBuffer->Write(AttackLocation);
    apSaveGameBuffer->Write(ThreatLocation);
    apSaveGameBuffer->SaveDataEndian(&eActorStance, 4, 4, 0);
    Flags.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fCoverOffset);
    apSaveGameBuffer->Write(fAttackOffset);
    apSaveGameBuffer->Write(ucMinHeight);
    apSaveGameBuffer->Write(ucMaxHeight);
}
}   // namespace f4m_14100be90
