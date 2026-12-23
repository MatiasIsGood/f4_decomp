// src/f4staging/f4blk_1412e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>

// @f4 0x1412e91b0
namespace f4m_1412e91b0 {
// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& aItem);

    // Returns the index of the first element equal to the item, or -1.
    uint32_t GetItemIndex(const T& aItem) const {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i) {
            if (static_cast<T*>(this->data)[i] == aItem) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    bool operator==(const BSTSmartPointer& aRhs) const { return pObject == aRhs.pObject; }

    T* pObject;
};

namespace BSScript {
class Object;
}

namespace GameScript {
namespace Internal {

class BroadcastEventManager {
private:
    void RegisterImpl(const BSTSmartPointer<BSScript::Object>& aspObject);

    uint64_t uiLock;
    BSTArray<BSTSmartPointer<BSScript::Object> > RegisteredObjects;
};

// Adds the object to the registered list unless it is already there.
// src: PC_PDB_2019 0x1412e91b0
void BroadcastEventManager::RegisterImpl(const BSTSmartPointer<BSScript::Object>& aspObject) {
    if (RegisteredObjects.GetItemIndex(aspObject) == (uint32_t)-1) {
        RegisteredObjects.Add(aspObject);
    }
}

}  // namespace Internal
}  // namespace GameScript
}   // namespace f4m_1412e91b0

// @f4 0x1412e9210
namespace f4m_1412e9210 {
namespace BSScript { class Object; }

struct ObjectSmartPtr
{
    BSScript::Object* pObject;
};

struct ObjectArray
{
    ObjectSmartPtr* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;

    uint32_t Find(const ObjectSmartPtr& arItem) const
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (pData[i].pObject == arItem.pObject)
                uiIndex = i;
        }
        return uiIndex;
    }
};

void FUN_1412ea230(ObjectArray* apArray, uint32_t auiIndex, uint32_t auiCount);

namespace GameScript { namespace Internal {
class BroadcastEventManager
{
public:
    void UnregisterImpl(const ObjectSmartPtr& apObject);

    char pad0[8];
    ObjectArray kObjects;
};

// src: PC_PDB_2019 0x1412e9210
void BroadcastEventManager::UnregisterImpl(const ObjectSmartPtr& apObject)
{
    uint32_t uiIndex = kObjects.Find(apObject);
    if (uiIndex != 0xFFFFFFFF)
        FUN_1412ea230(&kObjects, uiIndex, 1);
}
}}
}   // namespace f4m_1412e9210

// @f4 0x1412e9290
namespace f4m_1412e9290 {
extern "C" int FUN_140466520(void* self, int a);

struct Cls_1412e9290 {
    uint8_t* unk00;
    uint8_t* unk08;
    uint8_t* unk10;
};

struct Sub_1412e9290 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
    uint8_t unk18;
};

extern "C" bool FUN_1412e9290(Cls_1412e9290* self, void** value)
{
    void* rdx = *value;
    void** vtbl = *reinterpret_cast<void***>(self->unk10);
    void* rax = reinterpret_cast<void*(*)(void*, void*)>(vtbl[8])(self->unk10, rdx);
    Sub_1412e9290* rbx = reinterpret_cast<Sub_1412e9290*>(self->unk08);
    void* local = rax;
    int eax;
    if (rbx->unk18 != 0 && rbx->unk10 != nullptr) {
        eax = FUN_140466520(rbx, 8);
        if (eax == 0) {
            uint8_t* r8 = rbx->unk10;
            void* rcx = local;
            void** rdx2 = *reinterpret_cast<void***>(r8 + 0x10);
            *rdx2 = rcx;
            *reinterpret_cast<uint8_t**>(r8 + 0x10) += 8;
        }
    } else {
        void** vtbl2 = *reinterpret_cast<void***>(rbx);
        eax = reinterpret_cast<int(*)(void*, int, void**)>(vtbl2[5])(rbx, 8, &local);
    }
    uint8_t* rax2 = self->unk00;
    uint8_t cl = (eax == 0) ? 1 : 0;
    *rax2 = cl;
    uint8_t* rcx2 = self->unk00;
    return *rcx2 != 0;
}
}   // namespace f4m_1412e9290

