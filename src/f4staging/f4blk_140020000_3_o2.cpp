// src/f4staging/f4blk_140020000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include <string.h>

// @f4 0x140023030
namespace f4m_140023030 {
struct Form;

struct FormEntry {
    uint32_t formId;
    Form* form;
    FormEntry* next;
};

struct FormTable {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FormEntry* endOfChain;
};

FormEntry* FUN_140023030(const FormTable* table, FormEntry* entries, uint32_t hash,
                        const uint32_t& formId)
{
    FormEntry* result = nullptr;
    if (entries) {
        const size_t bucket = static_cast<size_t>(table->capacity - 1) & hash;
        FormEntry* entry = entries + bucket;
        if (entry && entry->next) {
            const uint32_t wantedId = formId;
            do {
                if (entry->formId == wantedId) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->endOfChain);
        }
    }
    return result;
}
}   // namespace f4m_140023030

// @f4 0x140023090
namespace f4m_140023090 {
extern "C" bool FUN_14001e290(void* a, void* b, void* c);

struct Holder {
    void* pad;
    void* ptr;
};

bool FUN_140023090(Holder* self, void* arg2, void* arg3)
{
    void* local = arg3;
    void* p = self->ptr;
    if (p)
        return FUN_14001e290(p, arg2, &local);
    return false;
}
}   // namespace f4m_140023090

