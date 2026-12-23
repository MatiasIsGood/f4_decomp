// src/f4staging/f4blk_1402a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1402ad390
namespace f4m_1402ad390 {
// Releases the object's render resources through the renderer: one of kind A (+100), one of kind B (+F0) and six
// of kind C.

struct RenderResources
{
	void FUN_141d0e940(void* a_resource);  // release kind A
	void FUN_141d0dbd0(void* a_resource);  // release kind B
	void FUN_141d0dce0(void* a_resource);  // release kind C
};

extern RenderResources DAT_1461e0900;

struct ResourceOwner
{
	void FUN_1402ad390();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	void* resourceB;    // 0F0
	uint64_t unk0F8;    // 0F8
	void* resourceA;    // 100
	void* resourceC0;   // 108
	uint64_t unk110;    // 110
	void* resourceC1;   // 118
	uint64_t unk120;    // 120
	void* resourceC2;   // 128
	void* resourceC3;   // 130
	void* resourceC4;   // 138
	void* resourceC5;   // 140
};

void ResourceOwner::FUN_1402ad390()
{
	DAT_1461e0900.FUN_141d0e940(resourceA);
	DAT_1461e0900.FUN_141d0dbd0(resourceB);
	DAT_1461e0900.FUN_141d0dce0(resourceC0);
	DAT_1461e0900.FUN_141d0dce0(resourceC1);
	DAT_1461e0900.FUN_141d0dce0(resourceC2);
	DAT_1461e0900.FUN_141d0dce0(resourceC3);
	DAT_1461e0900.FUN_141d0dce0(resourceC4);
	DAT_1461e0900.FUN_141d0dce0(resourceC5);
}
}   // namespace f4m_1402ad390

// @f4 0x1402ad440
namespace f4m_1402ad440 {
struct RenderResource;
struct ResourceManager;

extern ResourceManager DAT_1461e0900;

void FUN_141d0d8a0(ResourceManager* manager, RenderResource* resource);
void FUN_141d0d920(ResourceManager* manager, RenderResource* resource);

// Owner of a set of render resources registered with the global resource manager.
struct ResourceSet
{
    uint8_t pad000[0xf0];
    RenderResource* primary;    // 0xf0
    uint8_t pad0f8[0x10];
    RenderResource* texture0;   // 0x108
    uint8_t pad110[8];
    RenderResource* texture1;   // 0x118
    uint8_t pad120[8];
    RenderResource* texture2;   // 0x128
    RenderResource* texture3;   // 0x130
    RenderResource* texture4;   // 0x138
    RenderResource* texture5;   // 0x140

    void FUN_1402ad440();
};

// Hands every resource back to the resource manager.
void ResourceSet::FUN_1402ad440()
{
    FUN_141d0d8a0(&DAT_1461e0900, primary);
    FUN_141d0d920(&DAT_1461e0900, texture0);
    FUN_141d0d920(&DAT_1461e0900, texture1);
    FUN_141d0d920(&DAT_1461e0900, texture2);
    FUN_141d0d920(&DAT_1461e0900, texture3);
    FUN_141d0d920(&DAT_1461e0900, texture4);
    FUN_141d0d920(&DAT_1461e0900, texture5);
}
}   // namespace f4m_1402ad440

// @f4 0x1402ad4e0
namespace f4m_1402ad4e0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	unsigned int u1c;
};

extern char DAT_1458e2a00[];
extern void* DAT_142c6b168[];
void FUN_141b965e0();
void FUN_141b966c0(Object*, void*);

Object* FUN_1402ad4e0(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	FUN_141b965e0();
	apThis->pVtable = DAT_142c6b168;
	apThis->u18 = (unsigned int)auiArg1;
	apThis->u1c = (unsigned int)auiArg2;
	FUN_141b966c0(apThis, DAT_1458e2a00);
	return apThis;
}
}   // namespace f4m_1402ad4e0

// @f4 0x1402ad560
namespace f4m_1402ad560 {
// addr: 0x1402ad560
// src: public symbol name, PC_PDB_2019 0x1402ad560

class NiAVObject_1402ad560;

class NiRefObject_1402ad560
{
public:
    virtual ~NiRefObject_1402ad560();
    virtual void Delete();

    long DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            Delete();
        return count;
    }