// @f4 0x1412e9340
namespace f4m_1412e9340 {
int FUN_140550b00(uint8_t *, char *, uint64_t, uint64_t, ...);
uint8_t * FUN_141b41e70(uint8_t *, char *);

void FUN_1412e9340(uint64_t *a1,uint8_t *a2)
{
    char *v1;
    struct { uint8_t f0[1024]; char *f1; uint32_t f2; } m_s418;

    m_s418.f1 = (char *)0x0;
    m_s418.f2 = 0;
    FUN_140550b00(m_s418.f0,"Object with save ID 0x%016I64X is missing, discarding %s event registration", *(uint64_t *)*a1,*(uint64_t *)a1[1]);
    v1 = "";
    if (m_s418.f1 != (char *)0x0) {
        v1 = m_s418.f1;
    }
    FUN_141b41e70(a2,v1);
    return;
}
}   // namespace f4m_1412e9340

// @f4 0x1412e93d0
namespace f4m_1412e93d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412e93d0(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x12;
    char* value2 = *reinterpret_cast<char**>(arg0);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x18));
    char* value4 = *reinterpret_cast<char**>(value2);
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value6 = *reinterpret_cast<char**>((arg0 + 0x8));
    (*reinterpret_cast<void (***)(char*, char*, char*, char*, char*)>(value2))[45](value2, arg1, value6, value5, value3);
    DAT_146a8c9c0 = value1;
    return 1;
}
}   // namespace f4m_1412e93d0

// @f4 0x1412e9470
namespace f4m_1412e9470 {
extern "C" void* FUN_1426ec110(void* object);
extern "C" int32_t FUN_141b42170(void* object);
extern "C" bool FUN_142710cc0(void* object, void* value);
extern "C" void FUN_14270a120(void* builder);
extern "C" void FUN_141b41ca0(void* message);
extern "C" void FUN_14270a8f0(void* target, void* builder, bool flag);
extern "C" void FUN_141b41e60(void* message);
extern "C" void FUN_14270a140(void* builder);

extern "C" uint8_t DAT_142d8e708[];

// The argument passed to the check.  src: reasoned name
struct ErrorArgument
{
    void* m_pField00;  // 0x00
};

// The object performing the check.  src: reasoned name
struct ErrorObject
{
    void* m_pField00;  // 0x00
    void* m_pField08;  // 0x08
    void* m_pField10;  // 0x10
    void* m_pField18;  // 0x18
    void* m_pField20;  // 0x20
};

// The captured values.  src: reasoned name
struct ErrorCapture
{
    ErrorArgument* m_pArgument;  // 0x00
    void* m_pField08;            // 0x08
    void* m_pField10;            // 0x10
};

// The stack error-message builder.  src: reasoned name
struct ErrorBuilder
{
    void* m_pVtable;        // 0x00
    ErrorCapture* m_pCapture; // 0x08
    void* m_kMessage;       // 0x10
    ErrorCapture m_kCapture; // 0x18
};

// src: reasoned name — reports the error if the object check fails.
int32_t FUN_1412e9470(ErrorObject* self, ErrorArgument* argument)
{
    if (!argument->m_pField00)
        return 1;

    if (FUN_1426ec110(argument->m_pField00) != self->m_pField10)
        return 1;

    if (FUN_141b42170(self->m_pField18))
    {
        if (!FUN_142710cc0(self->m_pField18, argument->m_pField00))
            return 1;
    }

    ErrorBuilder builder;
    builder.m_kCapture.m_pArgument = argument;
    builder.m_kCapture.m_pField08 = self->m_pField00;
    builder.m_kCapture.m_pField10 = self->m_pField08;

    void* target = self->m_pField20;
    FUN_14270a120(&builder);
    builder.m_pVtable = DAT_142d8e708;
    builder.m_pCapture = &builder.m_kCapture;

    FUN_141b41ca0(&builder.m_kMessage);
    FUN_14270a8f0(target, &builder, false);

    FUN_141b41e60(&builder.m_kMessage);
    FUN_14270a140(&builder);
    return 1;
}
}   // namespace f4m_1412e9470

