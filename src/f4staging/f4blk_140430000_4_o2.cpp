// src/f4staging/f4blk_140430000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x140434000
namespace f4m_140434000 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140434000(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140434000

// @f4 0x140434050
namespace f4m_140434050 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140434050(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140434050

// @f4 0x1404340a0
namespace f4m_1404340a0 {
// Object whose vtable is installed here (src: RTTI REFREventCallbacks::IEventCallback).
struct REFREventCallbacks_IEventCallback {
    const void* const* vtable;
};

// vtable of REFREventCallbacks::IEventCallback (src: RTTI .?AVIEventCallback@REFREventCallbacks@@)
extern const void* const DAT_142c89a78[];

// src: RTTI (constructor of REFREventCallbacks::IEventCallback with nothing to do but install its vtable)
void ConstructREFREventCallbacks_IEventCallback(REFREventCallbacks_IEventCallback* object)
{
    object->vtable = DAT_142c89a78;
}
}   // namespace f4m_1404340a0

// @f4 0x1404340c0
namespace f4m_1404340c0 {
// addr: 0x1404340c0
// src: PC_PDB_2019 0x1404340c0
// src: public symbol name, PC_PDB_2019 0x1404340c0

// Saves the callback's event string: a 4-byte length prefix followed by its bytes.

// BSStorageDefs::StreamBuffer
struct StreamBuffer_1404340c0
{
    char* pBufferStart;
    size_t uiBufferSize;
    char* pCurrent;
};

// BSStorage
struct BSStorage_1404340c0
{
    virtual int FUN_slot0() = 0;
    virtual int FUN_slot1() = 0;
    virtual int FUN_slot2() = 0;
    virtual int FUN_slot3() = 0;
    virtual int FUN_slot4() = 0;
    virtual int Write(uint64_t uiSize, const uint8_t* pData) = 0;

    uint64_t unk08;
    StreamBuffer_1404340c0* upStreamBuffer;
    bool UseStreamBuffer;

    // PrepareStreamBuffer
    int FUN_140466520(uint64_t uiSize) throw();
    // Write<uint32_t>
    int FUN_1404447e0(uint32_t uiValue) throw();
};

// BSFixedString
struct BSFixedString_1404340c0
{
    // QString
    const char* FUN_141b41fe0() const throw();
};

// REFREventCallbacks::IEventCallback
struct IEventCallback_1404340c0
{
    virtual ~IEventCallback_1404340c0();
    virtual void func1() = 0;
    virtual bool Save(BSStorage_1404340c0& arkStorage) const;
    virtual BSFixedString_1404340c0& GetString() const;

    bool FUN_1404340c0(BSStorage_1404340c0& arkStorage) const throw();
};

bool IEventCallback_1404340c0::FUN_1404340c0(BSStorage_1404340c0& arkStorage) const throw()
{
    const char* text = GetString().FUN_141b41fe0();

    unsigned int length = text ? (unsigned int)strlen(text) : 0;

    int eResult;
    if (arkStorage.UseStreamBuffer && arkStorage.upStreamBuffer)
    {
        eResult = arkStorage.FUN_140466520((size_t)length + 4);
        if (eResult == 0)
        {
            StreamBuffer_1404340c0* pBuffer = arkStorage.upStreamBuffer;

            unsigned int slen = text ? (unsigned int)strlen(text) : 0;

            *reinterpret_cast<uint32_t*>(pBuffer->pCurrent) = slen;
            pBuffer->pCurrent += 4;

            if (slen)
            {
                size_t n = slen;
                memcpy_s(pBuffer->pCurrent,
                         pBuffer->pBufferStart + pBuffer->uiBufferSize - pBuffer->pCurrent,
                         text, slen);
                pBuffer->pCurrent += n;
            }
        }
    }
    else
    {
        eResult = arkStorage.FUN_1404447e0(length);
        if (eResult == 0 && length)
            eResult = arkStorage.Write(length, reinterpret_cast<const uint8_t*>(text));
    }

    return eResult == 0;
}
}   // namespace f4m_1404340c0

// @f4 0x140434350
namespace f4m_140434350 {
// Always true (a trivial override).
bool FUN_140434350()
{
    return true;
}
}   // namespace f4m_140434350

// @f4 0x140434360
namespace f4m_140434360 {
// Object whose vtable is installed here (src: RTTI REFREventCallbacks::IEventCallbackFactory).
struct REFREventCallbacks_IEventCallbackFactory {
    const void* const* vtable;
};

// vtable of REFREventCallbacks::IEventCallbackFactory (src: RTTI .?AVIEventCallbackFactory@REFREventCallbacks@@)
extern const void* const DAT_142c89aa8[];

// src: RTTI (constructor of REFREventCallbacks::IEventCallbackFactory with nothing to do but install its vtable)
void ConstructREFREventCallbacks_IEventCallbackFactory(REFREventCallbacks_IEventCallbackFactory* object)
{
    object->vtable = DAT_142c89aa8;
}
}   // namespace f4m_140434360

// @f4 0x140434380
namespace f4m_140434380 {
// src: PC_PDB_2019 0x140434380 (symbol map: REFREventCallbacks::IEventCallbackFactory::GetFactory(char const*);
//      the factories form a list headed by DAT_1459d7610, compared with _strnicmp over 0x50 characters)

namespace REFREventCallbacks
{
    // src: RTTI
    class IEventCallbackFactory
    {
    public:
        virtual ~IEventCallbackFactory();
        virtual void Slot08();
        virtual const char* GetName() const;
        virtual IEventCallbackFactory* GetNext() const;

        static IEventCallbackFactory* GetFactory(const char* name);
    };
}

extern REFREventCallbacks::IEventCallbackFactory* DAT_1459d7610;

namespace REFREventCallbacks
{
    IEventCallbackFactory* IEventCallbackFactory::GetFactory(const char* name)
    {
        IEventCallbackFactory* result = 0;
        IEventCallbackFactory* factory = DAT_1459d7610;
        while (factory) {
            if (_strnicmp(factory->GetName(), name, 0x50) == 0) {
                result = factory;
                break;
            }
            factory = factory->GetNext();
        }
        return result;
    }
}
}   // namespace f4m_140434380

// @f4 0x140434400
namespace f4m_140434400 {
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* a, const char* b, size_t count);

namespace REFREventCallbacks
{
    class IEventCallbackFactory
    {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual const char* GetName() = 0;                              // 0x10
        virtual IEventCallbackFactory* GetNext() = 0;                   // 0x18
        virtual void SetNext(IEventCallbackFactory* apNext) = 0;        // 0x20

    protected:
        static void RegisterFactory(IEventCallbackFactory* apFactory);
    };
}

extern REFREventCallbacks::IEventCallbackFactory* DAT_1459d7610;   // pHead

// src: PC_PDB_2019 0x140434400
void REFREventCallbacks::IEventCallbackFactory::RegisterFactory(IEventCallbackFactory* apFactory)
{
    for (IEventCallbackFactory* it = DAT_1459d7610; it; it = it->GetNext())
    {
        const char* newName = apFactory->GetName();
        if (_strnicmp(it->GetName(), newName, 80) == 0)
            return;
    }
    apFactory->SetNext(DAT_1459d7610);
    DAT_1459d7610 = apFactory;
}
}   // namespace f4m_140434400

// @f4 0x140434490
namespace f4m_140434490 {
// An intrusive-list node: the first three virtuals occupy the vtable slots the engine reserves;
// GetNext (slot 3) walks the list and SetNext (slot 4) relinks it.  The call offsets in the
// original routine fix the slots, so the stand-in keeps them explicit.
struct ListNode {
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual ListNode* GetNext() = 0;
    virtual void SetNext(ListNode* next) = 0;
};

extern ListNode* DAT_1459d7610;

// FUN_140434490: unlink target from the intrusive list rooted at DAT_1459d7610.
void FUN_140434490(ListNode* target) {
    ListNode* prev = DAT_1459d7610;
    ListNode* cur = prev;
    if (prev == nullptr) return;

    while (cur != nullptr) {
        if (cur == target) {
            if (cur == DAT_1459d7610) {
                DAT_1459d7610 = cur->GetNext();
            } else {
                prev->SetNext(cur->GetNext());
            }
            return;
        }
        prev = cur;
        cur = cur->GetNext();
    }
}
}   // namespace f4m_140434490

// @f4 0x140434510
namespace f4m_140434510 {
struct Id_140434510
{
    uint32_t v;
    Id_140434510() {}
    Id_140434510(const Id_140434510& o) : v(o.v) {}
};

struct Obj_140434510
{
    char pad00[0x44];
    Id_140434510 id;        // 0x44
    char pad48[0xe0 - 0x48];
    void* cached;           // 0xe0
    char pade8[0x100 - 0xe8];
    bool enabled;           // 0x100

    void* FUN_140434510();
};

void FUN_14000ac90(Id_140434510 id, void** out);

void* Obj_140434510::FUN_140434510()
{
    if (enabled)
    {
        void** slot = &cached;
        if (!*slot)
            FUN_14000ac90(id, slot);
    }
    return cached;
}
}   // namespace f4m_140434510

// @f4 0x140434560
namespace f4m_140434560 {
struct TESObjectREFR;

// Opaque handle used by the pointer-handle manager. // src: PDB 1.10.155
struct BSPointerHandle
{
    unsigned int Bits;
};

// TESHitEvent layout up to the hit-data flag. // src: PDB 1.10.155
struct TESHitEvent
{
    char HitDataPrefix[0x40];
    BSPointerHandle HitAggressor; // HitData.hAggressor.iBits
    char HitDataRest[0x9c];
    TESObjectREFR* spTarget;
    TESObjectREFR* spCause;
    char Material[8];
    unsigned int uiSourceFormID;
    unsigned int uiProjectileFormID;
    bool bUsesHitData;
};

// Resolves a pointer handle into a smart pointer. // src: PDB 1.10.155
bool FUN_14000ac90(const BSPointerHandle* handle, TESObjectREFR** result);

// TESHitEvent::GetCause // src: PDB 1.10.155
TESObjectREFR* FUN_140434560(TESHitEvent* thisPtr)
{
    if (thisPtr->bUsesHitData)
    {
        if (thisPtr->spCause == nullptr)
        {
            BSPointerHandle handle;
            handle.Bits = thisPtr->HitAggressor.Bits;
            FUN_14000ac90(&handle, &thisPtr->spCause);
        }
    }
    return thisPtr->spCause;
}
}   // namespace f4m_140434560

// @f4 0x1404345b0
namespace f4m_1404345b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xcc];
    int mcc; // +0xcc
    uint8_t padd0[0x20];
    void* mf0; // +0xf0
    uint8_t padf8[0x8];
    unsigned char m100; // +0x100
};

