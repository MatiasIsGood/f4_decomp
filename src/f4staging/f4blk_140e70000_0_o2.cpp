// src/f4staging/f4blk_140e70000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x140e700a0
namespace f4m_140e700a0 {
class BipedAnim;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer;
class TESBoundObject;
class TESObjectREFR;

// src: PC_PDB_2019 (TESForm::formType at +0x1a; FormType 0x2d = NPC_)
class TESForm
{
public:
    char unk00[0x1a];
    unsigned char formType;  // 1a
};

class TESNPC
{
public:
    void InitParts(TESObjectREFR* apRef, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped, bool abForce);
};

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESObjectREFR
{
public:
    virtual void VirtualSlot000();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;  // slot 162

    void InitDefaultWorn(bool abForce, bool abFirstPerson);

    char unk008[0xe0 - 0x8];
    TESForm* pObjectReference;  // e0  (data.objectReference)
};

class MiddleHighProcessData
{
public:
    char unk000[0x496];
    unsigned short usUpdateFlags;  // 496
};

class TESPackage : public TESForm
{
public:
    char unk1b[0x24 - 0x1b];
    unsigned char ePackType;  // 24
};

// src: PC_PDB_2019 (struct ActorPackage: lock, package, ..., the package flags copied from the base package)
struct ActorPackage
{
    BSSpinLock PackageLock;      // 00
    TESPackage* pPackage;        // 08
    char unk10[0x24 - 0x10];
    unsigned int uiPackageFlags;  // 24

    bool IsPackageFlagSet(unsigned int auiFlag) const { return (uiPackageFlags >> auiFlag) & 1; }
};

class Actor;

// src: PC_PDB_2019 (class AIProcess)
class AIProcess
{
public:
    void* pMiddleLow;                     // 00
    MiddleHighProcessData* pMiddleHigh;   // 08
    void* pHigh;                          // 10
    ActorPackage CurrentPackage;          // 18

    void AddToProcedureIndexRunning(Actor* apActor, int aiIndex);
    void ProcessRemoveWorn(Actor* apActor, bool abInterateIndex);
};

class Actor : public TESObjectREFR
{
public:
    char unk0e8[0x300 - 0xe8];
    AIProcess* pCurrentProcess;  // 300
};

enum
{
    FORM_TYPE_NPC = 0x2d,
    PACKAGE_TYPE_SLEEP = 4,
    PACKAGE_FLAG_KEEP_WORN = 21,
};

// src: PC_PDB_2019 0x140e700a0
void AIProcess::ProcessRemoveWorn(Actor* apActor, bool abInterateIndex)
{
    if (!apActor) {
        return;
    }
    TESForm* pBase = apActor->pObjectReference;
    if (!pBase || pBase->formType != FORM_TYPE_NPC) {
        return;
    }
    if (pMiddleHigh) {
        TESPackage* pPackage = CurrentPackage.pPackage;
        ActorPackage* pActorPackage = pPackage ? &CurrentPackage : 0;
        bool bForce = true;
        if (pPackage) {
            if (pPackage->ePackType == PACKAGE_TYPE_SLEEP) {
                bForce = false;
            } else if (pActorPackage && pActorPackage->IsPackageFlagSet(PACKAGE_FLAG_KEEP_WORN)) {
                bForce = false;
            }
        }
        apActor->InitDefaultWorn(bForce, true);
        MiddleHighProcessData* pData = apActor->pCurrentProcess->pMiddleHigh;
        if (pData) {
            pData->usUpdateFlags |= 1;
        }
    } else {
        ((TESNPC*)pBase)->InitParts(apActor, apActor->GetCurrentBiped(), true);
    }
    if (abInterateIndex) {
        AddToProcedureIndexRunning(apActor, 1);
    }
}
}   // namespace f4m_140e700a0

// @f4 0x140e701a0
namespace f4m_140e701a0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4A0(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1184]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e701a0

// @f4 0x140e701c0
namespace f4m_140e701c0 {
// Object holding a byte flag at offset 0x4a0.
struct FlagTarget {
    uint8_t pad[0x4a0];
    bool flag;
};

// Wrapper holding an optional target pointer at offset 8.
struct FlagTargetHolder {
    void* vtbl;
    FlagTarget* target;
};

// Sets the flag on the held target when there is one.
void FUN_140e701c0(FlagTargetHolder* holder, bool value)
{
    FlagTarget* target = holder->target;
    if (target)
        target->flag = value;
}
}   // namespace f4m_140e701c0

