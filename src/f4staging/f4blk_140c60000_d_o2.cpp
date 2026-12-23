// src/f4staging/f4blk_140c60000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140c6d090
namespace f4m_140c6d090 {
class ActiveEffect;
class MagicItem;

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t unknown14;
    uint8_t traversalCount;

    class iterator
    {
    public:
        iterator(ActiveEffect** apEntry) : entry(apEntry) {}
        ActiveEffect*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        ActiveEffect** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data) + size);
    }
};

class AlchemyItem
{
public:
    struct Data
    {
        int32_t iCostOverride;
        uint32_t uiFlags;
        MagicItem* pAddictionItem;
    };

    uint8_t baseClasses[0x1a8];
    Data data;
};
class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ActiveEffectList* GetActiveEffectList();

    bool IsAddicted(AlchemyItem* apAddictedToPotion);
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
};

enum VisitResult { Stop, Continue };

// src: PC_PDB_2019 0x140c6d090
bool MagicTarget::IsAddicted(AlchemyItem* apAddictedToPotion)
{
    VisitResult result = Continue;
    if (apAddictedToPotion) {
        MagicItem* addiction = apAddictedToPotion->data.pAddictionItem;
        if (addiction) {
            ActiveEffectList* effects = GetActiveEffectList();
            if (effects) {
                ++effects->traversalCount;
                for (ActiveEffect* effect : *effects) {
                    if (effect && effect->pSpell == addiction) {
                        result = Stop;
                        break;
                    }
                }
                --effects->traversalCount;
            }
        }
    }
    return result == Stop;
}
}   // namespace f4m_140c6d090

// @f4 0x140c6d130
namespace f4m_140c6d130 {
// Reasoned: runs the operation only with both arguments present.
struct FUN_140c6d130_Owner
{
    void FUN_140c6db10(void* a, void* b);
    void FUN_140c6d130(void* a, void* b);
};

void FUN_140c6d130_Owner::FUN_140c6d130(void* a, void* b)
{
    if (a && b)
        FUN_140c6db10(a, b);
}
}   // namespace f4m_140c6d130

// @f4 0x140c6d150
namespace f4m_140c6d150 {
class ActiveEffect;
class MagicItem;
class EffectItem;

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t unknown14;
    uint8_t traversalCount;

    class iterator
    {
    public:
        iterator(ActiveEffect** apEntry) : entry(apEntry) {}
        ActiveEffect*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        ActiveEffect** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data) + size);
    }};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ActiveEffectList* GetActiveEffectList();

    ActiveEffect* FindEffect(MagicItem* apSpell, EffectItem* apEffectItem);
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
    EffectItem* pEffect;
};

// src: PC_PDB_2019 0x140c6d150
ActiveEffect* MagicTarget::FindEffect(MagicItem* apSpell, EffectItem* apEffectItem)
{
    ActiveEffect* found = nullptr;
    ActiveEffectList* effects = GetActiveEffectList();
    if (effects) {
        ++effects->traversalCount;
        for (ActiveEffect* effect : *effects) {
            if (effect && effect->pSpell == apSpell && effect->pEffect == apEffectItem) {
                found = effect;
                break;
            }
        }
        --effects->traversalCount;
    }
    return found;
}
}   // namespace f4m_140c6d150

// @f4 0x140c6d1f0
namespace f4m_140c6d1f0 {
struct Local8;
struct Localm28;
class Object;
struct Result0;

struct Local8
{
	unsigned __int64 u0;
};

struct Localm28
{
	void* p0;
	void* p8;
	void* p10;
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual Result0* V7();
};

struct Result0
{
	char pad00[0x18];
	unsigned char u18;
};

void FUN_140c6fca0(Result0*, void*);

unsigned __int64 FUN_140c6d1f0(Object* apThis, unsigned int auiArg1, unsigned char auiArg2)
{
	Localm28 kLocalm28;
	Local8 kLocal8;
	kLocal8.u0 = 0;
	kLocalm28.p0 = &auiArg1;
	kLocalm28.p8 = &auiArg2;
	kLocalm28.p10 = &kLocal8;
	Result0* r0 = apThis->V7();
	if (r0)
	{
	++r0->u18;
	FUN_140c6fca0(r0, &kLocalm28);
	--r0->u18;
	}
	return kLocal8.u0;
}
}   // namespace f4m_140c6d1f0

