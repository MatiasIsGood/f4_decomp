// src/f4staging/f4blk_141330000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <functional>

// @f4 0x1413311d0
namespace f4m_1413311d0 {
namespace BSScript {
struct Object;
}

namespace GameScript {

// BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>.  // src: PDB 1.10.155
struct ObjectSmartPointer {
    BSScript::Object* pPtr;
};

// GameScript::Internal::LOSEventData: the intrusive count follows the vftable.  // src: PDB 1.10.155
struct LOSEventData {
    void** __vftable;  // 0x00
    long uiRefCount;   // 0x08
};

// GameScript::Internal::LOSDirectEventData  // src: PDB 1.10.155
struct LOSDirectEventData : LOSEventData {
};

// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>
// src: PDB 1.10.155
struct LOSEventArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The match arguments of the conditional remove.  // src: PDB 1.10.155
struct LOSEventMatch {
    const ObjectSmartPointer* apObject;     // 0x00
    const unsigned __int64* aViewer;        // 0x08
    const unsigned __int64* aTarget;        // 0x10
    unsigned __int8* aeType;                // 0x18
    const BSFixedString* asSourceNode;      // 0x20
    const BSFixedString* asTargetNode;      // 0x28
    bool* bfound;                           // 0x30
};

// BSTArray<...>::ConditionalRemove<...>  // src: PDB 1.10.155
extern "C" void FUN_141333660(LOSEventArray* array, const LOSEventMatch* predicate, bool bRemoveAll);
// GameScript::Internal::LOSDirectEventData::LOSDirectEventData  // src: PDB 1.10.155
extern "C" LOSDirectEventData* FUN_1413348d0(void* memory, const ObjectSmartPointer* apObject,
                                              unsigned __int64 aViewer, unsigned __int64 aTarget, int eType,
                                              const BSFixedString* asSourceNode, const BSFixedString* asTargetNode);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern "C" void* FUN_141b0efd0(void* buffer, unsigned int size, unsigned int align, bool zeroed);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void FUN_141b0f450(void* buffer, unsigned int* fence);
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c4a948[];
// MemoryManager singleton buffer and init fence  // src: PDB 1.10.155
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

// GameScript::LOSEventHandler  // src: PDB 1.10.155
struct LOSEventHandler {
    void** __vftable;         // 0x00
    char pad_08[0x08];        // 0x08 (singleton base)
    void* pVM;                // 0x10
    BSSpinLock LOSLock;       // 0x18
    LOSEventArray LOSEventA;  // 0x20

    void RegisterForDirectLOSEventsImpl(const ObjectSmartPointer* apObject, unsigned __int64 aViewer,
                                        const BSFixedString* asSourceNode, unsigned __int64 aTarget,
                                        const BSFixedString* asTargetNode, unsigned __int8 aeType);
};

void LOSEventHandler::RegisterForDirectLOSEventsImpl(const ObjectSmartPointer* apObject, unsigned __int64 aViewer,
                                                     const BSFixedString* asSourceNode, unsigned __int64 aTarget,
                                                     const BSFixedString* asTargetNode, unsigned __int8 aeType)
{
    if (aeType < 2u) {
        LOSEventArray* pArray = &LOSEventA;
        bool bfound = false;
        LOSEventMatch predicate;
        predicate.apObject = apObject;
        predicate.aViewer = &aViewer;
        predicate.aTarget = &aTarget;
        predicate.aeType = &aeType;
        predicate.asSourceNode = asSourceNode;
        predicate.asTargetNode = asTargetNode;
        predicate.bfound = &bfound;

        FUN_141333660(pArray, &predicate, true);
        if (!bfound) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

            LOSDirectEventData* pNew = (LOSDirectEventData*)FUN_141b0efd0(DAT_1438cc980, 0x40, 0, false);
            LOSEventData* pEvent =
                pNew != nullptr
                    ? (LOSEventData*)FUN_1413348d0(pNew, apObject, aViewer, aTarget, aeType, asSourceNode, asTargetNode)
                    : nullptr;

            if (pEvent != nullptr)
                _InterlockedIncrement(&pEvent->uiRefCount);

            unsigned int capacity = pArray->allocator.capacity;
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&pArray->allocator);
            unsigned int index = pArray->base.AddUninitialized(functor, capacity, 8u);
            if (index != 0xFFFFFFFFu) {
                LOSEventData** buffer = (LOSEventData**)pArray->allocator.data;
                LOSEventData** slot = &buffer[index];
                if (slot != nullptr) {
                    *slot = pEvent;
                    if (pEvent == nullptr)
                        return;
                    _InterlockedIncrement(&pEvent->uiRefCount);
                }
            }

            if (pEvent != nullptr && _InterlockedDecrement(&pEvent->uiRefCount) == 0)
                ((void(__fastcall*)(LOSEventData*, int))pEvent->__vftable[0])(pEvent, 1);
        }
    }
}

}  // namespace GameScript
}   // namespace f4m_1413311d0

