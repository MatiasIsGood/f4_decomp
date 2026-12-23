// src/f4staging/f4blk_1411b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x1411bf190
namespace f4m_1411bf190 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	Member10_Object k10;
};

void FUN_14108bbf0(unsigned __int64, unsigned __int64);
void FUN_14108bd10(unsigned __int64, unsigned __int64);
void FUN_140e8f060(void*, unsigned __int64);

void FUN_1411bf190(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14108bbf0(auiArg1, apThis->u0);
	FUN_14108bd10(auiArg1, apThis->u8);
	FUN_140e8f060(&apThis->k10, auiArg1);
}
}   // namespace f4m_1411bf190

// @f4 0x1411bf1e0
namespace f4m_1411bf1e0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObj_1411bf1e0 {
public:
    virtual void FUN_slot0();
    virtual void FUN_Destroy();
    volatile long ref;
};

extern RefObj_1411bf1e0* FUN_14108b190(void* src) throw();
extern RefObj_1411bf1e0* FUN_14108b310(void* src) throw();
extern void FUN_140e8f110(void* dst, void* src) throw();

struct Holder_1411bf1e0 {
    RefObj_1411bf1e0* a;
    RefObj_1411bf1e0* b;
    char f10[1];
};

void FUN_1411bf1e0(Holder_1411bf1e0* self, void* src)
{
    RefObj_1411bf1e0* n = FUN_14108b190(src);
    RefObj_1411bf1e0* old = self->a;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        self->a = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    n = FUN_14108b310(src);
    old = self->b;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        self->b = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    FUN_140e8f110(self->f10, src);
}
}   // namespace f4m_1411bf1e0

