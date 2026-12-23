// src/f4staging/f4blk_141c50000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiRefObject.h"

// @f4 0x141c5e020
namespace f4m_141c5e020 {
uint64_t FUN_141c5e020(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint16_t>(arg2) != 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
        return value1;
    }
    if (!(static_cast<uint16_t>(arg2) != 1)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
        return value1;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_141c5e020

// @f4 0x141c5e040
namespace f4m_141c5e040 {
struct RefCounted_141c5e040 {
    virtual void unk00();
    virtual void release();

    long refCount;    
};

struct Holder_141c5e040 {
    char unk00[0x48];
    RefCounted_141c5e040* field48;    
    char unk50[0x10];
    RefCounted_141c5e040* field60;    
};

void FUN_141c5e040(Holder_141c5e040* self, RefCounted_141c5e040* value, uint16_t which)
{
    if (which == 0) {
        RefCounted_141c5e040* prev = self->field48;
        if (prev == value)
            return;
        if (value != 0)
            _InterlockedIncrement(&value->refCount);
        self->field48 = value;
        if (prev != 0 && _InterlockedDecrement(&prev->refCount) == 0)
            prev->release();
    } else if (which == 1) {
        RefCounted_141c5e040* prev = self->field60;
        if (prev == value)
            return;
        if (value != 0)
            _InterlockedIncrement(&value->refCount);
        self->field60 = value;
        if (prev != 0 && _InterlockedDecrement(&prev->refCount) == 0)
            prev->release();
    }
}
}   // namespace f4m_141c5e040

// @f4 0x141c5e0a0
namespace f4m_141c5e0a0 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
unsigned int FUN_141c1df30(unsigned __int64, float);
unsigned int FUN_141c341c0(unsigned __int64, unsigned int);

unsigned int FUN_141c5e0a0(void*, unsigned short auiArg1)
{
	if (!(unsigned short)auiArg1)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x30, 0, false);
	if (!r1)
	{
	return 0;
	}
	return FUN_141c1df30(r1, 0.0f);

	}
	if ((unsigned short)auiArg1 == 1)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r4 = (unsigned __int64)DAT_1438cc980.Allocate(0x30, 0, false);
	if (r4)
	{
	return FUN_141c341c0(r4, 0);

	}
	}
	return 0;
}
}   // namespace f4m_141c5e0a0

// @f4 0x141c5e150
namespace f4m_141c5e150 {
class NiPSysEmitterCtlr;

void FUN_141c5e150(NiPSysEmitterCtlr*)
{
}
}   // namespace f4m_141c5e150

// @f4 0x141c5e160
namespace f4m_141c5e160 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
unsigned int FUN_141c253a0(unsigned __int64, unsigned int, float, unsigned int);
unsigned int FUN_141c31560(unsigned __int64, unsigned int, float, unsigned int);

unsigned int FUN_141c5e160(void*, unsigned short auiArg1, unsigned char auiArg2, void*, float afArg4, unsigned char auiArg5)
{
	if (!(unsigned short)auiArg1)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x50, 0, false);
	if (!r1)
	{
	return 0;
	}
	return FUN_141c253a0(r1, (unsigned char)((unsigned char)auiArg2), afArg4, (unsigned char)auiArg5);

	}
	if ((unsigned short)auiArg1 == 1)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r4 = (unsigned __int64)DAT_1438cc980.Allocate(0x50, 0, false);
	if (r4)
	{
	return FUN_141c31560(r4, (unsigned char)((unsigned char)auiArg2), afArg4, (unsigned char)auiArg5);

	}
	}
	return 0;
}
}   // namespace f4m_141c5e160

