// src/f4staging/f4blk_140b70000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x140b78070
namespace f4m_140b78070 {
extern uint8_t DAT_142d204a8[];
extern uint8_t DAT_142d20528[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_140b78070(uint64_t *argument1)

{
  int64_t value1;
  
  *argument1 = (uint64_t)DAT_142d20528;
  value1 = argument1[6];
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    argument1[6] = 0;
  }
  value1 = argument1[4];
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    argument1[4] = 0;
  }
  *argument1 = (uint64_t)DAT_142d204a8;
  return;
}
}   // namespace f4m_140b78070

// @f4 0x140b78320
namespace f4m_140b78320 {
struct Interface
{
    virtual void unknown000(int value) = 0;
};

int FUN_140b78320(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_140b78320

// @f4 0x140b78360
namespace f4m_140b78360 {
extern const char DAT_142c4bb83[];
template<class T,int Limit>class DynamicMemoryManagementPol {};
template<class T,int Limit,template<class,int>class Policy>class BSStringT:public Policy<T,Limit> {
public:
 T* pString;unsigned short sLen,sMaxLen;
 const T* c_str()const{return pString?pString:DAT_142c4bb83;}
  static int CompareValues(const T* safe,const T* text,const T* current) {
  int result=0;if(text)result=_stricmp(safe,text);else result=current!=0;return result;
 }
 int Compare(const T* text)const {return CompareValues(c_str(),text,pString);}
 bool operator==(const BSStringT& other)const {return Compare(other.c_str())==0;}
};
template<class A,class B>struct ArrayEqualFunctor {bool operator()(const A&,const B&)const;};
// src: PC_PDB_2019 0x140b78360
template<>
bool ArrayEqualFunctor<BSStringT<char,-1,DynamicMemoryManagementPol>,BSStringT<char,-1,DynamicMemoryManagementPol> >::operator()(const BSStringT<char,-1,DynamicMemoryManagementPol>& arOne,const BSStringT<char,-1,DynamicMemoryManagementPol>& arTwo)const {
 return arOne==arTwo;
}
}   // namespace f4m_140b78360

// @f4 0x140b783c0
namespace f4m_140b783c0 {
struct MovieObjectInterface;

struct MovieValue {
    MovieObjectInterface* interface;
    uint32_t type;
    void* object;
};

extern MovieValue DAT_145a67a40;

bool FUN_1420b1d20(MovieObjectInterface* interface, void* object, MovieValue* result,
    const char* name, const MovieValue* args, size_t count, bool displayObject);

struct CloseModManagerConfirmCallback {
    void FUN_140b783c0(uint8_t choice);
};

void CloseModManagerConfirmCallback::FUN_140b783c0(uint8_t choice)
{
    if (choice == 1)
    {
        const bool displayObject = (DAT_145a67a40.type & 0x8f) == 10;
        FUN_1420b1d20(DAT_145a67a40.interface, DAT_145a67a40.object, 0,
            "onConfirmCloseManager", 0, 0, displayObject);
    }
}
}   // namespace f4m_140b783c0

// @f4 0x140b78410
namespace f4m_140b78410 {
void FUN_140b745b0(void* a_object);

// Runs FUN_140b745b0 on the object only when the event code is 1.
void FUN_140b78410(void* a_object, char a_code)
{
	if (a_code == 1)
		FUN_140b745b0(a_object);
}
}   // namespace f4m_140b78410

// @f4 0x140b78420
namespace f4m_140b78420 {
extern "C" {
    extern void FUN_140b6af60(void* rcx);
}

extern "C" void FUN_140b78420(void* rcx, uint8_t dl)
{
    if (dl == 1)
    {
        void* next_rcx = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rcx) + 0x10);
        FUN_140b6af60(next_rcx);
    }
}
}   // namespace f4m_140b78420

// @f4 0x140b78430
namespace f4m_140b78430 {
extern "C" {
    extern void FUN_140b6aab0(void* rcx);
}

extern "C" void FUN_140b78430(void* rcx, uint8_t dl)
{
    if (dl == 1)
    {
        void* next_rcx = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rcx) + 0x10);
        FUN_140b6aab0(next_rcx);
    }
}
}   // namespace f4m_140b78430

