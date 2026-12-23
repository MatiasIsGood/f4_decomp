// src/f4staging/f4blk_1407e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1407ec250
namespace f4m_1407ec250 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ec250Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown1407ec250Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_1407ee2a0(Unknown1407ec250Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown1407ec250Array {
    Unknown1407ec250Entry* Data() const { return static_cast<Unknown1407ec250Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407ec250Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407ec250Entry));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            Unknown1407ec250Entry* slot = Data() + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407ec250Array DAT_145a57e98;
extern const char DAT_142d03314[];

// Adds the "Quest" entry to the list.
void FUN_1407ec250()
{
    DAT_145a57e98.Add(1, "Quest", DAT_142d03314);
}
}   // namespace f4m_1407ec250

// @f4 0x1407ec2d0
namespace f4m_1407ec2d0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407ec2d0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407ec2d0Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void FUN_1407ee2a0(Unknown1407ec2d0Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];
extern const char DAT_142d02ff0[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407ec2d0Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407ec2d0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407ec2d0Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407ec2d0Entry* slot = static_cast<Unknown1407ec2d0Entry*>(allocator.data) + index;
            if (slot) {
                FUN_1407ee2a0(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407ec2d0Array DAT_145a57e00;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void FUN_1407ec2d0()
{
    DAT_145a57e00.Add(0, "Victim", DAT_142d02fdc);
    DAT_145a57e00.Add(0, "Trespasser", DAT_142d02fe0);
    DAT_145a57e00.Add(2, "Location", DAT_142d02fec);
    DAT_145a57e00.Add(3, "Crime", DAT_142d02ff0);
}
}   // namespace f4m_1407ec2d0

// @f4 0x1407ec4e0
namespace f4m_1407ec4e0 {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};


Object* FUN_1407ec4e0(Object* apThis)
{
	apThis->u0 = 0xffffffffffffffff;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_1407ec4e0

// @f4 0x1407ec510
namespace f4m_1407ec510 {
struct Base {
  uint32_t first;
  uint32_t second;
};

struct Record : Base {
  uint8_t data[0x30];
};

Record *FUN_1407ec510(Record *output, const Record *input) {
  static_cast<Base *>(output)->first = static_cast<const Base *>(input)->first;
  static_cast<Base *>(output)->second =
      static_cast<const Base *>(input)->second;
  output->first = input->first;
  output->second = input->second;
  memcpy_s(output->data, sizeof(output->data), input->data,
           sizeof(input->data));
  return output;
}
}   // namespace f4m_1407ec510

// @f4 0x1407ec690
namespace f4m_1407ec690 {
uint64_t FUN_1407ec690(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value3;
    static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>((arg1 + 8)), static_cast<size_t>(0x30), reinterpret_cast<const void*>(arg2 + 0x8), static_cast<size_t>(0x30)));
    return arg1;
}
}   // namespace f4m_1407ec690

// @f4 0x1407ec6d0
namespace f4m_1407ec6d0 {
uint64_t FUN_1407ec6d0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg3)) * 8) + 0x8);
    *reinterpret_cast<uint32_t*>(arg2) = value1;
    return arg2;
}
}   // namespace f4m_1407ec6d0

// @f4 0x1407ec6f0
namespace f4m_1407ec6f0 {
// src: unknown; returns the entry at an index of a pointer table stored after an 8-byte header.
struct PointerTable_1407ec6f0
{
    uint64_t header;     // +0x00
    void*    entries[1]; // +0x08
};

void* FUN_1407ec6f0(PointerTable_1407ec6f0* table, uint32_t index)
{
    return table->entries[index];
}
}   // namespace f4m_1407ec6f0

// @f4 0x1407ec700
namespace f4m_1407ec700 {
// src: unknown; returns the entry at an index of a pointer table stored after an 8-byte header.
struct PointerTable_1407ec700
{
    uint64_t header;     // +0x00
    void*    entries[1]; // +0x08
};

void* FUN_1407ec700(PointerTable_1407ec700* table, uint32_t index)
{
    return table->entries[index];
}
}   // namespace f4m_1407ec700

// @f4 0x1407ec710
namespace f4m_1407ec710 {
struct Record_1407ec710
{
    unsigned int value;
    unsigned int unk04;
};
unsigned int FUN_1407ec710(const Record_1407ec710* values, unsigned int index)
{
    return values[static_cast<unsigned __int64>(index) + 1].value;
}
}   // namespace f4m_1407ec710

