// src/f4staging/f4blk_1412e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1412eb000
namespace f4m_1412eb000 {
class TESFile;
template <class T> class BSSimpleList;
enum ENUM_FORM_ID {
    kKYWD = 4, kENCH = 24, kSPEL = 25, kINGR = 33,
    kWEAP = 43, kALCH = 48, kEXPL = 90, kFLST = 94
};
namespace GameScript
{
class CombatEventHandler
{
public:
    bool ValidHitSourceFilter(const TESForm* source);
};

// src: PC_PDB_2019 0x1412eb000
bool CombatEventHandler::ValidHitSourceFilter(const TESForm* source)
{
    bool valid = source == 0;
    if (!valid) {
        const unsigned int type = source->cFormType;
        valid = type == kFLST || type == kKYWD || type == kENCH || type == kSPEL ||
                type == kINGR || type == kWEAP || type == kALCH || type == kEXPL;
    }
    return valid;
}
}
}   // namespace f4m_1412eb000

// @f4 0x1412eb040
namespace f4m_1412eb040 {
// A form: form type at +0x1A.
struct Form_1412eb040
{
	void* m_vtable;              // 00
	void* m_08;                  // 08
	unsigned int m_flags;        // 10
	unsigned int m_14;           // 14
	unsigned short m_18;         // 18
	unsigned char m_formType;    // 1A
};

// The owner, unused here.
struct Owner_1412eb040
{
	bool FUN_1412eb040(const Form_1412eb040* a_form) const;
};
// True for no form, or a form of type 0x5E, 4 or 0x33.

bool Owner_1412eb040::FUN_1412eb040(const Form_1412eb040* a_form) const
{
	bool result = !a_form;
	if (!result)
	{
		int type = a_form->m_formType;
		result = type == 0x5E || type == 4 || type == 0x33;
	}
	return result;
}
}   // namespace f4m_1412eb040

