// src/f4staging/f4blk_140470000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"

// @f4 0x14047c3f0
namespace f4m_14047c3f0 {
struct Object;
int FUN_14047c410(Object* object, int start, bool flag);

// True when the search finds something.
bool FUN_14047c3f0(Object* object, bool flag)
{
    return FUN_14047c410(object, 0, flag) != -1;
}
}   // namespace f4m_14047c3f0

// @f4 0x14047c780
namespace f4m_14047c780 {
extern "C" void FUN_141b10930(void* self);
extern "C" void FUN_140484e60(void* self, void* arg);
extern "C" void FUN_141b10bf0(void* self);

struct Cls_14047c780 {
    uint8_t unk00[0xe0];
    void* unk_e0;
    uint8_t unk_e8[0x18];
    void* unk_100;
};

struct Arg_14047c780 {
    void* ptr;
    uint8_t flag;
};

extern "C" uint8_t FUN_14047c780(Cls_14047c780* self)
{
    void* rbx = static_cast<uint8_t*>(self->unk_100) + 0x20;
    FUN_141b10930(rbx);
    void* rcx = self->unk_e0;
    uint8_t dil = 0;
    if (rcx != nullptr) {
        uint8_t al = *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(rcx) + 0x1a);
        if (al == 0x2a || al == 0x37) {
            Arg_14047c780 arg;
            arg.ptr = self;
            arg.flag = 1;
            FUN_140484e60(rcx, &arg);
            dil = arg.flag;
        }
    }
    if (rbx != nullptr) {
        FUN_141b10bf0(rbx);
    }
    return dil;
}
}   // namespace f4m_14047c780

// @f4 0x14047c800
namespace f4m_14047c800 {
// addr: 0x14047c800
// src: public symbol name, PC_PDB_2019 0x14047c800
// TESObjectREFR::HasUsersOtherThan(apOtherThanThis, abIgnoreReservations)

struct BSExtraData_14047c800;
struct Actor_14047c800;
struct TESFurniture_14047c800;

// BSReadWriteLock
struct BSReadWriteLock_14047c800 { char pad[0x20]; };

// BSReadWriteLock::LockForRead
void FUN_141b10930(BSReadWriteLock_14047c800* lock);
// BSReadWriteLock::UnlockRead
void FUN_141b10bf0(BSReadWriteLock_14047c800* lock);

// scoped read lock holder
struct ReadGuard_14047c800 { BSReadWriteLock_14047c800* pLock; };

// BaseExtraList
struct BaseExtraList_14047c800 { char pad[0x18]; };

// BaseExtraList::GetExtraData
BSExtraData_14047c800* FUN_140080680(const BaseExtraList_14047c800* list, unsigned char type);

// ExtraDataList
struct ExtraDataList_14047c800
{
  char pad00[0x08];
  BaseExtraList_14047c800 base;
  BSReadWriteLock_14047c800 lock;
};

// TESBoundObject
struct TESBoundObject_14047c800 { char pad[0x1a]; unsigned char formType; };

// TESObjectREFR
struct TESObjectREFR_14047c800
{
  char pad00[0xe0];
  TESBoundObject_14047c800* pObjectReference;
  char pad01[0x18];
  ExtraDataList_14047c800* spExtraList;
};

// captured state for the furniture user walk
struct UsersFunctor_14047c800
{
  const TESObjectREFR_14047c800* self;
  Actor_14047c800** other;
  bool* result;
  BSExtraData_14047c800** reservation;
};

// furniture user walk
void FUN_140484af0(TESFurniture_14047c800* furniture, UsersFunctor_14047c800* functor);

bool FUN_14047c800(const TESObjectREFR_14047c800* self, Actor_14047c800* apOtherThanThis, bool abIgnoreReservations)
{
  bool bResult = false;
  const TESBoundObject_14047c800* object = self->pObjectReference;
  if (object && (object->formType == 0x2a || object->formType == 0x37)) {
    ReadGuard_14047c800 preserved = { &self->spExtraList->lock };
    FUN_141b10930(preserved.pLock);
    TESFurniture_14047c800* furniture = (TESFurniture_14047c800*)self->pObjectReference;
    BSExtraData_14047c800* reservation;
    if (abIgnoreReservations) {
      reservation = 0;
    } else {
      ExtraDataList_14047c800* list = self->spExtraList;
      ReadGuard_14047c800 guard = { &list->lock };
      FUN_141b10930(guard.pLock);
      BSExtraData_14047c800* extra = FUN_140080680(&list->base, 0x7e);
      if (guard.pLock)
        FUN_141b10bf0(guard.pLock);
      reservation = extra;
    }
    UsersFunctor_14047c800 functor = { self, &apOtherThanThis, &bResult, &reservation };
    FUN_140484af0(furniture, &functor);
    if (preserved.pLock)
      FUN_141b10bf0(preserved.pLock);
  }
  return bResult;
}
}   // namespace f4m_14047c800