// @f4 0x141331360
namespace f4m_141331360 {
// Does nothing (an empty override or callback).
void FUN_141331360()
{
}
}   // namespace f4m_141331360

// @f4 0x141331370
namespace f4m_141331370 {
struct StorageBuf;
struct Storage;
struct SaveLoadIface;
struct HandleRW;
struct LOSEventData;

struct StorageBuf
{
    uint8_t pad0[0x10];
    unsigned char* m10;
};

struct Storage
{
    void** vtbl;
    uint8_t pad8[0x8];
    StorageBuf* m10;
    unsigned char m18;
};

struct SaveLoadIface
{
    void** vtbl;
};

struct HandleRW
{
    void** vtbl;
};

struct LOSEventData
{
    void** vtbl;
    uint8_t pad8[0x8];
    StorageBuf* pObject;
    unsigned __int64 ViewerHandle;
    unsigned __int64 TargetHandle;
    unsigned char eEventType;
};

extern "C" int FUN_140466520(void*, unsigned __int64);

bool FUN_141331370(LOSEventData* apThis, Storage* arStorage, SaveLoadIface* aSaveLoadInterface, HandleRW* aHandleReaderWriter)
{
    union
    {
        unsigned char b;
        unsigned __int64 q;
    } tmp;
    bool ok;
    tmp.b = ((unsigned char(*)(LOSEventData*))apThis->vtbl[2])(apThis);
    if (arStorage->m18 != 0 && arStorage->m10 != 0)
    {
        if (FUN_140466520(arStorage, 1) != 0)
        {
            goto fail;
        }
        StorageBuf* buf = arStorage->m10;
        *buf->m10 = tmp.b;
        buf->m10 = buf->m10 + 1;
    }
    else
    {
        if (((int(*)(Storage*, unsigned __int64, unsigned char*))arStorage->vtbl[5])(arStorage, 1, &tmp.b) != 0)
        {
            goto fail;
        }
    }
    tmp.q = ((unsigned __int64(*)(SaveLoadIface*, StorageBuf*))aSaveLoadInterface->vtbl[8])(aSaveLoadInterface, apThis->pObject);
    if (arStorage->m18 != 0 && arStorage->m10 != 0)
    {
        if (FUN_140466520(arStorage, 8) != 0)
        {
            goto fail;
        }
        StorageBuf* buf = arStorage->m10;
        *(unsigned __int64*)buf->m10 = tmp.q;
        buf->m10 = buf->m10 + 8;
    }
    else
    {
        if (((int(*)(Storage*, unsigned __int64, unsigned __int64*))arStorage->vtbl[5])(arStorage, 8, &tmp.q) != 0)
        {
            goto fail;
        }
    }
    if (((bool(*)(HandleRW*, Storage*, void*))aHandleReaderWriter->vtbl[2])(aHandleReaderWriter, arStorage, (void*)apThis->ViewerHandle) == false)
    {
        goto fail;
    }
    if (((bool(*)(HandleRW*, Storage*, void*))aHandleReaderWriter->vtbl[2])(aHandleReaderWriter, arStorage, (void*)apThis->TargetHandle) == false)
    {
        goto fail;
    }
    tmp.b = apThis->eEventType;
    if (arStorage->m18 != 0 && arStorage->m10 != 0)
    {
        if (FUN_140466520(arStorage, 1) != 0)
        {
            goto fail;
        }
        StorageBuf* buf = arStorage->m10;
        *buf->m10 = tmp.b;
        buf->m10 = buf->m10 + 1;
        ok = true;
    }
    else
    {
        if (((int(*)(Storage*, unsigned __int64, unsigned char*))arStorage->vtbl[5])(arStorage, 1, &tmp.b) != 0)
        {
            goto fail;
        }
        ok = true;
    }
    return ok;
fail:
    return false;
}
}   // namespace f4m_141331370