// @f4 0x140b78440
namespace f4m_140b78440 {
struct FUN_140b78440_Settings
{
    uint8_t unk00[0x25];
    bool    a; // 0x25
    bool    b; // 0x26
};

extern FUN_140b78440_Settings* DAT_145aa4278;
void FUN_140b3bca0();

// Reasoned: unless skipped, refreshes and turns both settings on.
struct FUN_140b78440_Object
{
    void FUN_140b78440(bool skip);
};

void FUN_140b78440_Object::FUN_140b78440(bool skip)
{
    if (!skip)
    {
        FUN_140b3bca0();
        FUN_140b78440_Settings* settings = DAT_145aa4278;
        settings->a = true;
        settings->b = true;
    }
}
}   // namespace f4m_140b78440

// @f4 0x140b78460
namespace f4m_140b78460 {
uint64_t FUN_140b69670(uint64_t, uint32_t);

void FUN_140b78460(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) != 7)) {
        FUN_140b69670((arg1 + 16), 0);
        return;
    }
    if (!(static_cast<uint8_t>(arg2) == 8)) {
        FUN_140b69670((arg1 + 16), (static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(static_cast<uint8_t>(arg2)))) + 1));
        return;
    }
    return;
}
}   // namespace f4m_140b78460

// @f4 0x140b78760
namespace f4m_140b78760 {
// DestroyAndFreeBlock: destroys one object or a counted run of objects, then releases the
// storage through the global manager.  // src: reasoned name
void FUN_142114350(void* object);
void FUN_141b0f450(void* manager, BSSpinLock* lock);
void FUN_141b0f2e0(void* manager, void* block, bool aligned);

extern char DAT_1438cc980[];
extern BSSpinLock DAT_1438cce00;

void* DestroyAndFreeBlock(void* ptr, uint32_t flags)
{
    char* objects = static_cast<char*>(ptr);
    if (flags & 2) {
        int count = *reinterpret_cast<int*>(objects - 8);
        char* end = objects + static_cast<int64_t>(count) * 40;
        char* base = objects - 8;
        while (--count >= 0) {
            end -= 40;
            FUN_142114350(end);
        }
        if (flags & 1) {
            if (DAT_1438cce00.owningThread != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, base, false);
        }
        return base;
    }
    FUN_142114350(objects);
    if (flags & 1) {
        if (DAT_1438cce00.owningThread != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, objects, false);
    }
    return objects;
}
}   // namespace f4m_140b78760

