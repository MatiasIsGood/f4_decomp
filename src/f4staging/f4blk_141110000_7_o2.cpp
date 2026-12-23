// src/f4staging/f4blk_141110000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141117010
namespace f4m_141117010 {
// FUN_141117010: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool FUN_141117010(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_141117010

// @f4 0x141117020
namespace f4m_141117020 {
class CombatBehaviorFindAllyAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_141117020(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_141117020

// @f4 0x141117030
namespace f4m_141117030 {
class CombatBehaviorFindAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_141117030(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_141117030

// @f4 0x141117040
namespace f4m_141117040 {
class CombatBehaviorFindHoldPositionAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_141117040(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_141117040

// @f4 0x141117050
namespace f4m_141117050 {
class CombatBehaviorFindLateralAttackLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_141117050(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_141117050

// @f4 0x141117060
namespace f4m_141117060 {
class CombatBehaviorSetBlackboardData;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_141117060(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSetBlackboardData>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_141117060

// @f4 0x141117070
namespace f4m_141117070 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141117070(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141117070

// @f4 0x141117090
namespace f4m_141117090 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_141117090(void **item);
};

bool HolderStub::FUN_141117090(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_141117090

// @f4 0x1411170d0
namespace f4m_1411170d0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1411170d0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1411170d0

// @f4 0x1411170e0
namespace f4m_1411170e0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1411170e0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1411170e0

// @f4 0x141117130
namespace f4m_141117130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141117130(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141117130

// @f4 0x1411177c0
namespace f4m_1411177c0 {
struct CombatTargetLocation; // src: PDB 1.10.155

// src: PDB 1.10.155
struct CombatBehaviorContextFlankingMovement
{
    CombatTargetLocation* spTargetLocation; // NiPointer

    void SaveGame(void* apSaveGameBuffer);
};

extern void FUN_141137fd0(CombatBehaviorContextFlankingMovement* apThis, void* apSaveGameBuffer);
extern void FUN_14108bbf0(void* apSaveGameBuffer, unsigned __int64 auiTarget);

// src: PDB 1.10.155
void CombatBehaviorContextFlankingMovement::SaveGame(void* apSaveGameBuffer)
{
    FUN_141137fd0(this, apSaveGameBuffer);
    FUN_14108bbf0(apSaveGameBuffer, (unsigned __int64)this->spTargetLocation);
}
}   // namespace f4m_1411177c0

// @f4 0x1411177f0
namespace f4m_1411177f0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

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
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* FUN_14108b190(LoadSource* a_source);

class LoadedObject;

void FUN_141136580(LoadedObject* a_object, LoadSource* a_source);

// Loads the first part through FUN_141136580, then the object pointer at +0 from the source.
class LoadedObject
{
public:
	void FUN_1411177f0(LoadSource* a_source);

	NiPointer<NiRefObject> m_object;  // 00
};

void LoadedObject::FUN_1411177f0(LoadSource* a_source)
{
	FUN_141136580(this, a_source);
	m_object = FUN_14108b190(a_source);
}
}   // namespace f4m_1411177f0