// @f4 0x141331950
namespace f4m_141331950 {
class Actor;
class TESObjectREFR;

// Only the form type byte is needed here.
class TESForm {
public:
    uint8_t pad[0x1a];
    uint8_t formType;
};

namespace BSScript {
// src: RTTI (class); slot order from the modding community
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t type, uint64_t handle) const = 0;
    virtual bool GetHandleType(uint64_t handle, uint32_t& type) const = 0;
    virtual bool IsHandleLoaded(uint64_t handle) const = 0;
    virtual bool IsHandleObjectAvailable(uint64_t handle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(uint64_t handle) const = 0;
    virtual uint64_t EmptyHandle() const = 0;
    virtual uint64_t GetHandleForObject(uint32_t type, const void* object) const = 0;
    virtual bool HasParent(uint64_t childHandle) const = 0;
    virtual uint64_t GetParentHandle(uint64_t childHandle) const = 0;
    virtual uint64_t GetHandleScriptsMovedFrom(uint64_t newHandle) const = 0;
    virtual uint64_t GetSaveLoadHandle(uint64_t handle) const = 0;
    virtual TESForm* GetObjectForHandle(uint32_t type, uint64_t handle) const = 0;
};
}

bool FUN_14135b680(Actor* viewer, TESForm* target, void* context);

namespace GameScript {
namespace Internal {

struct LOSEventKey {
    uint64_t value;
};

// src: RTTI (class name); fields from this function
class LOSDetectionEventData {
public:
    typedef std::function<void(const LOSEventKey&, bool, Actor*, TESForm*)> Callback;

    virtual ~LOSDetectionEventData();
    virtual bool Process(void* context, BSScript::IObjectHandlePolicy* policy, const Callback& callback);

    uint64_t unk08;
    LOSEventKey key;
    uint64_t viewerHandle;
    uint64_t targetHandle;
    uint32_t losType;
};

// src: reasoned name (resolves the viewer actor and target, tests line of sight, fires the callback when the
// result is the one this registration waits for: 0 = gained, 1 = lost)
bool LOSDetectionEventData::Process(void* context, BSScript::IObjectHandlePolicy* policy, const Callback& callback)
{
    TESForm* viewerForm = policy->GetObjectForHandle(0x40, viewerHandle);
    TESForm* target = policy->GetObjectForHandle(0x40, targetHandle);
    Actor* viewer = 0;
    if (viewerForm && viewerForm->formType == 0x41)
        viewer = (Actor*)viewerForm;
    bool handled = false;
    if (viewer && target) {
        bool hasLOS = FUN_14135b680(viewer, target, context);
        if ((hasLOS && losType == 0) || (!hasLOS && losType == 1)) {
            callback(key, hasLOS, viewer, target);
            handled = true;
        }
    }
    return handled;
}

}
}
}   // namespace f4m_141331950

// @f4 0x141331bb0
namespace f4m_141331bb0 {
// src: PC_PDB_2019 0x141331bb0
// GameScript::Internal::LOSDetectionEventData::DumpToLogIfMatches (Game/Script/EventHandlers/BGSGameScriptLOSEventHandler.cpp):
// when the event's script object has the handle (and, if given, the script type) being dumped, posts a log line.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    unsigned int QLength() const;

    const char* data;
};