// @f4 0x141c5e230
namespace f4m_141c5e230 {
uint64_t FUN_141c64a30();
class DispatchInterface141c5e230_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_141c5e230(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141c64a30();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    if (value2 == 0) {
        return callResult1;
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c5e230_24*>(value2)->Invoke(arg2);
    return callResult2;
}
}   // namespace f4m_141c5e230

// @f4 0x141c5e270
namespace f4m_141c5e270 {
struct Object
{
	void** pVtable;
	char pad08[0x58];
	volatile unsigned __int64 u60;
	volatile unsigned __int64 u68;
	volatile unsigned int u70;
	volatile unsigned int u74;
	volatile unsigned char u78;
};
extern void* DAT_142e261b8[];
void FUN_141c64c10(Object* apThis);

Object* FUN_141c5e270(Object* apThis)
{
	FUN_141c64c10(apThis);
	apThis->pVtable = DAT_142e261b8;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u74 = 0;
	apThis->u78 = 0;
	apThis->u70 = 0xff7fffff;
	return apThis;
}
}   // namespace f4m_141c5e270

// @f4 0x141c5e2b0
namespace f4m_141c5e2b0 {
struct RTTIBase_141c5e2b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
    RTTIBase_141c5e2b0* unk08_next;
};

extern RTTIBase_141c5e2b0 DAT_145c0a880;
extern RTTIBase_141c5e2b0 DAT_145c0a920;
extern RTTIBase_141c5e2b0 DAT_145c0b928;
extern RTTIBase_141c5e2b0 DAT_145c0b8d0;

static bool HasRTTI_141c5e2b0(RTTIBase_141c5e2b0* object, RTTIBase_141c5e2b0* target)
{
    RTTIBase_141c5e2b0* rtti = (RTTIBase_141c5e2b0*)object->unk10();
    while (rtti != 0) {
        if (rtti == target)
            return true;
        rtti = rtti->unk08_next;
    }
    return false;
}

bool FUN_141c5e2b0(void* unused, RTTIBase_141c5e2b0* object, uint16_t kind)
{
    if (kind == 0) {
        if (object == 0)
            return false;
        if (HasRTTI_141c5e2b0(object, &DAT_145c0a880))
            return true;
        if (HasRTTI_141c5e2b0(object, &DAT_145c0a920))
            return true;
        return false;
    }
    if (kind == 1) {
        if (object == 0)
            return false;
        if (HasRTTI_141c5e2b0(object, &DAT_145c0b928))
            return true;
        if (HasRTTI_141c5e2b0(object, &DAT_145c0b8d0))
            return true;
        return false;
    }
    return false;
}
}   // namespace f4m_141c5e2b0

// @f4 0x141c5e380
namespace f4m_141c5e380 {
// FUN_141c5e380: NiPSysEmitterCtlr, virtual function slot 63 (TargetIsRequiredType): the base
// check must pass, and the target particle system must have a modifier with this
// controller's modifier name that is an NiPSysEmitter.

struct NiRTTI
{
    const char* name;
    const NiRTTI* baseRTTI;
};

extern NiRTTI DAT_145c0be60;

class PSysModifier
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual const NiRTTI* GetRTTI() const;

    unsigned char pad08[0x8];
    void* name;
};

struct ModifierListNode
{
    ModifierListNode* next;
    ModifierListNode* prev;
    PSysModifier* element;
};

struct ParticleSystemTarget
{
    unsigned char pad000[0x170];
    ModifierListNode* modifiersHead;
};

class NiPSysEmitterCtlr
{
public:
    bool FUN_141c5e380(ParticleSystemTarget* a_target);
    bool FUN_141c64c50(ParticleSystemTarget* a_target);

    unsigned char pad00[0x50];
    void* modifierName;
};

inline bool IsKindOfEmitter(const PSysModifier* a_object)
{
    if (!a_object) {
        return false;
    }
    for (const NiRTTI* rtti = a_object->GetRTTI(); rtti; rtti = rtti->baseRTTI) {
        if (rtti == &DAT_145c0be60) {
            return true;
        }
    }
    return false;
}