    long refCount;
};

class NiAVObject_1402ad560 : public NiRefObject_1402ad560
{
};

template <class T>
class NiPointer_1402ad560
{
public:
    NiPointer_1402ad560() : m_pObject(0) {}
    ~NiPointer_1402ad560()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSTArrayIteratorBase_1402ad560
{
public:
    ~BSTArrayIteratorBase_1402ad560() {}
};

template <class T>
class BSTArrayIterator_1402ad560 : public BSTArrayIteratorBase_1402ad560
{
public:
    explicit BSTArrayIterator_1402ad560(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator_1402ad560(const BSTArrayIterator_1402ad560& arOther) : pEntry(arOther.pEntry) {}

    bool operator!=(const BSTArrayIterator_1402ad560& arOther) const { return pEntry != arOther.pEntry; }
    BSTArrayIterator_1402ad560& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray_1402ad560 : public Allocator, public BSTArrayBase
{
public:
    __forceinline T* beginptr()
    {
        if (size == 0)
            return 0;
        return static_cast<T*>(data);
    }

    __forceinline T* endptr()
    {
        if (size == 0)
            return 0;
        return static_cast<T*>(data) + size;
    }

    void Release()
    {
        if (!data)
            return;

        if (size)
        {
            T* pItem = static_cast<T*>(data);
            uint64_t uiCount = size;
            do
            {
                pItem->~T();
                ++pItem;
            } while (--uiCount);
        }

        Deallocate();
        size = 0;
    }
};

class NiExtraData_1402ad560
{
public:
    virtual ~NiExtraData_1402ad560();

    uint64_t unk08;
    uint64_t unk10;
};

enum LIMB_ENUM_1402ad560
{
    kLimb_None_1402ad560 = -1
};

class BSDismembermentExtraData_1402ad560 : public NiExtraData_1402ad560
{
public:
    void FUN_1402ad560(LIMB_ENUM_1402ad560 aeBodyPart);

    BSTArray_1402ad560<NiPointer_1402ad560<NiAVObject_1402ad560>, BSTArrayHeapAllocator> LimbObjectsA[16];
};

extern void* DAT_145ac64f0;
extern void FUN_140d58ae0(void* pQueue, NiAVObject_1402ad560* pObject);

void BSDismembermentExtraData_1402ad560::FUN_1402ad560(LIMB_ENUM_1402ad560 aeBodyPart)
{
    BSTArray_1402ad560<NiPointer_1402ad560<NiAVObject_1402ad560>, BSTArrayHeapAllocator>& rArray = LimbObjectsA[aeBodyPart];

    BSTArrayIterator_1402ad560<NiPointer_1402ad560<NiAVObject_1402ad560> > it(rArray.beginptr());
    BSTArrayIterator_1402ad560<NiPointer_1402ad560<NiAVObject_1402ad560> > itEnd(rArray.endptr());
    for (; it != itEnd; ++it)
    {
        if (*it)
            FUN_140d58ae0(DAT_145ac64f0, *it);
    }

    rArray.Release();
}
}   // namespace f4m_1402ad560

// @f4 0x1402ad630
namespace f4m_1402ad630 {
struct BGSObjectInstance;

void FUN_1402f7bf0(BGSObjectInstance* a_this, const BGSObjectInstance* a_other);

struct NiMatrix3
{
	__m128 m_pEntry[3];
};

struct NiTransform // src: PDB 1.10.155
{
	NiMatrix3 m_Rotate;
	__m128 m_TranslateAndScale;
};

struct NiObject
{
	void* m_pVTable;
	volatile long m_uiRefCount;
};

struct NiNode : NiObject {};
struct BSShaderTextureSet : NiObject {};

struct BSPointerHandle
{
	unsigned int iBits;
};

struct BGSObjectInstance // src: PDB 1.10.155
{
	void* pObject;
	void* spInstanceData;
};

struct ActorValueInfo;

enum LimbEnum { eLimbNone = 0 };
enum CauseOfDeath { eCauseNone = 0 };

// DISMEMBERMENT_CREATION_DATA // src: PDB 1.10.155
struct DISMEMBERMENT_CREATION_DATA
{
	NiTransform ReferencePose;                              // 00
	BSPointerHandle hActor;                                 // 40
	NiNode* spModelRoot;                                    // 48
	NiNode* spDismemberBone;                                // 50
	BSShaderTextureSet* spDismemberTexSet;                  // 58
	BSShaderTextureSet* spMeatCollarTexSet;                 // 60
	BGSObjectInstance DismemberObject;                      // 68
	const ActorValueInfo* pDismemberLocation;               // 78
	float fCutOffset;                                       // 80
	float fCutRadius;                                       // 84
	float fTessellationFactor;                              // 88
	LimbEnum eLimb;                                         // 8c
	CauseOfDeath eDismemberCause;                           // 90
	unsigned int uiSeg;                                     // 94
	bool bAlreadyDismembered;                               // 98
	bool bBodyBloodSpray;                                   // 99
	bool bSpawnEffects;                                     // 9a
	bool bExplode;                                          // 9b
	bool bBloodyMess;                                       // 9c
	bool bModelSwapDismemberment;                           // 9d
	bool bNoBodyStump;                                      // 9e
	bool bFindFirstValidChildBone;                          // 9f