// @f4 0x140c6d260
namespace f4m_140c6d260 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c6d260(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[3](arg0);
    if (result2 != 0) {
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arg0 - 0xFC));
        return value6;
    }
    char* value3 = *reinterpret_cast<char**>(arg0);
    char* result4 = (*reinterpret_cast<char* (***)(char*)>(arg0))[2](arg0);
    uint32_t value5 = *reinterpret_cast<uint32_t*>((result4 + 0x14));
    return value5;
}
}   // namespace f4m_140c6d260

// @f4 0x140c6d2a0
namespace f4m_140c6d2a0 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
uint64_t FUN_140152c90();

uint64_t FUN_140c6d2a0(void)



{

  int64_t *value1;

  uint64_t value2;

  

  value1 = (int64_t *)FUN_140152c90();

  if (value1 != (int64_t *)0x0) {

    value1 = (int64_t *)(*reinterpret_cast<const StoredCallback1*>((*value1 + 0x198)))((uint64_t)(value1));

    if (value1 != (int64_t *)0x0) {

                    

                    

      value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 1000)))((uint64_t)(value1));

      return value2;

    }

  }

  return 0;

}
}   // namespace f4m_140c6d2a0

// @f4 0x140c6d2e0
namespace f4m_140c6d2e0 {
class MagicTarget;

// src: RTTI (slot 5 of MagicTarget's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c6d2e0(MagicTarget* object)
{
}
}   // namespace f4m_140c6d2e0

// @f4 0x140c6d370
namespace f4m_140c6d370 {
extern float DAT_142c48d60;

float FUN_140c6d370()
{
    return DAT_142c48d60;
}
}   // namespace f4m_140c6d370

// @f4 0x140c6d380
namespace f4m_140c6d380 {
void FUN_140c70010(char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c6d380(char* arg0, uint64_t arg1)
{
    uint64_t out1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    out1 = arg1;
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[7](arg0);
    if (result2 != 0) {
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) += 1;
        FUN_140c70010(result2, &out1);
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) -= 1;
    }
}
}   // namespace f4m_140c6d380

// @f4 0x140c6d3c0
namespace f4m_140c6d3c0 {
class MagicTarget;

// src: RTTI (slot 9 of MagicTarget's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c6d3c0(MagicTarget* object)
{
}
}   // namespace f4m_140c6d3c0

// @f4 0x140c6d3d0
namespace f4m_140c6d3d0 {
class MagicTarget;

// src: RTTI (slot 10 of MagicTarget's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c6d3d0(MagicTarget* object)
{
}
}   // namespace f4m_140c6d3d0

// @f4 0x140c6d3e0
namespace f4m_140c6d3e0 {
class MagicTarget;

// src: RTTI (slot 11 of MagicTarget's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c6d3e0(MagicTarget* object)
{
}
}   // namespace f4m_140c6d3e0

// @f4 0x140c6d3f0
namespace f4m_140c6d3f0 {
class MagicTarget;

bool FUN_140c6d3f0(const MagicTarget*)
{
    return false;
}
}   // namespace f4m_140c6d3f0

// @f4 0x140c6d400
namespace f4m_140c6d400 {
// MagicTarget::ResetEffectElapsedTime: restarts the first active effect of the spell (optionally from that caster and
// for that effect item); returns whether one was found.

class Actor;
class MagicItem;

class EffectItem
{
public:
    bool Compare(const EffectItem* apOther) const;
};

class ActiveEffect
{
public:
    bool IsCaster(const Actor* apCaster) const;