struct Object2
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
Object2* FUN_1404b3580(int);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void* FUN_1404345b0(Object* apArg1)
{
    if (apArg1->m100 != 0)
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 = DAT_1458d4178 | 1;
            FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
            FUN_142936bcc(FUN_142b57d10);
        }
        if ((void*)apArg1->mf0 == (void*)DAT_1458d4170)
        {
            Object2* result3 = (Object2*)FUN_1404b3580(apArg1->mcc);
            if (result3 != 0)
            {
                FUN_141b41ed0(&apArg1->mf0, &result3->m60);
            }
        }
    }
    return &apArg1->mf0;
}
}   // namespace f4m_1404345b0

// @f4 0x140434740
namespace f4m_140434740 {
// What the lookup returns: the cached value sits at +0x14.  src: reasoned name
struct LookupResult
{
    uint8_t m_uiUnk00[0x14];
    uint32_t m_uiValue;  // 0x14
};

extern "C" LookupResult* FUN_14034c870(void* pSource, void* pKey, void* pContext);

// The object whose cached value this reads.  src: reasoned name
struct CachedValue
{
    uint8_t m_uiUnk000[0x58];
    void* m_pSource;   // 0x58
    void* m_pContext;  // 0x60
    uint8_t m_uiUnk068[0x80 - 0x68];
    void* m_pKey;      // 0x80
    uint8_t m_uiUnk088[0xfc - 0x88];
    uint32_t m_uiCached;  // 0xfc
    bool m_bValid;        // 0x100