// @f4 0x1407ec720
namespace f4m_1407ec720 {
// src: unknown; returns the entry at an index of a pointer table stored after an 8-byte header.
struct PointerTable_1407ec720
{
    uint64_t header;     // +0x00
    void*    entries[1]; // +0x08
};

void* FUN_1407ec720(PointerTable_1407ec720* table, uint32_t index)
{
    return table->entries[index];
}
}   // namespace f4m_1407ec720

// @f4 0x1407ec730
namespace f4m_1407ec730 {
// src: unknown; returns the entry at an index of a pointer table stored after an 8-byte header.
struct PointerTable_1407ec730
{
    uint64_t header;     // +0x00
    void*    entries[1]; // +0x08
};

void* FUN_1407ec730(PointerTable_1407ec730* table, uint32_t index)
{
    return table->entries[index];
}
}   // namespace f4m_1407ec730

// @f4 0x1407ec740
namespace f4m_1407ec740 {
extern volatile long DAT_145a57f18; // the last id handed out

// Reasoned: an id assigned on first use.
struct FUN_1407ec740_Id
{
    int32_t FUN_1407ec740();
    int32_t value;
};

int32_t FUN_1407ec740_Id::FUN_1407ec740()
{
    if (value == -1)
        value = _InterlockedIncrement(&DAT_145a57f18);
    return value;
}
}   // namespace f4m_1407ec740

// @f4 0x1407ec760
namespace f4m_1407ec760 {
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

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ab60(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    FUN_14000ab60(handle, ref.m_pointer);
    return ref;
}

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


// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (BGSRegisteredStoryEvent); only the fields used here
class BGSRegisteredStoryEvent
{
public:
    // src: reasoned name (kind of value held by one event member: 0 reference handle, 1/2/4 form, 3 value)
    enum MEMBER_TYPE
    {
    };

    // src: reasoned name (one member slot description of the event)
    struct Member
    {
        MEMBER_TYPE eType;      // 00
        uint8_t pad04[0x18 - 0x04];
    };

    uint32_t uiUniqueID;                // 00
    BSTArray<Member>* pMembers;         // 08
};

class BGSStoryEventManager;

// src: symbol map (BSTSingletonImplicit<BGSStoryEventManager>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (BGSStoryEventManager)
class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    const BGSRegisteredStoryEvent* GetEventData(uint32_t index) const;
};

// src: PC_PDB_2019 (BGSStoryEvent)
class BGSStoryEvent
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiID;              // 00
    uint32_t uiIndex;           // 04
    uint64_t MemberArray[6];    // 08
};

// src: PC_PDB_2019 0x1407ec760
void BGSStoryEvent::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    const BGSRegisteredStoryEvent* event = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventData(uiIndex);
    apSaveGameBuffer->Write(uiID);
    uint32_t uiuniqueID = event->uiUniqueID;
    apSaveGameBuffer->Write(uiuniqueID);
    uint32_t uimemberCount = event->pMembers->size;
    apSaveGameBuffer->Write(uimemberCount);
    const uint32_t& count = uimemberCount;
    for (uint32_t i = 0; i < count; ++i) {
        BGSRegisteredStoryEvent::MEMBER_TYPE etype = (*event->pMembers)[i].eType;
        apSaveGameBuffer->SaveDataEndian(&etype, 4, 4, 0);
        switch (etype) {
        case 0: {
            ObjectRefHandle handle;
            handle.m_handle = (uint32_t)MemberArray[i];
            RefPointer ref = LookupRef(handle);
            apSaveGameBuffer->SaveFormID(ref.m_pointer, 0);
            if (ref.m_pointer)
                ref.m_pointer->DecRefHandle();
            break;
        }
        case 1:
            apSaveGameBuffer->SaveFormID((const TESForm*)MemberArray[i], 0);
            break;
        case 2:
            apSaveGameBuffer->SaveFormID((const TESForm*)MemberArray[i], 0);
            break;
        case 3: {
            uint32_t uivalue = (uint32_t)MemberArray[i];
            apSaveGameBuffer->Write(uivalue);
            break;
        }
        case 4:
            apSaveGameBuffer->SaveFormID((const TESForm*)MemberArray[i], 0);
            break;
        }
    }
}
}   // namespace f4m_1407ec760

// @f4 0x1407ec940
namespace f4m_1407ec940 {
class BGSLoadGameBuffer
{
public:
	void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
	bool LoadFormID(uint32_t& formID);
};

class TESForm
{
public:
	virtual ~TESForm();
	static TESForm* GetFormByNumericID(uint32_t formID);