// @f4 0x1412eb150
namespace f4m_1412eb150 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_1412eb150
{
    explicit ScopedMemoryContext_1412eb150(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1412eb150() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// Holds the spin lock for its scope.
struct BSAutoLock_1412eb150
{
    explicit BSAutoLock_1412eb150(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_1412eb150() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Key_1412eb150
{
    void* first;
};

struct Closure_1412eb150
{
    Key_1412eb150* key;
    uint64_t* b;
    uint64_t* c;
    uint64_t* d;
};

struct Table_1412eb150
{
    void FUN_1412f8ed0(uint64_t* a, Closure_1412eb150* closure) throw();
};

struct Owner_1412eb150
{
    char pad00[0x60];
    BSSpinLock lock;            // 0x60
    Table_1412eb150 table;      // 0x68

    void FUN_1412eb150(Key_1412eb150* key, uint64_t a, uint64_t b, uint64_t c, uint64_t d);
};

void Owner_1412eb150::FUN_1412eb150(Key_1412eb150* key, uint64_t a, uint64_t b, uint64_t c, uint64_t d)
{
    if (key->first) {
        ScopedMemoryContext_1412eb150 memoryContext(0x12);
        BSAutoLock_1412eb150 guard(&lock);
        Closure_1412eb150 closure = { key, &b, &c, &d };
        table.FUN_1412f8ed0(&a, &closure);
    }
}
}   // namespace f4m_1412eb150

// @f4 0x1412eb2f0
namespace f4m_1412eb2f0 {
template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount {};

namespace BSScript {
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const = 0;
    virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& auiType) const = 0;
    virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const = 0;
    virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const = 0;
    virtual bool VirtualSlot05(unsigned __int64 ahHandle) const = 0;
    virtual unsigned __int64 EmptyHandle() const = 0;
};

class IVirtualMachine {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual IObjectHandlePolicy& GetObjectHandlePolicy() = 0;
};
}  // namespace BSScript

namespace GameScript {
class CombatEventHandler {
public:
    bool ValidMagicEffectApplyTarget(unsigned __int64 ahTarget);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

// src: PC_PDB_2019 0x1412eb2f0
bool CombatEventHandler::ValidMagicEffectApplyTarget(unsigned __int64 ahTarget) {
    BSScript::IObjectHandlePolicy& kPolicy = pVM->GetObjectHandlePolicy();
    bool bValid = ahTarget != kPolicy.EmptyHandle();
    if (bValid) {
        bValid = kPolicy.HandleIsType(0x40, ahTarget) || kPolicy.HandleIsType(0xA1, ahTarget) ||
                 kPolicy.HandleIsType(0xA5, ahTarget);
    }
    return bValid;
}
}  // namespace GameScript
}   // namespace f4m_1412eb2f0

// @f4 0x1412eb380
namespace f4m_1412eb380 {
class TESForm
{
public:
    virtual ~TESForm();

    // slots 1-45 are not used here
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual bool Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void* Slot50();

    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

namespace BSScript
{
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(uint32_t type, uint64_t handle);
        virtual bool GetHandleType(uint64_t handle, uint32_t& type);
        virtual bool Slot03();
        virtual bool Slot04();
        virtual bool Slot05();
        virtual uint64_t EmptyHandle();
        virtual void Slot07();
        virtual void Slot08();
        virtual void Slot09();
        virtual void Slot10();
        virtual void Slot11();
        virtual TESForm* GetObjectForHandle(uint32_t type, uint64_t handle);
    };
}

class VirtualMachine
{
public:
    virtual ~VirtualMachine();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual BSScript::IObjectHandlePolicy* GetObjectHandlePolicy();
};

struct ScriptOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    VirtualMachine* vm;

    bool FUN_1412eb380(uint64_t handle);
};

// True when the handle is empty, refers to a form of type 0x5e, 4 or 0xe or one
// the form's own checks accept, or (with no loaded object) to handle type 0xa1 or 0xa5.
bool ScriptOwner::FUN_1412eb380(uint64_t handle)
{
    BSScript::IObjectHandlePolicy* policy = vm->GetObjectHandlePolicy();
    bool result = handle == policy->EmptyHandle();
    if (!result)
    {
        TESForm* form = policy->GetObjectForHandle(0, handle);
        if (form)
        {
            uint32_t type = form->formType;
            result = type == 0x5e || type == 4 || type == 0xe || form->Slot46() || form->Slot50() != 0;
        }
        else
        {
            uint32_t handleType = 0;
            if (policy->GetHandleType(handle, handleType))
                result = handleType == 0xa1 || handleType == 0xa5;
        }
    }
    return result;
}
}   // namespace f4m_1412eb380

// @f4 0x1412eb480
namespace f4m_1412eb480 {
// A form: form type at +0x1A.
struct Form_1412eb480
{
	void* m_vtable;              // 00
	void* m_08;                  // 08
	unsigned int m_flags;        // 10
	unsigned int m_14;           // 14
	unsigned short m_18;         // 18
	unsigned char m_formType;    // 1A
};

// The owner, unused here.
struct Owner_1412eb480
{
	bool FUN_1412eb480(const Form_1412eb480* a_form) const;
};
// True for no form, or a form of type 0x5E, 4 or 0x15.

bool Owner_1412eb480::FUN_1412eb480(const Form_1412eb480* a_form) const
{
	bool result = !a_form;
	if (!result)
	{
		int type = a_form->m_formType;
		result = type == 0x5E || type == 4 || type == 0x15;
	}
	return result;
}
}   // namespace f4m_1412eb480

// @f4 0x1412eb4b0
namespace f4m_1412eb4b0 {
// A recursive spin lock; the release is inlined.  src: reasoned name
struct RecursiveLock {
    uint32_t owningThread;  // +0x00
    uint32_t lockCount;     // +0x04

    void Unlock();
};

// Drops one reference; the last one clears the owner and the count atomically.
// src: reasoned name
inline void RecursiveLock::Unlock()
{
    uint32_t count = lockCount;
    uint32_t next = count - 1;
    if (next == 0) {
        owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lockCount, next, count);
    } else {
        _InterlockedDecrement((long*)&lockCount);
    }
}

extern "C" void FUN_1400244d0(RecursiveLock* lock, uint32_t spin);

// Holds the lock for the length of the enclosing scope.  src: reasoned name
class LockGuard {
public:
    explicit LockGuard(RecursiveLock& lock) : m_lock(&lock) { FUN_1400244d0(m_lock, 0); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            m_lock->Unlock();
    }

private:
    RecursiveLock* m_lock;
};

// The object whose sub-object is updated under the lock.  src: reasoned name
struct UpdateTarget {
    char pad000[0x98];
    RecursiveLock lock;  // +0x98
    char field0a0[1];    // +0xa0
};

// The per-thread flag that is briefly changed; it lives at offset 0x9c0 of the
// module's thread-local block.  src: reasoned name
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

extern "C" void FUN_1412f4020(void* field, void* out, void* argument);

// Restores the per-thread flag when it goes out of scope.  src: reasoned name
class ThreadFlagGuard {
public:
    explicit ThreadFlagGuard(uint32_t value) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ThreadFlagGuard() { DAT_146a8c9c0 = m_saved; }

private:
    uint32_t m_saved;
};

// Updates the target's sub-object under its lock, marking the thread busy.
// src: reasoned name
void UpdateUnderLock(UpdateTarget* self, void** item, void** result)
{
    if (*item == NULL)
        return;

    ThreadFlagGuard flag(0x12);

    {
        LockGuard guard(self->lock);
        void** value = item;
        FUN_1412f4020(self->field0a0, &result, &value);
    }
}
}   // namespace f4m_1412eb4b0