// @f4 0x140e70530
namespace f4m_140e70530 {
class AIProcess;
class TESAmmo;

// Which hand an equipped item is in.  src: modding community (CommonLibF4 BGSEquipIndex)
struct BGSEquipIndex {
    uint32_t index;
};

// A reference-counted object (Gamebryo): the count at 0x8, slot 1 deletes it.  src: Gamebryo NiRefObject
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

// A smart pointer to a reference-counted object.  src: Gamebryo NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }
    T* operator->() const { return object; }

    T* object;
};

// The data of an equipped weapon: its ammunition at 0x10.  src: modding community (CommonLibF4 EquippedWeaponData)
class EquippedWeaponData : public NiRefObject {
public:
    TESAmmo* ammo;
};

bool FUN_140e8d8b0(const AIProcess* process, BGSEquipIndex index, NiPointer<EquippedWeaponData>* data) throw();

// An actor's AI process.  src: modding community (CommonLibF4 AIProcess)
class AIProcess {
public:
    TESAmmo* GetCurrentAmmo(BGSEquipIndex index, void* unused) const;
};

// The ammunition loaded in the weapon in a hand, if there is one.  src: modding community (CommonLibF4 + Address Library)
TESAmmo* AIProcess::GetCurrentAmmo(BGSEquipIndex index, void* unused) const
{
    TESAmmo* ammo = 0;
    NiPointer<EquippedWeaponData> data;
    if (FUN_140e8d8b0(this, index, &data)) {
        ammo = data->ammo;
    }
    return ammo;
}
}   // namespace f4m_140e70530

// @f4 0x140e70580
namespace f4m_140e70580 {
class BGSEquipIndex {
public:
	unsigned int uiIndex;
};

// Reference-counted weapon data; the count is at +8 and the ammo count at +0x18.
class EquippedWeaponData {
public:
	virtual ~EquippedWeaponData();
	virtual void DeleteThis();
	volatile long refCount;
	unsigned int pad0c;
	unsigned long long pad10;
	unsigned int ammoCount;
};

template <class T>
class NiPointer {
public:
	T* ptr;
	NiPointer() : ptr(0) {}
	~NiPointer() throw()
	{
		if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
			ptr->DeleteThis();
	}
};

class AIProcess {
public:
	bool GetEquippedWeaponData(BGSEquipIndex aEquipIndex, NiPointer<EquippedWeaponData>& out) const throw();
	unsigned int GetCurrentAmmoCount(BGSEquipIndex aEquipIndex, int unused) const;
};

// src: PC_PDB_2019 0x140e70580
unsigned int AIProcess::GetCurrentAmmoCount(BGSEquipIndex aEquipIndex, int unused) const
{
	NiPointer<EquippedWeaponData> spequippedWeaponData;
	if (!GetEquippedWeaponData(aEquipIndex, spequippedWeaponData))
		return 0;
	return spequippedWeaponData.ptr->ammoCount;
}
}   // namespace f4m_140e70580

// @f4 0x140e70850
namespace f4m_140e70850 {
uint64_t FUN_140e8d8b0(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140e70850_3b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_140e70850(uint64_t arg1, uint64_t arg2, uint32_t arg3)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult231 = FUN_140e8d8b0(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value281 = outputValue1;
    if (!(static_cast<uint8_t>(callResult231) == 0)) {
        *reinterpret_cast<uint32_t*>(value281 + 0x18) = arg3;
    }
    if (value281 == 0) {
        return callResult231;
    } else {
        const uint32_t atomicValue451 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value281)->value));
        if (atomicValue451 != 0) {
            return callResult231;
        } else {
            const uint64_t value511 = outputValue1;
            const uint64_t value561 = *reinterpret_cast<const uint64_t*>(value511);
            const uint64_t callResult591 = reinterpret_cast<DispatchInterface140e70850_3b*>(value511)->Invoke();
            return callResult591;
        }
    }
}
}   // namespace f4m_140e70850

// @f4 0x140e70a60
namespace f4m_140e70a60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
};

struct Object2
{
    uint8_t pad0[0x220];
    void* m220;
};

