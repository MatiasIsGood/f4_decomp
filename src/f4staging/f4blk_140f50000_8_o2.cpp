// src/f4staging/f4blk_140f50000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"

// @f4 0x140f58640
namespace f4m_140f58640 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f58640(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f58640

// @f4 0x140f586c0
namespace f4m_140f586c0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f586c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f586c0

// @f4 0x140f58750
namespace f4m_140f58750 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f58750(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f58750

// @f4 0x140f58770
namespace f4m_140f58770 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f58770(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f58770

// @f4 0x140f587c0
namespace f4m_140f587c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f587c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f587c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f587c0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140f587c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f587c0(void* context, Entry140f587c0** item)
{
    EntryManager140f587c0* manager = DAT_1438ccfd0;
    Entry140f587c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f587c0

// @f4 0x140f58810
namespace f4m_140f58810 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f58810(ManagedObject* const& object)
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
}   // namespace f4m_140f58810

// @f4 0x140f58870
namespace f4m_140f58870 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PatrolActorPackageData;

void FUN_140f574f0(PatrolActorPackageData* object);  // PatrolActorPackageData's destructor

// src: RTTI (slot 0 of PatrolActorPackageData's vtable, .?AVPatrolActorPackageData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PatrolActorPackageData* object, unsigned int flags)
{
    FUN_140f574f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f58870

// @f4 0x140f588d0
namespace f4m_140f588d0 {
class PatrolActorPackageData;

unsigned int FUN_140f588d0(const PatrolActorPackageData*)
{
    return 0xdu;
}
}   // namespace f4m_140f588d0

// @f4 0x140f588e0
namespace f4m_140f588e0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140f588e0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140f588e0

// @f4 0x140f58900
namespace f4m_140f58900 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140f58900(void **item);
};

bool HolderStub::FUN_140f58900(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140f58900

// @f4 0x140f58940
namespace f4m_140f58940 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140f58940(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140f58940

// @f4 0x140f58950
namespace f4m_140f58950 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f58950(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f58950

// @f4 0x140f589a0
namespace f4m_140f589a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f589a0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f589a0

// @f4 0x140f589f0
namespace f4m_140f589f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
    uint8_t padc[0x1c];
    Object3* m28; // +0x28
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(void*);
};



void FUN_140f589f0(Object* apArg1)
{
    if (apArg1->m38 != 0)
    {
        if (apArg1->m38->m28 != 0)
        {
            apArg1->m38->m28->vf61(apArg1->m38);
        }
        if (apArg1->m38 != 0)
        {
            Object2* value = apArg1->m38;
            apArg1->m38 = 0;
            long count0 = _InterlockedDecrement((long*)&value->m8);
            if (count0 == 0)
            {
                value->vf1();
            }
        }
    }
    if (apArg1->m38 != 0)
    {
        Object2* value2 = apArg1->m38;
        if (_InterlockedDecrement((long*)&apArg1->m38->m8) == 0)
        {
            value2->vf1();
        }
    }
}
}   // namespace f4m_140f589f0

// @f4 0x140f58a60
namespace f4m_140f58a60 {
struct Object;
struct SpectatorThreatInfo;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    int m28;
    uint8_t pad2c[0x354];
    int m380;
};

struct SpectatorThreatInfo
{
    int m0;
    int m4;
    uint8_t pad8[0x2c];
    unsigned char m34;
    unsigned char m35;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern int DAT_1438cce04;
void* FUN_1400229c0(void*, Object*);
void* FUN_140023740(void*, void*);
void* FUN_1403f4c10(void*, unsigned char);
void* FUN_140f58b60(void*);

void FUN_140f58a60(SpectatorThreatInfo* apThis, Object* aSource)
{
    int tmp;
    void* tmp2;
    void* tmp3;
    int value2;
    if (aSource != 0 && (aSource->m28 & 0x3ff) == 0)
    {
        tmp = DAT_1438cce04;
        value2 = DAT_1438cce04;
    }
    else
    {
        FUN_1400229c0(&tmp, aSource);
        value2 = tmp;
    }
    apThis->m0 = value2;
    apThis->m4 = aSource->m380;
    tmp2 = 0;
    FUN_140023740(apThis, &tmp2);
    tmp3 = 0;
    FUN_140023740(&apThis->m4, &tmp3);
    apThis->m34 = (tmp2 != 0);
    apThis->m35 = (tmp3 != 0);
    Object3* value9 = (Object3*)tmp3;
    void* value10 = tmp2;
    if (tmp2 != 0)
    {
        void* value6 = tmp3;
        void* value7 = tmp2;
        FUN_1403f4c10(tmp2, 1);
        value9 = (Object3*)value6;
        value10 = value7;
    }
    if (value9 != 0)
    {
        FUN_1403f4c10(value9, 1);
    }
    FUN_140f58b60(apThis);
    Object5* value16 = (Object5*)value10;
    if (value9 != 0)
    {
        Object4* sub = (Object4*)&value9->m20;
        long result7 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result7 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value16 = (Object5*)tmp2;
    }
    int value20 = -1;
    if (value16 != 0)
    {
        Object6* sub2 = (Object6*)&value16->m20;
        long result9 = _InterlockedExchangeAdd((long*)&sub2->m8, -1) - 1;
        if ((result9 & 0x3ff) == 0)
        {
            sub2->vf1();
        }
        value20 = result9;
    }
}
}   // namespace f4m_140f58a60

// @f4 0x140f58b60
namespace f4m_140f58b60 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64() throw(); // Q14: nonthrowing call during reference cleanup.
class BSHandleRefObject : public NiRefObject {
public:
    void Release() {
        long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
        if (!(count & 1023)) DeleteThis();
    }
};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw(); // Q14: nonthrowing call during reference cleanup.
    long refCount;
};
class BGSObjectInstance {
public:
    TESForm *pObject;
    TBO_InstanceData *pInstanceData;
    BGSObjectInstance(TESForm *, TBO_InstanceData *) throw(); // Q14: nonthrowing call during reference cleanup.
    BGSObjectInstance &operator=(const BGSObjectInstance &) throw(); // Q14: nonthrowing call during reference cleanup.
    ~BGSObjectInstance() {
        TBO_InstanceData *data = pInstanceData;
        if (data && !_InterlockedDecrement(&data->refCount))
            delete data;
    }
};
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT() throw() : BGSObjectInstance(0,0) {}
};
enum COMBAT_WEAPON_TYPE : int;
class TESObjectWEAP : public TESForm {
public:
    struct InstanceData : TBO_InstanceData {};
    COMBAT_WEAPON_TYPE GetCombatWeaponType(const InstanceData *) const throw(); // Q14: nonthrowing call during reference cleanup.
};
class BGSEquipIndex { public: unsigned index; BGSEquipIndex(); };
class Actor : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xd0 - 0x30];
    NiPoint3 location;
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>&) const throw(); // Q14: nonthrowing call during reference cleanup.
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const throw(); // Q14: nonthrowing call during reference cleanup.
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(reinterpret_cast<long*>(&ptr->m_uiRefCount));
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(reinterpret_cast<long*>(&value->m_uiRefCount));
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        handle.value=0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
extern float DAT_14371b3f0, DAT_14371b3d8, DAT_14371b408, DAT_14371b420;
class SpectatorThreatInfo {
public:
    enum THREAT_LEVEL { None, Low, Medium, High };
    ActorHandle hSource, hTarget;
    THREAT_LEVEL eThreatLevel;
    unsigned __int64 iLastPerceivedTime;
    float fRadius;
    NiPoint3 LastKnownPosSource, LastKnownPosTarget;
    bool bHasSource,bHasTarget;
    NiPointer<class NiAVObject> spDebugGeometry;
    void Update() throw(); // Q14: nonthrowing call during reference cleanup.
};
// src: PC_PDB_2019 0x140f58b60
void SpectatorThreatInfo::Update() throw() {
    NiPointer<Actor> spsource;
    BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer(hSource,spsource);
    NiPointer<Actor> sptarget;
    BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer(hTarget,sptarget);
    BGSObjectInstanceT<TESObjectWEAP> weapon;
    if (spsource.ptr) {
        iLastPerceivedTime=GetTickCount64();
        LastKnownPosSource=spsource.ptr->location;
        weapon=spsource.ptr->GetCurrentWeapon(spsource.ptr->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>()));
    }
    if (sptarget.ptr) LastKnownPosTarget=sptarget.ptr->location;
    THREAT_LEVEL threat=None;
    if (weapon.pObject) {
        switch (static_cast<TESObjectWEAP*>(weapon.pObject)->GetCombatWeaponType(static_cast<TESObjectWEAP::InstanceData*>(weapon.pInstanceData))) {
        case 1: case 2: case 4: case 5: threat=Medium; fRadius=DAT_14371b3f0; break;
        case 0: threat=Low; fRadius=DAT_14371b3d8; break;
        case 3: threat=High; fRadius=DAT_14371b408; break;
        case 6: threat=High; fRadius=DAT_14371b420; break;
        }
    }
    eThreatLevel=eThreatLevel > threat ? eThreatLevel : threat;
}
}   // namespace f4m_140f58b60

