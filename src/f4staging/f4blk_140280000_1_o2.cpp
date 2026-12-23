// src/f4staging/f4blk_140280000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <math.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x140281220
namespace f4m_140281220 {
// Does nothing (an empty override or callback).
void FUN_140281220()
{
}
}   // namespace f4m_140281220

// @f4 0x140281230
namespace f4m_140281230 {
class DispatchInterface140281230_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface140281230_27 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140281230_35 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140281230_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140281230_51 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140281230_5f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140281230_77 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t FUN_140281230(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    reinterpret_cast<DispatchInterface140281230_19*>(arg2)->Invoke(value2);
    const float value5 = *reinterpret_cast<const float*>(arg1 + 0x3c);
    reinterpret_cast<DispatchInterface140281230_27*>(arg2)->Invoke(value5);
    const float value8 = *reinterpret_cast<const float*>(arg1 + 0x40);
    reinterpret_cast<DispatchInterface140281230_35*>(arg2)->Invoke(value8);
    const float value11 = *reinterpret_cast<const float*>(arg1 + 0x44);
    reinterpret_cast<DispatchInterface140281230_43*>(arg2)->Invoke(value11);
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0x48);
    reinterpret_cast<DispatchInterface140281230_51*>(arg2)->Invoke(value14);
    const float value17 = *reinterpret_cast<const float*>(arg1 + 0x4c);
    reinterpret_cast<DispatchInterface140281230_5f*>(arg2)->Invoke(value17);
    const float value20 = *reinterpret_cast<const float*>(arg1 + 0x50);
    return reinterpret_cast<DispatchInterface140281230_77*>(arg2)->Invoke(value20);
}
}   // namespace f4m_140281230

// @f4 0x1402812c0
namespace f4m_1402812c0 {
// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool ReadUInt32(uint32_t& arValue);
};

// The key of the movement interface the handler switches.
class Unknown1402812c0InterfaceID;
extern const Unknown1402812c0InterfaceID DAT_1465946b8;

// A movement interface that can be turned on and off.
class Unknown1402812c0Interface {
public:
    virtual ~Unknown1402812c0Interface();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void SetEnabled(bool abEnabled);
};

// Where a movement agent registers with its controller.  src: RTTI (IMovementControllerRegisterInterface)
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual Unknown1402812c0Interface* QueryInterface(const Unknown1402812c0InterfaceID& arID);
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class IMovementState;
class TESObjectREFR;

// A part of a movement controller.  src: PC_PDB_2019 MovementAgent
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent();

    const IMovementState* pMovementState;
};

// The interface of a movement handler.  src: RTTI (IMovementHandlerAgent)
class IMovementHandlerAgent {
public:
    virtual ~IMovementHandlerAgent();
};

// A movement agent that handles movement.  src: PC_PDB_2019 MovementHandlerAgent
class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T>
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

// How each type is read from a pathing stream.  src: f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
namespace BSPathingStream {
    template <class T>
    struct Trait;

    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue) { return arStream.ReadFloat(arValue); }
    };

    template <>
    struct Trait<NiPoint3> {
        static bool Read(BSPathingStreamRead& arStream, NiPoint3& arValue)
        {
            Trait<float>::Read(arStream, arValue.x);
            Trait<float>::Read(arStream, arValue.y);
            return Trait<float>::Read(arStream, arValue.z);
        }
    };
}

// A movement handler driven by animation.  src: PC_PDB_2019 MovementHandlerAgentAnimationDriven
class MovementHandlerAgentAnimationDriven : public MovementHandlerAgent {
public:
    // src: PC_PDB_2019 MovementHandlerAgentAnimationDriven::StateData
    struct StateData {
        enum TRANSITION_STATE {
        };

        TRANSITION_STATE eTransitionState;
        NiPoint3 vLastDelta;
        NiPoint3 vLastRotationDelta;
        NiPoint3 vThisDelta;
        NiPoint3 vThisRotationDelta;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSPointerHandle<TESObjectREFR> hRefr;
};

// Reads the transition state and this frame's deltas; outside state 1 the switched interface is turned on again.
// src: PC_PDB_2019 0x1402812c0
void MovementHandlerAgentAnimationDriven::LoadGame(BSPathingStreamRead& arStream)
{
    uint32_t uiState;
    arStream.ReadUInt32(uiState);
    State.eTransitionState = static_cast<StateData::TRANSITION_STATE>(uiState);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.vThisDelta);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.vThisRotationDelta);
    if (State.eTransitionState != 1 && pRegisterInterface) {
        Unknown1402812c0Interface* pInterface = pRegisterInterface->QueryInterface(DAT_1465946b8);
        if (pInterface) {
            pInterface->SetEnabled(true);
        }
    }
}
}   // namespace f4m_1402812c0