struct Object3
{
    void* m0;
    void* m8;
    int m10;
    int m14;
    void* m18;
    uint8_t pad20[0x9];
    unsigned char m29;
    unsigned char m2a;
    unsigned char m2b;
    unsigned char m2c;
    uint8_t pad2d[0x3];
    Object5* m30;
    unsigned char m38;
};

struct Object4
{
    virtual void* vf0(int);
    int m8;
};

struct Object5
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30;
};

struct StackObj60
{
    uint8_t pad0[0x8];
    Object4* m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459d75c8;
void* FUN_1402f7b50(void*, void*, int);
void* FUN_140e1bcd0(void*, void*, void*, int, int, void*, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void FUN_140e70a60(Object* apArg1, void* apArg2)
{
    StackObj60 tmp;
    if (apArg1->m8 != 0 && apArg1->m8->m220 != 0)
    {
        Object2* value = apArg1->m8;
        Object3* cur = (Object3*)value->m220;
        while (cur != 0)
        {
            value->m220 = cur->m0;
            if (cur->m38 != 0)
            {
                FUN_1402f7b50(&tmp, cur->m8, 0);
                FUN_140e1bcd0(DAT_1459d75c8, apArg2, &tmp, cur->m10, cur->m14, cur->m18, 0, cur->m29, cur->m2a, cur->m2b, cur->m2c);
                if (tmp.m8 != 0)
                {
                    Object4* value5 = tmp.m8;
                    long count0 = _InterlockedDecrement((long*)&tmp.m8->m8);
                    if (count0 == 0)
                    {
                        value5->vf0(1);
                    }
                }
                if (cur->m30 != 0)
                {
                    Object5* value7 = cur->m30;
                    if (_InterlockedDecrement((long*)&cur->m30->m30) == 0)
                    {
                        value7->vf0(1);
                    }
                }
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, cur, 0);
            }
            cur = (Object3*)value->m220;
        }
    }
}
}   // namespace f4m_140e70a60

// @f4 0x140e70ba0
namespace f4m_140e70ba0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalQwordAt8Offset220(const uint64_t* const* fields) {
    const uint64_t* values = fields[1];
    if (values && values[68]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e70ba0

// @f4 0x140e70bc0
namespace f4m_140e70bc0 {
class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int* state);
void* FUN_141b0efd0(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class TESForm;

struct SavedContext {
    uint32_t value;
};

struct HandleKey {
    uint32_t id;
    uint32_t count;
    uint64_t handle;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t unk1a;
    uint8_t unk1b;
    uint8_t unk1c;
    uint8_t unk1d;

    HandleKey() : id(0xFFFFFFFF), count(1), handle(0), unk10(0), unk18(0), unk1a(1), unk1b(0), unk1c(0), unk1d(0) {}
};

struct QueuedNode {
    QueuedNode* next;
    TESForm* form;
    HandleKey key;
    void* unk30;
    uint8_t loaded;

    QueuedNode() : next(0), form(0), unk30(0), loaded(0) {}
    void FUN_140e85c20(void* target);
};

class QueueOwner;

struct Stand {
    void* unk00;
    QueueOwner* owner;

    void FUN_140e70bc0(void* target, uint8_t loaded, TESForm* form, const HandleKey& key);
};

// Queues a load request for the form unless an equal request (same loaded flag, form, id and handle) is already in
// the owner's list; the new node is appended at the tail.
void Stand::FUN_140e70bc0(void* target, uint8_t loaded, TESForm* form, const HandleKey& key)
{
    if (owner) {
        SavedContext saved = { DAT_146a8c9c0 };
        DAT_146a8c9c0 = 0x6e;
        QueuedNode** link = reinterpret_cast<QueuedNode**>(reinterpret_cast<uint8_t*>(owner) + 0x220);
        bool found = false;
        QueuedNode* node = *link;
        while (node && !found) {
            found = node->loaded == loaded && node->form == form && key.id == node->key.id && key.handle == node->key.handle;
            link = &node->next;
            node = *link;
        }
        if (!found) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(QueuedNode), 0, false);
            QueuedNode* created = memory ? new (memory) QueuedNode() : 0;
            created->form = form;
            created->loaded = loaded;
            created->key = key;
            created->FUN_140e85c20(target);
            *link = created;
        }
        DAT_146a8c9c0 = saved.value;
    }
}
}   // namespace f4m_140e70bc0

// @f4 0x140e70d50
namespace f4m_140e70d50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
};