    uint32_t GetValue();
};

// Returns the cached value, resolving it once when the object is valid and the
// cache is still empty.  src: reasoned name
uint32_t CachedValue::GetValue()
{
    if (!m_bValid || m_uiCached != 0)
        return m_uiCached;
    if (m_pSource != NULL && m_pKey != NULL)
    {
        LookupResult* pResult = FUN_14034c870(m_pSource, m_pKey, m_pContext);
        if (pResult != NULL)
            m_uiCached = pResult->m_uiValue;
    }
    return m_uiCached;
}
}   // namespace f4m_140434740

// @f4 0x1404347b0
namespace f4m_1404347b0 {
struct Object;
struct Owner;
Owner* FUN_140441290(Object* object);
void FUN_1404667b0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404347b0(Object* object)
{
    FUN_1404667b0(FUN_140441290(object), object);
}
}   // namespace f4m_1404347b0

// @f4 0x1404347e0
namespace f4m_1404347e0 {
struct Object;
struct Owner;
Owner* FUN_140441290(Object* object);
void FUN_140471520(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404347e0(Object* object)
{
    FUN_140471520(FUN_140441290(object), object);
}
}   // namespace f4m_1404347e0

// @f4 0x140434810
namespace f4m_140434810 {
struct Key140434810 {
    uint32_t id;     // 00
    bool value;        // 04
};
// Get the manager.
void* FUN_140441290();
void FUN_140456920(void* manager, const Key140434810* key);

void FUN_140434810(uint32_t id, bool value)
{
    Key140434810 key;
    key.id = id;
    key.value = value;
    FUN_140456920(FUN_140441290(), &key);
}
}   // namespace f4m_140434810

// @f4 0x140434840
namespace f4m_140434840 {
struct Object;
struct Owner;
Owner* FUN_140444530(Object* object);
void FUN_14046f060(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140434840(Object* object)
{
    FUN_14046f060(FUN_140444530(object), object);
}
}   // namespace f4m_140434840

// @f4 0x140434870
namespace f4m_140434870 {
struct Object;
struct Owner;
Owner* FUN_140444530(Object* object);
void FUN_1404798c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140434870(Object* object)
{
    FUN_1404798c0(FUN_140444530(object), object);
}
}   // namespace f4m_140434870

// @f4 0x1404348a0
namespace f4m_1404348a0 {
extern "C" void* FUN_140444530();
extern "C" void FUN_140465c20(void* self, void* arg);

struct RefCounted_1404348a0 {
    void* vtable;
    volatile long refCount;
};

struct Arg_1404348a0 {
    RefCounted_1404348a0* ptr;
    void* unk08;
    uint32_t unk10;
    uint16_t unk14;
};

extern "C" void FUN_1404348a0(uint32_t a1, uint16_t a2, void* a3, Arg_1404348a0* a4)
{
    RefCounted_1404348a0* obj = a4->ptr;
    Arg_1404348a0 local;
    local.ptr = obj;
    if (obj != nullptr) {
        _InterlockedIncrement(&obj->refCount);
    }
    local.unk08 = a3;
    local.unk10 = a1;
    local.unk14 = a2;
    void* result = FUN_140444530();
    FUN_140465c20(result, &local);
    RefCounted_1404348a0* p = local.ptr;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = static_cast<void**>(p->vtable);
            typedef void (*Fn)(RefCounted_1404348a0*, int);
            reinterpret_cast<Fn>(vt[0])(p, 1);
        }
    }
}
}   // namespace f4m_1404348a0