bool NiPSysEmitterCtlr::FUN_141c5e380(ParticleSystemTarget* a_target)
{
    if (!FUN_141c64c50(a_target)) {
        return false;
    }
    for (ModifierListNode* node = a_target->modifiersHead; node; ) {
        PSysModifier* const* element = &node->element;
        node = node->next;
        PSysModifier* modifier = *element;
        if (modifier && modifier->name == modifierName) {
            const NiRTTI* rtti = modifier->GetRTTI();
            if (!rtti) {
                return false;
            }
            do {
                if (rtti == &DAT_145c0be60) {
                    return true;
                }
                rtti = rtti->baseRTTI;
            } while (rtti);
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c5e380

// @f4 0x141c5e420
namespace f4m_141c5e420 {
// src: PC_PDB_2019 0x141c5e420
// NiPSysEmitterCtlr::TargetIsRequiredType (Gamebryo/CoreLibs/NiParticle/NiPSysEmitterCtlr.cpp): the target must be
// a particle system whose modifier of this controller's name is an emitter.

// src: Gamebryo (NiRTTI)
class NiRTTI
{
public:
    const char* m_pcName;          // 00
    const NiRTTI* m_pkBaseRTTI;    // 08
};

extern const NiRTTI DAT_145c0be60;   // NiPSysEmitter::ms_RTTI

// src: Gamebryo (NiFixedString: a pooled string handle, equal when the handles are)
class NiFixedString
{
public:
    bool operator==(const NiFixedString& akString) const { return m_kHandle == akString.m_kHandle; }

    const char* m_kHandle;
};

// src: Gamebryo (NiObject: GetRTTI is virtual slot 2)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTmp = GetRTTI();
        while (pkTmp)
        {
            if (pkTmp == pkRTTI)
                return true;
            pkTmp = pkTmp->m_pkBaseRTTI;
        }
        return false;
    }

    unsigned int m_uiRefCount;   // 08
};

// src: Gamebryo (NiPSysModifier, reduced)
class NiPSysModifier : public NiObject
{
public:
    const NiFixedString& GetName() const { return m_kName; }

    NiFixedString m_kName;   // 10
};

typedef void* NiTListIterator;

// src: Gamebryo (NiTPointerList<T>, reduced: the walk)
template <class T>
class NiTPointerList
{
public:
    struct NiTListItem
    {
        NiTListItem* m_pkNext;   // 00
        NiTListItem* m_pkPrev;   // 08
        T m_element;             // 10
    };

    NiTListIterator GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListIterator& kPos) const
    {
        T& element = ((NiTListItem*)kPos)->m_element;
        kPos = ((NiTListItem*)kPos)->m_pkNext;
        return element;
    }

    NiTListItem* m_pkHead;   // 00
};

// src: Gamebryo (NiParticleSystem, reduced)
class NiParticleSystem
{
public:
    NiPSysModifier* GetModifierByName(const NiFixedString& kName) const
    {
        NiTListIterator kIter = m_kModifierList.GetHeadPos();
        while (kIter)
        {
            NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
            if (pkModifier && pkModifier->GetName() == kName)
                return pkModifier;
        }
        return 0;
    }

    char m_pad00[0x170];
    NiTPointerList<NiPSysModifier*> m_kModifierList;   // 170
};

// src: Gamebryo (NiTimeController, reduced)
class NiTimeController : public NiObject
{
public:
    char m_pad10[0x38 - 0x10];
    NiObject* m_pkTarget;   // 38
};

// src: Gamebryo (NiSingleInterpController)
class NiSingleInterpController : public NiTimeController
{
protected:
    virtual bool TargetIsRequiredType() const;
};

// src: Gamebryo (NiPSysModifierCtlr, reduced)
class NiPSysModifierCtlr : public NiSingleInterpController
{
public:
    char m_pad40[0x50 - 0x40];
    NiFixedString m_kModifierName;   // 50
};

// src: PC_PDB_2019 (NiPSysEmitterCtlr)
class NiPSysEmitterCtlr : public NiPSysModifierCtlr
{
protected:
    virtual bool TargetIsRequiredType() const;
};

bool NiPSysEmitterCtlr::TargetIsRequiredType() const
{
    if (!NiPSysModifierCtlr::TargetIsRequiredType())
        return false;

    NiPSysModifier* pkModifier = ((NiParticleSystem*)m_pkTarget)->GetModifierByName(m_kModifierName);
    if (!pkModifier)
        return false;
    return pkModifier->IsKindOf(&DAT_145c0be60);
}
}   // namespace f4m_141c5e420

// @f4 0x141c5e7a0
namespace f4m_141c5e7a0 {
class NiPSysEmitterCtlr;

void FUN_141c5e7a0(NiPSysEmitterCtlr*)
{
}
}   // namespace f4m_141c5e7a0

// @f4 0x141c5e7b0
namespace f4m_141c5e7b0 {
void FUN_141c5d400();

void FUN_141c5e7b0(void)
{
    FUN_141c5d400();
    return;
}
}   // namespace f4m_141c5e7b0