// @f4 0x140281390
namespace f4m_140281390 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140281390(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140281390

// @f4 0x140281410
namespace f4m_140281410 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140281410(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140281410

// @f4 0x1402814a0
namespace f4m_1402814a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402814a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402814a0

// @f4 0x1402814f0
namespace f4m_1402814f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402814f0(ManagedObject* const& object)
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
}   // namespace f4m_1402814f0

// @f4 0x140281570
namespace f4m_140281570 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140281570(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140281570

// @f4 0x140281590
namespace f4m_140281590 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140281590(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140281590

// @f4 0x1402815d0
namespace f4m_1402815d0 {
// src: PC_PDB_2019 0x1402815d0
struct BSFixedString { void* data; ~BSFixedString(); };
struct Entry { BSFixedString key; void* value; void* extra; };
struct Table {
    uint8_t pad0[4];
    uint32_t count;
    uint32_t f8;
    uint32_t fc;
    uint8_t pad1[0x608];
    Entry* table;
};
void FUN_1402815d0(Table* self, void(__cdecl* cb)(BSFixedString const&, void* const&), bool freeMem) {
    Table* s = self;
    Entry* p = s->table;
    if (p) {
        uint32_t n = s->count;
        if (n) {
            do {
                --n;
                if (p->extra) { cb(p->key, p->value); p->extra = nullptr; p->key.~BSFixedString(); }
                p = (Entry*)((uint8_t*)p + 0x18);
            } while (n);
        }
        if (freeMem) { s->count = 0; s->table = nullptr; }
    } else { s->count = 0; }
    uint32_t c = s->count; s->f8 = c; s->fc = c;
}
}   // namespace f4m_1402815d0

// @f4 0x140281680
namespace f4m_140281680 {
struct VTable_140281680 {
    void* unk00;
    void (*func08)(void* self, void* out);
};

struct Object_140281680 {
    VTable_140281680* vtable;
};

extern "C" bool FUN_140281680(Object_140281680* self, uint8_t* out)
{
    self->vtable->func08(self, out);
    self->vtable->func08(self, out + 4);
    self->vtable->func08(self, out + 8);
    return true;
}
}   // namespace f4m_140281680

// @f4 0x1402816c0
namespace f4m_1402816c0 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source1402816c0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_1402816c0(Source1402816c0* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_1402816c0

// @f4 0x1402816e0
namespace f4m_1402816e0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1402816e0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1402816e0* m_next;     // 10

	ScatterEntry_1402816e0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1402816e0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1402821c0(ScatterEntry_1402816e0* a_entry, ScatterEntry_1402816e0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1402816e0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1402816e0* m_eolPtr;   // 10

	ScatterEntry_1402816e0* FUN_1402822f0(ScatterEntry_1402816e0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1402816e0* Find(ScatterEntry_1402816e0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1402816e0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1402816e0(ScatterEntry_1402816e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1402816e0::FUN_1402816e0(ScatterEntry_1402816e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1402816e0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1402816e0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1402816e0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1402816e0* freeEntry = FUN_1402822f0(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1402816e0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1402821c0(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1402816e0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1402816e0), entry, sizeof(ScatterEntry_1402816e0));
						prev->m_next = freeEntry;
						FUN_1402821c0(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1402816e0

// @f4 0x140281850
namespace f4m_140281850 {
extern "C" {
void FUN_141b10830(unsigned int* outIndex, void* key, unsigned int flags);
unsigned char FUN_1402816e0(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void FUN_140282630(void* self);
}

struct EntryOwner_140281850
{
    char pad_0[0x618];
    void* entryList_618;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_140281850(EntryOwner_140281850* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    FUN_141b10830(&slot, *item, 0);
    index = slot;
    result = FUN_1402816e0(self, self->entryList_618, index, item, arg3, arg4);
    while (result == 0)
    {
        FUN_140282630(self);
        result = FUN_1402816e0(self, self->entryList_618, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_140281850

// @f4 0x140281900
namespace f4m_140281900 {
struct FUN_140281900_Struct
{
    void** vtable;
};

typedef void (*FUN_140281900_VFunc)(void*, float);

extern "C" bool FUN_140281900(FUN_140281900_Struct* self, float* values)
{
    FUN_140281900_VFunc fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[0]);
    fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[1]);
    fn = reinterpret_cast<FUN_140281900_VFunc>(self->vtable[1]);
    fn(self, values[2]);
    return true;
}
}   // namespace f4m_140281900

// @f4 0x140281960
namespace f4m_140281960 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const DAT_142c69088;
// vtable of AutoRegisterCreator<MovementHandlerAgentAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const DAT_142c690a8;

class BSFixedString;

void* FUN_140282470();
void FUN_140282840(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<MovementHandlerAgentAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the MovementAgent
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_MovementHandlerAgentAnimationDriven(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c69088;
    const void* self = creator;
    FUN_140282840(static_cast<char*>(FUN_140282470()) + 8, key, &self);
    *creator = &DAT_142c690a8;
    return creator;
}
}   // namespace f4m_140281960

// @f4 0x1402819b0
namespace f4m_1402819b0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const DAT_142c69088;

class BSFixedString;

void* FUN_140282470();
void FUN_140282840(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): registers the creator under its key with the MovementAgent factory manager.
const void** AutoRegisterFactory_MovementHandlerAgentAnimationDriven(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c69088;
    const void* self = creator;
    FUN_140282840(static_cast<char*>(FUN_140282470()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1402819b0

// @f4 0x140281a00
namespace f4m_140281a00 {
// Vtables stored into the object during construction.
extern void* DAT_142c69088;
extern void* DAT_142c690c8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140282470(CreatorObject* object);
void FUN_140282840(void* subobject, void* manager, CreatorObject** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_140281a00(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_142c69088;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_142c690c8;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_140281a00

// @f4 0x140281b20
namespace f4m_140281b20 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_140281b20(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_140281b20

// @f4 0x140281b50
namespace f4m_140281b50 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_140281b50(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_140281b50(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_140281b50

// @f4 0x140281c10
namespace f4m_140281c10 {
// addr: 0x140281c10
// src: reasoned name

struct V3_140281c10
{
    float x;
    float y;
    float z;
};

struct S140281c10
{
    float ex;
    float ey;
    float ez;
    char pad0[4];
    float speed;
};

S140281c10* FUN_140281c10(S140281c10* self, int type, const V3_140281c10* v, float speed)
{
    self->speed = speed;
    switch (type)
    {
    case 0:
        self->ex = v->x;
        self->ey = v->y;
        self->ez = v->z;
        break;
    case 1:
        {
            __m128 vy = _mm_load_ss(&v->y);
            __m128 vx = _mm_load_ss(&v->x);
            __m128 q = _mm_sqrt_ps(_mm_add_ss(_mm_mul_ss(vx, vx), _mm_mul_ss(vy, vy)));
            self->ex = -atan2f(v->z, q.m128_f32[0]);
            self->ey = 0.0f;
            self->ez = atan2f(_mm_cvtss_f32(vx), _mm_cvtss_f32(vy));
        }
        break;
    }
    return self;
}
}   // namespace f4m_140281c10

// @f4 0x140281cb0
namespace f4m_140281cb0 {
struct Object;

struct Object
{
	unsigned int u0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
	float f24;
	float f28;
	float f2c;
	float f30;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

Object* FUN_140281cb0(Object* apThis)
{
	apThis->u0 = 0;
	apThis->f4 = DAT_145c08da0;
	apThis->f8 = DAT_145c08da4;
	apThis->fc = DAT_145c08da8;
	apThis->f10 = DAT_145c08da0;
	apThis->f14 = DAT_145c08da4;
	apThis->f18 = DAT_145c08da8;
	apThis->f1c = DAT_145c08da0;
	apThis->f20 = DAT_145c08da4;
	apThis->f24 = DAT_145c08da8;
	apThis->f28 = DAT_145c08da0;
	float v0 = DAT_145c08da4;
	apThis->f2c = v0;
	apThis->f30 = DAT_145c08da8;
	return apThis;
}
}   // namespace f4m_140281cb0

// @f4 0x140281d60
namespace f4m_140281d60 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<MovementAgent>).
struct IBSTCreator_MovementAgent {
    const void* const* vtable;
};

// vtable of IBSTCreator<MovementAgent> (src: RTTI .?AU?$IBSTCreator@VMovementAgent@@@@)
extern const void* const DAT_142c69048[];

// src: RTTI (constructor of IBSTCreator<MovementAgent> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_MovementAgent_140281d60(IBSTCreator_MovementAgent* object)
{
    object->vtable = DAT_142c69048;
}
}   // namespace f4m_140281d60

// @f4 0x140281d70
namespace f4m_140281d70 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<MovementAgent>).
struct IBSTCreator_MovementAgent {
    const void* const* vtable;
};

// vtable of IBSTCreator<MovementAgent> (src: RTTI .?AU?$IBSTCreator@VMovementAgent@@@@)
extern const void* const DAT_142c69048[];

// src: RTTI (constructor of IBSTCreator<MovementAgent> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_MovementAgent_140281d70(IBSTCreator_MovementAgent* object)
{
    object->vtable = DAT_142c69048;
}
}   // namespace f4m_140281d70

// @f4 0x140281d80
namespace f4m_140281d80 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<MovementAgent>).
struct IBSTCreator_MovementAgent {
    const void* const* vtable;
};

// vtable of IBSTCreator<MovementAgent> (src: RTTI .?AU?$IBSTCreator@VMovementAgent@@@@)
extern const void* const DAT_142c69048[];

// src: RTTI (constructor of IBSTCreator<MovementAgent> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_MovementAgent_140281d80(IBSTCreator_MovementAgent* object)
{
    object->vtable = DAT_142c69048;
}
}   // namespace f4m_140281d80

// @f4 0x140281d90
namespace f4m_140281d90 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<MovementAgent>).
struct IBSTCreator_MovementAgent {
    const void* const* vtable;
};

// vtable of IBSTCreator<MovementAgent> (src: RTTI .?AU?$IBSTCreator@VMovementAgent@@@@)
extern const void* const DAT_142c69048[];

// src: RTTI (constructor of IBSTCreator<MovementAgent> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_MovementAgent_140281d90(IBSTCreator_MovementAgent* object)
{
    object->vtable = DAT_142c69048;
}
}   // namespace f4m_140281d90

// @f4 0x140281da0
namespace f4m_140281da0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140281de0(void*);

void FUN_140281da0(Object* apArg1)
{
    FUN_140281de0(&apArg1->m8);
}
}   // namespace f4m_140281da0

// @f4 0x140281db0
namespace f4m_140281db0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140281de0(void*);

void FUN_140281db0(Object* apArg1)
{
    FUN_140281de0(&apArg1->m8);
}
}   // namespace f4m_140281db0

// @f4 0x140281dc0
namespace f4m_140281dc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140281de0(void*);

void FUN_140281dc0(Object* apArg1)
{
    FUN_140281de0(&apArg1->m8);
}
}   // namespace f4m_140281dc0

// @f4 0x140281dd0
namespace f4m_140281dd0 {
void FUN_140281de0();

void FUN_140281dd0(void)
{
    FUN_140281de0();
    return;
}
}   // namespace f4m_140281dd0

// @f4 0x140281de0
namespace f4m_140281de0 {
struct BSFixedString {
    ~BSFixedString();
};

struct ScatterEntry140281de0 {
    BSFixedString key;
    uint64_t val;
    ScatterEntry140281de0* next;
};

void FUN_140282440(ScatterEntry140281de0* a_entry, uint64_t* a_val);

struct Pad64 {
    uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
};

struct Pad512 {
    Pad64 b0, b1, b2, b3, b4, b5, b6, b7;
};

struct ScatterTable140281de0 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0c;
    Pad512 p10;
    Pad512 p210;
    Pad512 p410;
    uint64_t p610;
    ScatterEntry140281de0* entries;

    void FUN_140281de0();
};

void ScatterTable140281de0::FUN_140281de0() {
    ScatterEntry140281de0* cur = entries;
    if (cur != nullptr) {
        uint32_t n = capacity;
        while (n != 0) {
            --n;
            if (cur->next != nullptr) {
                FUN_140282440(cur, &cur->val);
                cur->next = nullptr;
                cur->key.~BSFixedString();
            }
            ++cur;
        }
        capacity = 0;
        freeCount = 0;
        entries = nullptr;
        unk0c = 0;
    } else {
        capacity = 0;
        freeCount = 0;
        unk0c = 0;
    }
}
}   // namespace f4m_140281de0

// @f4 0x140281f20
namespace f4m_140281f20 {
struct MovementHandlerAgentAnimationDrivenPrimaryBase_140281f20 {
    virtual ~MovementHandlerAgentAnimationDrivenPrimaryBase_140281f20();
    char pad[0x10];
};

struct MovementHandlerAgentAnimationDrivenSecondaryBase_140281f20 {
    virtual ~MovementHandlerAgentAnimationDrivenSecondaryBase_140281f20();
};

class MovementHandlerAgentAnimationDriven : public MovementHandlerAgentAnimationDrivenPrimaryBase_140281f20, public MovementHandlerAgentAnimationDrivenSecondaryBase_140281f20 {
public:
    // src: RTTI 0x140281f20
    virtual ~MovementHandlerAgentAnimationDriven();
};


template <class T>
void InstantiateVtable_140281f20() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140281f20<MovementHandlerAgentAnimationDriven>();
}   // namespace f4m_140281f20

// @f4 0x140281f30
namespace f4m_140281f30 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementHandlerAgentAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentAnimationDriven_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140281f30

// @f4 0x140281f80
namespace f4m_140281f80 {
class MovementAgent;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterFactory_BSTDerivedCreator_MovementHandlerAgentAnimationDriven_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140281f80

// @f4 0x140281fd0
namespace f4m_140281fd0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69048;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140281fd0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69048;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140281fd0