	void* sourceFiles;
	uint32_t formFlags;
	uint32_t formID;
	uint16_t inGameFormFlags;
	uint8_t formType;
};

class BGSKeyword : public TESForm
{
};

class BGSLocation : public TESForm
{
};

class NiRefObject
{
public:
	virtual ~NiRefObject();

	uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
	uint32_t QRefCount() const { return refCount & 0x3FF; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

extern uint32_t DAT_1438cce04;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() { handle.handle = DAT_1438cce04; }

	Handle handle;
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface
{
public:
	static BSPointerHandle<T> CreateHandle(T* ptr);
	static BSPointerHandle<T> GetHandle(T* ptr)
	{
		if (ptr && ptr->QRefCount() == 0)
		{
			return BSPointerHandle<T>();
		}
		return CreateHandle(ptr);
	}
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

enum STORY_EVENT_MEMBER_TYPE
{
	SEM_REF = 0,
	SEM_FORM = 1,
	SEM_LOCATION = 2,
	SEM_VALUE = 3,
	SEM_KEYWORD = 4,
	SEM_NONE = 5
};

struct BGSStoryEventMember
{
	STORY_EVENT_MEMBER_TYPE type;
	uint32_t pad04;
	uint64_t data08;
	uint64_t data10;
};

class BGSRegisteredStoryEvent
{
public:
	uint32_t eventType;
	BSTArray<BGSStoryEventMember>* members;
};

template <class T>
class BSTSingletonImplicit
{
public:
	static T& QInstance();
};

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
	uint32_t GetEventIndex(uint32_t eventType) const;
	const BGSRegisteredStoryEvent* GetEventData(uint32_t index) const;
};

class BGSStoryEvent
{
public:
	void LoadGame(BGSLoadGameBuffer* buffer);

	uint32_t eventID;
	uint32_t eventIndex;
	uint64_t memberData[8];
};

// src: PC_PDB_2019 0x1407ec940
void BGSStoryEvent::LoadGame(BGSLoadGameBuffer* buffer)
{
	buffer->LoadDataEndian(&eventID, 4, 4);
	uint32_t eventType = 0;
	buffer->LoadDataEndian(&eventType, 4, 4);
	uint32_t index = BGSStoryEventManager::QInstance().GetEventIndex(eventType);
	eventIndex = index;
	const BGSRegisteredStoryEvent* registered = BGSStoryEventManager::QInstance().GetEventData(index);
	uint32_t memberCount = 0;
	buffer->LoadDataEndian(&memberCount, 4, 4);
	for (uint32_t i = 0; i < memberCount; ++i)
	{
		STORY_EVENT_MEMBER_TYPE memberType = SEM_NONE;
		buffer->LoadDataEndian(&memberType, 4, 4);
		switch (memberType)
		{
		case 0:
			{
				uint32_t formID = 0;
				buffer->LoadFormID(formID);
				TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(formID));
				BSPointerHandle<TESObjectREFR> handle = BSPointerHandleManagerInterface<TESObjectREFR>::GetHandle(ref);
				memberData[i] = handle.handle.handle;
			}
			break;
		case 1:
			{
				uint32_t formID = 0;
				buffer->LoadFormID(formID);
				memberData[i] = reinterpret_cast<uint64_t>(TESForm::GetFormByNumericID(formID));
			}
			break;
		case 2:
			{
				uint32_t formID = 0;
				buffer->LoadFormID(formID);
				memberData[i] = reinterpret_cast<uint64_t>(dynamic_cast<BGSLocation*>(TESForm::GetFormByNumericID(formID)));
			}
			break;
		case 3:
			{
				uint32_t value = 0;
				buffer->LoadDataEndian(&value, 4, 4);
				memberData[i] = value;
			}
			break;
		case 4:
			{
				uint32_t formID = 0;
				buffer->LoadFormID(formID);
				memberData[i] = reinterpret_cast<uint64_t>(dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(formID)));
			}
			break;
		}
		if (i >= registered->members->size || memberType != (*registered->members)[i].type)
		{
			memberData[i] = 0;
		}
	}
}
}   // namespace f4m_1407ec940

// @f4 0x1407ecb70
namespace f4m_1407ecb70 {
extern "C" void* FUN_14038ad70(void* self);
extern "C" void* FUN_1407ed350(void* self, uint32_t index);

struct Cls_1407ecb70 {
    uint32_t unk00;
    uint32_t unk04;
};

struct Entry_1407ecb70 {
    uint32_t unk00;
    uint8_t unk04[0x14];
};

struct Table_1407ecb70 {
    Entry_1407ecb70* data;
    uint8_t unk08[8];
    uint32_t count;
    uint32_t unk14;
};

extern "C" bool FUN_1407ecb70(Cls_1407ecb70* self, uint32_t index, uint32_t value)
{
    void* rax = FUN_14038ad70(self);
    Table_1407ecb70* table = static_cast<Table_1407ecb70*>(FUN_1407ed350(rax, self->unk04));
    if (table == nullptr || table->count < index) {
        return false;
    }
    return table->data[index].unk00 == value;
}
}   // namespace f4m_1407ecb70