// @f4 0x141c5e7c0
namespace f4m_141c5e7c0 {
struct RefObj { void* vt; volatile long refCount; };
struct RefCountedPtr_141c5e7c0 { RefObj* p; RefCountedPtr_141c5e7c0(RefObj* o); };
RefCountedPtr_141c5e7c0::RefCountedPtr_141c5e7c0(RefObj* o) : p(o) { if (p) _InterlockedIncrement(&p->refCount); }
}   // namespace f4m_141c5e7c0

// @f4 0x141c5e7e0
namespace f4m_141c5e7e0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141c5e7e0(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_141c5e7e0

// @f4 0x141c5e800
namespace f4m_141c5e800 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x60];
	NiRefObject* p60;
};
void FUN_141c64950(Object* apThis);

void FUN_141c5e800(Object* apThis)
{
	if (NiRefObject* p60 = apThis->p60)
	{
		if (_InterlockedDecrement(&p60->m_uiRefCount) == 0)
			p60->DeleteThis();
	}
	FUN_141c64950(apThis);
}
}   // namespace f4m_141c5e800

// @f4 0x141c5e850
namespace f4m_141c5e850 {
// The pointee holds its vtable pointer at +0 and an atomic refcount at +8; when
// the count reaches zero the slot-1 virtual (destructor) is called.  src: reasoned
class RefCountedEntry {
public:
    virtual void v00();
    virtual void v01();
    volatile long refCount;   // +0x08
};

// Stand-in owner of FUN_141c5e850.  src: reasoned (staging file, no RTTI for it yet)
class Container {
public:
    uint8_t          unknown_00[0x60];
    RefCountedEntry* field60;   // +0x60, refcounted pointer

    Container* FUN_141c5e850(unsigned int a2);
};

// Placeholder callees (Q9 debt): bound by address, signatures inferred from the call sites.
extern void FUN_141c64950(Container* holder);
extern void FUN_141b0f450(unsigned char* lock, int* state);
extern void FUN_141b0f2e0(unsigned char* lock, void* holder, void* arg);
extern unsigned char DAT_1438cc980;   // registry lock
extern int DAT_1438cce00;             // registry lock state

Container* Container::FUN_141c5e850(unsigned int a2)
{
    RefCountedEntry* entry = field60;
    if (entry != nullptr) {
        if (_InterlockedDecrement(&entry->refCount) == 0) {
            entry->v01();
        }
    }
    FUN_141c64950(this);
    if ((a2 & 1u) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, nullptr);
    }
    return this;
}
}   // namespace f4m_141c5e850

// @f4 0x141c5e8d0
namespace f4m_141c5e8d0 {
struct NiRTTI {
    const char* m_name;
    const NiRTTI* m_base;

    bool IsKindOf(const NiRTTI* type) const {
        for (const NiRTTI* current = this; current; current = current->m_base) {
            if (current == type)
                return true;
        }
        return false;
    }
};

extern const NiRTTI DAT_145c0a880; // NiFloatInterpolator RTTI.
extern const NiRTTI DAT_145c0a920; // NiBlendFloatInterpolator RTTI.
extern const unsigned char DAT_142e1ee78; // Invalid blend index.

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* type) const { return GetRTTI()->IsKindOf(type); }
};