	// src: PC_PDB_2019 0x1402ad630
	DISMEMBERMENT_CREATION_DATA(const DISMEMBERMENT_CREATION_DATA& aRhs);
};

DISMEMBERMENT_CREATION_DATA::DISMEMBERMENT_CREATION_DATA(const DISMEMBERMENT_CREATION_DATA& aRhs)
{
	_mm_store_ps((float*)&ReferencePose.m_Rotate.m_pEntry[0], _mm_load_ps((const float*)&aRhs.ReferencePose.m_Rotate.m_pEntry[0]));
	_mm_store_ps((float*)&ReferencePose.m_Rotate.m_pEntry[1], _mm_load_ps((const float*)&aRhs.ReferencePose.m_Rotate.m_pEntry[1]));
	_mm_store_ps((float*)&ReferencePose.m_Rotate.m_pEntry[2], _mm_load_ps((const float*)&aRhs.ReferencePose.m_Rotate.m_pEntry[2]));
	((float*)&ReferencePose.m_TranslateAndScale)[3] = 1.0f;
	_mm_store_ps((float*)&ReferencePose.m_TranslateAndScale, _mm_load_ps((const float*)&aRhs.ReferencePose.m_TranslateAndScale));

	hActor = aRhs.hActor;

	spModelRoot = aRhs.spModelRoot;
	NiNode* pModelRoot = aRhs.spModelRoot;
	if (pModelRoot != nullptr)
		_InterlockedIncrement(&pModelRoot->m_uiRefCount);
	spModelRoot = pModelRoot;

	spDismemberBone = aRhs.spDismemberBone;
	NiNode* pDismemberBone = aRhs.spDismemberBone;
	if (pDismemberBone != nullptr)
		_InterlockedIncrement(&pDismemberBone->m_uiRefCount);
	spDismemberBone = pDismemberBone;

	spDismemberTexSet = aRhs.spDismemberTexSet;
	BSShaderTextureSet* pDismemberTexSet = aRhs.spDismemberTexSet;
	if (pDismemberTexSet != nullptr)
		_InterlockedIncrement(&pDismemberTexSet->m_uiRefCount);
	spDismemberTexSet = pDismemberTexSet;

	spMeatCollarTexSet = aRhs.spMeatCollarTexSet;
	BSShaderTextureSet* pMeatCollarTexSet = aRhs.spMeatCollarTexSet;
	if (pMeatCollarTexSet != nullptr)
		_InterlockedIncrement(&pMeatCollarTexSet->m_uiRefCount);
	spMeatCollarTexSet = pMeatCollarTexSet;

	FUN_1402f7bf0(&DismemberObject, &aRhs.DismemberObject);

	pDismemberLocation = aRhs.pDismemberLocation;
	fCutOffset = aRhs.fCutOffset;
	fCutRadius = aRhs.fCutRadius;
	fTessellationFactor = aRhs.fTessellationFactor;
	eLimb = aRhs.eLimb;
	eDismemberCause = aRhs.eDismemberCause;
	uiSeg = aRhs.uiSeg;
	bAlreadyDismembered = aRhs.bAlreadyDismembered;
	bBodyBloodSpray = aRhs.bBodyBloodSpray;
	bSpawnEffects = aRhs.bSpawnEffects;
	bExplode = aRhs.bExplode;
	bBloodyMess = aRhs.bBloodyMess;
	bModelSwapDismemberment = aRhs.bModelSwapDismemberment;
	bNoBodyStump = aRhs.bNoBodyStump;
	bFindFirstValidChildBone = aRhs.bFindFirstValidChildBone;
}
}   // namespace f4m_1402ad630

// @f4 0x1402ad7b0
namespace f4m_1402ad7b0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct Ref_1402ad7b0
{
    virtual ~Ref_1402ad7b0();
    virtual void DeleteThis();
    volatile long refs;
};

struct Holder_1402ad7b0
{
    char pad[0x48];
    Ref_1402ad7b0* p48;
    Ref_1402ad7b0* p50;
    Ref_1402ad7b0* p58;
    Ref_1402ad7b0* p60;
    char pad68[8];
    Ref_1402ad7b0* p70;
};

void FUN_1402ad7b0(Holder_1402ad7b0* h)
{
    Ref_1402ad7b0* a = h->p70;
    if (a && AtomicDecrement(&a->refs) == 0)
        delete a;
    Ref_1402ad7b0* b = h->p60;
    if (b && AtomicDecrement(&b->refs) == 0)
        b->DeleteThis();
    Ref_1402ad7b0* c = h->p58;
    if (c && AtomicDecrement(&c->refs) == 0)
        c->DeleteThis();
    Ref_1402ad7b0* d = h->p50;
    if (d && AtomicDecrement(&d->refs) == 0)
        d->DeleteThis();
    Ref_1402ad7b0* e = h->p48;
    if (e && AtomicDecrement(&e->refs) == 0)
        e->DeleteThis();
}
}   // namespace f4m_1402ad7b0

// @f4 0x1402ad840
namespace f4m_1402ad840 {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
    unsigned DecRef() {
        unsigned remaining = _InterlockedDecrement(&refCount);
        if (!remaining) DeleteThis();
        return remaining;
    }
};
template<class T> struct NiPointer {
    T* ptr;
    void operator=(const NiPointer& rhs) {
        T* old = ptr;
        T* next = rhs.ptr;
        if (old != next) {
            if (next) _InterlockedIncrement(&next->refCount);
            ptr = next;
            if (old) old->DecRef();
        }
    }
};
struct NiPoint4 {
    float x, y, z, w;
    void Set(float a, float b, float c, float d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
    void operator=(const NiPoint4& p) { Set(p.x, p.y, p.z, p.w); }
};
struct LimbAttachment {
    void* owner;
    void* attachment;
};
extern LimbAttachment& FUN_1402f7c20(LimbAttachment*, const LimbAttachment*);
struct LimbRecord {
    NiPoint4 rotation[3];
    float translation[3], scale;
    unsigned handle;
    NiPointer<NiRefObject> objects[4];
    LimbAttachment attachment;
    void* data;
    unsigned parameters[6];
    unsigned char options[8];
};

// src: reasoned from the transform and reference assignments in the limb processing unit
LimbRecord& FUN_1402ad840(LimbRecord& self, const LimbRecord& src) {
    for (unsigned i = 0; i < 3; ++i)
        self.rotation[i] = src.rotation[i];
    for (unsigned i = 0; i < 3; ++i)
        self.translation[i] = src.translation[i];
    self.scale = src.scale;
    self.handle = src.handle;
    NiRefObject* nx0 = src.objects[0].ptr;
    NiRefObject* od0 = self.objects[0].ptr;
    if (od0 != nx0) {
        if (nx0)
            _InterlockedIncrement(&nx0->refCount);
        self.objects[0].ptr = nx0;
        if (od0)
            od0->DecRef();
    }
    self.objects[1] = src.objects[1];
    self.objects[2] = src.objects[2];
    self.objects[3] = src.objects[3];
    FUN_1402f7c20(&self.attachment, &src.attachment);
    self.data = src.data;
    for (unsigned i = 0; i < 6; ++i)
        self.parameters[i] = src.parameters[i];
    for (unsigned i = 0; i < 8; ++i)
        self.options[i] = src.options[i];
    return self;
}
}   // namespace f4m_1402ad840

// @f4 0x1402ada70
namespace f4m_1402ada70 {
// Lock-free state ring holding per-dismemberment work states; this unit only needs its
// footprint and constructor. // src: PDB 1.10.155 BGSDismembermentManager::DismemberStateRing
struct DismemberStateRing {
    unsigned char ringStorage[0x8380];
};

// Pending finalize work per reference. // src: PDB 1.10.155 FinalizeDismembermentData
struct FinalizeDismembermentData;

// One scatter-table entry: reference handle key, finalize work value, chain link.
// src: PDB 1.10.155 BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTScatterTableDefaultKVStorage>
struct FinalizeDismembermentMapEntry {
    unsigned int Key;                        // BSPointerHandle<TESObjectREFR>
    FinalizeDismembermentData* Value;
    FinalizeDismembermentMapEntry* pNext;
};

// Scatter table backing the finalize map; the empty policy bases leave one aligned gap
// before uiSize and another before pTable.
// src: PDB 1.10.155 BSTScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
struct FinalizeDismembermentScatterTable {
    unsigned char gap0[4];                   // empty BSTScatterTableTraits + BSTScatterTableDefaultHashPolicy bases
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    FinalizeDismembermentMapEntry* pTerminator;
    unsigned char gap18[8];                  // empty BSTScatterTableHeapAllocator base
    FinalizeDismembermentMapEntry* pTable;
};

// Hash map from reference handles to pending finalize work.
// src: PDB 1.10.155 BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTDefaultScatterTable>
struct FinalizeDismembermentMap {
    unsigned char gap0[8];                   // empty BSTHashMapTraits base
    FinalizeDismembermentScatterTable scatterTable;

