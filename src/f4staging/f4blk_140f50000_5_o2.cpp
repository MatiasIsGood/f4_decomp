// src/f4staging/f4blk_140f50000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140f55150
namespace f4m_140f55150 {
class Actor;
class CombatController;
class TESObjectCELL;
class TESObjectREFR;

extern bool FUN_14089df50(CombatController const *self, Actor *apActor) throw();
extern bool FUN_140d719e0(Actor const *self) throw();
extern bool FUN_140d72600(Actor const *self) throw();
extern bool FUN_140d719a0(Actor const *self) throw();
extern float FUN_140410b80(TESObjectREFR const *self) throw();

struct RefMethods {
    void *pad[0x600 / 8];
    bool (*IsDead)(TESObjectREFR *, bool);
    void *pad608[(0x7f0 - 0x608) / 8];
    bool (*IsInCombat)(TESObjectREFR *);
};

class TESObjectREFR {
public:
    RefMethods *vtable;
    char pad08[0x10 - 8];
    unsigned int formFlags;
    char pad14[0x1a - 0x14];
    unsigned char formType;
    char pad1b[0xb8 - 0x1b];
    TESObjectCELL *parentCell;
    char padc0[0xd0 - 0xc0];
    float location[3];

    bool IsDead(bool abNotEssential) { return vtable->IsDead(this, abNotEssential); }
    bool IsInCombat() { return vtable->IsInCombat(this); }
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsDisabled() const { return (formFlags >> 11) & 1; }
    bool IsIgnored() const { return (formFlags >> 14) & 1; }
};

class Actor : public TESObjectREFR {
public:
    char pade0[0x2d0 - 0xe0];
    unsigned int niFlags;
    char pad2d4[0x328 - 0x2d4];
    CombatController *pCombatController;
    bool IsFlag30Set() const { return (niFlags >> 30) & 1; }
};

extern Actor *DAT_1459d6fd0;
extern TESObjectREFR *DAT_145ad46d0;

class FleePackage {
public:
    static bool EvaluateReferenceforGuardorFriend(TESObjectREFR *apRef, __int64 aiFilterData);
};

// src: PC_PDB_2019 0x140f55150
bool FleePackage::EvaluateReferenceforGuardorFriend(TESObjectREFR *apRef, __int64 aiFilterData)
{
    Actor *pFleeingActor = (Actor *)aiFilterData;
    if (!apRef || apRef->IsDead(false) || apRef->IsDeleted() || apRef->IsIgnored() || apRef->IsDisabled())
        return false;
    if (!pFleeingActor)
        return false;

    Actor *pActor = apRef->formType == 0x41 ? (Actor *)apRef : 0;
    bool bHostile = false;
    if (!pActor)
        return false;
    if (pActor->IsInCombat())
        bHostile = true;
    else if (pFleeingActor->IsInCombat()) {
        if (FUN_14089df50(pFleeingActor->pCombatController, pActor))
            bHostile = true;
    }

    if (pActor == pFleeingActor || pFleeingActor == DAT_1459d6fd0 || bHostile || pActor->IsDisabled()
        || pActor->IsDead(false) || pActor->IsDeleted() || !pActor->IsFlag30Set())
        return false;

    float fZ = pActor->location[2];
    if (FUN_140d719e0(pFleeingActor) && FUN_140d72600(pFleeingActor)) {
        if (FUN_140d719a0(pFleeingActor) && pActor->parentCell && !(FUN_140410b80(pActor) >= fZ))
            return false;
    } else if (pActor->parentCell && FUN_140410b80(pActor) > fZ)
        return false;
    DAT_145ad46d0 = pActor;
    return true;

}
}   // namespace f4m_140f55150

// @f4 0x140f55300
namespace f4m_140f55300 {
extern int DAT_1438cce04;
void FUN_14000a8a0(int* out);

struct Obj_140f55300 {
    char pad[0x28];
    uint32_t flags;
};

struct Holder_140f55300 {
    char pad[0xF0];
    int value;
    void FUN_140f55300(Obj_140f55300* obj);
};
void Holder_140f55300::FUN_140f55300(Obj_140f55300* obj) {
    int v;
    if (obj && (obj->flags & 0x3ff) == 0) {
        v = DAT_1438cce04;
    } else {
        FUN_14000a8a0(&v);
    }
    value = v;
}
}   // namespace f4m_140f55300