struct Object2
{
    uint8_t pad0[0x220];
    unsigned char m220;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x1c];
    Object5* m30;
};

struct Object5
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    long m30;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145fff088;
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void* FUN_141ca35a0(void*, void*, int);

void FUN_140e70d50(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg1->m8 != 0)
    {
        Object3* list = (Object3*)&apArg1->m8->m220;
        Object4* cur = (Object4*)list->m0;
        bool found = false;
        while (cur != 0)
        {
            if (found)
            {
                break;
            }
            if ((void*)cur->m8 == apArg2 && apArg3 == cur->m10)
            {
                Object5* task = cur->m30;
                found = true;
                if (task != 0)
                {
                    FUN_141ca35a0(DAT_145fff088, task, 0);
                }
                list->m0 = cur->m0;
                Object5* task2 = cur->m30;
                if (task2 != 0)
                {
                    long count0 = _InterlockedDecrement(&task2->m30);
                    if (count0 == 0)
                    {
                        task2->vf0(1);
                    }
                }
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, cur, 0);
            }
            else
            {
                found = false;
                list = (Object3*)cur;
            }
            cur = (Object4*)list->m0;
        }
    }
}
}   // namespace f4m_140e70d50

// @f4 0x140e70e40
namespace f4m_140e70e40 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_145fff088;

void FUN_141b0f450(void* manager, int* state);
void FUN_141ca35a0(void* registry, void* object, int flag);

inline long AtomicDecrement(volatile long* v)
{
	long count = _InterlockedDecrement(v);
	return count;
}

class RefCounted_140e70e40
{
public:
	virtual void DeleteThis(int flag);
	char pad[0x28];
	volatile long refCount;         // 0x30 (object at 0x00)
};

struct Node_140e70e40
{
	Node_140e70e40* next;           // 0x00
	char pad08[0x28];
	void* tracked;                  // 0x30
};

struct Owner_140e70e40
{
	char pad00[0x220];
	Node_140e70e40* head;           // 0x220
};

class Holder_140e70e40
{
public:
	char pad00[8];
	Owner_140e70e40* owner;         // 0x08

	void FUN_140e70e40();
};

void Holder_140e70e40::FUN_140e70e40()
{
	Owner_140e70e40* o = owner;
	if (!o)
		return;
	Node_140e70e40* node = o->head;
	while (node) {
		if (node->tracked)
			FUN_141ca35a0(DAT_145fff088, node->tracked, 0);
		o->head = node->next;
		RefCounted_140e70e40* ref = (RefCounted_140e70e40*)node->tracked;
		if (ref && AtomicDecrement(&ref->refCount) == 0)
			ref->DeleteThis(1);
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		((MemoryManager*)&DAT_1438cc980)->Deallocate(node, false);
		node = o->head;
	}
}
}   // namespace f4m_140e70e40

// @f4 0x140e70ef0
namespace f4m_140e70ef0 {
struct Value_140e70ef0
{
    uint32_t value;
};

struct Target_140e70ef0
{
    char pad00[8];
    void* handle;           // 0x08
};

struct Source_140e70ef0
{
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void* GetThing();
};

void* FUN_1401e6c30(void* a, uint32_t b);
int FUN_141c93980(void* a, void* b, bool c, bool d);

struct Owner_140e70ef0
{
    int FUN_140e70ef0(Source_140e70ef0* source, Target_140e70ef0** target, Value_140e70ef0 value);
};

int Owner_140e70ef0::FUN_140e70ef0(Source_140e70ef0* source, Target_140e70ef0** target, Value_140e70ef0 value)
{
    void* thing = FUN_1401e6c30(source->GetThing(), value.value);
    if (*target)
        return FUN_141c93980((*target)->handle, thing, true, true);
    return 0;
}
}   // namespace f4m_140e70ef0

// @f4 0x140e70f50
namespace f4m_140e70f50 {
// src: reasoned layout from this function: the argument's object (its target at +8)
struct SmallTargetHolder {
    void* unk00;
    void* target;   // 08
};

// src: reasoned layout from this function: the object tested (a pointer at +8)
struct SmallTargetOwner {
    void* unk00;
    void* unk08;    // 08
};

extern uint8_t DAT_1458d4ee8;                                              // the key passed on
void* FUN_141c93980(void* target, const void* name, bool a, bool b);       // finds the named object under the target

// src: the function's name is not known. When +8 is set and the argument holds an object, returns FUN_141c93980 for that
// object's target with DAT_1458d4ee8; null otherwise.
void* FUN_140e70f50(SmallTargetOwner* owner, SmallTargetHolder** holder)
{
    if (owner->unk08 && *holder) {
        return FUN_141c93980((*holder)->target, &DAT_1458d4ee8, true, true);
    }
    return 0;
}
}   // namespace f4m_140e70f50