// @f4 0x1412e9560
namespace f4m_1412e9560 {
// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct Source_1412e9560
{
    void* inner;
};

struct Event_1412e9560
{
    Source_1412e9560* source;    // 0x00
    const char* name;            // 0x08
    const char* type;            // 0x10
};

struct Text_1412e9560
{
    char buffer[0x400];
    const char* result;
    int length;
};

extern const char DAT_142c4bb83[];

void FUN_1426ec040(void* a, char* buf, uint32_t size, uint32_t flags);
void FUN_140550b00(Text_1412e9560* out, const char* fmt, const char* a, const char* b, const char* c);

void FUN_1412e9560(Event_1412e9560* ev, BSFixedString* out)
{
    char name[0x400];
    FUN_1426ec040(*(void**)ev->source, name, 0x400, 0);
    Text_1412e9560 text;
    text.result = 0;
    text.length = 0;
    FUN_140550b00(&text, "%s%s is registered for %s events", ev->name, name, ev->type);
    *out = text.result ? text.result : DAT_142c4bb83;
}
}   // namespace f4m_1412e9560

// @f4 0x1412e9610
namespace f4m_1412e9610 {
namespace BSScript { class Object; }
extern void FUN_1426ed160(BSScript::Object*) throw();

struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(BSScript::Object* object) { FUN_1426ed160(object); }
};

template<class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr) {
        if (other.ptr)
            Policy::Acquire(other.ptr);
    }
private:
    T* ptr;
};
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x1412e9610
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<ObjectPtr, BSTArrayHeapAllocator>::ConstructItems<const ObjectPtr&>(
    unsigned, unsigned, const ObjectPtr&);
}   // namespace f4m_1412e9610

// @f4 0x1412e9670
namespace f4m_1412e9670 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1412e9670(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1412e9670

// @f4 0x1412e96c0
namespace f4m_1412e96c0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1412e96c0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1412e96c0

// @f4 0x1412e97d0
namespace f4m_1412e97d0 {
// src: PC_PDB_2019 0x1412e97d0
// BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<lambda>
// (Game/Script/EventHandlers/BGSGameScriptBroadcastEventMgr.cpp): the walk of GameScript::Internal::BroadcastEventManager::SaveGame
// (0x1412e8a20) over the registered script objects. Its closure holds {bool* bSuccess, BSStorage* storage, const IVMSaveLoadInterface* vm}:
// every object's save id is written through the storage's stream buffer and the walk stops at the first failed write.

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSStorageDefs::ErrorCode, BSStorageDefs::StreamBuffer; layout from the kept copies of
// BSStorage::FlushStreamBuffer (0x140455910) and BSStorage::PrepareStreamBuffer (0x140466520))
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
        kError = 1
    };

    class StreamBuffer
    {
    public:
        unsigned __int64 GetRemainingSize() const { return uiSize - (pCurrent - pBuffer); }
        unsigned __int64 GetUsedSize() const { return pCurrent - pBuffer; }

        unsigned __int64 uiSize;      // +0x00
        unsigned char* pBuffer;       // +0x08
        unsigned char* pCurrent;      // +0x10
    };
}

// src: PC_PDB_2019 (BSStorage; kept copies: Write<unsigned __int64> 0x1412cf070, FlushStreamBuffer 0x140455910,
// PrepareStreamBuffer 0x140466520)
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiBytes, unsigned char* apBuffer) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiBytes, const unsigned char* apBuffer) = 0;

    // Writes a value through the stream buffer when it is active, falling back to the virtual Write.
    // Q14: forced inline, as are FlushStreamBuffer and PrepareStreamBuffer below: the build that made the executable
    // inlined the three (and the closure's call operator) into the walk, and cl will not inline PrepareStreamBuffer
    // into this walk on its own.
    template <class T>
    __forceinline BSStorageDefs::ErrorCode Write(T aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aValue;
                pBuffer->pCurrent += sizeof(T);
            }
        }
        else
        {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eResult;
    }

protected:
    // Hands the buffered bytes to the virtual Write and restarts the buffer.
    __forceinline BSStorageDefs::ErrorCode FlushStreamBuffer()
    {
        BSStorageDefs::ErrorCode eResult = BSStorageDefs::kSuccess;
        if (upStreamBuffer->GetUsedSize() != 0)
        {
            UseStreamBuffer = false;
            eResult = Write(upStreamBuffer->GetUsedSize(), upStreamBuffer->pBuffer);
            UseStreamBuffer = true;
            upStreamBuffer->pCurrent = upStreamBuffer->pBuffer;
        }
        return eResult;
    }

    // Makes room for a value of auiBytes in the stream buffer, flushing it first when it is short.
    __forceinline BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiBytes)
    {
        BSStorageDefs::ErrorCode eResult = BSStorageDefs::kSuccess;
        if (upStreamBuffer->GetRemainingSize() < auiBytes)
        {
            eResult = FlushStreamBuffer();
            if (eResult == BSStorageDefs::kSuccess && upStreamBuffer->GetRemainingSize() < auiBytes)
                eResult = BSStorageDefs::kError;
        }
        return eResult;
    }

    BSStorageDefs::StreamBuffer* upStreamBuffer;   // +0x10
    bool UseStreamBuffer;                          // +0x18
};