template <class T> class NiPointer {
public:
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiInterpolator : public NiObject {
    float m_fLastTime;
};

class NiKeyBasedInterpolator : public NiInterpolator {};
class NiFloatInterpolator : public NiKeyBasedInterpolator {};

class NiBlendInterpolator : public NiInterpolator {
public:
    unsigned char GetHighestWeightedIndex() const;

    NiInterpolator* GetInterpolator(unsigned char index) const {
        if (m_ucInterpCount == 1 && index == m_ucSingleIdx)
            return m_spSingleInterpolator;
        return m_pkInterpArray[index].m_spInterpolator;
    }

private:
    struct InterpArrayItem {
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        unsigned char m_ucPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    unsigned char m_ucFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    InterpArrayItem* m_pkInterpArray;
    NiPointer<NiInterpolator> m_spSingleInterpolator;
};

class NiBlendFloatInterpolator : public NiBlendInterpolator {};
class NiObjectNET;

class NiTimeController : public NiObject {
    unsigned short m_flags;
    float m_frequency, m_phase, m_lowKeyTime, m_highKeyTime;
    float m_startTime, m_lastTime, m_weightedLastTime, m_scaledTime;
    NiObjectNET* m_target;
    NiPointer<NiTimeController> m_next;
};

class NiInterpController : public NiTimeController {};
class NiSingleInterpController : public NiInterpController {
protected:
    NiPointer<NiInterpolator> m_spInterpolator;
};

class NiPSysModifierCtlr : public NiSingleInterpController {
    BSFixedString m_kModifierName;
};

class NiPSysEmitterCtlr : public NiPSysModifierCtlr {
public:
    NiFloatInterpolator* GetBirthRateInterpolator() const;
};

template <class T>
T* NiDynamicCast(const NiRTTI* type, NiObject* object) {
    if (!object)
        return nullptr;
    return object->IsKindOf(type) ? static_cast<T*>(object) : nullptr;
}

// src: PC_PDB_2019 0x141c5e8d0
NiFloatInterpolator* NiPSysEmitterCtlr::GetBirthRateInterpolator() const {
    static_assert(sizeof(NiTimeController) == 0x48, "NiTimeController layout");
    NiFloatInterpolator* interpolator = NiDynamicCast<NiFloatInterpolator>(&DAT_145c0a880, m_spInterpolator);
    if (interpolator)
        return interpolator;

    NiBlendFloatInterpolator* blend = NiDynamicCast<NiBlendFloatInterpolator>(&DAT_145c0a920, m_spInterpolator);
    if (blend) {
        const unsigned char index = blend->GetHighestWeightedIndex();
        if (index != DAT_142e1ee78)
            return static_cast<NiFloatInterpolator*>(blend->GetInterpolator(index));
    }
    return nullptr;
}
}   // namespace f4m_141c5e8d0

// @f4 0x141c5ea00
namespace f4m_141c5ea00 {
// src: reasoned name
struct TypeNode
{
    void* m_pName;      // 0x00
    TypeNode* m_pParent;  // 0x08
};

extern "C" TypeNode DAT_145c0b8d0;
extern "C" unsigned char DAT_142e1ee78;

// src: reasoned name
struct Slotted
{
    virtual void Slot00();
    virtual void Slot01();
    virtual TypeNode* GetType();  // slot 2
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0a();
    virtual void Slot0b();
    virtual void Slot0c();
    virtual void Slot0d();
    virtual void Slot0e();
    virtual void Slot0f();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1a();
    virtual void Slot1b();
    virtual void Slot1c();
    virtual void Slot1d();
    virtual void Slot1e();
    virtual void Slot1f();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2a();
    virtual void Slot2b();
    virtual void Slot2c();
    virtual void Slot2d();
    virtual void Slot2e();
    virtual void Slot2f();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void* Lookup();  // slot 58
};

// src: reasoned name
struct Table
{
    uint8_t m_auGap000[0x18];
    uint8_t m_bMode;    // 0x18 gap follows
    uint8_t m_bPad19;
    uint8_t m_bKind;    // 0x1a
    uint8_t m_bIndex;   // 0x1b
    uint8_t m_auGap01c[4];
    void* m_pEntries;   // 0x20
    void* m_pDefault;   // 0x28
};

// src: reasoned name
struct Owner
{
    uint8_t m_auGap000[0x60];
    Slotted* m_pTarget;  // 0x60
};

unsigned char FUN_141c2a710(void* table);

static bool DerivesFromTable(TypeNode* type)
{
    for (; type; type = type->m_pParent)
    {
        if (type == &DAT_145c0b8d0)
            return true;
    }
    return false;
}

static Table* AsTable(Slotted* object)
{
    bool isTable = DerivesFromTable(object->GetType());
    return isTable ? (Table*)object : nullptr;
}

// src: reasoned name
void* FUN_141c5ea00(Owner* self)
{
    void* result = self->m_pTarget->Lookup();
    if (result)
        return result;

    Slotted* target = self->m_pTarget;
    if (target)
    {
        Table* table = AsTable(target);
        if (table)
        {
            unsigned char key = FUN_141c2a710(table);
            if (key != DAT_142e1ee78)
            {
                if (table->m_bKind == 1 && key == table->m_bIndex)
                    return table->m_pDefault;
                return *(void**)((char*)table->m_pEntries + ((unsigned __int64)key << 5));
            }
        }
    }
    return nullptr;
}
}   // namespace f4m_141c5ea00

// @f4 0x141c5eb20
namespace f4m_141c5eb20 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bdb8;

class NiPSysEmitterCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterCtlr::GetRTTI() const
{
    return &DAT_145c0bdb8;
}
}   // namespace f4m_141c5eb20