// @f4 0x140f58d80
namespace f4m_140f58d80 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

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

class NiAVObject;

// src: symbol map (NiPointer<T>)
template <class T>
struct NiPointer
{
    T* m_pObject;
};

// src: PC_PDB_2019 (SpectatorThreatInfo)
class SpectatorThreatInfo
{
public:
    enum THREAT_LEVEL
    {
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveFormBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefCount();
    }

    ActorHandle hSource;                    // 00
    ActorHandle hTarget;                    // 04
    THREAT_LEVEL eThreatLevel;              // 08
    uint64_t iLastPerceivedTime;            // 10
    float fRadius;                          // 18
    NiPoint3 LastKnownPosSource;            // 1c
    NiPoint3 LastKnownPosTarget;            // 28
    bool bHasSource;                        // 34
    bool bHasTarget;                        // 35
    NiPointer<NiAVObject> spDebugGeometry;  // 38
};

// src: PC_PDB_2019 0x140f58d80
void SpectatorThreatInfo::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveDataEndian(&eThreatLevel, 4, 4, 0);
    const uint64_t elapsed = GetTickCount64() - iLastPerceivedTime;
    apSaveGameBuffer->Write(elapsed);
    apSaveGameBuffer->Write(fRadius);
    apSaveGameBuffer->Write(LastKnownPosSource);
    apSaveGameBuffer->Write(LastKnownPosTarget);
    apSaveGameBuffer->Write(bHasSource);
    apSaveGameBuffer->Write(bHasTarget);
    SaveActor(apSaveGameBuffer, hSource);
    SaveActor(apSaveGameBuffer, hTarget);
}
}   // namespace f4m_140f58d80