// @f4 0x1412eb570
namespace f4m_1412eb570 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_1412eb570
{
    explicit ScopedMemoryContext_1412eb570(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1412eb570() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// Holds the spin lock for its scope.
struct BSAutoLock_1412eb570
{
    explicit BSAutoLock_1412eb570(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_1412eb570() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Entry_1412eb570
{
    void* object;
};

struct Table_1412eb570
{
    void FUN_1412f9370(void* const& key, const Entry_1412eb570* const& value) throw();
};

struct Owner_1412eb570
{
    void FUN_1412eb570(const Entry_1412eb570& entry, void* key);

    char pad00[0x98];
    BSSpinLock lock;                // 0x98
    Table_1412eb570 table;          // 0xa0
};

// Under the lock and memory context 0x12, records the entry in the table under its key.
void Owner_1412eb570::FUN_1412eb570(const Entry_1412eb570& entry, void* key)
{
    if (entry.object == 0)
        return;
    ScopedMemoryContext_1412eb570 memoryContext(0x12);
    BSAutoLock_1412eb570 guard(&lock);
    const Entry_1412eb570* value = &entry;
    table.FUN_1412f9370(key, value);
}
}   // namespace f4m_1412eb570

// @f4 0x1412eb710
namespace f4m_1412eb710 {
class TESHitEvent;
struct TESMagicEffectApplyEvent;
struct BGSRadiationDamageEvent;
enum class BSEventNotifyControl : int;
template <class Event> class BSTEventSource;
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Policy> struct BSTSDMTraits { typedef Policy Storage; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Storage {};
template <class T, template <class> class Policy = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Policy<T> > > {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return ptr; }
private:
    T* ptr;
};

namespace BSScript
{
struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int typeID, uint64_t handle) const = 0;
    virtual bool GetHandleType(uint64_t handle, unsigned int& typeID) const = 0;
    virtual bool IsHandleLoaded(uint64_t handle) const = 0;
    virtual bool IsHandleObjectAvailable(uint64_t handle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(uint64_t handle) const = 0;
    virtual uint64_t EmptyHandle() const = 0;
};

class IVirtualMachine
{
public:
    IObjectHandlePolicy& GetObjectHandlePolicy() { return vtable->getObjectHandlePolicy(this); }
private:
    struct VTable {
        // The getter follows 51 virtual methods on the primary VM interface.
        void (*precedingMethods[51])();
        IObjectHandlePolicy& (*getObjectHandlePolicy)(IVirtualMachine*);
    };
    const VTable* vtable;
};
}

namespace GameScript
{
class CombatEventHandler :
    public BSTSingletonSDM<CombatEventHandler>,
    public BSTEventSink<TESHitEvent>,
    public BSTEventSink<TESMagicEffectApplyEvent>,
    public BSTEventSink<BGSRadiationDamageEvent>
{
public:
    bool ValidRadiationDamageTarget(uint64_t handle);
private:
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
};

// src: PC_PDB_2019 0x1412eb710
bool CombatEventHandler::ValidRadiationDamageTarget(uint64_t handle)
{
    enum { kActor = 0x41, kReferenceAlias = 0xA1, kRefCollectionAlias = 0xA5 };
    BSScript::IObjectHandlePolicy& policy = pVM->GetObjectHandlePolicy();
    bool valid = handle != policy.EmptyHandle();
    if (valid) {
        valid = policy.HandleIsType(kActor, handle) ||
                policy.HandleIsType(kReferenceAlias, handle) ||
                policy.HandleIsType(kRefCollectionAlias, handle);
    }
    return valid;
}
}
}   // namespace f4m_1412eb710
