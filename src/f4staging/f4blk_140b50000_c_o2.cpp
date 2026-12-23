// src/f4staging/f4blk_140b50000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <stdint.h>

// @f4 0x140b5c010
namespace f4m_140b5c010 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1ff08[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b5c010(void** self, uint32_t flags) {
    *self = DAT_142d1ff08;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5c010

// @f4 0x140b5c060
namespace f4m_140b5c060 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d1ff08[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink140b5c060 {
    const void* const* vftable;

    EventSink140b5c060* FUN_140b5c060(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink140b5c060* EventSink140b5c060::FUN_140b5c060(uint32_t flags)
{
    vftable = DAT_142d1ff08;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140b5c060

// @f4 0x140b5c0b0
namespace f4m_140b5c0b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1fe88[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b5c0b0(void** self, uint32_t flags) {
    *self = DAT_142d1fe88;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5c0b0

// @f4 0x140b5c100
namespace f4m_140b5c100 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1ff48[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b5c100(void** self, uint32_t flags) {
    *self = DAT_142d1ff48;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5c100

// @f4 0x140b5c150
namespace f4m_140b5c150 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1ffc8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b5c150(void** self, uint32_t flags) {
    *self = DAT_142d1ffc8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5c150

// @f4 0x140b5c1a0
namespace f4m_140b5c1a0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSPlatform
{
    enum BNetResult
    {
    };

    class BSCreation;
}

typedef std::_Func_base<void, BSPlatform::BNetResult, uint64_t, const BSPlatform::BSCreation&> CallbackBase_140b5c1a0;

// A stored callback for a creation request result.
struct Callback_140b5c1a0 : CallbackBase_140b5c1a0
{
    Callback_140b5c1a0* FUN_140b5c1a0(uint32_t flags);
};

// Deleting destructor: runs the base destructor and frees the callback when bit 0 is set.
Callback_140b5c1a0* Callback_140b5c1a0::FUN_140b5c1a0(uint32_t flags)
{
    this->CallbackBase_140b5c1a0::~CallbackBase_140b5c1a0();
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_140b5c1a0

// @f4 0x140b5c1f0
namespace f4m_140b5c1f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1fec8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b5c1f0(void** self, uint32_t flags) {
    *self = DAT_142d1fec8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5c1f0

// @f4 0x140b5c240
namespace f4m_140b5c240 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d20008[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b5c240(void** self, uint32_t flags) {
    *self = DAT_142d20008;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b5c240

// @f4 0x140b5c290
namespace f4m_140b5c290 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUAsyncModRequest@CreationClub@@)
namespace CreationClub {
    struct AsyncModRequest {
    public:
        virtual ~AsyncModRequest() {}
    };
}

// src: RTTI (slot 0 of CreationClub::AsyncModRequest's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::AsyncModRequest* object, unsigned int flags)
{
    object->CreationClub::AsyncModRequest::~AsyncModRequest();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b5c290

// @f4 0x140b5c2e0
namespace f4m_140b5c2e0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140151790 {
    void* head;
};

extern "C" Cls_140151790* FUN_140b5c2e0(Cls_140151790* self, uint32_t flags)
{
    void* node = self->head;
    if (node != nullptr) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
        self->head = nullptr;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140b5c2e0

// @f4 0x140b5c380
namespace f4m_140b5c380 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140b5b210(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140b5c380(void* apArg1, int apArg2)
{
    FUN_140b5b210(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140b5c380

// @f4 0x140b5c3e0
namespace f4m_140b5c3e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140b5b440(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140b5c3e0(void* apArg1, int apArg2)
{
    FUN_140b5b440(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140b5c3e0

// @f4 0x140b5c440
namespace f4m_140b5c440 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x18];
};

struct Member38
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
	Member38 k38;
};
extern void* DAT_142d1f500[];
void FUN_140b5b210(void* apThis);
extern void* DAT_142d1f4f0[];
void FUN_140b5aaa0(void* apThis);
extern void* DAT_142d1f4e0[];

Object* FUN_140b5c440(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d1f500;
	FUN_140b5b210(&apThis->k38);
	apThis->pVtable = DAT_142d1f4f0;
	FUN_140b5aaa0(&apThis->k20);
	apThis->pVtable = DAT_142d1f4e0;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b5c440

// @f4 0x140b5c4d0
namespace f4m_140b5c4d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
};
extern void* DAT_142d1f4f0[];
void FUN_140b5aaa0(void* apThis);
extern void* DAT_142d1f4e0[];

Object* FUN_140b5c4d0(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d1f4f0;
	FUN_140b5aaa0(&apThis->k20);
	apThis->pVtable = DAT_142d1f4e0;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b5c4d0

// @f4 0x140b5c540
namespace f4m_140b5c540 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AUCreationChanged_ConfirmResetCallback@CreationClub@@)
namespace CreationClub {
    struct CreationChanged_ConfirmResetCallback : public IMessageBoxCallback {
    public:
        virtual ~CreationChanged_ConfirmResetCallback() {}
    };
}

// src: RTTI (slot 0 of CreationClub::CreationChanged_ConfirmResetCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::CreationChanged_ConfirmResetCallback* object, unsigned int flags)
{
    object->CreationClub::CreationChanged_ConfirmResetCallback::~CreationChanged_ConfirmResetCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b5c540

// @f4 0x140b5c590
namespace f4m_140b5c590 {
extern "C" void FUN_140b464e0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140b5c590(unsigned int flag);
};

void *ObjectStub::FUN_140b5c590(unsigned int flag)
{
    FUN_140b464e0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140b5c590

// @f4 0x140b5c5d0
namespace f4m_140b5c5d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
};
extern void* DAT_142d1f4f0[];
void FUN_140b5aaa0(void* apThis);
extern void* DAT_142d1f4e0[];

Object* FUN_140b5c5d0(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d1f4f0;
	FUN_140b5aaa0(&apThis->k20);
	apThis->pVtable = DAT_142d1f4e0;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b5c5d0

// @f4 0x140b5c640
namespace f4m_140b5c640 {
// src: PC_PDB_2019 0x140b5c640
// Game/Interface/Menus/CreationClubMenu.cpp: CreationClub::DownloadCreationData::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ManagedBit = 0x40
    };

    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* val, void* pobj);
    };

    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = 0;
    }

    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    void* mValue;
    void* DataAux;
};
}
}

namespace CreationClub
{
struct DownloadCreationData
{
    Scaleform::GFx::Value Creation;
};
}

void* FUN_140b5c640(CreationClub::DownloadCreationData* pData, unsigned int uiFlags)
{
    pData->~DownloadCreationData();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pData, false);
    return pData;
}
}   // namespace f4m_140b5c640

// @f4 0x140b5c6c0
namespace f4m_140b5c6c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace CreationClub {
    struct DownloadCreationRequest;
}

void FUN_140b5b6e0(CreationClub::DownloadCreationRequest* object);  // CreationClub::DownloadCreationRequest's destructor

// src: RTTI (slot 0 of CreationClub::DownloadCreationRequest's vtable, .?AUDownloadCreationRequest@CreationClub@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::DownloadCreationRequest* object, unsigned int flags)
{
    FUN_140b5b6e0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b5c6c0

// @f4 0x140b5c720
namespace f4m_140b5c720 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace CreationClub {
    struct DownloadImageRequest;
}

void FUN_140b5b760(CreationClub::DownloadImageRequest* object);  // CreationClub::DownloadImageRequest's destructor

// src: RTTI (slot 0 of CreationClub::DownloadImageRequest's vtable, .?AUDownloadImageRequest@CreationClub@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::DownloadImageRequest* object, unsigned int flags)
{
    FUN_140b5b760(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b5c720

// @f4 0x140b5c780
namespace f4m_140b5c780 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace CreationClub {
    struct GetCreationRequest;
}

void FUN_140b5b7f0(CreationClub::GetCreationRequest* object);  // CreationClub::GetCreationRequest's destructor

// src: RTTI (slot 0 of CreationClub::GetCreationRequest's vtable, .?AUGetCreationRequest@CreationClub@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::GetCreationRequest* object, unsigned int flags)
{
    FUN_140b5b7f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b5c780

// @f4 0x140b5c7e0
namespace f4m_140b5c7e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUAsyncModRequest@CreationClub@@)
namespace CreationClub {
    struct AsyncModRequest {
    public:
        virtual ~AsyncModRequest() {}
    };
}

// src: RTTI (.?AUGetIntRequest@CreationClub@@)
namespace CreationClub {
    struct GetIntRequest : public CreationClub::AsyncModRequest {
    public:
        virtual ~GetIntRequest() {}
    };
}

// src: RTTI (slot 0 of CreationClub::GetIntRequest's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::GetIntRequest* object, unsigned int flags)
{
    object->CreationClub::GetIntRequest::~GetIntRequest();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b5c7e0

// @f4 0x140b5c830
namespace f4m_140b5c830 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const void* const DAT_142d1f560[];
extern const void* const DAT_142d1f4e0[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

namespace CreationClub
{
struct AsyncModRequest
{
    const void* const* requestVtable;
    unsigned char requestState[24];
};

struct SavedGFxValueRequest : AsyncModRequest
{
    Scaleform::GFx::Value _Value;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b5c830 (SavedGFxValueRequest scalar deleting destructor)
void* CreationClub::SavedGFxValueRequest::Destroy(unsigned int flags)
{
    requestVtable = DAT_142d1f560;
    _Value.Reset();
    requestVtable = DAT_142d1f4e0;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_140b5c830

// @f4 0x140b5c8d0
namespace f4m_140b5c8d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace CreationClub {
    struct StringStringRequest;
}

void FUN_140b5b8e0(CreationClub::StringStringRequest* object);  // CreationClub::StringStringRequest's destructor

// src: RTTI (slot 0 of CreationClub::StringStringRequest's vtable, .?AUStringStringRequest@CreationClub@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::StringStringRequest* object, unsigned int flags)
{
    FUN_140b5b8e0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b5c8d0

// @f4 0x140b5c930
namespace f4m_140b5c930 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140b5c930(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140b5c930

// @f4 0x140b5c990
namespace f4m_140b5c990 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_140b5c990(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140b5c990

// @f4 0x140b5c9f0
namespace f4m_140b5c9f0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140b5c9f0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140b5c9f0

// @f4 0x140b5cae0
namespace f4m_140b5cae0 {
extern const unsigned char DAT_142c496c8[];
extern const unsigned char DAT_142c4a948[];
extern const unsigned char DAT_142c4bb83[];

extern void FUN_140044040(void* destination, const char* source, int count);

// A platform network image: URL string plus decoded byte count.
struct BNetImage  // src: PDB 1.10.155
{
    char* sImageURL;           // 0x00
    uint32_t sImageURLLength;  // 0x08
    uint32_t pad0c;
    uint64_t uiImageSize;      // 0x10
};

struct BNetImageArray  // src: PDB 1.10.155
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Allocation functor for the heap-backed array.
struct HeapAllocatorFunctor  // src: PDB 1.10.155
{
    const unsigned char* vftable;
    BNetImageArray* allocator;

    HeapAllocatorFunctor(BNetImageArray* a)
        : vftable(DAT_142c4a948), allocator(a) {}
};

// BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t FUN_140b5cae0(BNetImageArray* aArray, const BNetImage* aValue)
{
    HeapAllocatorFunctor functor(aArray);
    uint32_t capacity = aArray->allocator.capacity;
    uint32_t index = aArray->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, 0x18);
    functor.vftable = DAT_142c496c8;

    if (index != 0xFFFFFFFF)
    {
        BNetImage* slot = static_cast<BNetImage*>(aArray->allocator.data) + index;
        if (slot != nullptr)
        {
            slot->sImageURL = nullptr;
            slot->sImageURLLength = 0;
            const char* url = reinterpret_cast<const char*>(DAT_142c4bb83);
            if (aValue->sImageURL != nullptr)
                url = aValue->sImageURL;
            FUN_140044040(slot, url, 0);
            slot->uiImageSize = aValue->uiImageSize;
        }
    }
    return index;
}
}   // namespace f4m_140b5cae0

// @f4 0x140b5cb80
namespace f4m_140b5cb80 {
// src: modding community (BSTArray of 0x108-byte elements)
class BSTArray_140b5cb80 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t FUN_140b5cb80(const void* source);
    void     FUN_140b57ec0(uint32_t index, uint32_t count, const void* source); // constructs elements
};

// Adds one element built from the source; returns its index (0xFFFFFFFF on failure).
uint32_t BSTArray_140b5cb80::FUN_140b5cb80(const void* source)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, 0x108);
    if (index != 0xFFFFFFFF)
        FUN_140b57ec0(index, 1, source);
    return index;
}
}   // namespace f4m_140b5cb80

// @f4 0x140b5cbf0
namespace f4m_140b5cbf0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t FUN_141b10d80(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void FUN_14256c360(void* a_elem, const void* a_src);

struct Functor_140b5cbf0 {
    void* vftable;
    void* m_allocator;
};

struct Array_140b5cbf0 {
    uint8_t* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[8];
};

uint32_t FUN_140b5cbf0(Array_140b5cbf0* a_this, const void* a_src) {
    Functor_140b5cbf0 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_allocator = a_this;
    uint32_t idx = FUN_141b10d80(a_this->m_o10, &functor, a_this->m_o08, 0x40);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        uint8_t* elem = a_this->m_o00 + (static_cast<uint64_t>(idx) << 6);
        if (elem) {
            FUN_14256c360(elem, a_src);
        }
    }
    return idx;
}
}   // namespace f4m_140b5cbf0

// @f4 0x140b5cc70
namespace f4m_140b5cc70 {
struct CreationClub_AsyncModRequest;  // CreationClub::AsyncModRequest

// BSTArray<CreationClub::AsyncModRequest*, BSTArrayHeapAllocator>
struct CreationClub_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CreationClub_AsyncModRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CreationClub_AsyncModRequest*));
}
}   // namespace f4m_140b5cc70

// @f4 0x140b5ccb0
namespace f4m_140b5ccb0 {
struct CreationClub_DownloadCreationData;  // CreationClub::DownloadCreationData

// BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>
struct CreationClub_DownloadCreationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CreationClub_DownloadCreationDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CreationClub_DownloadCreationData*));
}
}   // namespace f4m_140b5ccb0

// @f4 0x140b5ccf0
namespace f4m_140b5ccf0 {
struct CreationClub_DownloadImageRequest;  // CreationClub::DownloadImageRequest

// BSTArray<CreationClub::DownloadImageRequest*, BSTArrayHeapAllocator>
struct CreationClub_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CreationClub_DownloadImageRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CreationClub_DownloadImageRequest*));
}
}   // namespace f4m_140b5ccf0

// @f4 0x140b5cd30
namespace f4m_140b5cd30 {
struct BSStringTChar1DynamicMemoryManagementPol;  // BSStringT<char,-1,DynamicMemoryManagementPol>

// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>, BSTArrayHeapAllocator>
struct BSStringTChar1DynamicMemoryManagementPolArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSStringTChar1DynamicMemoryManagementPolArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSStringT<char,-1,DynamicMemoryManagementPol>) */);
}
}   // namespace f4m_140b5cd30

// @f4 0x140b5cd70
namespace f4m_140b5cd70 {
struct BSPlatform_BNetImage;  // BSPlatform::BNetImage

// BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>
struct BSPlatform_BNetImageArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BNetImageArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSPlatform::BNetImage) */);
}
}   // namespace f4m_140b5cd70

// @f4 0x140b5cdb0
namespace f4m_140b5cdb0 {
struct BSPlatform_BSCreation;  // BSPlatform::BSCreation

// BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>
struct BSPlatform_BSCreationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BSCreationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 264  /* sizeof(BSPlatform::BSCreation) */);
}
}   // namespace f4m_140b5cdb0

// @f4 0x140b5cdf0
namespace f4m_140b5cdf0 {
struct BSPlatform_BSLegalDocument;  // BSPlatform::BSLegalDocument

// BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>
struct BSPlatform_BSLegalDocumentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BSLegalDocumentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(BSPlatform::BSLegalDocument) */);
}
}   // namespace f4m_140b5cdf0