    MagicItem* QSpell() const { return *reinterpret_cast<MagicItem* const*>(reinterpret_cast<const char*>(this) + 0x48); }
    EffectItem* QEffect() const { return *reinterpret_cast<EffectItem* const*>(reinterpret_cast<const char*>(this) + 0x50); }
    float& QElapsedSeconds() { return *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x78); }
    unsigned int QFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x84); }
    bool QDispelled() const { return ((QFlags() >> 18) & 1) != 0; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
    struct iterator
    {
        T* p;
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& r) const { return p != r.p; }
    };
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
};

class ActiveEffectList
{
public:
    BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> DataA;   // 00
    unsigned char ucIterating;                                               // 18
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual ActiveEffectList* GetActiveEffectList();   // slot 7 (+0x38)

    bool ResetEffectElapsedTime(MagicItem* apSpell, Actor* apCaster, ActiveEffect* apActiveEffect);
};

// src: PC_PDB_2019 0x140c6d400
bool MagicTarget::ResetEffectElapsedTime(MagicItem* apSpell, Actor* apCaster, ActiveEffect* apActiveEffect)
{
    bool bResult = false;
    ActiveEffectList* pList = GetActiveEffectList();
    if (pList)
    {
        ++pList->ucIterating;
        typedef BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::iterator It;
        for (It it = pList->DataA.ibegin(), itEnd = pList->DataA.iend(); it != itEnd; ++it)
        {
            ActiveEffect* pEffect = it->get();
            if (pEffect && !pEffect->QDispelled() && pEffect->QSpell() == apSpell
                && (!apCaster || pEffect->IsCaster(apCaster))
                && (!apActiveEffect || !pEffect->QEffect()->Compare(apActiveEffect->QEffect())))
            {
                pEffect->QElapsedSeconds() = 0.0f;
                bResult = true;
                break;
            }
        }
        --pList->ucIterating;
    }
    return bResult;
}
}   // namespace f4m_140c6d400

// @f4 0x140c6da30
namespace f4m_140c6da30 {
extern "C" void* DAT_145ac64f0;
extern "C" void* FUN_140411410(void* self, void* out);
extern "C" void FUN_140d5ecb0(void* a, void* b, void* c);

struct Cls_140c6da30 {
    void** vtable;
};

extern "C" void FUN_140c6da30(Cls_140c6da30* self, void* arg)
{
    void* result = nullptr;
    bool ok = reinterpret_cast<bool(*)(Cls_140c6da30*)>(self->vtable[3])(self);
    if (ok) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) - 0x110;
        if (p != nullptr) {
            result = p;
        }
    }
    if (result == nullptr) {
        result = reinterpret_cast<void*(*)(Cls_140c6da30*)>(self->vtable[2])(self);
        if (result == nullptr) {
            return;
        }
    }
    uint8_t buf[8];
    void* global = DAT_145ac64f0;
    void* out = FUN_140411410(result, buf);
    FUN_140d5ecb0(global, out, arg);
}
}   // namespace f4m_140c6da30

// @f4 0x140c6daa0
namespace f4m_140c6daa0 {
extern "C" void* DAT_145ac64f0;
extern "C" void* FUN_140411410(void* self, void* out);
extern "C" void FUN_140d5ed80(void* a, void* b, void* c);

struct Cls_140c6da30 {
    void** vtable;
};

extern "C" void FUN_140c6daa0(Cls_140c6da30* self, void* arg)
{
    void* result = nullptr;
    bool ok = reinterpret_cast<bool(*)(Cls_140c6da30*)>(self->vtable[3])(self);
    if (ok) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) - 0x110;
        if (p != nullptr) {
            result = p;
        }
    }
    if (result == nullptr) {
        result = reinterpret_cast<void*(*)(Cls_140c6da30*)>(self->vtable[2])(self);
        if (result == nullptr) {
            return;
        }
    }
    uint8_t buf[8];
    void* global = DAT_145ac64f0;
    void* out = FUN_140411410(result, buf);
    FUN_140d5ed80(global, out, arg);
}
}   // namespace f4m_140c6daa0

