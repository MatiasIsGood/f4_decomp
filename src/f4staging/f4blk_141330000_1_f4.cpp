// src/f4staging/f4blk_141330000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x141331080
namespace f4m_141331080 {
extern "C" int DAT_1438cce00;
extern "C" uint64_t DAT_1438cc980;
extern "C" void* DAT_142c4a948;

struct FuncObject_141331080 {
    virtual void unk00(uint32_t freeMemory) = 0;
    long refCount;                       
};

struct ArrayHolder_141331080 {
    FuncObject_141331080** items;        
    uint32_t capacity;                   
    uint32_t unk0c;                      
    BSTArrayBase base;                   
};

struct Container_141331080 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    ArrayHolder_141331080 holder;        
};

struct CallArgs_141331080 {
    FuncObject_141331080* func;          
    void** arg3;                         
    void** arg4;                         
    uint8_t* arg5;                       
    bool* handled;                       
};

struct AllocatorFunctor_141331080 {
    void* unk00;                         
    BSTArrayHeapAllocator* allocator;    
};

extern "C" void FUN_141b0f450(uint64_t* heap, int* state);
extern "C" void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
extern "C" void FUN_141333a70(ArrayHolder_141331080* holder, CallArgs_141331080* args, bool flag);
extern "C" FuncObject_141331080* FUN_141334830(void* memory, FuncObject_141331080* func,
                                               void* arg3, void* arg4, uint32_t arg5);

struct LocalRef_141331080 {
    FuncObject_141331080* object;        

    explicit LocalRef_141331080(FuncObject_141331080* obj) : object(obj) {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~LocalRef_141331080() {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
    }
};

void FUN_141331080(Container_141331080* container, FuncObject_141331080* func,
                   void* arg3, void* arg4, uint8_t arg5)
{
    if (arg5 >= 2)
        return;

    bool handled = false;
    CallArgs_141331080 args;
    args.func = func;
    args.arg3 = &arg3;
    args.arg4 = &arg4;
    args.arg5 = &arg5;
    args.handled = &handled;

    ArrayHolder_141331080* holder = &container->holder;
    FUN_141333a70(holder, &args, true);
    if (handled)
        return;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false);
    FuncObject_141331080* created = memory ? FUN_141334830(memory, func, arg3, arg4, arg5) : 0;
    LocalRef_141331080 localRef(created);

    AllocatorFunctor_141331080 functor;
    functor.unk00 = &DAT_142c4a948;
    functor.allocator = reinterpret_cast<BSTArrayHeapAllocator*>(holder);
    uint32_t index = holder->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), holder->capacity, 8);

    if (index != (uint32_t)-1)
    {
        FuncObject_141331080** slot = &holder->items[index];
        if (slot)
        {
            *slot = created;
            if (created)
                _InterlockedIncrement(&created->refCount);
        }
    }
}
}   // namespace f4m_141331080

// @f4 0x141331500
namespace f4m_141331500 {
// src: PC_PDB_2019 0x141331500
// GameScript::Internal::LOSEventData::LoadAndCreate

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern const void* const DAT_142d90778[];

void FUN_141b0f450(void* manager, uint32_t* initState);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_14270a120(void* message);
void FUN_14270a140(void* message);
void FUN_141b41ca0(void* string);
void FUN_141b41e60(void* string);

inline void* AllocateGameMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

class BSStorage
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int32_t Read(size_t size, void* buffer) const;
};

// Reads one value; leaves it unchanged when the read fails.
template <class T>
inline bool LoadValue(const BSStorage& storage, T& value)
{
    T loaded;
    int32_t error = storage.Read(sizeof(T), &loaded);
    if (error == 0)
    {
        value = loaded;
    }
    return error == 0;
}

// A cached error message whose text is built on demand from a captured event type.
struct EventTypeErrorMessage
{
    const void* const* vftable;
    const uint8_t* const* eventType;
    BSFixedString text;
};

namespace BSScript
{
    class IVMSaveLoadInterface;
    struct IHandleReaderWriter;