// @f4 0x1407ecc10
namespace f4m_1407ecc10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407ecc10(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ecc10

// @f4 0x1407ecc90
namespace f4m_1407ecc90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407ecc90(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ecc90

// @f4 0x1407ecd20
namespace f4m_1407ecd20 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407ecd20 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407ecd20 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407ecd20* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1407ecd20* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1407ecd20(void* context, Entry1407ecd20** item)
{
    EntryManager1407ecd20* manager = DAT_1438ccfd0;
    Entry1407ecd20* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407ecd20

// @f4 0x1407ecd70
namespace f4m_1407ecd70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407ecd70(ManagedObject* const& object)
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
}   // namespace f4m_1407ecd70

// @f4 0x1407ecdf0
namespace f4m_1407ecdf0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407ecdf0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407ecdf0

// @f4 0x1407ece10
namespace f4m_1407ece10 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407ece10(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407ece10

// @f4 0x1407ecf10
namespace f4m_1407ecf10 {
// Initialises the sub-record.  src: reasoned name
extern "C" void FUN_140044040(void* aSub, void* a2, void* a3);

// The sub-record.  src: reasoned name
struct Sub
{
    void* m_p0;           // 0x00
    unsigned int m_u8;    // 0x08
};

// The object being constructed.  src: reasoned name
struct Self
{
    unsigned int m_u0;    // 0x00
    char pad004[0x04];
    void* m_p8;           // 0x08
    Sub m_sub;            // 0x10
    unsigned char m_b20;  // 0x20
};

// Initialises the object and its sub-record.
// src: reasoned name
Self* FUN_1407ecf10(Self* self, void* a2, unsigned int a3, void* a4, unsigned char a5)
{
    self->m_u0 = a3;
    self->m_p8 = a4;
    Sub* sub = &self->m_sub;
    sub->m_p0 = NULL;
    sub->m_u8 = 0;
    self->m_b20 = a5;
    FUN_140044040(sub, a2, 0);
    return self;
}
}   // namespace f4m_1407ecf10

// @f4 0x1407ecf50
namespace f4m_1407ecf50 {
extern const char DAT_142c4bb83[]; // ""

// Reasoned: the name at 0x10, or "".
struct FUN_1407ecf50_Object
{
    const char* FUN_1407ecf50() const;

    uint8_t     unk00[0x10];
    const char* name; // 0x10
};

const char* FUN_1407ecf50_Object::FUN_1407ecf50() const
{
    return name ? name : DAT_142c4bb83;
}
}   // namespace f4m_1407ecf50

// @f4 0x1407ecf70
namespace f4m_1407ecf70 {
struct Entry
{
    uint8_t unknown000[0x4];
    uint32_t value;
    uint8_t unknown008[0x10];
};

struct EntryArray
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Object
{
    uint8_t unknown000[0x8];
    EntryArray* array;
};

Entry* FUN_1407ecf70(Object* object, uint32_t value)
{
    EntryArray* array = object->array;
    if (array)
    {
        uint32_t count = array->count;
        uint32_t index = 0;
        if (count != 0)
        {
            Entry* entry = array->entries;
            do
            {
                if (entry->value == value)
                    return entry;
                ++index;
                ++entry;
            } while (index < count);
        }
    }
    return nullptr;
}
}   // namespace f4m_1407ecf70

// @f4 0x1407ecfb0
namespace f4m_1407ecfb0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The end mark of the event map.  src: reasoned (.data)
extern uint32_t DAT_1436cdad4;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

class BGSStoryEventManager;
// The one story event manager.  src: reasoned (.data)
extern BGSStoryEventManager* DAT_145a57f28;

// Keeps the story events and who listens to them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSStoryEventManager {
public:
    BGSStoryEventManager();

    BSTArray events;
    BSTHashMap<&DAT_1436cdad4> eventIndex;
    BSTArray registered;
    BSReadWriteLock lock;
};

// src: modding community (Buffout 4 PDB)
BGSStoryEventManager::BGSStoryEventManager()
{
    DAT_145a57f28 = this;
}
}   // namespace f4m_1407ecfb0