// @f4 0x140f55540
namespace f4m_140f55540 {
// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ab60(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct ObjectRefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline ObjectRefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    ObjectRefPointer ref;
    ref.m_pointer = 0;
    FUN_14000ab60(handle, ref.m_pointer);
    return ref;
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
    void SaveVariableSizedValue(uint32_t value);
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

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

// src: symbol map (BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>)
class ObjectRefHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ObjectRefHandle& operator[](uint32_t index) const { return static_cast<ObjectRefHandle*>(data)[index]; }
};

// src: PC_PDB_2019 (TESPackage)
class TESPackage : public TESForm
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad20[0xc8 - 0x20];
};

// src: PC_PDB_2019 (FleePackage)
class FleePackage : public TESPackage
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    // src: reasoned name (saves the form ID of the reference behind a handle)
    static void SaveRef(BGSSaveFormBuffer* buffer, const ObjectRefHandle& handle)
    {
        ObjectRefPointer ref = LookupRef(handle);
        buffer->SaveFormID(ref.m_pointer, 0);
        if (ref.m_pointer)
            ref.m_pointer->DecRefCount();
    }

    ObjectRefHandleArray AvoidRefsA;        // c8
    NiPoint3 pFleePoint;                    // e0
    float fFleeTimer;                       // ec
    ObjectRefHandle hTeleportDoor;          // f0
    ObjectRefHandle hRefFleeTo;             // f4
    bool bEvaluatePoint;                    // f8
    bool bCombatMode;                       // f9
    bool bFleeSucceeded;                    // fa
    bool bknowstarget;                      // fb
    bool busehorse;                         // fc
};

// src: PC_PDB_2019 0x140f55540
void FleePackage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESPackage::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bEvaluatePoint);
    apSaveGameBuffer->Write(bCombatMode);
    apSaveGameBuffer->Write(pFleePoint);
    apSaveGameBuffer->Write(fFleeTimer);
    apSaveGameBuffer->Write(bFleeSucceeded);
    apSaveGameBuffer->Write(bknowstarget);
    apSaveGameBuffer->Write(busehorse);
    SaveRef(apSaveGameBuffer, hTeleportDoor);
    SaveRef(apSaveGameBuffer, hRefFleeTo);
    const ObjectRefHandleArray* refs = &AvoidRefsA;
    const uint32_t count = refs ? AvoidRefsA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        SaveRef(apSaveGameBuffer, (*refs)[i]);
}
}   // namespace f4m_140f55540

// @f4 0x140f55820
namespace f4m_140f55820 {
// src: checked FO4 Buffer field serialization reference; target offsets, array resize and element loop independently recovered.
struct Buffer{void FUN_140d06e20(void*,unsigned,unsigned);void FUN_140009f10(unsigned*);unsigned FUN_140d06dc0();};struct Point{float x,y,z;};struct Array{unsigned* data;unsigned count,capacity;void FUN_140029ca0(unsigned);};
struct Object{void* unk00;void* unk08;void* unk10;void* unk18;void* unk20;void* unk28;void* unk30;void* unk38;void* unk40;void* unk48;void* unk50;void* unk58;void* unk60;void* unk68;void* unk70;void* unk78;void* unk80;void* unk88;void* unk90;void* unk98;void* unka0;void* unka8;void* unkb0;void* unkb8;void* unkc0;Array array;void* unkD8;Point fieldE0;unsigned fieldEC,fieldF0,fieldF4;unsigned char fieldF8,fieldF9,fieldFA,fieldFB,fieldFC;void FUN_14071dab0(Buffer*);void FUN_140f55820(Buffer*);};
void Object::FUN_140f55820(Buffer* buffer){FUN_14071dab0(buffer);buffer->FUN_140d06e20(&fieldF8,1,1);buffer->FUN_140d06e20(&fieldF9,1,1);buffer->FUN_140d06e20(&fieldE0,12,4);buffer->FUN_140d06e20(&fieldEC,4,4);buffer->FUN_140d06e20(&fieldFA,1,1);buffer->FUN_140d06e20(&fieldFB,1,1);buffer->FUN_140d06e20(&fieldFC,1,1);buffer->FUN_140009f10(&fieldF0);buffer->FUN_140009f10(&fieldF4);unsigned n=buffer->FUN_140d06dc0();array.FUN_140029ca0(n);for(unsigned i=0;i<n;++i)buffer->FUN_140009f10(&array.data[i]);}
}   // namespace f4m_140f55820