    void Reset();
};

// Spin lock guarding the finalize map. // src: PDB 1.10.155 BSNonReentrantSpinLock
struct BSNonReentrantSpinLock {
    unsigned int uiLock;
};

// Dismemberment manager singleton; the stateless singleton base leaves the 128-byte
// aligned state ring to start at offset 0x80.
// src: PDB 1.10.155 BGSDismembermentManager : BSTSingletonSDM<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer>
struct BGSDismembermentManager {
    unsigned char gapSingletonBase[0x80];
    DismemberStateRing StateRing;
    BSNonReentrantSpinLock FinalizeDismembermentMapLock;
    FinalizeDismembermentMap FinalizeDismembermentMap;
};

// Singleton instance slot filled by InitSDM. // src: PDB 1.10.155 BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>>>::QInstancePtr::pinstanceS
extern BGSDismembermentManager* DAT_1458d4bd0;

// Shared sentinel entry an empty scatter table stores as its terminator.
// src: PDB 1.10.155 BSTScatterTableKernel<...>::QTerminatorAddr::deadbeef
extern FinalizeDismembermentMapEntry DAT_1436e01ac;

// Construct the empty state ring. // src: PDB 1.10.155 BGSDismembermentManager::DismemberStateRing::DismemberStateRing
void __fastcall FUN_1402afae0(DismemberStateRing* aRing);

// Dismemberment manager singleton; the stateless singleton base leaves the 128-byte
// aligned state ring to start at offset 0x80.
// src: PDB 1.10.155 BGSDismembermentManager : BSTSingletonSDM<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer>
struct BGSDismembermentManager;

// Empty the map for a fresh manager: point the terminator at the shared sentinel and
// clear the bookkeeping fields. // src: PDB 1.10.155 BSTHashMap<...> default constructor
void FinalizeDismembermentMap::Reset()
{
    scatterTable.pTerminator = &DAT_1436e01ac;
    scatterTable.uiSize = 0;
    scatterTable.uiFree = 0;
    scatterTable.uiLastFree = 0;
    scatterTable.pTable = NULL;
}

// Construct the dismemberment manager: register the singleton slot, build the state ring
// and reset the finalize map. // src: PDB 1.10.155 BGSDismembermentManager::BGSDismembermentManager
BGSDismembermentManager* __fastcall FUN_1402ada70(BGSDismembermentManager* apManager)
{
    DAT_1458d4bd0 = apManager;
    FUN_1402afae0(&apManager->StateRing);
    apManager->FinalizeDismembermentMapLock.uiLock = 0;
    apManager->FinalizeDismembermentMap.Reset();
    return apManager;
}
}   // namespace f4m_1402ada70

// @f4 0x1402adad0
namespace f4m_1402adad0 {
struct Object;

struct Member8410_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8410];
	Member8410_Object k8410;
};