    class IVirtualMachine
    {
    public:
        virtual void Unk000();
        virtual void Unk008();
        virtual void Unk010();
        virtual void Unk018();
        virtual void Unk020();
        virtual void Unk028();
        virtual void Unk030();
        virtual void Unk038();
        virtual void Unk040();
        virtual void Unk048();
        virtual void Unk050();
        virtual void Unk058();
        virtual void Unk060();
        virtual void Unk068();
        virtual void Unk070();
        virtual void Unk078();
        virtual void Unk080();
        virtual void Unk088();
        virtual void Unk090();
        virtual void Unk098();
        virtual void Unk0A0();
        virtual void Unk0A8();
        virtual void Unk0B0();
        virtual void Unk0B8();
        virtual void Unk0C0();
        virtual void Unk0C8();
        virtual void Unk0D0();
        virtual void Unk0D8();
        virtual void Unk0E0();
        virtual void Unk0E8();
        virtual void Unk0F0();
        virtual void Unk0F8();
        virtual void Unk100();
        virtual void Unk108();
        virtual void Unk110();
        virtual void Unk118();
        virtual void Unk120();
        virtual void Unk128();
        virtual void Unk130();
        virtual void Unk138();
        virtual void Unk140();
        virtual void Unk148();
        virtual void Unk150();
        virtual void Unk158();
        virtual void Unk160();
        virtual void Unk168();
        virtual void Unk170();
        virtual void Unk178();
        virtual void Unk180();
        virtual void Unk188();
        virtual void Unk190();
        virtual void Unk198();
        virtual void Unk1A0();
        virtual void Unk1A8();
        virtual void Unk1B0();
        virtual void Unk1B8();
        virtual void Unk1C0();
        virtual void Unk1C8();
        virtual void Unk1D0();
        virtual void Unk1D8();
        virtual void Unk1E0();
        virtual void PostError(const EventTypeErrorMessage& message, int32_t severity);
    };
}

class ScriptObject;

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : refCount(0) {}

    long refCount;
};

template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer() : pointer(0) {}

    T* pointer;

    void operator=(T* other)
    {
        T* previous = pointer;
        if (other != previous)
        {
            if (other)
            {
                _InterlockedIncrement(&other->refCount);
            }
            pointer = other;
            if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            {
                previous->Destroy(1);
            }
        }
    }

    void Reset()
    {
        T* previous = pointer;
        if (previous)
        {
            pointer = 0;
            if (!_InterlockedDecrement(&previous->refCount))
            {
                previous->Destroy(1);
            }
        }
    }
};


namespace GameScript
{
    namespace Internal
    {
        class LOSEventData : public BSIntrusiveRefCounted
        {
        public:
            LOSEventData() : viewerHandle(0), targetHandle(0), eventType(0) {}

            virtual void Destroy(uint32_t flags);
            virtual void Unk08();
            virtual void Unk10();
            virtual void Unk18();
            virtual void Unk20();
            virtual void Unk28();
            virtual void Unk30();
            virtual bool Load(const BSStorage& storage, const BSScript::IVMSaveLoadInterface& saveLoadInterface,
                              const BSScript::IHandleReaderWriter& handleReaderWriter, uint16_t loadedVersion,
                              BSScript::IVirtualMachine& vm);

            static void* operator new(size_t size) { return AllocateGameMemory(size); }
            static void* operator new(size_t, void* memory) { return memory; }
            static void operator delete(void*, void*) {}
            static void operator delete(void* memory);

            BSTSmartPointer<ScriptObject> object;
            uint64_t viewerHandle;
            uint64_t targetHandle;
            int32_t eventType;

            static bool FUN_141331500(const BSStorage& storage, const BSScript::IVMSaveLoadInterface& saveLoadInterface,
                                      const BSScript::IHandleReaderWriter& handleReaderWriter, uint16_t loadedVersion,
                                      BSScript::IVirtualMachine& vm, BSTSmartPointer<LOSEventData>& newData);
        };

        class LOSDetectionEventData : public LOSEventData
        {
        public:
            LOSDetectionEventData() {}

            virtual void Destroy(uint32_t flags);
            virtual bool Load(const BSStorage& storage, const BSScript::IVMSaveLoadInterface& saveLoadInterface,
                              const BSScript::IHandleReaderWriter& handleReaderWriter, uint16_t loadedVersion,
                              BSScript::IVirtualMachine& vm);
        };

        class LOSDirectEventData : public LOSEventData
        {
        public:
            LOSDirectEventData();