// @f4 0x141c5eb30
namespace f4m_141c5eb30 {
float FUN_141c5eb30(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1a);
    if (!(value1 != 1)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1b);
        if (!(static_cast<uint8_t>(arg2) != value2)) {
            const float value3 = *reinterpret_cast<const float*>(arg1 + 0x34);
            return value3;
        }
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
        const float value4 = *reinterpret_cast<const float*>((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg2))) << 5) + value3 + 0x18);
        return value4;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const float value3 = *reinterpret_cast<const float*>((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg2))) << 5) + value2 + 0x18);
    return value3;
}
}   // namespace f4m_141c5eb30

// @f4 0x141c5eb90
namespace f4m_141c5eb90 {
// FUN_141c5eb90: returns the float at +0x194.
// src: reasoned (name unknown)
struct Object_141c5eb90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint32_t unk190;  // 190
    float    value;  // 194

    float FUN_141c5eb90();
};

float Object_141c5eb90::FUN_141c5eb90()
{
    return value;
}
}   // namespace f4m_141c5eb90

// @f4 0x141c5eba0
namespace f4m_141c5eba0 {
// FUN_141c5eba0: returns the float at +0x188.
// src: reasoned (name unknown)
struct Object_141c5eba0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    float    value;  // 188

    float FUN_141c5eba0();
};

float Object_141c5eba0::FUN_141c5eba0()
{
    return value;
}
}   // namespace f4m_141c5eba0

// @f4 0x141c5ebb0
namespace f4m_141c5ebb0 {
// FUN_141c5ebb0: returns the float at +0x18C.
// src: reasoned (name unknown)
struct Object_141c5ebb0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint32_t unk188;  // 188
    float    value;  // 18C

    float FUN_141c5ebb0();
};

float Object_141c5ebb0::FUN_141c5ebb0()
{
    return value;
}
}   // namespace f4m_141c5ebb0

// @f4 0x141c5ebc0
namespace f4m_141c5ebc0 {
extern unsigned short DAT_14384bbb0;

// Returns the global 16-bit setting value.
unsigned short FUN_141c5ebc0()
{
    return DAT_14384bbb0;
}
}   // namespace f4m_141c5ebc0

// @f4 0x141c5ebd0
namespace f4m_141c5ebd0 {
// FUN_141c5ebd0: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141c5ebd0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141c5ebd0 {
    uint64_t unk00;  // 00

    void FUN_141c5ebd0(Inner_141c5ebd0* a_object);
};

void Object_141c5ebd0::FUN_141c5ebd0(Inner_141c5ebd0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141c5ebd0

// @f4 0x141c5ebf0
namespace f4m_141c5ebf0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
    int m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142e201c8[];
extern unsigned char DAT_1438cc980[];
Object2* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*, int, int);
void* FUN_141b94ee0(Object2*);
void* FUN_141c33890(void*, void*, int, int);

void FUN_141c5ebf0(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    if (apArg4 != 0)
    {
        if (apArg1->m20 == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00, apArg3, apArg4);
            }
            Object2* result2 = (Object2*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x28, 0, 0));
            Object2* value5;
            if (result2 != 0)
            {
                FUN_141b94ee0(result2);
                result2->m10 = 0;
                result2->m0 = DAT_142e201c8;
                result2->m18 = 0;
                result2->m20 = 0;
                result2->m24 = 0;
                value5 = result2;
            }
            else
            {
                value5 = 0;
            }
            if ((void*)apArg1->m20 != (void*)value5)
            {
                Object3* value7 = apArg1->m20;
                if (value5 != 0)
                {
                    void* value6 = apArg1->m20;
                    _InterlockedIncrement((long*)&value5->m8);
                    value7 = (Object3*)value6;
                }
                apArg1->m20 = (Object3*)value5;
                if (value7 != 0)
                {
                    if (_InterlockedDecrement((long*)&value7->m8) == 0)
                    {
                        value7->vf1();
                    }
                }
            }
        }
        FUN_141c33890(apArg1->m20, apArg2, apArg4, apArg3);
        apArg1->m28 = 0;
        return;
    }
    if (apArg1->m20 != 0)
    {
        FUN_141c33890(apArg1->m20, 0, 0, 0);
    }
}
}   // namespace f4m_141c5ebf0