extern unsigned __int64 DAT_1458d4bd0;
unsigned __int64 FUN_1402bcad0(void*);

void FUN_1402adad0(Object* apThis)
{
	unsigned __int64 r0 = FUN_1402bcad0(&apThis->k8410);
	unsigned __int64 v0 = r0;
	DAT_1458d4bd0 = 0;
}
}   // namespace f4m_1402adad0

// @f4 0x1402adb30
namespace f4m_1402adb30 {
extern void FUN_1402afc70(void*);
struct S { char pad[0x8c]; int32_t val; char pad2[0xd]; uint8_t flag; };
void FUN_1402adb30(void* a, S* s)
{
    if (s->val > 0xf && s->flag == 0) return;
    FUN_1402afc70((char*)a + 0x80);
}
}   // namespace f4m_1402adb30

// @f4 0x1402adb60
namespace f4m_1402adb60 {
struct Entry_1402adb60
{
    char pad00[0x40];
    uint32_t id;                // 0x40
    char pad44[0x8c - 0x44];
    uint32_t value;             // 0x8c
};

struct Out_1402adb60;

class Queue_1402adb60
{
public:
    void FUN_1402adb60(const uint32_t* id, Out_1402adb60* out);

    char pad0000[0x80];
    char lockArea[0x7a00];      // 0x80
    Entry_1402adb60* ring[256];     // 0x7a80
    char pad8280[0x82c0 - 0x8280];
    volatile uint64_t writeIndex;   // 0x82c0
    char pad82c8[0x8340 - 0x82c8];
    uint64_t readIndex;             // 0x8340
    char pad8348[0x8380 - 0x8348];
    int64_t readers;       // 0x8380
};

void FUN_1402afed0(char* lockOwner);
uint32_t* FUN_1402c0180(Out_1402adb60* out);

void Queue_1402adb60::FUN_1402adb60(const uint32_t* id, Out_1402adb60* out)
{
    FUN_1402afed0(lockArea);
    for (uint64_t i = readIndex; i != writeIndex; ++i)
    {
        Entry_1402adb60* e = ring[(uint8_t)i];
        if (e->id == *id)
        {
            uint32_t* dst = FUN_1402c0180(out);
            if (dst)
                *dst = e->value;
        }
    }
    _InterlockedDecrement64((long long*)&readers);
}
}   // namespace f4m_1402adb60