// @f4 0x140c6db10
namespace f4m_140c6db10 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle.Handle) {}

	HANDLE Handle;
};

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();

	BSPointerHandle<TESObjectREFR> GetHandle();

	unsigned char pad08[0x110 - 8];
};

class Actor;
class ActiveEffect;

class MagicTarget
{
public:
	virtual ~MagicTarget();
	virtual bool AddTarget();
	virtual TESObjectREFR* GetTargetStatsObject();
	virtual bool MagicTargetIsActor() const;

	void QueueTransferEffect(ActiveEffect& arEffect, MagicTarget& arNewTarget);

	void* pPostUpdateDispelList;
	unsigned char ucFlags;
};

class Actor : public TESObjectREFR, public MagicTarget
{
};

class TaskQueueInterface
{
public:
	void QueueTransferActiveEffect(BSPointerHandle<TESObjectREFR> ahOldTarget, BSPointerHandle<TESObjectREFR> ahNewTarget, ActiveEffect& arEffect);
};

// The task queue singleton (no symbol yet).
extern TaskQueueInterface* g_145ac64f0;

// The reference a magic target belongs to: the actor itself, or the target's stats object.
inline TESObjectREFR* GetTargetReference(MagicTarget& arTarget)
{
	TESObjectREFR* ref = 0;
	if (arTarget.MagicTargetIsActor())
	{
		ref = static_cast<Actor*>(&arTarget);
	}
	if (!ref)
	{
		ref = arTarget.GetTargetStatsObject();
	}
	return ref;
}

// src: PC_PDB_2019 0x140c6db10
void MagicTarget::QueueTransferEffect(ActiveEffect& arEffect, MagicTarget& arNewTarget)
{
	TESObjectREFR* oldRef = GetTargetReference(*this);
	TESObjectREFR* newRef = GetTargetReference(arNewTarget);
	if (oldRef && newRef)
	{
		TaskQueueInterface* taskQueue = g_145ac64f0;
		taskQueue->QueueTransferActiveEffect(oldRef->GetHandle(), newRef->GetHandle(), arEffect);
	}
}
}   // namespace f4m_140c6db10

// @f4 0x140c6dbc0
namespace f4m_140c6dbc0 {
struct Target_140c6dbc0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void* unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50(void* arg);
};

struct Source_140c6dbc0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
};

struct Item_140c6dbc0
{
    uint8_t unk00[0x84];
    uint32_t flags;              
};

void FUN_140c6ad80(void* a, void* b);

void FUN_140c6dbc0(Target_140c6dbc0* target, Item_140c6dbc0* item, bool flag)
{
    if (item == 0)
        return;

    if (flag)
    {
        void* result = target->unk38();
        if (result != 0)
        {
            target->unk50(item);
            ((Source_140c6dbc0*)item)->unk18();
            FUN_140c6ad80(result, item);
        }
    }
    else
    {
        item->flags |= 0x80000000;
    }
}
}   // namespace f4m_140c6dbc0

