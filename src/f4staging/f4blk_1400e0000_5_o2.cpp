// src/f4staging/f4blk_1400e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1400e51a0
namespace f4m_1400e51a0 {
class TESObjectCELL {
public:
    int GetCriticalQueuedRefCount() const;
};

// Noncritical queued reference count.
extern "C" int FUN_1403c2110(const TESObjectCELL* cell);

class ModelLoader {
public:
    bool IsFileQueuedForCell(TESObjectCELL* cell, bool criticalOnly);
};

// src: PC_PDB_2019 0x1400e51a0
bool ModelLoader::IsFileQueuedForCell(TESObjectCELL* cell, bool criticalOnly) {
    return cell && (criticalOnly ? cell->GetCriticalQueuedRefCount() > 0 : FUN_1403c2110(cell) > 0);
}
}   // namespace f4m_1400e51a0

// @f4 0x1400e5630
namespace f4m_1400e5630 {
uint64_t FUN_141cadef0(uint64_t);
uint64_t FUN_1400e5690(uint64_t, uint64_t);

void FUN_1400e5630(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg3 == 0)) {
        if (!(arg2 == 0)) {
            const uint32_t value261 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
            if (!((static_cast<uint8_t>((value261 >> 7)) & 1) != 0)) {
                const uint64_t callResult391 = FUN_141cadef0(arg3);
                if (!(callResult391 == 0)) {
                    const uint32_t value491 = *reinterpret_cast<const uint32_t*>(callResult391 + 0x18);
                    if (!((static_cast<uint8_t>((value491 >> 4)) & 1) == 0)) {
                        FUN_1400e5690(arg1, arg3);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1400e5630

// @f4 0x1400e57f0
namespace f4m_1400e57f0 {
// Does nothing (an empty override or callback).
void FUN_1400e57f0()
{
}
}   // namespace f4m_1400e57f0

// @f4 0x1400e5800
namespace f4m_1400e5800 {
extern "C" const char DAT_142c55330[];

// src: reasoned name; formats a message and appends a missing newline.
void FormatMessageWithNewline(void*, const char* format, ...)
{
    char message[0x104];
    va_list args;
    va_start(args, format);
    vsprintf_s(message, sizeof(message), format, args);
    va_end(args);

    if (message[strlen(message) - 1] != '\n')
        strcat_s(message, sizeof(message), DAT_142c55330);
}
}   // namespace f4m_1400e5800

// @f4 0x1400e59e0
namespace f4m_1400e59e0 {
void FUN_140011500(void* apObject);

int FUN_1400e59e0(void** appObject)
{
	FUN_140011500(*appObject);
	return 1;
}
}   // namespace f4m_1400e59e0

// @f4 0x1400e5a10
namespace f4m_1400e5a10 {
void FUN_1400115b0(void* apObject);

int FUN_1400e5a10(void** appObject)
{
	FUN_1400115b0(*appObject);
	return 1;
}
}   // namespace f4m_1400e5a10

// @f4 0x1400e5a30
namespace f4m_1400e5a30 {
extern "C" {
void FUN_1400e0f40(void* self, uint32_t* value);
extern uint8_t DAT_142c54ec8;
extern uint8_t DAT_142c54fb0;
}

// src: QueuedTree vtable identifies the object initialized here.
void* InitializeQueuedTree(void* self, const uint32_t* value)
{
    uint32_t copy = *value;
    FUN_1400e0f40(self, &copy);
    static_cast<const void**>(self)[0] = &DAT_142c54ec8;
    static_cast<const void**>(self)[0x60 / sizeof(void*)] = &DAT_142c54fb0;
    return self;
}
}   // namespace f4m_1400e5a30

// @f4 0x1400e5bd0
namespace f4m_1400e5bd0 {
extern "C" bool FUN_1400e16d0(void* self);
// src: PC_PDB_2019 0x1400e5bd0
bool FUN_1400e5bd0(void* self) { return FUN_1400e16d0(self); }
}   // namespace f4m_1400e5bd0

// @f4 0x1400e5cc0
namespace f4m_1400e5cc0 {
// FUN_1400e5cc0: 97 bytes.
// The virtual call on vtable slot 2 returns a type descriptor; the two static
// descriptors select which handler on the shared manager to dispatch to.

struct TypeDescriptor {
    uint32_t reserved;
};

extern "C" TypeDescriptor DAT_146721a48;
extern "C" TypeDescriptor DAT_146721a38;

struct Manager;
extern "C" Manager* DAT_1458d0890;

struct Subject {
    virtual uint32_t unused0();
    virtual uint32_t unused1();
    virtual const TypeDescriptor* GetType() const;
};

extern "C" void FUN_140695000(Manager* mgr, Subject* subject);
extern "C" void FUN_1406956d0(Manager* mgr, Subject* subject);

struct Dispatcher {
    void FUN_1400e5cc0(Subject* subject);
};

void Dispatcher::FUN_1400e5cc0(Subject* subject)
{
    if (!subject)
        return;
    if (subject->GetType() == &DAT_146721a48)
        return FUN_140695000(DAT_1458d0890, subject);
    if (subject->GetType() == &DAT_146721a38)
        FUN_1406956d0(DAT_1458d0890, subject);
}
}   // namespace f4m_1400e5cc0

// @f4 0x1400e5d30
namespace f4m_1400e5d30 {
uint64_t FUN_1400e0f40(uint64_t, uint64_t);

extern unsigned char DAT_142c54fd8[];
extern unsigned char DAT_142c550c0[];

uint64_t FUN_1400e5d30(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    outputValue1 = value1;
    FUN_1400e0f40(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c54fd8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = reinterpret_cast<uintptr_t>(DAT_142c550c0);
    return arg1;
}
}   // namespace f4m_1400e5d30

// @f4 0x1400e5d70
namespace f4m_1400e5d70 {
// src: PC_PDB_2019 0x1400e5d70
// QueuedActor::DoRequestHandles

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : handle(0) {}
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    BSHandleRefObject handleRef;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    NiPoint3 position;
};

class Actor : public TESObjectREFR
{
public:
    bool ChangeProcessLevel(bool& deleted, bool force, bool keepCurrent);
    unsigned int CheckHighDetail();
};

namespace DeferredDeleter
{
    void Add(const BSPointerHandle<TESObjectREFR>& handle);
}

unsigned int GetDesiredDegradeLevel(const NiPoint3& position, float distanceBias);

struct HandleEntry
{
    uint32_t flags;
    BSHandleRefObject* object;
};

extern HandleEntry DAT_1438cd030[];
extern Actor* DAT_1459d6fd0;
extern __declspec(thread) int32_t DAT_146a8c6d4;

struct SmartPtr_14000ac90
{
    SmartPtr_14000ac90() : object(0) {}

    void Release()
    {
        if (object)
            object->handleRef.DecRefCount();
    }

    void Assign(TESObjectREFR* newObject)
    {
        TESObjectREFR* old = object;
        if (old != newObject)
        {
            if (newObject)
                _InterlockedIncrement(&newObject->handleRef.refCount);
            object = newObject;
            if (old)
                old->handleRef.DecRefCount();
        }
    }

    TESObjectREFR* object;
};

inline bool ResolveHandle_14000ac90(const unsigned int* handlePointer, SmartPtr_14000ac90& out)
{
    const unsigned int handle = *handlePointer;
    if (handle == 0)
    {
        out.Assign(0);
        return false;
    }
    const unsigned int index = handle & 0x1fffff;
    const unsigned int age = handle & 0x3e00000;
    HandleEntry& entry = DAT_1438cd030[index];
    TESObjectREFR* object = entry.object
        ? reinterpret_cast<TESObjectREFR*>(reinterpret_cast<char*>(entry.object) - 0x20)
        : 0;
    out.Assign(object);
    if ((entry.flags & 0x3e00000) == age && (entry.flags & 0x4000000) != 0)
        return out.object != 0;
    out.Assign(0);
    return false;
}

struct QueuedActor
{
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void RequestReferenceHandles();

    void FUN_1400e5d70();

    uint8_t queuedReferenceState[0x300];
    unsigned int referenceHandle;
};

void QueuedActor::FUN_1400e5d70()
{
    SmartPtr_14000ac90 reference;
    unsigned int handle = referenceHandle;
    ResolveHandle_14000ac90(&handle, reference);
    if (reference.object)
    {
        bool deleted = false;
        Actor* actor = reference.object->formType == 0x41 ? static_cast<Actor*>(reference.object) : 0;
        if (actor)
        {
            actor->ChangeProcessLevel(deleted, false, false);
            if (deleted)
            {
                DeferredDeleter::Add(reference.object->GetHandle());
            }
            else
            {
                const int32_t savedDegradeLevel = DAT_146a8c6d4;
                if (actor == DAT_1459d6fd0)
                    DAT_146a8c6d4 = 0;
                else if (!actor->CheckHighDetail())
                    DAT_146a8c6d4 = GetDesiredDegradeLevel(reference.object->position, 0.0f);
                RequestReferenceHandles();
                DAT_146a8c6d4 = savedDegradeLevel;
            }
        }
    }
    reference.Release();
}
}   // namespace f4m_1400e5d70

// @f4 0x1400e5f90
namespace f4m_1400e5f90 {
template <int32_t A, int32_t B>
class BSUntypedPointerHandle  // src: symbol registry
{
public:
	uint32_t handle;
};

class TESObjectREFR;  // src: RTTI

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle  // src: symbol registry
{
public:
	BSPointerHandle(const BSPointerHandle& a_rhs) : value(a_rhs.value) {}

	Handle value;
};

enum IO_TASK_PRIORITY
{
};

namespace BSResource
{
	class IEntryDB  // src: RTTI
	{
	public:
		class PostFlushNotify  // src: RTTI
		{
		public:
			virtual ~PostFlushNotify();
		};
	};
}

class QueuedFile  // src: RTTI
{
public:
	virtual ~QueuedFile();

	uint8_t unk08[0x58];
};

class QueuedReference :  // src: RTTI
	public QueuedFile,
	public BSResource::IEntryDB::PostFlushNotify
{
public:
	QueuedReference(BSPointerHandle<TESObjectREFR> a_handle, IO_TASK_PRIORITY a_priority);
	virtual ~QueuedReference();
	virtual void QueueChildren();  // first virtual added by QueuedReference

	uint8_t unk68[0x2C0];
};

struct CharacterLoadPtr
{
	CharacterLoadPtr() : ptr(0) {}

	void* ptr;
};

class QueuedCharacter : public QueuedReference  // src: RTTI
{
public:
	QueuedCharacter(BSPointerHandle<TESObjectREFR> a_handle, IO_TASK_PRIORITY a_priority);
	virtual ~QueuedCharacter();

	CharacterLoadPtr unk328;  // 328
};

QueuedCharacter::QueuedCharacter(BSPointerHandle<TESObjectREFR> a_handle, IO_TASK_PRIORITY a_priority) :
	QueuedReference(a_handle, a_priority)
{
}
}   // namespace f4m_1400e5f90