// @f4 0x140f58ff0
namespace f4m_140f58ff0 {
struct Object;
struct Local8;

struct Member4_Object
{
	char data[0x4];
};

struct Member8_Object
{
	char data[0x8];
};

struct Member18_Object
{
	char data[0x4];
};

struct Member1c_Object
{
	char data[0xc];
};

struct Member28_Object
{
	char data[0xc];
};

struct Member34_Object
{
	char data[0x1];
};

struct Member35_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x4];
	Member4_Object k4;
	Member8_Object k8;
	unsigned __int64 u10;
	Member18_Object k18;
	Member1c_Object k1c;
	Member28_Object k28;
	Member34_Object k34;
	Member35_Object k35;
};

struct Local8
{
	unsigned __int64 u0;
};

void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
void FUN_14001de60(unsigned __int64, void*);

void FUN_140f58ff0(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	FUN_140d06e20(auiArg1, &apThis->k8, 4, 4);
	kLocal8.u0 = 0;
	FUN_140d06e20(auiArg1, &kLocal8, 8, 8);
	unsigned __int64 r2 = GetTickCount64();
	apThis->u10 = r2 - kLocal8.u0;
	FUN_140d06e20(auiArg1, &apThis->k18, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->k1c, 0xc, 4);
	FUN_140d06e20(auiArg1, &apThis->k28, 0xc, 4);
	FUN_140d06e20(auiArg1, &apThis->k34, 1, 1);
	FUN_140d06e20(auiArg1, &apThis->k35, 1, 1);
	FUN_14001de60(auiArg1, apThis);
	FUN_14001de60(auiArg1, &apThis->k4);
}
}   // namespace f4m_140f58ff0