namespace BSScript
{
    class Object;

    // src: PC_PDB_2019 (BSScript::IVMSaveLoadInterface; only slot 8 is used here, it answers an object's save id)
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void unresolved_vfunc_1();
        virtual void unresolved_vfunc_2();
        virtual void unresolved_vfunc_3();
        virtual void unresolved_vfunc_4();
        virtual void unresolved_vfunc_5();
        virtual void unresolved_vfunc_6();
        virtual void unresolved_vfunc_7();
        virtual unsigned __int64 GetObjectID(const Object* apObject) const;   // +0x40
    };
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, BSTSmartPointer<T, RefCount>)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ScriptObjectPointer;

// The closure of BroadcastEventManager::SaveGame, by reference: the success flag, the storage and the interface
// that ids the objects.
struct lambda_54439b4d1d3f6dc4c3608b3e9e7cfa5a
{
    bool* pbSuccess;
    BSStorage* pStorage;
    const BSScript::IVMSaveLoadInterface* pSaveLoad;

    __forceinline BSContainer::ForEachResult operator()(const ScriptObjectPointer& arObject) const
    {
        *pbSuccess = (pStorage->Write(pSaveLoad->GetObjectID(arObject.pObject)) == BSStorageDefs::kSuccess);
        return *pbSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    class Iterator
    {
    public:
        explicit Iterator(U* apItem) : pItem(apItem) {}
        bool operator!=(const Iterator& arRhs) const { return pItem != arRhs.pItem; }
        Iterator& operator++() {
            ++pItem;
            return *this;
        }
        U& operator*() const { return *pItem; }

        U* pItem;
    };

    typedef Iterator<T> iterator;
    typedef Iterator<const T> const_iterator;

    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }
    const_iterator begin() const { return const_iterator(!size ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(!size ? 0 : static_cast<const T*>(data) + size); }

    template <class Func>
    BSContainer::ForEachResult ForEach(const Func& functor) const;
};

typedef BSTArray<ScriptObjectPointer, BSTArrayHeapAllocator> ScriptObjectArray;

template <>
template <>
BSContainer::ForEachResult ScriptObjectArray::ForEach<lambda_54439b4d1d3f6dc4c3608b3e9e7cfa5a>(
    const lambda_54439b4d1d3f6dc4c3608b3e9e7cfa5a& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue) {
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_1412e97d0

// @f4 0x1412e9930
namespace f4m_1412e9930 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1412e9470(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1412e9930(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1412e9470(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1412e9930

// @f4 0x1412e99a0
namespace f4m_1412e99a0 {
extern char DAT_142d8e708;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1412e99a0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8e708;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1412e99a0

// @f4 0x1412e9a20
namespace f4m_1412e9a20 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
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
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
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
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8e6f0;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1412e9a20(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8e6f0;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1412e9a20

// @f4 0x1412e9aa0
namespace f4m_1412e9aa0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1412e9aa0: construct the array allocator and base, then return it.
void* FUN_1412e9aa0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412e9aa0

// @f4 0x1412e9af0
namespace f4m_1412e9af0 {
extern char DAT_142d8e6f0;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1412e9af0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8e6f0;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412e9af0

// @f4 0x1412e9b30
namespace f4m_1412e9b30 {
extern char DAT_142d8e708;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1412e9b30(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8e708;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412e9b30

// @f4 0x1412e9b70
namespace f4m_1412e9b70 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1412e9b70(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x8)));
    }
    char* value4 = *reinterpret_cast<char**>(arg0);
    if (value4 != 0) {
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*)>(value4))[3](value4);
    }
    return arg0;
}
}   // namespace f4m_1412e9b70

// @f4 0x1412e9bb0
namespace f4m_1412e9bb0 {
void FUN_1412e9f50(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_1412e9bb0(void* apArg1)
{
    FUN_1412e9f50(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_1412e9bb0

// @f4 0x1412e9bf0
namespace f4m_1412e9bf0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_1412e9bf0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_1412e9bf0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_1412e9bf0

// @f4 0x1412e9c10
namespace f4m_1412e9c10 {
extern "C" void FUN_141b41e60(void* p);
extern "C" void FUN_14270a140(void* p);

// BSScript::ICachedErrorMessage // src: PDB 1.10.155
struct CachedErrorMessageBase {
    void* vftable;
    __int64 refCount;
};

// BSScript::Internal::CachedErrorMessageImpl<lambda_c45d90f3f35e188aaed57e7a51a3a7da> // src: PDB 1.10.155
struct CachedErrorMessageImpl {
    CachedErrorMessageBase base;
    char sCachedValue[8];
};

// BSScript::Internal::CachedErrorMessageImpl<lambda_c45d90f3f35e188aaed57e7a51a3a7da>::~CachedErrorMessageImpl() // src: PDB 1.10.155
void FUN_1412e9c10(CachedErrorMessageImpl* self)
{
    FUN_141b41e60(&self->sCachedValue);
    FUN_14270a140(self);
}
}   // namespace f4m_1412e9c10

// @f4 0x1412e9c30
namespace f4m_1412e9c30 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412e9c30(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*)>(value1))[4](value1);
    }
    char* value4 = *reinterpret_cast<char**>(arg0);
    if (value4 != 0) {
        long value5 = _InterlockedDecrement(reinterpret_cast<long*>((value4 + 0x8)));
        if (value5 == 0) {
            char* value6 = *reinterpret_cast<char**>(value4);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[0](value4, 1);
        }
        return;
    }
}
}   // namespace f4m_1412e9c30

// @f4 0x1412e9d00
namespace f4m_1412e9d00 {
extern "C" int FUN_1426ed210(void* self);
extern "C" void FUN_1426ebfa0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_1412e9d00 {
    void* ptr;
};

extern "C" Cls_1412e9d00* FUN_1412e9d00(Cls_1412e9d00* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        if (FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1412e9d00

// @f4 0x1412e9db0
namespace f4m_1412e9db0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1412e9db0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1412e9db0* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl1412e9db0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1412e9db0* CachedErrorMessageImpl1412e9db0::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1412e9db0

// @f4 0x1412e9e20
namespace f4m_1412e9e20 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1412e9e20 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1412e9e20* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl1412e9e20* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1412e9e20* CachedErrorMessageImpl1412e9e20::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1412e9e20

// @f4 0x1412e9e90
namespace f4m_1412e9e90 {
extern "C" void FUN_1426ed160(void* object);

// A refcounted pointer element.  src: reasoned name
struct RefPtr
{
    void* m_pObject;

    RefPtr& operator=(const RefPtr& rhs)
    {
        m_pObject = rhs.m_pObject;
        if (rhs.m_pObject)
            FUN_1426ed160(rhs.m_pObject);
        return *this;
    }
};

// src: reasoned name — a growable array of refcounted pointers.
class PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: reasoned name — appends a pointer and returns its index, or -1.
uint32_t FUN_1412e9e90(PtrArray* self, const RefPtr* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    uint32_t index = self->AddUninitialized(functor, self->capacity, 8);
    if (index != (uint32_t)-1)
    {
        RefPtr* slot = (RefPtr*)((char*)self->data + (size_t)index * 8);
        if (slot)
            *slot = *value;
    }
    return index;
}
}   // namespace f4m_1412e9e90

// @f4 0x1412e9f10
namespace f4m_1412e9f10 {
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1412e9f10

// @f4 0x1412e9f50
namespace f4m_1412e9f50 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);
extern void FUN_141b111f0(uint64_t);
extern void FUN_1426ebfa0(uint64_t);
extern uint64_t FUN_1426ed210(uint64_t);

void FUN_1412e9f50(int64_t *argument1,char argument2)
{
  int64_t value1;
  int value2;
  uint64_t value3;
  int64_t *value4;

  value4 = (int64_t *)*argument1;
  if (value4 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *value4;
        if ((value1 != 0) && (value2 = (int)FUN_1426ed210((uint64_t)(value1)), value2 == 0)) {
          FUN_1426ebfa0((uint64_t)(value1));
          if (DAT_1438cce00 != 2) {
            FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
          }
          FUN_141b0f2e0((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
        }
        value4 = value4 + 1;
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
}   // namespace f4m_1412e9f50