// @f4 0x1400230e0
namespace f4m_1400230e0 {
// Looks a 32-bit key up in a scatter table; when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint64_t value;
        Entry* next;
    };

    bool FUN_1400230e0(const uint32_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::FUN_1400230e0(const uint32_t& key, uint64_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1400230e0

// @f4 0x140023190
namespace f4m_140023190 {
struct LookupEntry
{
    uint32_t key;
    void* value;
    LookupEntry* next;
};

struct LookupTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t count;
    uint32_t freeIndex;
    const LookupEntry* end;
    void* allocator;
    const LookupEntry* entries;

    bool Find(const uint32_t& key, const LookupEntry*& result) const;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

__forceinline bool LookupTable::Find(const uint32_t& key, const LookupEntry*& result) const
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    result = 0;
    if (entries)
    {
        size_t index = size_t(capacity - 1) & hash;
        const LookupEntry* entry = entries + index;
        if (entry && entry->next)
        {
            uint32_t searchKey = key;
            do
            {
                if (entry->key == searchKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry && entry != end);
        }
    }
    return result != 0;
}

bool FUN_140023190(const LookupTable* table, const uint32_t& key, void*& value)
{
    const LookupEntry* entry;
    bool found = table->Find(key, entry);
    if (found)
    {
        value = entry->value;
    }
    return found;
}
}   // namespace f4m_140023190

// @f4 0x1400232b0
namespace f4m_1400232b0 {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    float x;
    float y;
    float z;
};

class BSNavmeshTriangle
{
public:
    uint16_t usVertex[3];       // 0x00
    char pad06[0x18 - 0x06];
};

class BSNavmesh
{
public:
    NiPoint3 GetCenter(uint16_t ausTriangle) const;

    virtual ~BSNavmesh();
    char pad10[0x10 - 0x08];
    NiPoint3* Vertices;                 // 0x10
    char pad18[0x28 - 0x18];
    BSNavmeshTriangle* Triangles;       // 0x28
};

extern const float DAT_142c4b19c;      // 1/3

// src: PC_PDB_2019 0x1400232b0
NiPoint3 BSNavmesh::GetCenter(uint16_t ausTriangle) const
{
    const BSNavmeshTriangle& tri = Triangles[ausTriangle];
    const NiPoint3& a = Vertices[tri.usVertex[0]];
    const NiPoint3& b = Vertices[tri.usVertex[1]];
    const NiPoint3& c = Vertices[tri.usVertex[2]];
    return NiPoint3((b.x + a.x + c.x) * DAT_142c4b19c, (b.y + a.y + c.y) * DAT_142c4b19c, (b.z + a.z + c.z) * DAT_142c4b19c);
}
}   // namespace f4m_1400232b0

// @f4 0x140023350
namespace f4m_140023350 {
extern uint32_t DAT_1458ceaf0;

void FUN_141b10470(uint32_t* value, const char* name, uint32_t flags, uint32_t reserved);

uint32_t FUN_140023350()
{
    if (DAT_1458ceaf0 == 0)
    {
        FUN_141b10470(&DAT_1458ceaf0, "MovementParameters", 0, 0);
    }
    return DAT_1458ceaf0;
}
}   // namespace f4m_140023350

// @f4 0x1400233e0
namespace f4m_1400233e0 {
extern "C" uint32_t DAT_1438cd030[][4];

uint32_t* FUN_Unknown(uint32_t* out, const void* object)
{
    *out = 0;
    if (object) {
        uint32_t flags = *reinterpret_cast<const uint32_t*>(
            static_cast<const uint8_t*>(object) + 0x28);
        const uint8_t shifted = static_cast<uint8_t>(flags >> 10);
        if (shifted & 1) {
            const uint32_t index = flags >> 11;
            *out = (DAT_1438cd030[index][0] & 0x03E00000u) | index;
        }
    }
    return out;
}
}   // namespace f4m_1400233e0

// @f4 0x140023420
namespace f4m_140023420 {
// FUN_140023420: float getter at offset 0x24.
// src: reasoned â€” movss getter shape.
struct Self140023420 {
    void* f00; void* f08; void* f10; void* f18;
    int   f20;
    float value;
};
float FUN_140023420(Self140023420* self) { return self->value; }
}   // namespace f4m_140023420

// @f4 0x140023430
namespace f4m_140023430 {
extern uint8_t DAT_145a02fc0[];

// Returns the address of a static object.
void* FUN_140023430()
{
    return DAT_145a02fc0;
}
}   // namespace f4m_140023430

// @f4 0x140023440
namespace f4m_140023440 {
struct Record_140023440
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_140023440(const Record_140023440* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140023440

// @f4 0x140023450
namespace f4m_140023450 {
struct Object_140023450
{
    uint8_t unk00[0x58];
    uint8_t value; // 0x58
};

// Returns the address of the member at offset 0x58.
uint8_t* FUN_140023450(Object_140023450* object)
{
    return &object->value;
}
}   // namespace f4m_140023450

// @f4 0x140023460
namespace f4m_140023460 {
struct Record_140023460
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};

unsigned char FUN_140023460(const Record_140023460* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 11);
    return static_cast<unsigned char>(bits & 1ULL);
}
}   // namespace f4m_140023460

// @f4 0x140023470
namespace f4m_140023470 {
class TESFileArray;
bool FUN_140023470(const TESForm* form)
{
    const uint8_t disabled = static_cast<uint8_t>(form->iFormFlags >> 11);
    const uint8_t deleted = static_cast<uint8_t>(form->iFormFlags >> 5);
    return (disabled & 1) || (deleted & 1);
}
}   // namespace f4m_140023470

// @f4 0x140023490
namespace f4m_140023490 {
// FUN_140023490: small accessor; the real name is unknown (Q9).
// The object stores an entries pointer at +0x90 and a 32-bit count/flag at +0xA0.
// The accessor yields the pointer only when that count/flag is non-zero.
struct EntryHolder {
    uint8_t preceding[0x90];   // +0x00: earlier fields, not used here
    void* entries;             // +0x90
    uint64_t gap;              // +0x98: intervening field
    uint32_t count;            // +0xA0
};

void* FUN_140023490(EntryHolder* self)
{
    if (self->count == 0)
        return nullptr;
    return self->entries;
}
}   // namespace f4m_140023490

// @f4 0x1400234b0
namespace f4m_1400234b0 {
// The object holding the bit field tested here.  src: reasoned name
struct FlagHolder {
    char pad000[0x43c];
    uint32_t bits;  // +0x43c
};

// Tells whether the given bit of the holder's field is set.  src: reasoned name
bool IsBitSet(FlagHolder* self, uint32_t bit)
{
    if (self->bits & (1u << bit))
        return true;

    return false;
}
}   // namespace f4m_1400234b0

// @f4 0x1400234c0
namespace f4m_1400234c0 {
// Object read by this accessor: the word of interest sits at 0x14.
struct Source14
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

uint32_t FUN_1400234c0(Source14* self)
{
    return self->unk14;
}
}   // namespace f4m_1400234c0

// @f4 0x1400234d0
namespace f4m_1400234d0 {
struct UnkObject {
    uint16_t unk00;
    uint16_t unk02;
};

unsigned int FUN_1400234d0(UnkObject* self) {
    return self->unk02;
}
}   // namespace f4m_1400234d0

// @f4 0x1400234e0
namespace f4m_1400234e0 {
extern "C" int DAT_1438cce04;
void FUN_1400229c0(void* self);

struct Arg {
    char pad[0x28];
    int flags;
};

int* FUN_1400234e0(int* out, Arg* arg)
{
    if (arg && (arg->flags & 0x3ff) == 0) {
        *out = DAT_1438cce04;
        return out;
    }
    FUN_1400229c0(out);
    return out;
}
}   // namespace f4m_1400234e0

// @f4 0x140023560
namespace f4m_140023560 {
// Pathing movement parameter block (RTTI: MovementParameters).
class MovementParameters {
public:
    virtual float FUN_140023560();

    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    float unk1C;
};

// Read-only accessor for the float stored at +0x1c.
float MovementParameters::FUN_140023560() {
    return unk1C;
}
}   // namespace f4m_140023560

// @f4 0x140023570
namespace f4m_140023570 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void FUN_140023570(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace f4m_140023570

// @f4 0x140023580
namespace f4m_140023580 {
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeFollowerInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>> and values RangeFollowerInfo*: the counts of a hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* FUN_140023580(BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntryKernel::FUN_140023580(BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* entries)
{
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140023580

// @f4 0x1400235e0
namespace f4m_1400235e0 {
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeLeaderInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>> and values RangeLeaderInfo*: the counts of a hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* FUN_1400235e0(BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntryKernel::FUN_1400235e0(BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* entries)
{
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1400235e0

// @f4 0x1400236c0
namespace f4m_1400236c0 {
// One 24-byte entry of a static table; its first byte is a flag.
struct TableEntry1400236c0 {
    uint8_t flag;
    uint8_t unk01[7];
    void* unk08;
    void* unk10;
};

extern TableEntry1400236c0 DAT_1436cc150[];

struct TableOwner1400236c0 {
    uint8_t FUN_1400236c0(uint32_t index);
};

// Returns the flag of a table entry.
uint8_t TableOwner1400236c0::FUN_1400236c0(uint32_t index)
{
    return DAT_1436cc150[index].flag;
}
}   // namespace f4m_1400236c0

// @f4 0x1400236e0
namespace f4m_1400236e0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void FUN_1400236e0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace f4m_1400236e0

// @f4 0x1400236f0
namespace f4m_1400236f0 {
// Object read by this accessor: the pointer it holds sits at 0.
struct Source00
{
    void* unk00;
};

void* FUN_1400236f0(Source00* self)
{
    return self->unk00;
}
}   // namespace f4m_1400236f0

// @f4 0x140023700
namespace f4m_140023700 {
// Object read by this accessor: the pointer it holds sits at 0.
struct RawHolder
{
    void* unk00;
};

void* FUN_140023700(RawHolder* self)
{
    return self->unk00;
}
}   // namespace f4m_140023700

// @f4 0x140023710
namespace f4m_140023710 {
// Object read by this accessor: the pointer it holds sits at 0.
struct PointerField
{
    void* unk00;
};

void* FUN_140023710(PointerField* self)
{
    return self->unk00;
}
}   // namespace f4m_140023710

// @f4 0x140023720
namespace f4m_140023720 {
struct Value
{
    uint32_t elements[3];
};

struct Source
{
    char prefix[16];
    Value value;
};

void FUN_140023720(const Source* source, Value* destination)
{
    *destination = source->value;
}
}   // namespace f4m_140023720

// @f4 0x140023740
namespace f4m_140023740 {
// src: PC_PDB_2019 0x140023740

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};

class TESForm
{
public:
	virtual void Unk_00();
	char pad08[0x18];	// 0x08
};

// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry DAT_1438cd030[];

// Owns the slot table DAT_1438cd030; the lookup is done in the interface below.
class HandleManager
{
};

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(Handle& aHandle, NiPointer<Actor>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &DAT_1438cd030[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<Actor*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace f4m_140023740

// @f4 0x140023870
namespace f4m_140023870 {
struct TESForm {
    virtual ~TESForm();
    uint8_t baseFormBytes[0x18];
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCountAndHandle;

    void IncRefCount() {
        _InterlockedIncrement(&refCountAndHandle);
    }

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&refCountAndHandle, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    uint32_t GetHandleEntryIndex() const {
        return static_cast<uint32_t>(refCountAndHandle) >> 11;
    }
};

struct TESObjectREFR : public TESForm, public BSHandleRefObject {};

struct HandleEntry {
    uint32_t flags;
    BSHandleRefObject* object;
};

extern "C" HandleEntry DAT_1438cd030[];

template <class T>
class NiPointer {
public:
    T* ptr;

    void Reset() {
        T* old = ptr;
        if (old) {
            ptr = nullptr;
            old->DecRefCount();
        }
    }

    NiPointer& operator=(T* rhs) {
        if (ptr != rhs) {
            T* old = ptr;
            if (rhs) {
                rhs->IncRefCount();
            }
            ptr = rhs;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
};

struct ObjectRefHandle {
    uint32_t value;

    // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer  // src: reasoned
    bool FUN_140023870(NiPointer<TESObjectREFR>& outRef) const;
};

bool ObjectRefHandle::FUN_140023870(NiPointer<TESObjectREFR>& outRef) const {
    uint32_t raw = value;
    if (raw != 0) {
        uint32_t index = raw & 0x1FFFFFu;
        uint32_t age = raw & 0x03E00000u;
        const HandleEntry& entry = DAT_1438cd030[index];
        outRef = static_cast<TESObjectREFR*>(entry.object);

        uint32_t flags = entry.flags;
        if ((flags & (1u << 26)) == 0 || (flags & 0x03E00000u) != age ||
            outRef.ptr->GetHandleEntryIndex() != index) {
            outRef.Reset();
        }
    } else {
        outRef = nullptr;
    }
    return outRef.ptr != nullptr;
}
}   // namespace f4m_140023870

// @f4 0x140023a30
namespace f4m_140023a30 {
extern int DAT_1458ceaf0;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140023a30()
{
    if (DAT_1458ceaf0 == 0)
    {
        FUN_141b10470(&DAT_1458ceaf0, "MovementParameters", 0, 0);
    }
    return DAT_1458ceaf0;
}
}   // namespace f4m_140023a30

// @f4 0x140023a70
namespace f4m_140023a70 {
// Static data object of the package data type check.
extern uint8_t DAT_145a02fc0[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataInt>, virtual slot 1)
struct BGSPackageDataTypeCheck140023a70 {
    void* FUN_140023a70();
};

// Returns the address of the static type data.
void* BGSPackageDataTypeCheck140023a70::FUN_140023a70()
{
    return DAT_145a02fc0;
}
}   // namespace f4m_140023a70

// @f4 0x140023a80
namespace f4m_140023a80 {
unsigned short FUN_140023a80(const unsigned short* values, unsigned int index)
{
    return values[index];
}
}   // namespace f4m_140023a80

// @f4 0x140023a90
namespace f4m_140023a90 {
// Private stand-in (Q5 debt): owner of triple-int records behind a header.
struct TriplesOwner {
    char pad0000[0x10];
    int (*records)[3];           // 0x10
};

// Addresses the record at the given index.
int* FUN_140023a90(TriplesOwner* self, unsigned short index)
{
    return &self->records[index][0];
}
}   // namespace f4m_140023a90

// @f4 0x140023aa0
namespace f4m_140023aa0 {
// Global pointer this accessor returns.
extern void* DAT_145aa4358;

// Returns the global pointer.
void* FUN_140023aa0()
{
    return DAT_145aa4358;
}
}   // namespace f4m_140023aa0

// @f4 0x140023ab0
namespace f4m_140023ab0 {
struct Setting;

struct SettingTreeEntry {
    const char *name;
    Setting *setting;
};

struct SettingTreeNode {
    SettingTreeEntry entries[4];
    SettingTreeNode *branches[5];
    unsigned count;

    void copy(unsigned dest, const SettingTreeNode *source, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(SettingTreeEntry) * amount;
            memcpy_s(entries + dest, bytes,
                     source->entries + first, bytes);
            bytes = sizeof(SettingTreeNode *) * amount;
            memcpy_s(branches + 1 + dest, bytes,
                     source->branches + 1 + first, bytes);
        }
    }
    void move(unsigned dest, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(SettingTreeEntry) * amount;
            memmove_s(entries + dest, bytes,
                     entries + first, bytes);
            bytes = sizeof(SettingTreeNode *) * amount;
            memmove_s(branches + 1 + dest, bytes,
                     branches + 1 + first, bytes);
        }
    }
};
struct SettingTree {
    SettingTreeNode *root;
    void *storage;
    SettingTreeNode *freeNodes;

    // src: REASONED, repairs an underfull child in the setting collection tree.
    void RestoreUnderflow(SettingTreeNode *parent, SettingTreeNode *node, unsigned &underflow, unsigned index);
};

void SettingTree::RestoreUnderflow(SettingTreeNode *parent, SettingTreeNode *node,
                                  unsigned &underflow, unsigned index) {
    if (index < parent->count) {
        SettingTreeNode *right = parent->branches[index + 1];
        unsigned transfer = (right->count - 1) / 2;
        node->copy(1, parent, index, 1);
        node->branches[2] = right->branches[0];
        if (transfer) {
            unsigned remain = right->count - transfer;
            if (transfer - 1) {
                memcpy_s(node->entries + 2, (transfer - 1) * sizeof(SettingTreeEntry),
                         right->entries, (transfer - 1) * sizeof(SettingTreeEntry));
                memcpy_s(node->branches + 3, (transfer - 1) * sizeof(SettingTreeNode *),
                         right->branches + 1, (transfer - 1) * sizeof(SettingTreeNode *));
            }
            parent->copy(index, right, transfer - 1, 1);
            right->branches[0] = parent->branches[index + 1];
            parent->branches[index + 1] = right;
            if (remain) {
                memmove_s(right->entries, remain * sizeof(SettingTreeEntry),
                         right->entries + transfer, remain * sizeof(SettingTreeEntry));
                memmove_s(right->branches + 1, remain * sizeof(SettingTreeNode *),
                         right->branches + 1 + transfer, remain * sizeof(SettingTreeNode *));
            }
            right->count = remain;
            node->count = transfer + 1;
            underflow = 0;
        } else {
            unsigned count = parent->count - 1;
            node->copy(2, right, 0, 2);
            right->branches[0] = freeNodes;
            right->count = 0;
            freeNodes = right;
            if (count - index) {
                memmove_s(parent->entries + index, (count - index) * sizeof(SettingTreeEntry),
                         parent->entries + index + 1, (count - index) * sizeof(SettingTreeEntry));
                memmove_s(parent->branches + 1 + index, (count - index) * sizeof(SettingTreeNode *),
                         parent->branches + 2 + index, (count - index) * sizeof(SettingTreeNode *));
            }
            parent->count = count;
            node->count = 4;
            underflow = count < 2;
        }
    } else {
        --index;
        SettingTreeNode *left = parent->branches[index];
        unsigned count = left->count;
        unsigned transfer = (count - 1) / 2;
        if (transfer) {
            unsigned remain = count - transfer;
            node->move(transfer, 0, 1);
            node->copy(transfer - 1, parent, index, 1);
            node->branches[transfer] = node->branches[0];
            unsigned firstMoved = remain + 1;
            if (transfer - 1) {
                memcpy_s(node->entries, (transfer - 1) * sizeof(SettingTreeEntry),
                         left->entries + firstMoved, (transfer - 1) * sizeof(SettingTreeEntry));
                memcpy_s(node->branches + 1, (transfer - 1) * sizeof(SettingTreeNode *),
                         left->branches + 1 + firstMoved, (transfer - 1) * sizeof(SettingTreeNode *));
            }
            parent->copy(index, left, remain, 1);
            node->branches[0] = parent->branches[index + 1];
            parent->branches[index + 1] = node;
            node->count = transfer + 1;
            left->count = remain;
            underflow = 0;
        } else {
            parent->branches[index + 1] = node->branches[0];
            left->copy(2, parent, index, 1);
            left->copy(3, node, 0, 1);
            node->branches[0] = freeNodes;
            node->count = 0;
            freeNodes = node;
            left->count = 4;
            unsigned parentCount = parent->count - 1;
            parent->count = parentCount;
            underflow = parentCount < 2;
        }
    }
}
}   // namespace f4m_140023ab0

// @f4 0x140023fe0
namespace f4m_140023fe0 {
extern "C" int FUN_141b107a0(int* out, int val, void* arg);

int FUN_140023fe0(void* a, int* p)
{
    int result;
    FUN_141b107a0(&result, *p, nullptr);
    return result;
}
}   // namespace f4m_140023fe0