// @f4 0x140c6dc70
namespace f4m_140c6dc70 {
class ActiveEffect;
class EffectItem;
uint32_t FUN_140c6dc70(uint8_t *self, uint8_t *a1);
class ActiveEffect {
public:
    void Dispel(bool);
};
class EffectItem {
public:
    bool Compare(EffectItem const *) const;
};

extern int DAT_1438cce04;

void FUN_140c6dd50(uint8_t *, uint8_t *, uint8_t, uint8_t *);
inline bool bit_18(uint32_t f) { return (f >> 18) & 1; }

uint32_t FUN_140c6dc70(uint8_t *self, uint8_t *a1)
{
    int64_t v1;
    bool v2;
    uint32_t home_10;

    v1 = *(int64_t *)a1;
    if (((((v1 != 0) && (!bit_18(*(uint32_t *)(v1 + 0x84)))) && (*(int64_t *)(v1 + 0x48) == *(int64_t *)self)) && ((*(int *)(self + 8) == DAT_1438cce04 || (*(int *)(v1 + 0x38) == *(int *)(self + 8))))) && ((*(int64_t *)(self + 0x10) == 0 || (*(int64_t *)(self + 0x10) == *(int64_t *)(v1 + 0x60))))) {
        if ((*(uint8_t **)(self + 0x18) != (uint8_t *)0x0) && (v2 = ((EffectItem *)(*(uint8_t **)(self + 0x18)))->Compare((EffectItem const *)(*(uint8_t **)(v1 + 0x50))), v2)) {
            return 1;
        }
        if ((*(int *)(self + 0x28) == 4) || (*(int *)(*(int64_t *)a1 + 0x90) == *(int *)(self + 0x28))) {
            if (((uint8_t)(*(uint8_t **)(self + 0x20))[0x10] & 1) != 0) {
                home_10 = *(uint32_t *)(self + 8);
                FUN_140c6dd50(*(uint8_t **)(self + 0x20),(uint8_t *)(*(uint64_t *)self),(uint8_t)(&home_10),a1);
                return 1;
            }
            ((ActiveEffect *)(*(uint8_t **)a1))->Dispel(true);
        }
    }
    return 1;
}
}   // namespace f4m_140c6dc70

// @f4 0x140c6dd50
namespace f4m_140c6dd50 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

struct NiRefObject {
    virtual ~NiRefObject();

    long refCount;
};

struct RefPointer {
    NiRefObject* object;

    RefPointer& operator=(const RefPointer& other)
    {
        NiRefObject* incoming = other.object;
        NiRefObject* old = object;
        if (incoming != old) {
            if (incoming)
                _InterlockedIncrement(&incoming->refCount);
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
};

struct PendingEntry {
    void* key;
    uint32_t value;
    RefPointer object;
    PendingEntry* next;
};

struct SavedContext {
    uint32_t value;
};

struct PendingList {
    void* unk00;
    PendingEntry* head;

    void FUN_140c6dd50(void* key, const uint32_t& value, const RefPointer& object);
};

void PendingList::FUN_140c6dd50(void* key, const uint32_t& value, const RefPointer& object)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x5c;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(sizeof(PendingEntry), 0, false);
    PendingEntry* entry;
    if (memory) {
        entry = static_cast<PendingEntry*>(memory);
        entry->key = 0;
        entry->value = 0;
        entry->object.object = 0;
        entry->next = 0;
    } else {
        entry = 0;
    }
    entry->key = key;
    entry->value = value;
    entry->object = object;
    PendingEntry* previous = head;
    head = entry;
    entry->next = previous;
    DAT_146a8c9c0 = saved.value;
}
}   // namespace f4m_140c6dd50

// @f4 0x140c6de60
namespace f4m_140c6de60 {
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void FUN_141b0f2e0(void* p, bool aligned);
    static __forceinline MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((char*)&DAT_1438cc980, (unsigned*)&DAT_1438cce00);
        return *(MemoryManager*)&DAT_1438cc980;
    }
protected:
    static void FUN_141b0f450(char* a, unsigned* b);
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& r) : uiHandle(r.uiHandle) {}
    unsigned int uiHandle;
};

class Actor;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& r) : H(r) {}
};

class MagicItem;

class ActiveEffect
{
public:
    virtual void DeleteThis(unsigned);
    volatile long refCount;
};

struct ActiveEffectPtr
{
    ActiveEffect* p;
    ~ActiveEffectPtr() { ActiveEffect* q = p; if (q && _InterlockedDecrement(&q->refCount) == 0) q->DeleteThis(1); }
};