// @f4 0x140b5ce30
namespace f4m_140b5ce30 {
struct CreationClub_AsyncModRequest;  // CreationClub::AsyncModRequest

// BSTArray<CreationClub::AsyncModRequest*, BSTArrayHeapAllocator>
struct CreationClub_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CreationClub_AsyncModRequestPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b5ce30

// @f4 0x140b5ce60
namespace f4m_140b5ce60 {
struct CreationClub_DownloadCreationData;  // CreationClub::DownloadCreationData

// BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>
struct CreationClub_DownloadCreationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CreationClub_DownloadCreationDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b5ce60

// @f4 0x140b5ce90
namespace f4m_140b5ce90 {
struct CreationClub_DownloadImageRequest;  // CreationClub::DownloadImageRequest

// BSTArray<CreationClub::DownloadImageRequest*, BSTArrayHeapAllocator>
struct CreationClub_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CreationClub_DownloadImageRequestPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b5ce90

// @f4 0x140b5cec0
namespace f4m_140b5cec0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
void FUN_141b111f0(uint64_t);

void FUN_140b5cec0(uint64_t *argument1,char argument2)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;
  
  destination2 = (int64_t *)*argument1;
  if (destination2 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (DAT_1438cce00 != 2) {
            FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
          }
          FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 2;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140b5cec0

// @f4 0x140b5cf60
namespace f4m_140b5cf60 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
void FUN_141b111f0(uint64_t);

void FUN_140b5cf60(uint64_t *argument1,char argument2)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;
  
  destination2 = (int64_t *)*argument1;
  if (destination2 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (DAT_1438cce00 != 2) {
            FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
          }
          FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 3;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140b5cf60