// @f4 0x140434900
namespace f4m_140434900 {
struct Object;
struct Owner;
Owner* FUN_140441c90(Object* object);
void FUN_1404682b0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140434900(Object* object)
{
    FUN_1404682b0(FUN_140441c90(object), object);
}
}   // namespace f4m_140434900

// @f4 0x140434930
namespace f4m_140434930 {
struct Object;
struct Owner;
Owner* FUN_140441c90(Object* object);
void FUN_140472f20(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140434930(Object* object)
{
    FUN_140472f20(FUN_140441c90(object), object);
}
}   // namespace f4m_140434930

// @f4 0x140434960
namespace f4m_140434960 {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct RefCounted
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

void RefCounted::Destroy()
{
}

void RefCounted::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct SharedThing
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    RefCounted ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(SharedThing* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        SharedThing* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    SharedThing* ptr;
};

void* FUN_140441c90(SmartPointer& a, SmartPointer& b);
void FUN_140459920(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void FUN_140434960(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    FUN_140459920(FUN_140441c90(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace f4m_140434960

// @f4 0x140434a00
namespace f4m_140434a00 {
struct Object;
struct Owner;
Owner* FUN_140442a50(Object* object);
void FUN_14046a7d0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140434a00(Object* object)
{
    FUN_14046a7d0(FUN_140442a50(object), object);
}
}   // namespace f4m_140434a00

// @f4 0x140434a30
namespace f4m_140434a30 {
struct Object;
struct Owner;
Owner* FUN_140442a50(Object* object);
void FUN_1404752e0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140434a30(Object* object)
{
    FUN_1404752e0(FUN_140442a50(object), object);
}
}   // namespace f4m_140434a30

// @f4 0x140434a60
namespace f4m_140434a60 {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct RefCounted
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

void RefCounted::Destroy()
{
}

void RefCounted::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct SharedThing
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    RefCounted ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(SharedThing* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        SharedThing* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    SharedThing* ptr;
};

void* FUN_140442a50(SmartPointer& a, SmartPointer& b);
void FUN_14045db20(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void FUN_140434a60(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    FUN_14045db20(FUN_140442a50(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace f4m_140434a60

// @f4 0x140434b00
namespace f4m_140434b00 {
struct Object;
struct Owner;
Owner* FUN_140441d30(Object* object);
void FUN_140468460(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140434b00(Object* object)
{
    FUN_140468460(FUN_140441d30(object), object);
}
}   // namespace f4m_140434b00

// @f4 0x140434b30
namespace f4m_140434b30 {
struct Object;
struct Owner;
Owner* FUN_140441d30(Object* object);
void FUN_1404730c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140434b30(Object* object)
{
    FUN_1404730c0(FUN_140441d30(object), object);
}
}   // namespace f4m_140434b30

// @f4 0x140434b60
namespace f4m_140434b60 {
struct Object_140434b60;
struct Object2_140434b60;
struct Object3_140434b60;
struct Object4_140434b60;
struct Object5_140434b60;
struct Object6_140434b60;
struct Object7_140434b60;
struct Object8_140434b60;

struct Object_140434b60
{
    Object2_140434b60* m0; 
};

struct Object2_140434b60
{
    uint8_t pad0[0x28];
    int m28; 
};

struct Object3_140434b60
{
    Object4_140434b60* m0; 
};

struct Object4_140434b60
{
    uint8_t pad0[0x28];
    int m28; 
};

struct Object5_140434b60
{
    uint8_t pad0[0x20];
    unsigned char m20; 
};

struct Object6_140434b60
{
    virtual void unk0();
    virtual void* unk8();
    int m8; 
};

struct Object7_140434b60
{
    uint8_t pad0[0x20];
    unsigned char m20; 
};

struct Object8_140434b60
{
    virtual void unk0();
    virtual void* unk8();
    int m8; 
};

struct StackObj20_140434b60
{
    Object7_140434b60* m0; 
    Object5_140434b60* m8; 
    unsigned short m10; 
    unsigned char m12; 
};


void* FUN_140441d30(Object_140434b60*, Object3_140434b60*, unsigned short, unsigned char);
void* FUN_140459c20(void*, void*);

void FUN_140434b60(Object_140434b60* apArg1, Object3_140434b60* apArg2, unsigned short apArg3, unsigned char apArg4)
{
    StackObj20_140434b60 tmp;
    tmp.m0 = (Object7_140434b60*)apArg1->m0;
    void* value2 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        _InterlockedIncrement((long*)&apArg1->m0->m28);
        value2 = value;
    }
    tmp.m0 = (Object7_140434b60*)value2;
    tmp.m8 = (Object5_140434b60*)apArg2->m0;
    void* value4 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        void* value3 = apArg2->m0;
        _InterlockedIncrement((long*)&apArg2->m0->m28);
        value4 = value3;
    }
    tmp.m8 = (Object5_140434b60*)value4;
    tmp.m10 = apArg3;
    tmp.m12 = apArg4;
    void* result = FUN_140441d30(apArg1, apArg2, apArg3, apArg4);
    FUN_140459c20(result, &tmp);
    if (tmp.m8 != 0)
    {
        Object6_140434b60* sub = (Object6_140434b60*)&tmp.m8->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
    int value13 = -1;
    if (tmp.m0 != 0)
    {
        Object8_140434b60* sub2 = (Object8_140434b60*)&tmp.m0->m20;
        value13 = _InterlockedExchangeAdd((long*)&sub2->m8, value13) - 1;
        if ((value13 & 0x3ff) == 0)
        {
            sub2->unk8();
        }
    }
}
}   // namespace f4m_140434b60

// @f4 0x140434c10
namespace f4m_140434c10 {
struct Entry;
struct EntryRegistry;

EntryRegistry* FUN_140441dd0();
void FUN_140468610(EntryRegistry* registry, Entry* entry);

void FUN_140434c10(Entry* entry)
{
    FUN_140468610(FUN_140441dd0(), entry);
}
}   // namespace f4m_140434c10

// @f4 0x140434c40
namespace f4m_140434c40 {
struct Object;
struct Owner;
Owner* FUN_140441dd0(Object* object);
void FUN_140473260(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140434c40(Object* object)
{
    FUN_140473260(FUN_140441dd0(object), object);
}
}   // namespace f4m_140434c40

// @f4 0x140434c70
namespace f4m_140434c70 {
// addr: 0x140434c70
// src: reasoned from the disassembly of the location change dispatch

struct Handle_140434c70
{
	virtual void Unk00();
	virtual void DeleteThis();
	long refCount;
};

struct Obj_140434c70
{
	uint8_t         pad[0x20];
	Handle_140434c70 handle;
};

struct Event_140434c70
{
	Obj_140434c70* ref;
	void*          first;
	void*          second;
};

struct TESActorLocationChangeEvent;

template <class T>
struct BSTEventSource;

template <>
struct BSTEventSource<TESActorLocationChangeEvent>
{
	void Notify(const TESActorLocationChangeEvent& a_event);
};

BSTEventSource<TESActorLocationChangeEvent>* FUN_140441dd0();

void FUN_140434c70(Obj_140434c70** a_ref, void* a_first, void* a_second)
{
	Event_140434c70 ev;
	Obj_140434c70* p = *a_ref;
	ev.ref = p;
	if (p)
		_InterlockedIncrement(&p->handle.refCount);
	ev.ref = p;
	ev.first = a_first;
	ev.second = a_second;
	FUN_140441dd0()->Notify(reinterpret_cast<const TESActorLocationChangeEvent&>(ev));
	Obj_140434c70* q = ev.ref;
	if (q)
	{
		Handle_140434c70* h = &q->handle;
		if ((_InterlockedDecrement(&h->refCount) & 0x3FF) == 0)
			h->DeleteThis();
	}
}
}   // namespace f4m_140434c70

// @f4 0x140434ce0
namespace f4m_140434ce0 {
struct Object;
struct Owner;
Owner* FUN_140441e70(Object* object);
void FUN_1404687c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140434ce0(Object* object)
{
    FUN_1404687c0(FUN_140441e70(object), object);
}
}   // namespace f4m_140434ce0

// @f4 0x140434d10
namespace f4m_140434d10 {
struct Object;
struct Owner;
Owner* FUN_140441e70(Object* object);
void FUN_140473400(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140434d10(Object* object)
{
    FUN_140473400(FUN_140441e70(object), object);
}
}   // namespace f4m_140434d10

// @f4 0x140434e10
namespace f4m_140434e10 {
struct Object;
struct Owner;
Owner* FUN_140441f10(Object* object);
void FUN_1404735a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140434e10(Object* object)
{
    FUN_1404735a0(FUN_140441f10(object), object);
}
}   // namespace f4m_140434e10

// @f4 0x140434e40
namespace f4m_140434e40 {
// addr: 0x140434e40
// src: reasoned from the disassembly of the cell attach dispatch

struct Handle_140434e40
{
	virtual void Unk00();
	virtual void DeleteThis();
	long refCount;
};

struct Obj_140434e40
{
	uint8_t          pad[0x20];
	Handle_140434e40 handle;
};

struct Event_140434e40
{
	Obj_140434e40* ref;
	uint8_t        attached;
};

struct TESCellAttachDetachEvent;

template <class T>
struct BSTEventSource;

template <>
struct BSTEventSource<TESCellAttachDetachEvent>
{
	void Notify(const TESCellAttachDetachEvent& a_event);
};

BSTEventSource<TESCellAttachDetachEvent>* FUN_140441f10();

void FUN_140434e40(Obj_140434e40** a_ref, uint8_t a_attached)
{
	Event_140434e40 ev;
	Obj_140434e40* p = *a_ref;
	ev.ref = p;
	if (p)
		_InterlockedIncrement(&p->handle.refCount);
	ev.ref = p;
	ev.attached = a_attached;
	FUN_140441f10()->Notify(reinterpret_cast<const TESCellAttachDetachEvent&>(ev));
	Obj_140434e40* q = ev.ref;
	if (q)
	{
		Handle_140434e40* h = &q->handle;
		if ((_InterlockedDecrement(&h->refCount) & 0x3FF) == 0)
			h->DeleteThis();
	}
}
}   // namespace f4m_140434e40

// @f4 0x140434f00
namespace f4m_140434f00 {
struct Object;
struct Owner;
Owner* FUN_140441fb0(Object* object);
void FUN_140473740(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140434f00(Object* object)
{
    FUN_140473740(FUN_140441fb0(object), object);
}
}   // namespace f4m_140434f00

// @f4 0x140434f30
namespace f4m_140434f30 {
void* FUN_140441fb0();
void FUN_14045a820(void* apThis, void** apValue);

void FUN_140434f30(void* apValue)
{
	void* pValue = apValue;
	FUN_14045a820(FUN_140441fb0(), &pValue);
}
}   // namespace f4m_140434f30

// @f4 0x140434fc0
namespace f4m_140434fc0 {
struct Object;
struct Owner;
Owner* FUN_140442050(Object* object);
void FUN_1404738e0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140434fc0(Object* object)
{
    FUN_1404738e0(FUN_140442050(object), object);
}
}   // namespace f4m_140434fc0

// @f4 0x140434ff0
namespace f4m_140434ff0 {
void* FUN_140442050();
void FUN_14045ab20(void* apThis, void** apValue);

void FUN_140434ff0(void* apValue)
{
	void* pValue = apValue;
	FUN_14045ab20(FUN_140442050(), &pValue);
}
}   // namespace f4m_140434ff0