// @f4 0x1402adde0
namespace f4m_1402adde0 {
namespace BSGraphics
{
    class StructuredBuffer;

    class Renderer
    {
    public:
        // src: PC_PDB_2019 0x141d14e40
        bool IsBufferWritePending(StructuredBuffer& buffer);
    };
}

extern "C" BSGraphics::Renderer DAT_1461e0900;

namespace BSDismember
{
    // src: PC_PDB_2019. Partial layout of the compute state.
    struct DismemberCSData
    {
        uintptr_t unknown00, unknown08, unknown10, unknown18;
        uintptr_t unknown20, unknown28, unknown30, unknown38;
        uintptr_t unknown40, unknown48, unknown50, unknown58;
        uintptr_t unknown60, unknown68, unknown70, unknown78;
        uintptr_t unknown80, unknown88, unknown90, unknown98;
        uintptr_t unknownA0, unknownA8, unknownB0, unknownB8;
        uintptr_t unknownC0, unknownC8, unknownD0, unknownD8;
        uintptr_t unknownE0, unknownE8, unknownF0, unknownF8;
        BSGraphics::StructuredBuffer* writeBuffer; // src: checked for pending writes
    };

    // src: reports the first outstanding write in a compute state array
    class PendingWriteVisitor
    {
    public:
        explicit PendingWriteVisitor(int& pending) : pending(pending) {}

        bool operator()(DismemberCSData* state) const
        {
            pending = DAT_1461e0900.IsBufferWritePending(*state->writeBuffer);
            return pending != 0;
        }