            virtual void Destroy(uint32_t flags);
            virtual bool Load(const BSStorage& storage, const BSScript::IVMSaveLoadInterface& saveLoadInterface,
                              const BSScript::IHandleReaderWriter& handleReaderWriter, uint16_t loadedVersion,
                              BSScript::IVirtualMachine& vm);

            uint64_t sourceHandle;
            uint64_t lineOfSight;
        };

        bool LOSEventData::FUN_141331500(const BSStorage& storage, const BSScript::IVMSaveLoadInterface& saveLoadInterface,
                                         const BSScript::IHandleReaderWriter& handleReaderWriter, uint16_t loadedVersion,
                                         BSScript::IVirtualMachine& vm, BSTSmartPointer<LOSEventData>& newData)
        {
            uint8_t uctype;
            bool result = LoadValue(storage, uctype);
            if (uctype >= 2)
            {
                const uint8_t* capturedType = &uctype;
                EventTypeErrorMessage message;
                FUN_14270a120(&message);
                message.vftable = DAT_142d90778;
                message.eventType = &capturedType;
                FUN_141b41ca0(&message.text);
                vm.PostError(message, 2);
                FUN_141b41e60(&message.text);
                FUN_14270a140(&message);
                result = false;
            }
            else if (result)
            {
                LOSEventData* created;
                if (uctype == 0)
                {
                    created = new LOSDetectionEventData;
                }
                else if (uctype == 1)
                {
                    if (DAT_1438cce00 != 2)
                    {
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(LOSDirectEventData), 0, false);
                    created = new (memory) LOSDirectEventData;
                }
                else
                {
                    goto unknownType;
                }
                newData = created;
            unknownType:
                if (newData.pointer)
                {
                    result = newData.pointer->Load(storage, saveLoadInterface, handleReaderWriter, loadedVersion, vm);
                    if (!newData.pointer->object.pointer)
                    {
                        newData.Reset();
                    }
                }
            }
            return result;
        }
    }
}
}   // namespace f4m_141331500

// @f4 0x141331780
namespace f4m_141331780 {
// GameScript::Internal::LOSEventData::Load (0x141331780)
// src: PC_PDB_2019 (GameScript::Internal::LOSEventData::Load, GameScript::ReadFormIDFromSave,
//      GameScript::HandlePolicy::GetHandleForFormID, BSScript::Object, BSScript::ICachedErrorMessage,
//      BSScript::IVMSaveLoadInterface, BSScript::IHandleReaderWriter, BSScript::IVirtualMachine,
//      BSStorage, BSFixedString, MemoryManager)

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

class BSStorage {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual uint32_t Read(uint32_t a_numBytes, void* a_buf) const;
};

namespace BSScript {
    class Object {
    public:
        ~Object();
        uint32_t DecRef();
    };

    class ICachedErrorMessage {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
    };

    class IVMSaveLoadInterface {
    public:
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
        virtual bool GetReadableObject(uint64_t a_handle, Object*& a_outObj) const;
    };

    struct IHandleReaderWriter {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual bool ParseHandle(const BSStorage& a_storage, uint64_t& a_outHandle) const;
    };

    class IVirtualMachine {
    public:
        virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
        virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
        virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
        virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
        virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
        virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
        virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
        virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
        virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
        virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
        virtual void v60();
        virtual void ReportError(const ICachedErrorMessage& a_msg, uint32_t a_severity);
    };
}

extern "C" {
    // src: PC_PDB_2019 (BSScript::Internal::CachedErrorMessageImpl<lambda>::vftable)
    extern void* DAT_142d90790[];
}

namespace {
    struct HandleRefCapture {
        const uint64_t* handle;
    };

    struct CachedErrorMessageBase {
        BSScript::ICachedErrorMessage base;

        CachedErrorMessageBase()
            : base()
        {
            *reinterpret_cast<void**>(&base) = DAT_142d90790;
        }
    };

    struct CachedErrorMessageStub {
        CachedErrorMessageBase base;
        const HandleRefCapture* capture;
        BSFixedString cachedMessage;

        CachedErrorMessageStub(const HandleRefCapture& a_capture)
            : base()
            , capture(&a_capture)
            , cachedMessage()
        {}
    };
}

namespace GameScript {
    bool ReadFormIDFromSave(const BSStorage& a_storage, uint32_t& a_formID);