// @f4 0x140b78840
namespace f4m_140b78840 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d20d28[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b78840(void** self, uint32_t flags) {
    *self = DAT_142d20d28;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b78840

// @f4 0x140b78890
namespace f4m_140b78890 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d20ce8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b78890(void** self, uint32_t flags) {
    *self = DAT_142d20ce8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b78890

// @f4 0x140b788e0
namespace f4m_140b788e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d20d28[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b788e0(void** self, uint32_t flags) {
    *self = DAT_142d20d28;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b788e0

// @f4 0x140b78930
namespace f4m_140b78930 {
// vtable installed while destruction is in progress.
extern const unsigned char DAT_142d20ce8[];
// MemoryManager singleton state: allocation buffer and init fence.
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(unsigned char* aBuffer, unsigned* aInitFence);
void FUN_141b0f2e0(unsigned char* aBuffer, void* aObject, bool aFree);

// A callable wrapper holding a function object; offset 0 is its vtable pointer.
struct CallableImpl {
    const unsigned char* vtable;
};

// std::_Func_impl<...>::`scalar deleting destructor'  // src: PDB 1.10.155
CallableImpl* FUN_140b78930(CallableImpl* self, char flags) {
    self->vtable = DAT_142d20ce8;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140b78930

// @f4 0x140b78980
namespace f4m_140b78980 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUAsyncModRequest@ModManager@@)
namespace ModManager {
    struct AsyncModRequest {
    public:
        virtual ~AsyncModRequest() {}
    };
}

// src: RTTI (slot 0 of ModManager::AsyncModRequest's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::AsyncModRequest* object, unsigned int flags)
{
    object->ModManager::AsyncModRequest::~AsyncModRequest();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78980

// @f4 0x140b789d0
namespace f4m_140b789d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140b778d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140b789d0(void* apArg1, int apArg2)
{
    FUN_140b778d0(apArg1, apArg2);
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
}   // namespace f4m_140b789d0

// @f4 0x140b78a30
namespace f4m_140b78a30 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member28
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
};
extern void* DAT_142d204c8[];
void FUN_140b77570(void* apThis);
extern void* DAT_142d204a8[];

Object* FUN_140b78a30(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d204c8;
	FUN_140b77570(&apThis->k28);
	apThis->pVtable = DAT_142d204a8;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b78a30

// @f4 0x140b78aa0
namespace f4m_140b78aa0 {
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

// src: RTTI (.?AUCloseModManager_ConfirmCallback@ModManager@@)
namespace ModManager {
    struct CloseModManager_ConfirmCallback : public IMessageBoxCallback {
    public:
        virtual ~CloseModManager_ConfirmCallback() {}
    };
}

// src: RTTI (slot 0 of ModManager::CloseModManager_ConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::CloseModManager_ConfirmCallback* object, unsigned int flags)
{
    object->ModManager::CloseModManager_ConfirmCallback::~CloseModManager_ConfirmCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78aa0

// @f4 0x140b78af0
namespace f4m_140b78af0 {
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

// src: RTTI (.?AUDeleteAllMods_ConfirmCallback@ModManager@@)
namespace ModManager {
    struct DeleteAllMods_ConfirmCallback : public IMessageBoxCallback {
    public:
        virtual ~DeleteAllMods_ConfirmCallback() {}
    };
}

// src: RTTI (slot 0 of ModManager::DeleteAllMods_ConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::DeleteAllMods_ConfirmCallback* object, unsigned int flags)
{
    object->ModManager::DeleteAllMods_ConfirmCallback::~DeleteAllMods_ConfirmCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78af0

// @f4 0x140b78b40
namespace f4m_140b78b40 {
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
extern const void* const DAT_142c632f8[];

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

struct IMessageBoxCallback
{
    const void* const* callbackVtable;
    uint64_t callbackState;
};

namespace ModManager
{
struct DeleteLibraryMod_ConfirmCallback : IMessageBoxCallback
{
    Scaleform::GFx::Value deleteMod;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b78b40 (DeleteLibraryMod_ConfirmCallback scalar deleting destructor)
void* ModManager::DeleteLibraryMod_ConfirmCallback::Destroy(unsigned int flags)
{
    deleteMod.Reset();
    callbackVtable = DAT_142c632f8;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_140b78b40

// @f4 0x140b78bd0
namespace f4m_140b78bd0 {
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
extern const void* const DAT_142c632f8[];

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

struct IMessageBoxCallback
{
    const void* const* callbackVtable;
    uint64_t callbackState;
};

namespace ModManager
{
struct DeleteMod_ConfirmCallback : IMessageBoxCallback
{
    Scaleform::GFx::Value deleteMod;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b78bd0 (DeleteMod_ConfirmCallback scalar deleting destructor)
void* ModManager::DeleteMod_ConfirmCallback::Destroy(unsigned int flags)
{
    deleteMod.Reset();
    callbackVtable = DAT_142c632f8;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_140b78bd0

// @f4 0x140b78c60
namespace f4m_140b78c60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ModManager {
    struct DownloadImageRequest;
}

void FUN_140b77c70(ModManager::DownloadImageRequest* object);  // ModManager::DownloadImageRequest's destructor

// src: RTTI (slot 0 of ModManager::DownloadImageRequest's vtable, .?AUDownloadImageRequest@ModManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::DownloadImageRequest* object, unsigned int flags)
{
    FUN_140b77c70(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78c60

// @f4 0x140b78cc0
namespace f4m_140b78cc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace ModManager {
    struct DownloadModRequest;
}

void FUN_140b77cf0(ModManager::DownloadModRequest* object);  // ModManager::DownloadModRequest's destructor

// src: RTTI (slot 0 of ModManager::DownloadModRequest's vtable, .?AUDownloadModRequest@ModManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::DownloadModRequest* object, unsigned int flags)
{
    FUN_140b77cf0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78cc0

// @f4 0x140b78d20
namespace f4m_140b78d20 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x160];
};

struct Member180
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
	Member180 k180;
};
extern void* DAT_142d204e8[];
void FUN_140b778d0(void* apThis);
extern void* DAT_142d204d8[];
extern void* DAT_142d204a8[];

Object* FUN_140b78d20(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d204e8;
	FUN_140b778d0(&apThis->k180);
	apThis->pVtable = DAT_142d204d8;
	FUN_140b778d0(&apThis->k20);
	apThis->pVtable = DAT_142d204a8;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b78d20

// @f4 0x140b78db0
namespace f4m_140b78db0 {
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
extern void* DAT_142d204d8[];
void FUN_140b778d0(void* apThis);
extern void* DAT_142d204a8[];

Object* FUN_140b78db0(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d204d8;
	FUN_140b778d0(&apThis->k20);
	apThis->pVtable = DAT_142d204a8;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b78db0

// @f4 0x140b78e20
namespace f4m_140b78e20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUAsyncModRequest@ModManager@@)
namespace ModManager {
    struct AsyncModRequest {
    public:
        virtual ~AsyncModRequest() {}
    };
}

// src: RTTI (.?AUGetIntRequest@ModManager@@)
namespace ModManager {
    struct GetIntRequest : public ModManager::AsyncModRequest {
    public:
        virtual ~GetIntRequest() {}
    };
}

// src: RTTI (slot 0 of ModManager::GetIntRequest's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::GetIntRequest* object, unsigned int flags)
{
    object->ModManager::GetIntRequest::~GetIntRequest();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78e20

// @f4 0x140b78e70
namespace f4m_140b78e70 {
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

// src: RTTI (.?AUModsChanged_ConfirmResetCallback@ModManager@@)
namespace ModManager {
    struct ModsChanged_ConfirmResetCallback : public IMessageBoxCallback {
    public:
        virtual ~ModsChanged_ConfirmResetCallback() {}
    };
}

// src: RTTI (slot 0 of ModManager::ModsChanged_ConfirmResetCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::ModsChanged_ConfirmResetCallback* object, unsigned int flags)
{
    object->ModManager::ModsChanged_ConfirmResetCallback::~ModsChanged_ConfirmResetCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b78e70

// @f4 0x140b78ec0
namespace f4m_140b78ec0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140b77e20(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140b78ec0(void* apArg1, int apArg2)
{
    FUN_140b77e20(apArg1, apArg2);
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
}   // namespace f4m_140b78ec0

// @f4 0x140b78f20
namespace f4m_140b78f20 {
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
extern const void* const DAT_142c632f8[];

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

struct IMessageBoxCallback
{
    const void* const* callbackVtable;
    uint64_t callbackState;
};

namespace ModManager
{
struct ReportMod_CategoryCallback : IMessageBoxCallback
{
    Scaleform::GFx::Value reportMod;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b78f20 (ReportMod_CategoryCallback scalar deleting destructor)
void* ModManager::ReportMod_CategoryCallback::Destroy(unsigned int flags)
{
    reportMod.Reset();
    callbackVtable = DAT_142c632f8;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_140b78f20

// @f4 0x140b78fb0
namespace f4m_140b78fb0 {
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
extern const void* const DAT_142c632f8[];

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

struct IMessageBoxCallback
{
    const void* const* callbackVtable;
    uint64_t callbackState;
};

namespace ModManager
{
struct ReportMod_ConfirmCallback : IMessageBoxCallback
{
    Scaleform::GFx::Value reportMod;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b78fb0 (ReportMod_ConfirmCallback scalar deleting destructor)
void* ModManager::ReportMod_ConfirmCallback::Destroy(unsigned int flags)
{
    reportMod.Reset();
    callbackVtable = DAT_142c632f8;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_140b78fb0