// @f4 0x140f55980
namespace f4m_140f55980 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f55980(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140f55980

// @f4 0x140f559b0
namespace f4m_140f559b0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f559b0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140f559b0

// @f4 0x140f55cc0
namespace f4m_140f55cc0 {
// Handle-counted base of a reference: the low ten bits of refCount count the strong references.
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR {
    virtual ~TESObjectREFR();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void UnkA7();
    virtual void UnkA8();
    virtual void UnkA9();
    virtual void UnkAA();
    virtual void UnkAB();
    virtual void UnkAC();
    virtual void UnkAD();
    virtual void UnkAE();
    virtual void UnkAF();
    virtual void UnkB0();
    virtual void UnkB1();
    virtual void UnkB2();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void UnkB7();
    virtual void UnkB8();
    virtual void UnkB9();
    virtual void UnkBA();
    virtual void UnkBB();
    virtual void UnkBC();
    virtual void UnkBD();
    virtual void UnkBE();
    virtual void UnkBF();
    virtual bool IsDead(bool notEssential);

    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    BSHandleRefObject handleRef;

    bool IsDeleted() const { return (flags >> 5) & 1; }
};

struct RefPointer {
    TESObjectREFR* object;
};

struct Timestamp {
    float seconds;
};

struct TrackedData {
    Timestamp GetLastSeen() const { return *reinterpret_cast<const Timestamp*>(reinterpret_cast<const uint8_t*>(this) + 0x44); }
};

struct ActorOwner {
    bool IsEnabled() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xf9) != 0; }
};

struct Tracker;

extern float DAT_145ac7a08;
void FUN_14000ac90(const uint32_t& handle, RefPointer& reference);
TrackedData* FUN_140daa340(Tracker* tracker, TESObjectREFR* actor, uint32_t kind);

struct StaleActorCheck {
    ActorOwner* owner;
    Tracker* tracker;
    const float* maxAge;

    int FUN_140f55cc0(const uint32_t& handle, bool& stale);
};

int StaleActorCheck::FUN_140f55cc0(const uint32_t& handle, bool& stale)
{
    RefPointer reference = {0};
    FUN_14000ac90(handle, reference);
    TESObjectREFR* ref = reference.object;
    stale = !ref || ref->IsDead(false) || ref->IsDeleted();
    if (!stale && owner->IsEnabled()) {
        TESObjectREFR* actor = ref->formType == 0x41 ? ref : 0;
        if (actor) {
            TrackedData* data = FUN_140daa340(tracker, actor, 3);
            if (data) {
                Timestamp lastSeen = data->GetLastSeen();
                stale = DAT_145ac7a08 - lastSeen.seconds > *maxAge;
            }
        } else {
            stale = true;
        }
    }
    if (ref)
        ref->handleRef.DecRefHandle();
    return 1;
}
}   // namespace f4m_140f55cc0

// @f4 0x140f55dc0
namespace f4m_140f55dc0 {
struct ReferenceRegistry {};
struct ObjectReference;

struct ReferenceManager
{
    uintptr_t managerState[64];
    ReferenceRegistry registry;
};

extern ReferenceManager* DAT_1438ccfd8;
void FUN_140006840(ReferenceRegistry* registry, ObjectReference* reference, uint32_t group);

struct ReferenceVisitor
{
    uint32_t group;

    bool FUN_140f55dc0(ObjectReference* const& entry) const;
};

bool ReferenceVisitor::FUN_140f55dc0(ObjectReference* const& entry) const
{
    if (entry)
        FUN_140006840(&DAT_1438ccfd8->registry, entry, group);
    return false;
}
}   // namespace f4m_140f55dc0

// @f4 0x140f55e40
namespace f4m_140f55e40 {
struct Item;

struct Registry {
    void FUN_140006a20(Item* item, uint32_t value);
};

struct Manager {
    uint64_t unk00;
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    Registry registry;
};

extern Manager* DAT_1438ccfd0;

// Visits items and records each one with the visitor's value.
struct RecordVisitor {
    bool FUN_140f55e40(Item** item);

    uint32_t value;
};

// Records the item, when there is one, with the visitor's value in the manager's registry; always returns false so
// the walk goes on.
bool RecordVisitor::FUN_140f55e40(Item** item)
{
    Item* current = *item;
    if (current) {
        DAT_1438ccfd0->registry.FUN_140006a20(current, value);
    }
    return false;
}
}   // namespace f4m_140f55e40

// @f4 0x140f55ed0
namespace f4m_140f55ed0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f55ed0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f55ed0

// @f4 0x140f55ef0
namespace f4m_140f55ef0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f55ef0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f55ef0

// @f4 0x140f55f40
namespace f4m_140f55f40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f55f40(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f55f40

// @f4 0x140f55f90
namespace f4m_140f55f90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f55f90(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f55f90