// @f4 0x1411bf280
namespace f4m_1411bf280 {
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

extern "C" const float DAT_142c4b1f4;

struct CombatController;
extern "C" void FUN_14089ed60(CombatController* pController);

class CombatCoverLocation : public NiRefObject {
public:
    void UnreserveCoverLocation();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer& operator=(T* pOther) {
        if (m_pObject != pOther) {
            if (pOther) {
                pOther->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = pOther;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const {
        return m_pObject;
    }

    T* operator->() const {
        return m_pObject;
    }
};

struct AITimeStamp {
    float fTimeStamp;

    AITimeStamp(float fTime) : fTimeStamp(fTime) {}
};

struct CombatBehaviorContextUseCover {
    NiPointer<CombatCoverLocation> spCoverLocation;
    uint64_t pad08;
    uint64_t pad10;
    AITimeStamp kCoverTimeStamp;

    void ClearCover() {
        if (spCoverLocation) {
            spCoverLocation->UnreserveCoverLocation();
            spCoverLocation = 0;
        }
        kCoverTimeStamp = AITimeStamp(DAT_142c4b1f4);
    }
};

struct CombatBehaviorStackEntry {
    uint64_t unk00;
    uint32_t uiOffset;
    uint32_t pad0C;
};

struct CombatBehaviorStack {
    char* pData;
    uint64_t pad08;
    uint32_t uiAllocSize;
    uint32_t pad14;
    union {
        CombatBehaviorStackEntry* pEntries;
        CombatBehaviorStackEntry aLocal[1];
    };

    CombatBehaviorStackEntry* GetEntries() {
        return (uiAllocSize & 0x80000000) ? aLocal : pEntries;
    }
};

struct CombatBehaviorControllerHolder {
        unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    CombatController* pController;
};

struct CombatBehaviorThread {
        unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    CombatBehaviorStack* pStack;
    uint32_t uiContextIndex;
        unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    CombatBehaviorControllerHolder* pHolder;

    template <class T>
    T* GetContext() {
        unsigned int index = uiContextIndex; return reinterpret_cast<T*>(pStack->pData + pStack->GetEntries()[index].uiOffset);
    }
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatPath {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void Start();
};

struct CombatBehaviorCoverRush {
    CombatPath* pPath;
    void StartPath();
};

// src: PC_PDB_2019 0x1411bf280
void CombatBehaviorCoverRush::StartPath() {
    DAT_146a8c8f0->GetContext<CombatBehaviorContextUseCover>()->ClearCover();

    FUN_14089ed60(DAT_146a8c8f0->pHolder->pController);

    pPath->Start();
}
}   // namespace f4m_1411bf280

// @f4 0x1411bf9b0
namespace f4m_1411bf9b0 {
void FUN_140e8f060(void*, void*);
void FUN_14108bbf0(void*, void*);

void FUN_1411bf9b0(void* apArg1, void* apArg2)
{
    FUN_14108bbf0(apArg2, *reinterpret_cast<void**>(apArg1));
    FUN_140e8f060(reinterpret_cast<uint8_t*>(apArg1) + 8, apArg2);
}
}   // namespace f4m_1411bf9b0

// @f4 0x1411bf9f0
namespace f4m_1411bf9f0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* FUN_14108b190(void* a_source);
void FUN_140e8f110(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8, both set from one source by FUN_1411bf9f0.
struct PointerAndMember_1411bf9f0
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void FUN_1411bf9f0(void* a_source);
};

void PointerAndMember_1411bf9f0::FUN_1411bf9f0(void* a_source)
{
	NiRefObject* object = FUN_14108b190(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	FUN_140e8f110(&m_member, a_source);
}
}   // namespace f4m_1411bf9f0

// @f4 0x1411bfa50
namespace f4m_1411bfa50 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

extern "C" const float DAT_142c4b1f4;

struct CombatController;
extern "C" void FUN_14089ed60(CombatController* pController);

class CombatCoverLocation : public NiRefObject {
public:
    void UnreserveCoverLocation();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer& operator=(T* pOther) {
        if (m_pObject != pOther) {
            if (pOther) {
                pOther->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = pOther;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const {
        return m_pObject;
    }

    T* operator->() const {
        return m_pObject;
    }
};

struct AITimeStamp {
    float fTimeStamp;

    AITimeStamp(float fTime) : fTimeStamp(fTime) {}
};

struct CombatBehaviorContextUseCover {
    NiPointer<CombatCoverLocation> spCoverLocation;
    uint64_t pad08;
    uint64_t pad10;
    AITimeStamp kCoverTimeStamp;

    void ClearCover() {
        if (spCoverLocation) {
            spCoverLocation->UnreserveCoverLocation();
            spCoverLocation = 0;
        }
        kCoverTimeStamp = AITimeStamp(DAT_142c4b1f4);
    }
};

struct CombatBehaviorStackEntry {
    uint64_t unk00;
    uint32_t uiOffset;
    uint32_t pad0C;
};

struct CombatBehaviorStack {
    char* pData;
    uint64_t pad08;
    uint32_t uiAllocSize;
    uint32_t pad14;
    union {
        CombatBehaviorStackEntry* pEntries;
        CombatBehaviorStackEntry aLocal[1];
    };

    CombatBehaviorStackEntry* GetEntries() {
        return (uiAllocSize & 0x80000000) ? aLocal : pEntries;
    }
};

struct CombatBehaviorControllerHolder {
        unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    CombatController* pController;
};

struct CombatBehaviorThread {
        unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    CombatBehaviorStack* pStack;
    uint32_t uiContextIndex;
        unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    CombatBehaviorControllerHolder* pHolder;

    template <class T>
    T* GetContext() {
        unsigned int index = uiContextIndex; return reinterpret_cast<T*>(pStack->pData + pStack->GetEntries()[index].uiOffset);
    }
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatPath {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void Start();
};

struct CombatBehaviorCoverRush {
    CombatPath* pPath;
    void FUN_1411bfa50();
};

// src: PC_PDB_2019 0x1411bfa50
void CombatBehaviorCoverRush::FUN_1411bfa50() {
    DAT_146a8c8f0->GetContext<CombatBehaviorContextUseCover>()->ClearCover();

    FUN_14089ed60(DAT_146a8c8f0->pHolder->pController);

    pPath->Start();
}



}   // namespace f4m_1411bfa50