    class HandlePolicy {
    public:
        static uint64_t GetHandleForFormID(uint32_t a_formID);
    };

    namespace Internal {
        class LOSEventData {
        public:
            uint64_t unk08;
            BSScript::Object* object;
            uint64_t viewerHandle;
            uint64_t targetHandle;
            uint32_t eventType;

        protected:
            virtual bool Load(
                const BSStorage& a_storage,
                const BSScript::IVMSaveLoadInterface& a_saveLoad,
                const BSScript::IHandleReaderWriter& a_handleRW,
                uint16_t a_version,
                BSScript::IVirtualMachine& a_vm);
        };
    }
}

static inline bool ReadUInt64(const BSStorage& a_storage, uint64_t& a_out)
{
    uint64_t tmp;
    uint32_t err = a_storage.Read(sizeof(tmp), &tmp);
    if (err == 0) {
        a_out = tmp;
    }
    return err == 0;
}

bool GameScript::Internal::LOSEventData::Load(
    const BSStorage& a_storage,
    const BSScript::IVMSaveLoadInterface& a_saveLoad,
    const BSScript::IHandleReaderWriter& a_handleRW,
    uint16_t a_version,
    BSScript::IVirtualMachine& a_vm)
{
    uint64_t objHandle = 0;
    bool ok = ReadUInt64(a_storage, objHandle);

    if (a_version < 13) {
        uint32_t viewerFormID = 0;
        uint32_t targetFormID = 0;
        if (ok &&
            GameScript::ReadFormIDFromSave(a_storage, viewerFormID) &&
            GameScript::ReadFormIDFromSave(a_storage, targetFormID)) {
            viewerHandle = GameScript::HandlePolicy::GetHandleForFormID(viewerFormID);
            targetHandle = GameScript::HandlePolicy::GetHandleForFormID(targetFormID);
        } else {
            ok = false;
        }
    } else {
        if (!ok ||
            !a_handleRW.ParseHandle(a_storage, viewerHandle) ||
            !a_handleRW.ParseHandle(a_storage, targetHandle)) {
            ok = false;
        }
    }

    {
        struct { uint8_t value; } rawType;
        if (ok && a_storage.Read(1, &rawType) == 0 && rawType.value < 2) {
            eventType = rawType.value;
            ok = true;
        } else {
            ok = false;
        }
    }

    if (!a_saveLoad.GetReadableObject(objHandle, object)) {
        BSScript::Object* old = object;
        if (old) {
            object = 0;
            if (old->DecRef() == 0) {
                old->~Object();
                MemoryManager::Instance().Deallocate(old, false);
            }
        }

        HandleRefCapture cap = { &objHandle };
        CachedErrorMessageStub errMsg(cap);
        a_vm.ReportError(errMsg.base.base, 2);
    }

    return ok;
}
}   // namespace f4m_141331780

// @f4 0x141331a40
namespace f4m_141331a40 {
// Writes a line-of-sight detection event as a log message: the script object, the two handles, and whether
// detection was gained or lost.

// An interned string.  src: RTTI / PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    const char* QString() const;

    const char* data;
};

// Memory policy of a string with an inline fixed-size buffer.  src: PC_PDB_2019 (FixedLengthMemoryManagementPol)
class FixedLengthMemoryManagementPol {
};

// src: PC_PDB_2019 (BSStringT)
template <class T, uint32_t N, class Policy>
class BSStringT : public Policy {
public:
    BSStringT() : data(0), size(0), maxSize(0) {}
    ~BSStringT() { data = 0; }

    int SPrintF(const char* format, ...);
    const T* c_str() const { return data ? data : ""; }

    T buffer[N];
    T* data;
    uint16_t size;
    uint16_t maxSize;
};

namespace BSScript {

// src: PC_PDB_2019 (BSScript::Object)
class Object {
public:
    void CastToString(char* buffer, uint32_t bufferSize, bool quoted) const;
};

// Turns object handles into text, among other things.  src: RTTI (BSScript::IObjectHandlePolicy)
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    // src: reasoned name
    virtual void ConvertHandleToString(uint64_t handle, BSFixedString& string) const;
};

}

extern const char DAT_142d905f0[];