extern const void* DAT_142d907a8;   // vtable of CachedErrorMessageImpl<lambda> used below

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Object, reduced)
    class Object
    {
    public:
        unsigned __int64 GetHandle() const;
    };

    struct IObjectHandlePolicy;

    class ICachedErrorMessage;
    void FUN_14270a120(ICachedErrorMessage* apMessage) throw();   // ICachedErrorMessage::ICachedErrorMessage
    void FUN_14270a140(ICachedErrorMessage* apMessage) throw();   // ICachedErrorMessage::~ICachedErrorMessage

    // src: PC_PDB_2019 (BSScript::ICachedErrorMessage; its constructor and destructor are out of line)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() { FUN_14270a120(this); }
        ~ICachedErrorMessage() { FUN_14270a140(this); }
    };

    namespace Internal
    {
        // src: PC_PDB_2019 (BSScript::Internal::CachedErrorMessageImpl<F> for the lambda below; its vtable is
        // DAT_142d907a8, the lambda type cannot be named)
        template <class F>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const F& aFunctor) : vftable(&DAT_142d907a8), Functor(aFunctor) {}

            const void* vftable;        // 00
            const F& Functor;           // 08
            BSFixedString sMessage;     // 10
        };
    }

    // src: PC_PDB_2019 (BSScript::ErrorLogger, reduced)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        template <class F>
        void PostError(Severity aeSeverity, const F& aFunctor)
        {
            PostCachedError(Internal::CachedErrorMessageImpl<F>(aFunctor), aeSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
    };
}

// BSScript::IsTypeOrParentType (src: PC_PDB_2019; the address is bound under another name)
bool FUN_142710cc0(const BSFixedString& aTypeName, BSScript::Object* apObject);

// src: PC_PDB_2019 (BSTSmartPointer<T>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (GameScript::Internal::LOSEventData, reduced)
        class LOSEventData
        {
        public:
            virtual ~LOSEventData();
            virtual bool Unk01();
            virtual bool Unk02();
            virtual bool Unk03();
            virtual void ConvertToLogMessage(BSFixedString& arMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const = 0;
            virtual bool Unk05();
            virtual void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const = 0;

            unsigned int uiRefCount;                    // 08
            BSTSmartPointer<BSScript::Object> spObject; // 10
        };

        class LOSDetectionEventData : public LOSEventData
        {
        public:
            virtual void ConvertToLogMessage(BSFixedString& arMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const;
            virtual void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const;
        };
    }
}

void GameScript::Internal::LOSDetectionEventData::DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject,
    const BSFixedString& aScriptName, const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const throw()
{
    const BSTSmartPointer<BSScript::Object>& rspObject = spObject;
    if (rspObject && rspObject->GetHandle() == aObject && (!aScriptName.QLength() || FUN_142710cc0(aScriptName, rspObject))) {
        arLogger.PostError(BSScript::ErrorLogger::kInfo, [apLinePrefix, &rspObject, &aHandlePolicy, this](BSFixedString& arMessage) {
            ConvertToLogMessage(arMessage, aHandlePolicy);
        });
    }
}
}   // namespace f4m_141331bb0

// @f4 0x141331ca0
namespace f4m_141331ca0 {
class TESObjectREFR;
template<class Signature>
class BSTThreadScrapFunction : public std::function<Signature> {};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefCount>
class BSTSmartPointer { T* ptr; };

namespace BSScript {
class Object;
struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int, uint64_t) const = 0;
    virtual bool GetHandleType(uint64_t, unsigned int&) const = 0;
    virtual bool IsHandleLoaded(uint64_t) const = 0;
    virtual bool IsHandleObjectAvailable(uint64_t) const = 0;
    virtual bool ShouldAttemptToCleanHandle(uint64_t) const = 0;
    virtual uint64_t EmptyHandle() const = 0;
    virtual uint64_t GetHandleForObject(unsigned int, const void*) const = 0;
    virtual bool HasParent(uint64_t) const = 0;
    virtual uint64_t GetParentHandle(uint64_t) const = 0;
    virtual uint64_t GetHandleScriptsMovedFrom(uint64_t) const = 0;
    virtual uint64_t GetSaveRemappedHandle(uint64_t) const = 0;
    virtual void* GetObjectForHandle(unsigned int, uint64_t) const = 0;
};
}

