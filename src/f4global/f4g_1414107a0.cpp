#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"

#include "BSExtraData.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"

// src: PC_PDB_2019 0x140411410
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class ExtraRefrPath;

ObjectRefHandle* FUN_140411410(TESObjectREFR*, ObjectRefHandle*);
void FUN_141b10930(BSReadWriteLock*);
void FUN_141b10bf0(BSReadWriteLock*);
void FUN_141b41ca0(BSFixedString*) throw(); // Q14: This constructor cannot throw.
void FUN_141b41e60(BSFixedString*) throw(); // Q14: Interned string cleanup cannot throw.
ExtraRefrPath* FUN_1400c26e0(void*);
void FUN_1400c2710(ExtraRefrPath*, const NiPoint3&, const NiPoint3&, const NiPoint3&,
                   const NiPoint3&, float, float);

// src: reasoned name for the extra data chain and its presence information.
class BaseExtraList
{
public:
    BSExtraData* head;
    BSExtraData** tail;
    unsigned char* presence;

    BSExtraData* GetExtraData(unsigned char type) const;
};

// src: PC_PDB_2019 0x140042fa0
class ExtraDataList
{
public:
    uint32_t refCount;
    BaseExtraList extraData;
    BSReadWriteLock lock;

    BSExtraData* AddExtra(BSExtraData* extra);
};

// src: reasoned name for the scope of a read lock.
class ExtraListReadLock
{
public:
    explicit ExtraListReadLock(BSReadWriteLock* lock) : lock_(lock)
    {
        FUN_141b10930(lock_);
    }

    void Unlock()
    {
        if (lock_)
            FUN_141b10bf0(lock_);
    }

private:
    BSReadWriteLock* lock_;
};

// src: PC_PDB_2019 0x14000ab60
template<class T>
class NiPointer
{
public:
    NiPointer(T* object = nullptr) : object_(object)
    {
        if (object_)
            object_->IncRefCount();
    }

    void Release()
    {
        if (object_)
            object_->DecRefCount();
    }

private:
    T* object_;
};

class HandleManager;

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(ObjectRefHandle& handle, NiPointer<T>& object);
};

// src: PC_PDB_2019 0x1403e14d0
class TESObjectCELL
{
public:
    static void QueueMovingRefOperation(TESObjectREFR* object, bool add);
};

namespace TESObjectREFRTranslationEvent
{
enum REFR_TRANSLATION_EVENT_TYPE
{
    kFailed = 0
};
}

namespace TESObjectREFR_Events
{
void SendTranslationEvent(const NiPointer<TESObjectREFR>& object,
                          TESObjectREFRTranslationEvent::REFR_TRANSLATION_EVENT_TYPE event);
}

namespace BSScript
{
// src: PC_PDB_2019 0x14270a120
class ICachedErrorMessage
{
public:
    ICachedErrorMessage() throw(); // Q14: The base constructor cannot throw.
    virtual ~ICachedErrorMessage() throw(); // Q14: The base destructor cannot throw.
};

namespace Internal
{
// src: reasoned name for a scoped interned message string.
class ErrorMessageString : public BSFixedString
{
public:
    ErrorMessageString() { FUN_141b41ca0(this); }
    ~ErrorMessageString() { FUN_141b41e60(this); }
};

// src: PC_PDB_2019 0x142d8dce0
template<class Message>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    explicit CachedErrorMessageImpl(Message message) : message_(message) {}

private:
    Message message_;
    ErrorMessageString cachedMessage_;
};
}

// src: PC_PDB_2019 IVirtualMachine::PostErrorToLogger
class IVirtualMachine
{
public:
    void PostErrorToLogger(const ICachedErrorMessage& message, unsigned int stackID,
                           unsigned int severity) const throw()
    {
        typedef void (*PostErrorMethod)(const IVirtualMachine*, const ICachedErrorMessage&,
                                        unsigned int, unsigned int);
        const size_t postErrorSlot = 60; // src: reasoned from virtual dispatch.
        (*reinterpret_cast<const PostErrorMethod* const*>(this))[postErrorSlot](
            this, message, stackID, severity);
    }
};

// src: PC_PDB_2019 0x140405e50
inline NiRefObject* GetLoaded3D(const TESObjectREFR* object)
{
    typedef NiRefObject* (*Get3DMethod)(const TESObjectREFR*);
    const size_t get3DSlot = 140; // src: reasoned from virtual dispatch.
    return (*reinterpret_cast<const Get3DMethod* const*>(object))[get3DSlot](object);
}
}

extern const char DAT_142da96e0[];
extern const float DAT_14381d0f8;

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x1414107a0
void mem_ObjectReference_TranslateTo(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                                    TESObjectREFR* apSelf, float x, float y, float z,
                                    float xAngle, float yAngle, float zAngle, float speed,
                                    float maxRotationSpeed)
{
    TESObjectCELL* parentCell = apSelf->pParentCell;
    NiRefObject* loaded3D = BSScript::GetLoaded3D(apSelf);
    if (loaded3D)
        loaded3D->IncRefCount();
    ObjectRefHandle hself;
    FUN_140411410(apSelf, &hself);
    NiPointer<TESObjectREFR> spself;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hself, spself);

    if (parentCell && loaded3D)
    {
        ExtraRefrPath* path;
        {
            ExtraDataList* extraList = apSelf->spExtraList.pPtr;
            ExtraListReadLock lock(&extraList->lock);
            const unsigned char refrPathType = 0xa1; // src: reasoned from the extra data lookup.
            path = reinterpret_cast<ExtraRefrPath*>(extraList->extraData.GetExtraData(refrPathType));
            lock.Unlock();
        }
        if (!path)
        {
            const size_t extraRefrPathSize = 0x70; // src: reasoned from the path allocation.
            void* storage = MemoryManager::Instance().Allocate(extraRefrPathSize, 0, false);
            path = storage ? FUN_1400c26e0(storage) : nullptr;
            apSelf->spExtraList.pPtr->AddExtra(reinterpret_cast<BSExtraData*>(path));
            const int refrPathChange = INT32_MIN; // src: reasoned from the change flag.
            apSelf->AddChange(refrPathChange);
        }

        const float degreesToRadians = DAT_14381d0f8;
        FUN_1400c2710(path, apSelf->data.Location, apSelf->data.Angle, NiPoint3(x, y, z),
                      NiPoint3(degreesToRadians * xAngle, degreesToRadians * yAngle,
                               degreesToRadians * zAngle),
                      speed, degreesToRadians * maxRotationSpeed);
        TESObjectCELL::QueueMovingRefOperation(apSelf, true);
    }
    else
    {
        {
            BSScript::Internal::CachedErrorMessageImpl<const char*> message(DAT_142da96e0);
            apVM->PostErrorToLogger(message, auiStackID, 2);
        }
        TESObjectREFR_Events::SendTranslationEvent(spself, TESObjectREFRTranslationEvent::kFailed);
    }
    // Q14: Release the handle reference before the loaded scene object.
    spself.Release();
    if (loaded3D)
        loaded3D->DecRefCount();
}
}
}