namespace GameScript {
namespace Internal {

// src: RTTI (GameScript::Internal::LOSDetectionEventData)
class LOSDetectionEventData {
public:
    virtual void ConvertToLogMessage(BSFixedString& message, const BSScript::IObjectHandlePolicy& policy) const;

    uint64_t unk08;
    BSScript::Object* object;
    uint64_t viewerHandle;   // src: reasoned name
    uint64_t targetHandle;   // src: reasoned name
    int32_t lost;            // src: reasoned name
};

// src: PC_PDB_2019 0x141331a40
void LOSDetectionEventData::ConvertToLogMessage(BSFixedString& message, const BSScript::IObjectHandlePolicy& policy) const
{
    char objectText[1024];
    if (object) {
        object->CastToString(objectText, 1024, false);
    } else {
        strcpy_s(objectText, 1024, "<nullptr>");
    }
    BSFixedString viewerText;
    BSFixedString targetText;
    policy.ConvertHandleToString(viewerHandle, viewerText);
    policy.ConvertHandleToString(targetHandle, targetText);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> text;
    const int32_t state = lost;
    const char* targetName = targetText.QString();
    text.SPrintF(DAT_142d905f0, objectText, viewerText.QString(), targetName, state == 0 ? "gained" : "lost");
    message = text.c_str();
}

}
}
}   // namespace f4m_141331a40

// @f4 0x141331e70
namespace f4m_141331e70 {
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apText);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

extern const char DAT_142c4bb83[];

template <class T, uint32_t N>
class FixedLengthMemoryManagementPol
{
public:
    T cBuffer[N];
};

template <class T, uint32_t N, template <class, uint32_t> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }
    int SPrintF(const T* apFormat, ...);
    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

namespace BSScript
{
    class Object
    {
    public:
        void CastToString(char* apBuffer, uint32_t auiBufferSize, bool abUseHex) const;
    };

    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const;
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& auiType) const;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const;
        virtual unsigned __int64 EmptyHandle() const;
        virtual void Unknown07() const;
        virtual void Unknown08() const;
        virtual void Unknown09() const;
        virtual void Unknown10() const;
        virtual void Unknown11() const;
        virtual void Unknown12() const;
        virtual void Unknown13() const;
        virtual void Unknown14() const;
        virtual void ConvertHandleToString(unsigned __int64 auiHandle, BSFixedString& arString) const;
    };
}

extern const char DAT_142d90668[];
extern const char DAT_142d905d0[];
extern const char DAT_142d905dc[];
extern const char DAT_142d905e4[];

namespace GameScript
{
namespace Internal
{
    class LOSEventData
    {
    public:
        virtual ~LOSEventData();

        void* pUnk08;
        BSScript::Object* pObject;          // 10
        unsigned __int64 uiViewerHandle;    // 18
        unsigned __int64 uiTargetHandle;    // 20
        uint32_t bLost;                   // 28
    };

    class LOSDirectEventData : public LOSEventData
    {
    public:
        virtual void ConvertToLogMessage(BSFixedString& arsMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const;

        BSFixedString sViewerNode;          // 30
        BSFixedString sTargetNode;          // 38
    };

// src: PC_PDB_2019 0x141331e70
void LOSDirectEventData::ConvertToLogMessage(BSFixedString& arsMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const
{
    char sobjectName[1024];
    if (pObject)
        pObject->CastToString(sobjectName, 1024, false);
    else
        strcpy_s(sobjectName, 1024, DAT_142d905d0);

    BSFixedString viewerString;
    BSFixedString targetString;
    aHandlePolicy.ConvertHandleToString(uiViewerHandle, viewerString);
    aHandlePolicy.ConvertHandleToString(uiTargetHandle, targetString);

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> smessageBuffer;
    uint32_t uiLost = bLost;
    const char* pTargetNode = sTargetNode.QString();
    const char* pTarget = targetString.QString();
    const char* pViewerNode = sViewerNode.QString();
    smessageBuffer.SPrintF(DAT_142d90668, sobjectName, viewerString.QString(), pViewerNode, pTarget, pTargetNode,
                           uiLost == 0 ? DAT_142d905dc : DAT_142d905e4);
    arsMessage = smessageBuffer.c_str();
}

}
}
}   // namespace f4m_141331e70