namespace GameScript {
bool DirectLOSToTarget(const TESObjectREFR*, const BSFixedString&, TESObjectREFR*, const BSFixedString&, bool&);

namespace Internal {
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ScriptObjectPtr;
typedef BSTThreadScrapFunction<void(const ScriptObjectPtr&, bool, TESObjectREFR*, TESObjectREFR*)> SendLOSEvent;

class LOSEventData {
public:
    virtual ~LOSEventData();
    virtual bool Update(bool&, const BSScript::IObjectHandlePolicy&, const SendLOSEvent&) = 0;
protected:
    enum EventType { kGainLOS, kLoseLOS };
    uint32_t refCount;
    ScriptObjectPtr receiver;
    uint64_t viewerHandle;
    uint64_t targetHandle;
    EventType eventType;
};

class LOSDirectEventData : public LOSEventData {
public:
    virtual bool Update(bool&, const BSScript::IObjectHandlePolicy&, const SendLOSEvent&);
    BSFixedString sViewerNode;
    BSFixedString sTargetNode;
};

// src: PC_PDB_2019 0x141331ca0
bool LOSDirectEventData::Update(bool& arPerformedLOSCheck, const BSScript::IObjectHandlePolicy& aHandlePolicy,
                                const SendLOSEvent& aSendEventFunctor)
{
    const unsigned int referenceType = 0x40;
    TESObjectREFR* viewer = static_cast<TESObjectREFR*>(aHandlePolicy.GetObjectForHandle(referenceType, viewerHandle));
    TESObjectREFR* target = static_cast<TESObjectREFR*>(aHandlePolicy.GetObjectForHandle(referenceType, targetHandle));
    bool sent = false;
    if (viewer && target) {
        bool hasLOS = DirectLOSToTarget(viewer, sViewerNode, target, sTargetNode, arPerformedLOSCheck);
        if ((hasLOS && eventType == kGainLOS) || (!hasLOS && eventType == kLoseLOS)) {
            aSendEventFunctor(receiver, hasLOS, viewer, target);
            sent = true;
        }
    }
    return sent;
}
}
}
}   // namespace f4m_141331ca0

// @f4 0x141331d80
namespace f4m_141331d80 {
// The save string table.  src: PC_PDB_2019
class WritableStringTable
{
public:
    void AddToStringTable(BSFixedString const& str);
};

// The save/load interface.  src: PC_PDB_2019
class IVMSaveLoadInterface
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual WritableStringTable* V20();
};

// The LOS event data base.  src: PC_PDB_2019
class LOSEventData
{
public:
    virtual void Unknown00();
    char pad008[0x28];   // 0x08..0x2f
};

// The direct LOS event data.  src: PC_PDB_2019
class LOSDirectEventData : public LOSEventData
{
public:
    BSFixedString sViewerNode;   // 0x30
    BSFixedString sTargetNode;   // 0x38

    virtual void PreSave(IVMSaveLoadInterface& arSaveLoadInterface) const;
};

// The save string table append.  src: PC_PDB_2019
extern "C" void FUN_14270e710(WritableStringTable* self, BSFixedString const& str);

// src: PC_PDB_2019 0x141331d80
void LOSDirectEventData::PreSave(IVMSaveLoadInterface& arSaveLoadInterface) const
{
    FUN_14270e710(arSaveLoadInterface.V20(), sViewerNode);
    FUN_14270e710(arSaveLoadInterface.V20(), sTargetNode);
}
}   // namespace f4m_141331d80

// @f4 0x141331de0
namespace f4m_141331de0 {
struct Context_141331de0
{
    uint64_t unk00;      
};

struct Target_141331de0
{
    uint64_t unk00;      
};

struct Source_141331de0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual Target_141331de0* unk98();
};

struct Holder_141331de0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint64_t unk28;      
    uint64_t first;      
    uint64_t second;     
};

bool FUN_141331370(Holder_141331de0* holder, Context_141331de0* context, Source_141331de0* source);
bool FUN_14270e9e0(Target_141331de0* target, Context_141331de0* context, void* out);

bool FUN_141331de0(Holder_141331de0* holder, Context_141331de0* context, Source_141331de0* source)
{
    if (FUN_141331370(holder, context, source))
    {
        if (FUN_14270e9e0(source->unk98(), context, &holder->first))
        {
            if (FUN_14270e9e0(source->unk98(), context, &holder->second))
                return true;
        }
    }
    return false;
}
}   // namespace f4m_141331de0