// @f4 0x14047c910
namespace f4m_14047c910 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        FUN_141b109b0(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct SubE0_14047c910 {
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct Sub100_14047c910 {
    uint8_t unk00[0x08];
    uint8_t unk08[0x18];
    BSReadWriteLock lock;
};

struct GlobalFlag_14047c910 {
    uint8_t unk00[0x360];
    uint32_t flags;
    bool IsBit1() const {
        return (flags >> 1) & 1;
    }
};

extern GlobalFlag_14047c910* DAT_145a73360;
extern "C" void FUN_140484c20(SubE0_14047c910* s, void** selfPtr);
extern "C" void FUN_1400804c0(void* target, uint8_t val);

struct Target_14047c910 {
    uint8_t unk00[0xe0];
    SubE0_14047c910* sube0;
    uint8_t unke8[0x18];
    Sub100_14047c910* sub100;

    void Fn();
};

void Target_14047c910::Fn() {
    SubE0_14047c910* e0 = sube0;
    if (e0 && (e0->type == 0x2a || e0->type == 0x37)) {
        GlobalFlag_14047c910* g = DAT_145a73360;
        if (!g || !g->IsBit1()) {
            void* self = this;
            FUN_140484c20(e0, &self);
        }
        Sub100_14047c910* s = sub100;
        AutoWriteLock guard(&s->lock);
        FUN_1400804c0(s->unk08, 0x12);
    }
}
}   // namespace f4m_14047c910

// @f4 0x14047c9a0
namespace f4m_14047c9a0 {
struct Node_14047c9a0 {
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct Container_14047c9a0 {
    uint8_t unk00[0xe0];
    Node_14047c9a0* node;
};

extern "C" bool FUN_14047c9a0(Container_14047c9a0* self)
{
    Node_14047c9a0* node = self->node;
    if (node != nullptr)
    {
        uint8_t type = node->type;
        if (type == 0x2A || type == 0x37)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_14047c9a0

// @f4 0x14047c9d0
namespace f4m_14047c9d0 {
struct Target
{
    uint8_t unknown000[0x1a];
    uint8_t type;
    uint8_t unknown01b[0x161];
    uint32_t flags;
};

struct Object
{
    uint8_t unknown000[0xe0];
    Target* target;
};

uint8_t FUN_14047c9d0(Object* object)
{
    uint8_t result = 0;
    Target* target = object->target;
    if (target != NULL)
    {
        uint8_t type = target->type;
        if (type == 0x2a || type == 0x37)
            result = (target->flags >> 0x1a) & 1;
    }
    return result;
}
}   // namespace f4m_14047c9d0

// @f4 0x14047cb50
namespace f4m_14047cb50 {
// Returns the value (+0x18) of the reference's extra data of type 0x64 (ExtraDataList at +0x100, looked up under its
// lock by FUN_140080680), or the default (DAT_142c4b1f0) when there is none. Real names unknown.

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock14047cb50
{
    uint32_t writerThread;   // 00
    uint32_t lockCount;      // 04
};

void FUN_141b10930(BSReadWriteLock14047cb50* lock) throw();   // BSReadWriteLock::LockForWrite
void FUN_141b10bf0(BSReadWriteLock14047cb50* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct BSAutoWriteLock14047cb50
{
    BSAutoWriteLock14047cb50(BSReadWriteLock14047cb50* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoWriteLock14047cb50()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

    BSReadWriteLock14047cb50* lock;
};

extern const float DAT_142c4b1f0;   // default value

struct BSExtraData14047cb50
{
    char unk00[0x18];
    float value;   // 18
};

// src: modding community (BaseExtraList: the extra data chain)
struct BaseExtraList14047cb50
{
    BSExtraData14047cb50* FUN_140080680(uint8_t type) const throw();   // GetByType

    void* head;   // 00
};

// src: modding community (ExtraDataList)
struct ExtraDataList14047cb50
{
    BSExtraData14047cb50* GetByType(uint8_t type)
    {
        BSAutoWriteLock14047cb50 locker(&lock);
        return list.FUN_140080680(type);
    }

    void* vtable;                        // 00
    BaseExtraList14047cb50 list;         // 08
    char unk10[0x20 - 0x10];
    BSReadWriteLock14047cb50 lock;       // 20
};

struct Reference14047cb50
{
    float GetExtraValue();

    char unk000[0x100];
    ExtraDataList14047cb50* extraList;   // 100
};

float Reference14047cb50::GetExtraValue()
{
    BSExtraData14047cb50* extra = extraList->GetByType(0x64);
    if (extra)
        return extra->value;
    return DAT_142c4b1f0;
}
}   // namespace f4m_14047cb50

// @f4 0x14047cbc0
namespace f4m_14047cbc0 {
// Sets the bool at +0x24 of the owner's radio extra data (type 0x64),
// adding a new ExtraRadioData to the extra list first when there is none.
// The list calls are declared throw(): the game was built without exception
// unwinding, so the lock guards need no unwind state.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
void FUN_141b109b0(void* lock);
void FUN_141b10c00(void* lock);

class BSExtraData
{
public:
	BSExtraData(uint8_t a_type) : next(0), flags(0), type(a_type) {}
	virtual ~BSExtraData();

	BSExtraData* next;
	uint16_t flags;
	uint8_t type;
};

struct RadioInfo
{
	RadioInfo() : unk00(0), unk08(0) {}
	void* unk00;
	union
	{
		void* unk08;
		struct
		{
			uint32_t unk08lo;
			bool active;
		};
	};
};

class ExtraRadioData : public BSExtraData
{
public:
	ExtraRadioData() : BSExtraData(0x64) {}
	virtual ~ExtraRadioData();

	RadioInfo info;
};

struct BaseExtraList
{
	BSExtraData* head;
	BSExtraData* FUN_140080680(uint8_t a_type) throw();
	void FUN_140080410(BSExtraData* a_data) throw();
};

struct ReadLocker
{
	ReadLocker(void* a_lock) : lock(a_lock) { FUN_141b10930(lock); }
	~ReadLocker() { if (lock) FUN_141b10bf0(lock); }
	void* lock;
};

struct WriteLocker
{
	WriteLocker(void* a_lock) : lock(a_lock) { FUN_141b109b0(lock); }
	~WriteLocker() { if (lock) FUN_141b10c00(lock); }
	void* lock;
};

struct ExtraDataList
{
	BSExtraData* GetByType(uint8_t a_type)
	{
		ReadLocker locker(lock);
		return list.FUN_140080680(a_type);
	}

	void Add(BSExtraData* a_data)
	{
		WriteLocker locker(lock);
		list.FUN_140080410(a_data);
	}

	void* unk00;
	BaseExtraList list;
	char pad10[0x10];
	char lock[8];
};

struct RadioOwner
{
	char pad000[0x100];
	ExtraDataList* extraList;

	void FUN_14047cbc0(bool a_active);
};

void RadioOwner::FUN_14047cbc0(bool a_active)
{
	ExtraRadioData* data = static_cast<ExtraRadioData*>(extraList->GetByType(0x64));
	if (!data) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		ExtraRadioData* memory = (ExtraRadioData*)FUN_141b0efd0(&DAT_1438cc980, sizeof(ExtraRadioData), 0, false);
		if (memory)
			data = new (memory) ExtraRadioData();
		else
			data = memory;
		extraList->Add(data);
	}
	data->info.active = a_active;
}
}   // namespace f4m_14047cbc0

// @f4 0x14047ccd0
namespace f4m_14047ccd0 {
// Returns the value (+0x24) of the reference's extra data of type 0x64 (ExtraDataList at +0x100, looked up under its
// lock by FUN_140080680), or null when there is none. Real names unknown.

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock14047ccd0
{
    uint32_t writerThread;   // 00
    uint32_t lockCount;      // 04
};

void FUN_141b10930(BSReadWriteLock14047ccd0* lock) throw();   // BSReadWriteLock::LockForWrite
void FUN_141b10bf0(BSReadWriteLock14047ccd0* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct BSAutoWriteLock14047ccd0
{
    BSAutoWriteLock14047ccd0(BSReadWriteLock14047ccd0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoWriteLock14047ccd0()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

    BSReadWriteLock14047ccd0* lock;
};

struct BSExtraData14047ccd0
{
    char unk00[0x24];
    uint8_t value;   // 24
};

// src: modding community (BaseExtraList: the extra data chain)
struct BaseExtraList14047ccd0
{
    BSExtraData14047ccd0* FUN_140080680(uint8_t type) const throw();   // GetByType

    void* head;   // 00
};

// src: modding community (ExtraDataList)
struct ExtraDataList14047ccd0
{
    BSExtraData14047ccd0* GetByType(uint8_t type)
    {
        BSAutoWriteLock14047ccd0 locker(&lock);
        return list.FUN_140080680(type);
    }

    void* vtable;                        // 00
    BaseExtraList14047ccd0 list;         // 08
    char unk10[0x20 - 0x10];
    BSReadWriteLock14047ccd0 lock;       // 20
};

struct Reference14047ccd0
{
    uint8_t GetExtraValue();

    char unk000[0x100];
    ExtraDataList14047ccd0* extraList;   // 100
};

uint8_t Reference14047ccd0::GetExtraValue()
{
    BSExtraData14047ccd0* extra = extraList->GetByType(0x64);
    if (extra)
        return extra->value;
    return 0;
}
}   // namespace f4m_14047ccd0

// @f4 0x14047cd30
namespace f4m_14047cd30 {
// Sets the float at +0x1C of the owner's radio extra data (type 0x64),
// adding a new ExtraRadioData to the extra list first when there is none.
// The list calls are declared throw(): the game was built without exception
// unwinding, so the lock guards need no unwind state.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
void FUN_141b109b0(void* lock);
void FUN_141b10c00(void* lock);

class BSExtraData
{
public:
	BSExtraData(uint8_t a_type) : next(0), flags(0), type(a_type) {}
	virtual ~BSExtraData();

	BSExtraData* next;
	uint16_t flags;
	uint8_t type;
};

struct RadioInfo
{
	RadioInfo() : unk00(0), unk08(0) {}
	union
	{
		void* unk00;
		struct
		{
			uint32_t unk00lo;
			float frequency;
		};
	};
	union
	{
		void* unk08;
		struct
		{
			uint32_t unk08lo;
			bool active;
		};
	};
};

class ExtraRadioData : public BSExtraData
{
public:
	ExtraRadioData() : BSExtraData(0x64) {}
	virtual ~ExtraRadioData();

	RadioInfo info;
};

struct BaseExtraList
{
	BSExtraData* head;
	BSExtraData* FUN_140080680(uint8_t a_type) throw();
	void FUN_140080410(BSExtraData* a_data) throw();
};

struct ReadLocker
{
	ReadLocker(void* a_lock) : lock(a_lock) { FUN_141b10930(lock); }
	~ReadLocker() { if (lock) FUN_141b10bf0(lock); }
	void* lock;
};

struct WriteLocker
{
	WriteLocker(void* a_lock) : lock(a_lock) { FUN_141b109b0(lock); }
	~WriteLocker() { if (lock) FUN_141b10c00(lock); }
	void* lock;
};

struct ExtraDataList
{
	BSExtraData* GetByType(uint8_t a_type)
	{
		ReadLocker locker(lock);
		return list.FUN_140080680(a_type);
	}

	void Add(BSExtraData* a_data)
	{
		WriteLocker locker(lock);
		list.FUN_140080410(a_data);
	}

	void* unk00;
	BaseExtraList list;
	char pad10[0x10];
	char lock[8];
};

struct RadioOwner
{
	char pad000[0x100];
	ExtraDataList* extraList;

	void FUN_14047cd30(float a_frequency);
};

void RadioOwner::FUN_14047cd30(float a_frequency)
{
	ExtraRadioData* data = static_cast<ExtraRadioData*>(extraList->GetByType(0x64));
	if (!data) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		ExtraRadioData* memory = (ExtraRadioData*)FUN_141b0efd0(&DAT_1438cc980, sizeof(ExtraRadioData), 0, false);
		if (memory)
			data = new (memory) ExtraRadioData();
		else
			data = memory;
		extraList->Add(data);
	}
	data->info.frequency = a_frequency;
}
}   // namespace f4m_14047cd30

// @f4 0x14047ceb0
namespace f4m_14047ceb0 {
// Sets the float at +0x20 of the owner's radio extra data (type 0x64),
// adding a new ExtraRadioData to the extra list first when there is none.
// The list calls are declared throw(): the game was built without exception
// unwinding, so the lock guards need no unwind state.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
void FUN_141b109b0(void* lock);
void FUN_141b10c00(void* lock);

class BSExtraData
{
public:
	BSExtraData(uint8_t a_type) : next(0), flags(0), type(a_type) {}
	virtual ~BSExtraData();

	BSExtraData* next;
	uint16_t flags;
	uint8_t type;
};

struct RadioInfo
{
	RadioInfo() : unk00(0), unk08(0) {}
	union
	{
		void* unk00;
		struct
		{
			uint32_t unk00lo;
			float unk1c;
		};
	};
	union
	{
		void* unk08;
		struct
		{
			float value;
			bool active;
		};
	};
};

class ExtraRadioData : public BSExtraData
{
public:
	ExtraRadioData() : BSExtraData(0x64) {}
	virtual ~ExtraRadioData();

	RadioInfo info;
};

struct BaseExtraList
{
	BSExtraData* head;
	BSExtraData* FUN_140080680(uint8_t a_type) throw();
	void FUN_140080410(BSExtraData* a_data) throw();
};

struct ReadLocker
{
	ReadLocker(void* a_lock) : lock(a_lock) { FUN_141b10930(lock); }
	~ReadLocker() { if (lock) FUN_141b10bf0(lock); }
	void* lock;
};

struct WriteLocker
{
	WriteLocker(void* a_lock) : lock(a_lock) { FUN_141b109b0(lock); }
	~WriteLocker() { if (lock) FUN_141b10c00(lock); }
	void* lock;
};

struct ExtraDataList
{
	BSExtraData* GetByType(uint8_t a_type)
	{
		ReadLocker locker(lock);
		return list.FUN_140080680(a_type);
	}

	void Add(BSExtraData* a_data)
	{
		WriteLocker locker(lock);
		list.FUN_140080410(a_data);
	}

	void* unk00;
	BaseExtraList list;
	char pad10[0x10];
	char lock[8];
};

struct RadioOwner
{
	char pad000[0x100];
	ExtraDataList* extraList;

	void FUN_14047ceb0(float a_value);
};

void RadioOwner::FUN_14047ceb0(float a_value)
{
	ExtraRadioData* data = static_cast<ExtraRadioData*>(extraList->GetByType(0x64));
	if (!data) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		ExtraRadioData* memory = (ExtraRadioData*)FUN_141b0efd0(&DAT_1438cc980, sizeof(ExtraRadioData), 0, false);
		if (memory)
			data = new (memory) ExtraRadioData();
		else
			data = memory;
		extraList->Add(data);
	}
	data->info.value = a_value;
}
}   // namespace f4m_14047ceb0

// @f4 0x14047cfc0
namespace f4m_14047cfc0 {
// The locked container owned by the target.  src: reasoned name
struct LockedHolder {
    char pad00[8];
    char field08;      // +0x08
    char pad09[0x17];
    BSSpinLock lock;   // +0x20
};

// The owner of the locked container.  src: reasoned name
struct LockedOwner {
    char pad00[0x100];
    LockedHolder* holder;  // +0x100
};

// Takes the spin lock.  src: BSSpinLock
extern "C" void FUN_141b10930(BSSpinLock* lock);
// Releases the spin lock.  src: BSSpinLock
extern "C" void FUN_141b10bf0(BSSpinLock* lock);

// Reads the value under the lock.  src: reasoned name
extern "C" void* FUN_140080680(void* slot, uint8_t flag);

// The value used when the lookup finds nothing.  src: reasoned name
extern "C" float DAT_142c4b1f0;

// A scoped spin lock: takes it on construction and releases it on destruction.
// src: reasoned name
struct LockGuard {
    BSSpinLock* m_pLock;  // +0x00

    LockGuard(BSSpinLock* pLock) : m_pLock(pLock)
    {
        FUN_141b10930(pLock);
    }

    ~LockGuard()
    {
        if (m_pLock != NULL)
            FUN_141b10bf0(m_pLock);
    }
};

// Reads the holder's float value while holding its lock.
// src: reasoned name
float FUN_14047cfc0(LockedOwner* self)
{
    LockedHolder* holder = self->holder;
    void* result;
    {
        LockGuard guard(&holder->lock);
        result = FUN_140080680(&holder->field08, 0x64);
    }

    if (result != NULL)
        return *(float*)((char*)result + 0x20);
    return DAT_142c4b1f0;
}
}   // namespace f4m_14047cfc0