class MagicTarget
{
public:
    struct SpellDispelData
    {
        const MagicItem* pSpell;
        BSPointerHandle<Actor> hCaster;
        ActiveEffectPtr spEffect;
        SpellDispelData* pNext;
        static __forceinline void operator delete(void* p) { MemoryManager::GetSingleton().FUN_141b0f2e0(p, false); }
    };
    virtual ~MagicTarget();
    bool FUN_140c6b4c0(const MagicItem* apSpell, BSPointerHandle<Actor> ahCaster, ActiveEffect* apEffect);
    void DispelQueuedSpells();

    SpellDispelData* pPostUpdateDispelList;
    unsigned char ucFlags;
};

// src: PC_PDB_2019 0x140c6de60
void MagicTarget::DispelQueuedSpells()
{
    while (pPostUpdateDispelList)
    {
        SpellDispelData* pData = pPostUpdateDispelList;
        pPostUpdateDispelList = pPostUpdateDispelList->pNext;
        if (pData)
        {
            FUN_140c6b4c0(pData->pSpell, pData->hCaster, pData->spEffect.p);
            delete pData;
        }
    }
}
}   // namespace f4m_140c6de60

// @f4 0x140c6df40
namespace f4m_140c6df40 {
class Actor;
class EffectSetting;

class TESObjectREFR
{
public:
    const char* GetBaseFullName() const;
};

class MagicTarget
{
public:
    struct AddTargetData;
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& data);
    virtual TESObjectREFR* GetTargetStatsObject();
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(void* source);
    virtual void LoadComponent(void* file);
    virtual void SaveComponent(void* file);
    virtual void InitItem();
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;
};

class TESForm
{
public:
    virtual ~TESForm();

private:
    const void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESObject : public TESForm {};
class BGSPreviewTransform : public BaseFormComponent { const void* transform; };
class BGSSoundTagComponent : public BaseFormComponent {};

class TESBoundObject : public TESObject
{
    int16_t bounds[6];
    struct TemplateItems : BaseFormComponent, BSTArrayHeapAllocator, BSTArrayBase {} templateItems;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTag;
};

class MagicItem : public TESBoundObject, public TESFullName {};

static_assert(sizeof(TESBoundObject) == 0x68, "TESBoundObject layout");

namespace ActiveEffectFactory {

struct CheckTargetArgs
{
    enum FailReason { kNoFailure, kRejected, kTargetTooPowerful };

    MagicTarget* pTarget;
    Actor* pCaster;
    float fMagnitude;
    EffectSetting* pEffectSetting;
    MagicItem* pSpell;
    bool bDualCast;
    FailReason eFailReason;
};

void ReportAddTargetFailure(const CheckTargetArgs& arArgs);
}

extern Actor* DAT_1459d6fd0;
extern const char* DAT_143732110;
int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

namespace SendHUDMessage {
void ShowHUDMessage(const char* text, const char* sound, bool showImmediately, bool allowDuplicate);
}

// src: PC_PDB_2019 0x140c6df40
void ActiveEffectFactory::ReportAddTargetFailure(const CheckTargetArgs& arArgs)
{
    if (arArgs.pCaster && arArgs.pCaster == DAT_1459d6fd0) {
        char msg[1024];
        msg[0] = '\0';
        if (arArgs.eFailReason != CheckTargetArgs::kTargetTooPowerful || !arArgs.pTarget)
            return;

        TESObjectREFR* target = arArgs.pTarget->GetTargetStatsObject();
        if (target && arArgs.pSpell && arArgs.pSpell->GetFullNameLength()) {
            const char* format = DAT_143732110;
            const char* spell = arArgs.pSpell->GetFullName();
            const char* name = target->GetBaseFullName();
            FormatTextBuffer(msg, sizeof(msg), format, name, spell);
        }
        if (msg[0])
            SendHUDMessage::ShowHUDMessage(msg, nullptr, true, true);
    }
}
}   // namespace f4m_140c6df40