// @f4 0x140e70f80
namespace f4m_140e70f80 {
// src: reasoned layout from this function: the argument's object (its target at +8)
struct SmallTargetHolder {
    void* unk00;
    void* target;   // 08
};

// src: reasoned layout from this function: the object tested (a pointer at +8)
struct SmallTargetOwner {
    void* unk00;
    void* unk08;    // 08
};

extern uint8_t DAT_1458d4ee8;                                              // the key passed on
void* FUN_141c93980(void* target, const void* name, bool a, bool b);       // finds the named object under the target

// src: the function's name is not known. When +8 is set and the argument holds an object, returns FUN_141c93980 for that
// object's target with DAT_1458d4ee8; null otherwise.
void* FUN_140e70f80(SmallTargetOwner* owner, SmallTargetHolder** holder)
{
    if (owner->unk08 && *holder) {
        return FUN_141c93980((*holder)->target, &DAT_1458d4ee8, true, true);
    }
    return 0;
}
}   // namespace f4m_140e70f80

// @f4 0x140e70fb0
namespace f4m_140e70fb0 {
// src: reasoned layout from this function: the argument's object (its target at +8)
struct SmallTargetHolder {
    void* unk00;
    void* target;   // 08
};

// src: reasoned layout from this function: the object tested (a pointer at +8)
struct SmallTargetOwner {
    void* unk00;
    void* unk08;    // 08
};

extern uint8_t DAT_1458d4f00;                                              // the key passed on
void* FUN_141c93980(void* target, const void* name, bool a, bool b);       // finds the named object under the target

// src: the function's name is not known. When +8 is set and the argument holds an object, returns FUN_141c93980 for that
// object's target with DAT_1458d4f00; null otherwise.
void* FUN_140e70fb0(SmallTargetOwner* owner, SmallTargetHolder** holder)
{
    if (owner->unk08 && *holder) {
        return FUN_141c93980((*holder)->target, &DAT_1458d4f00, true, true);
    }
    return 0;
}
}   // namespace f4m_140e70fb0

// @f4 0x140e70fe0
namespace f4m_140e70fe0 {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class Actor;
class BSFixedString;
template <class Event> class DoNothingUnhandledPolicy
{
public:
    virtual ~DoNothingUnhandledPolicy();
};

struct BSIntrusiveRefCounted
{
    mutable volatile long refCount;

    long IncRefCount() const { return _InterlockedIncrement(&refCount); }
    long DecRefCount() const { return _InterlockedDecrement(&refCount); }
};

template <class Event, class Receiver, class Argument, template <class> class UnhandledPolicy>
class BSResponse : public BSIntrusiveRefCounted, public UnhandledPolicy<Event>
{
public:
    virtual ~BSResponse();
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* object) { object->IncRefCount(); }
    template <class T> static void Release(T* object)
    {
        if (object->DecRefCount() == 0)
            delete object;
    }
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* next = other.pointer;
        T* old = pointer;
        if (next != old) {
            if (next)
                Policy::Acquire(next);
            pointer = next;
            if (old)
                Policy::Release(old);
        }
        return *this;
    }
    operator bool() const { return pointer != 0; }
private:
    T* pointer;
};

typedef BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy> AnimationResponse;
typedef BSTSmartPointer<AnimationResponse, BSTSmartPointerIntrusiveRefCount> AnimationResponsePtr;

struct MiddleHighProcessData
{
    const AnimationResponsePtr& Response() const { return FieldAt<AnimationResponsePtr>(this, 0x100); }
};

struct MiddleLowProcessData;

class AIProcess
{
public:
    bool GetAnimationEventResponse(AnimationResponsePtr& response) const;
private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e70fe0
bool AIProcess::GetAnimationEventResponse(AnimationResponsePtr& response) const
{
    return pMiddleHigh && (response = pMiddleHigh->Response());
}
}   // namespace f4m_140e70fe0