// @f4 0x141c5ed10
namespace f4m_141c5ed10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
    int m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c85658[];
extern unsigned char DAT_1438cc980[];
Object2* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*, int, int);
void* FUN_141b94ee0(Object2*);
void* FUN_141c1d5a0(void*, void*, int, int);

void FUN_141c5ed10(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    if (apArg3 != 0)
    {
        if (apArg1->m20 == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00, apArg3, apArg4);
            }
            Object2* result2 = (Object2*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x28, 0, 0));
            Object2* value5;
            if (result2 != 0)
            {
                FUN_141b94ee0(result2);
                result2->m10 = 0;
                result2->m0 = DAT_142c85658;
                result2->m18 = 0;
                result2->m20 = 0;
                result2->m24 = 0;
                value5 = result2;
            }
            else
            {
                value5 = 0;
            }
            if ((void*)apArg1->m20 != (void*)value5)
            {
                Object3* value7 = apArg1->m20;
                if (value5 != 0)
                {
                    void* value6 = apArg1->m20;
                    _InterlockedIncrement((long*)&value5->m8);
                    value7 = (Object3*)value6;
                }
                apArg1->m20 = (Object3*)value5;
                if (value7 != 0)
                {
                    long count0 = _InterlockedDecrement((long*)&value7->m8);
                    if (count0 == 0)
                    {
                        value7->vf1();
                    }
                }
            }
        }
        FUN_141c1d5a0(apArg1->m20, apArg2, apArg3, apArg4);
        apArg1->m28 = 0;
        return;
    }
    if (apArg1->m20 != 0)
    {
        FUN_141c1d5a0(apArg1->m20, 0, 0, 0);
    }
}
}   // namespace f4m_141c5ed10

// @f4 0x141c5eeb0
namespace f4m_141c5eeb0 {
// NiPSysGravityModifier::CreateClone (vtable slot 26): makes a new modifier on
// the game heap (memory context 0x3E), copies the base modifier members, then
// copies the gravity axis, decay, strength, force type, turbulence, scale and world-aligned flag.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct Point3_FUN_141c5eeb0
{
	float x;
	float y;
	float z;
};

struct NiObject;
struct NiCloningProcess;

struct NiPSysGravityModifier
{
	void* vtbl;
	char pad08[0x30];
	Point3_FUN_141c5eeb0 gravityAxis;  // +0x38
	float decay;                       // +0x44
	float strength;                    // +0x48
	uint32_t forceType;                // +0x4C
	float turbulence;                  // +0x50
	float scale;                       // +0x54
	bool worldAligned;                 // +0x58
};

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
NiPSysGravityModifier* FUN_141c602e0(void* memory);
void FUN_141c64e00(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_141c5eeb0
{
	explicit ContextSave_FUN_141c5eeb0(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

NiObject* FUN_141c5eeb0(NiPSysGravityModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c5eeb0 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysGravityModifier), 0, false);
	NiPSysGravityModifier* clone;
	if (memory)
		clone = FUN_141c602e0(memory);
	else
		clone = 0;
	FUN_141c64e00(self, clone, cloning);
	clone->gravityAxis = self->gravityAxis;
	clone->decay = self->decay;
	clone->strength = self->strength;
	clone->forceType = self->forceType;
	clone->turbulence = self->turbulence;
	clone->scale = self->scale;
	clone->worldAligned = self->worldAligned;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c5eeb0

// @f4 0x141c5efb0
namespace f4m_141c5efb0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned char u58;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned char u58;
};

void FUN_141c64e00();

void FUN_141c5efb0(Object* apThis, Arg1* apArg1)
{
	FUN_141c64e00();
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = apThis->u40;
	apArg1->u44 = apThis->u44;
	apArg1->u48 = apThis->u48;
	apArg1->u4c = apThis->u4c;
	apArg1->u50 = apThis->u50;
	apArg1->u54 = apThis->u54;
	unsigned char v0 = apThis->u58;
	apArg1->u58 = (unsigned char)v0;
}
}   // namespace f4m_141c5efb0