    private:
        int& pending;
    };
}

// src: PC_PDB_2019. The shared header provides the array's allocator and count.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        return size == 0 ? nullptr : static_cast<T*>(this->data);
    }

    T* end()
    {
        if (size == 0)
            return nullptr;
        return static_cast<T*>(this->data) + size;
    }

    // src: traverses a bounded range and retains the stopping position
    class IteratorRange
    {
    public:
        IteratorRange(T*& first, T* const& last) : current(first), last(last) {}

        template <class Visitor>
        void VisitUntil(const Visitor& visitor)
        {
            for (; current != last; ++current) {
                if (visitor(*current))
                    break;
            }
        }

    private:
        T*& current;
        T* const& last;
    };

    template <class Visitor>
    void VisitUntil(const Visitor& visitor)
    {
        T* current = begin();
        T* last = end();
        IteratorRange(current, last).VisitUntil(visitor);
    }
};

namespace BSTLocklessQueue
{
    // src: PC_PDB_2019. The counters occupy separate cache lines.
    template <class T, unsigned int Capacity, unsigned int SpinCount>
    class PtrMultiProdCons
    {
    public:
        void Add(T* item); // src: PC_PDB_2019 0x1402bdd50

        T* entries[Capacity];
        __declspec(align(128)) volatile unsigned int readClaim;
        __declspec(align(128)) volatile unsigned int readCommit;
        __declspec(align(128)) volatile unsigned int writeClaim;
        __declspec(align(128)) volatile unsigned int writeCommit;
    };
}

template <class T>
class BSTSingletonSDMOpStaticBuffer;
template <class T, template <class> class Policy>
class BSTSingletonSDM
{
    uint8_t unknown00;
};

// src: PC_PDB_2019
class BGSDismembermentManager
    : public BSTSingletonSDM<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void ProcessQueuedPostDismemberments();

private:
    // src: PC_PDB_2019. Partial layout of a queued dismemberment.
    class DismemberState
    {
    public:
        ~DismemberState(); // src: PC_PDB_2019 0x1402afa50

        uintptr_t unknown00, unknown08, unknown10, unknown18;
        uintptr_t unknown20, unknown28, unknown30, unknown38;
        uintptr_t unknown40, unknown48, unknown50, unknown58;
        uintptr_t unknown60, unknown68, unknown70, unknown78;
        uintptr_t unknown80, unknown88, unknown90, unknown98;
        BSTArray<BSDismember::DismemberCSData*> computeStates; // src: checked for pending writes
        uintptr_t unknownB8, unknownC0, unknownC8, unknownD0, unknownD8;
    };

    // src: PC_PDB_2019. The slot and counter names describe the queue operations.
    class DismemberStateRing
    {
    public:
        BSTLocklessQueue::PtrMultiProdCons<DismemberState, 256, 0> freeStates;
        DismemberState statePool[128];
        DismemberState* queuedStates[256];
        __declspec(align(64)) volatile int64_t reserved;
        __declspec(align(64)) volatile int64_t published;
        __declspec(align(64)) volatile int64_t processed;
        __declspec(align(64)) volatile int64_t consumed;
        __declspec(align(64)) volatile int64_t iterationLock;

        bool TryConsume()
        {
            const bool locked = _InterlockedCompareExchange64(&iterationLock, 0x1000000000000000LL, 0) == 0;
            if (!locked)
                return false;

            uint64_t slot = consumed;
            slot &= 255;
            queuedStates[slot] = nullptr;
            _mm_mfence();
            ++consumed;
            _InterlockedExchange64(&iterationLock, 0);
            return true;
        }
    };

    void ApplyPostDismemberment(DismemberState& state); // src: PC_PDB_2019 0x1402b06b0
    DismemberStateRing StateRing;
};

// src: PC_PDB_2019 0x1402adde0
void BGSDismembermentManager::ProcessQueuedPostDismemberments()
{
    const int64_t processed = StateRing.processed;
    if (StateRing.consumed == processed)
        return;

    int fencePending = 0;
    uint64_t slot = StateRing.consumed;
    slot &= 255;
    DismemberState* state = StateRing.queuedStates[slot];
    state->computeStates.VisitUntil(BSDismember::PendingWriteVisitor(fencePending));

    if (fencePending)
        return;

    DismemberStateRing& ring = StateRing;
    if (ring.TryConsume()) {
        ApplyPostDismemberment(*state);
        state->~DismemberState();
        ring.freeStates.Add(state);
    }
}
}   // namespace f4m_1402adde0
