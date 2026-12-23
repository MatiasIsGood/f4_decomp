// src/f4staging/f4blk_140ae0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x140ae51b0
namespace f4m_140ae51b0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ae51b0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140ae51b0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140ae51b0;
class Unknown140ae51b0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ae51b0 {
public:
    virtual ~UnknownSink140ae51b0();
    virtual int ProcessEvent(const UnknownEvent140ae51b0* event, Unknown140ae51b0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ae51b0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ae51b0*> sinks;
    BSTArray<UnknownSink140ae51b0*> pendingRegisters;
    BSTArray<UnknownSink140ae51b0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140ae51b0(const UnknownEvent140ae51b0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ae51b0::FUN_140ae51b0(const UnknownEvent140ae51b0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140ae51b0

// @f4 0x140ae5770
namespace f4m_140ae5770 {
struct Params_140ae5770
{
    uint32_t id;
    float a;
    float b;
    uint8_t flag;
};

Params_140ae5770* FUN_140ae5770(Params_140ae5770* self, uint32_t id, float a, float b, uint8_t flag)
{
    self->id = id;
    self->a = a;
    self->b = b;
    self->flag = flag;
    return self;
}
}   // namespace f4m_140ae5770

// @f4 0x140ae5890
namespace f4m_140ae5890 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();
};
class MemoryManager {
public:
    void Deallocate(void* memory, bool aligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* buffer, unsigned int* state);
};
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}
namespace BSGraphics {
class RenderTargetManager {
public:
    void SetRenderTargetPersistency(int target, bool persistent);
};
}
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }
    long refCount;
};
namespace Interface3D {
class Renderer {
public:
    static void KillSDM();
    static void operator delete(void* ptr) { MemoryManager::GetSingleton().Deallocate(ptr, false); }
private:
    ~Renderer();
};
}
extern BSReadWriteLock DAT_145a66b50;
extern int DAT_145a66b44;
extern NiRefObject* DAT_145a66b48;
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern BSTArrayHeapAllocator DAT_145a66b58;
extern unsigned int DAT_145a66b68;

void Interface3D::Renderer::KillSDM() // src: PC_PDB_2019 0x140ae5890
{
    DAT_145a66b50.LockForWrite();
    if (DAT_145a66b48) {
        DAT_14384fd30.SetRenderTargetPersistency(DAT_145a66b44, false);
        NiRefObject* object = DAT_145a66b48;
        if (object) {
            DAT_145a66b48 = 0;
            object->DecRefCount();
        }
    }
    DAT_145a66b50.LockForRead();
    for (unsigned int i = 0; i < DAT_145a66b68; ++i) {
        Renderer* renderer = static_cast<Renderer**>(DAT_145a66b58.data)[i];
        delete renderer;
    }
    DAT_145a66b50.UnlockRead();
    if (DAT_145a66b58.data) {
        DAT_145a66b58.Deallocate();
        DAT_145a66b68 = 0;
    }
    DAT_145a66b50.UnlockWrite();
}
}   // namespace f4m_140ae5890

// @f4 0x140ae59b0
namespace f4m_140ae59b0 {
struct BSReadWriteLock {
    uint8_t unk[8];
};

extern void FUN_141b109b0(BSReadWriteLock* lock);
extern void FUN_141b10c00(BSReadWriteLock* lock);

struct ObjAe59b0 {
    uint8_t unk00[0x74];
    uint32_t u74;
};

struct ArrAe59b0;
struct MsgAe59b0 {
    void* vt;
    ArrAe59b0* arr;
    MsgAe59b0(void* v, ArrAe59b0* a) : vt(v), arr(a) {}
};

extern int32_t FUN_141b10d80(uint32_t* pCount, MsgAe59b0* msg, uint32_t cap, uint32_t stride);

struct ArrAe59b0 {
    ObjAe59b0** data;
    uint32_t cap;
    uint32_t unk;
    uint32_t count;
    uint32_t unk14;
};

extern BSReadWriteLock DAT_145a66b50;
extern ArrAe59b0 DAT_145a66b58;
extern void* DAT_142c4a948;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void FUN_141b0f450(void* mm, uint32_t* pId);
extern void* FUN_141b0efd0(void* mm, size_t sz, uint32_t align, uint8_t flag);
extern ObjAe59b0* FUN_140ae5ca0(void* arg1);
extern ObjAe59b0* FUN_140ae75a0(void* mem, void* arg1, float fArg3, uint8_t bArg4);

// src: PC_PDB_2019 0x140ae59b0
ObjAe59b0* fn_140ae59b0(void* arg1, uint32_t arg2, float fArg3, uint8_t bArg4) {
    FUN_141b109b0(&DAT_145a66b50);
    ObjAe59b0* res = FUN_140ae5ca0(arg1);
    if (!res) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* mem = FUN_141b0efd0(DAT_1438cc980, 0x248, 0, 0);
        res = mem ? FUN_140ae75a0(mem, arg1, fArg3, bArg4) : 0;
        MsgAe59b0 msg(&DAT_142c4a948, &DAT_145a66b58);
        int32_t idx = FUN_141b10d80(&DAT_145a66b58.count, &msg, DAT_145a66b58.cap, 8);
        if (idx != -1 && &DAT_145a66b58.data[(uint32_t)idx]) {
            DAT_145a66b58.data[(uint32_t)idx] = res;
        }
    }
    res->u74 = arg2;
    FUN_141b10c00(&DAT_145a66b50);
    return res;
}
}   // namespace f4m_140ae59b0

// @f4 0x140ae5ad0
namespace f4m_140ae5ad0 {
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
};

extern char DAT_1438cc980[];       // cbuffer
extern unsigned DAT_1438cce00;     // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned* pFence);
};

namespace Interface3D
{
    class Renderer
    {
    public:
        void Release();
        void operator delete(void* pMemory)
        {
            MemoryManager::GetSingleton().Deallocate(pMemory, false);
        }
    private:
        ~Renderer();
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Remove(unsigned index, unsigned count)
    {
        if (count == size)
        {
            if (data)
                size = 0;
        }
        else
        {
            MoveItems(data, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }
};

extern BSReadWriteLock DAT_145a66b50;
extern BSTArray<Interface3D::Renderer*, BSTArrayHeapAllocator> DAT_145a66b58;

// src: PC_PDB_2019 0x140ae5ad0
void Interface3D::Renderer::Release()
{
    DAT_145a66b50.LockForWrite();
    unsigned found = UINT32_MAX;
    const unsigned count = DAT_145a66b58.size;
    unsigned i = 0;
    if (count)
    {
        Renderer** current = static_cast<Renderer**>(DAT_145a66b58.data);
        do
        {
            if (found != UINT32_MAX)
                break;
            if (*current == this)
                found = i;
            ++i;
            ++current;
        } while (i < count);
    }
    DAT_145a66b58.Remove(found, 1);
    delete this;
    DAT_145a66b50.UnlockWrite();
}
}   // namespace f4m_140ae5ad0

// @f4 0x140ae5bb0
namespace f4m_140ae5bb0 {
// mov byte ptr [rip -> DAT_145a66b42], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_145a66b42; }

void FUN_140ae5bb0(char v)
{
    DAT_145a66b42 = v;
}
}   // namespace f4m_140ae5bb0

// @f4 0x140ae5bc0
namespace f4m_140ae5bc0 {
// The sound start.  src: traced callee
extern "C" void FUN_140aeb380(void* p, bool* flag);

// The sound object.  src: reasoned name
struct SoundObject {
    uint8_t m_pad000[0x4c];
    uint8_t m_ucField4c;   // +0x4c
    uint8_t m_pad04d[0x1f];
    int m_iField6c;        // +0x6c
    uint8_t m_pad070[8];
    void* m_pField78;      // +0x78
    void* m_pField80;      // +0x80
};

// Marks the object and starts the selected sound.  src: reasoned name
void FUN_140ae5bc0(SoundObject* self, bool a2)
{
    self->m_ucField4c = 1;
    if (!a2)
        return;

    void* p = (self->m_iField6c == 1) ? self->m_pField78 : self->m_pField80;
    bool flag;
    memset(&flag, 0, sizeof(flag));
    FUN_140aeb380(p, &flag);
}
}   // namespace f4m_140ae5bc0

// @f4 0x140ae5c10
namespace f4m_140ae5c10 {
// addr: 0x140ae5c10
// src: public symbol name Interface3D::Renderer::Disable, PC_PDB_2019 0x140ae5c10
struct NiAVObject_140ae5c10
{
    virtual void v00();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v0a(); virtual void v0b(); virtual void v0c();
    virtual void v0d(); virtual void v0e(); virtual void v0f(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v1a(); virtual void v1b(); virtual void v1c();
    virtual void v1d(); virtual void v1e(); virtual void v1f(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v2a(); virtual void v2b(); virtual void v2c();
    virtual void SetAppCulled(bool culled);
};

struct NodeArray_140ae5c10
{
    NiAVObject_140ae5c10** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    NiAVObject_140ae5c10** Edge_140ae5c10(uint32_t index);
};

inline NiAVObject_140ae5c10** NodeArray_140ae5c10::Edge_140ae5c10(uint32_t index)
{
    NiAVObject_140ae5c10** result = 0;
    if (size)
        result = data + index;
    return result;
}

struct Renderer_140ae5c10
{
    uint8_t pad00[0x4c];
    bool enabled;
    uint8_t pad4d;
    bool hasNodes;
    uint8_t pad4f[0x41];
    NodeArray_140ae5c10 nodes;
};

void FUN_140ae9e10(Renderer_140ae5c10* self);

void FUN_140ae5c10(Renderer_140ae5c10* self)
{
    self->enabled = false;
    if (self->hasNodes) {
        NiAVObject_140ae5c10** it = self->nodes.Edge_140ae5c10(0);
        NiAVObject_140ae5c10** last = self->nodes.Edge_140ae5c10(self->nodes.size);
        for (; it != last; ++it) {
            (*it)->SetAppCulled(true);
        }
    }
    FUN_140ae9e10(self);
}
}   // namespace f4m_140ae5c10

// @f4 0x140ae5d80
namespace f4m_140ae5d80 {
extern "C" void FUN_141b10930(void* self);
extern "C" void FUN_141b10bf0(void* self);
extern "C" uint8_t DAT_145a66b50;
extern "C" void* DAT_145a66b58;
extern "C" uint32_t DAT_145a66b68;

struct Cls_140ae5d80 {
    uint8_t unk00[0x4c];
    uint8_t unk4c;
    uint8_t unk4d[0x1f];
    uint32_t unk6c;
};

extern "C" uint8_t FUN_140ae5d80()
{
    FUN_141b10930(&DAT_145a66b50);
    uint32_t r8d = DAT_145a66b68;
    uint8_t bl = 0;
    uint32_t edx = 0;
    if (r8d != 0) {
        Cls_140ae5d80** rcx = static_cast<Cls_140ae5d80**>(DAT_145a66b58);
        do {
            if (bl != 0) {
                break;
            }
            Cls_140ae5d80* rax = *rcx;
            if (rax->unk4c != 0 && rax->unk6c == 1) {
                bl = 1;
            } else {
                bl = 0;
            }
            ++edx;
            ++rcx;
        } while (edx < r8d);
    }
    FUN_141b10bf0(&DAT_145a66b50);
    return bl;
}
}   // namespace f4m_140ae5d80

// @f4 0x140ae5e20
namespace f4m_140ae5e20 {
// Takes the engine's spin lock.  src: reasoned name
extern "C" void FUN_141b10930(BSSpinLock* lock);

// Releases the engine's spin lock.  src: reasoned name
extern "C" void FUN_141b10bf0(BSSpinLock* lock);

// The spin lock guarding the global table.  src: reasoned name
extern "C" char DAT_145a66b50[];
// The table's element pointers.  src: reasoned name
extern "C" void** DAT_145a66b58;
// The table's element count.  src: reasoned name
extern "C" uint32_t DAT_145a66b68;

// One table entry: two tags, two optional pointers and a flag.  src: reasoned name
struct ScanElement {
    char pad4c[0x4c];
    uint8_t tagA;   // +0x4c
    uint8_t tagB;   // +0x4d
    char pad4e[0x88 - 0x4e];
    void* first;    // +0x88
    char pad90[0xb0 - 0x90];
    void* second;   // +0xb0
    uint8_t flag;   // +0xb8
};

// True when the table holds an entry with both tags set and one of the payloads present.
bool FUN_140ae5e20()
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(DAT_145a66b50);
    FUN_141b10930(lock);

    uint32_t count = DAT_145a66b68;
    bool found = false;
    uint32_t index = 0;

    while (index < count) {
        if (found)
            break;

        ScanElement* element = reinterpret_cast<ScanElement**>(DAT_145a66b58)[index];
        found = element->tagA != 0 && element->tagB != 0
                && (element->first != NULL || (element->second != NULL && element->flag != 0));
        ++index;
    }

    FUN_141b10bf0(lock);
    return found;
}
}   // namespace f4m_140ae5e20

// @f4 0x140ae5eb0
namespace f4m_140ae5eb0 {
// src: reasoned name. An object with a uint32_t field at +0x5c.
struct FieldHolder_u32_5c {
    char unk00[0x5c];
    uint32_t field;  // 5c
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void FUN_140ae5eb0(FieldHolder_u32_5c* holder, uint32_t value)
{
    holder->field = value;
}
}   // namespace f4m_140ae5eb0

// @f4 0x140ae5ec0
namespace f4m_140ae5ec0 {
struct Object_140ae5ec0;
struct Object2_140ae5ec0;
struct Object3_140ae5ec0;

struct Object_140ae5ec0
{
    uint8_t pad0[0x59];
    unsigned char m59; // +0x59
    uint8_t pad5a[0x26];
    Object3_140ae5ec0* m80; // +0x80
};

struct Object2_140ae5ec0
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3_140ae5ec0
{
    virtual void unk0();
    virtual void unk8();
    int m8; // +0x8
};


struct Flag_140ae5ec0
{
    unsigned char value;
};

void FUN_140aeb4f0(void*, void*);

void FUN_140ae5ec0(Object_140ae5ec0* apArg1, Object2_140ae5ec0* apArg2)
{
    Object3_140ae5ec0* value2 = apArg1->m80;
    if ((void*)value2 != (void*)apArg2)
    {
        if (apArg2 != 0)
            _InterlockedIncrement((long*)&apArg2->m8);
        apArg1->m80 = (Object3_140ae5ec0*)apArg2;
        if (value2 != 0 && _InterlockedDecrement((long*)&value2->m8) == 0)
            value2->unk8();
    }
    Flag_140ae5ec0 tmp = Flag_140ae5ec0();
    FUN_140aeb4f0(apArg2, &tmp);
    apArg1->m59 = 1;
}
}   // namespace f4m_140ae5ec0

// @f4 0x140ae5f30
namespace f4m_140ae5f30 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x78.  src: reasoned name
struct Holder {
    char unknown000[0x78];
    RefObject* object;

    void FUN_140ae5f30(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_140ae5f30(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_140ae5f30

// @f4 0x140ae5f70
namespace f4m_140ae5f70 {
// src: reasoned name. An object with a void* field at +0xa8.
struct FieldHolder_ptr_a8 {
    char unk00[0xa8];
    void* field;  // a8
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void FUN_140ae5f70(FieldHolder_ptr_a8* holder, void* value)
{
    holder->field = value;
}
}   // namespace f4m_140ae5f70

// @f4 0x140ae5f80
namespace f4m_140ae5f80 {
struct NiColor
{
    uint32_t r;
    uint32_t g;
    uint32_t b;
};

struct Object2
{
    uint8_t pad0[0x8];
    long refs;
    uint8_t padc[0x54];
    float x;
    float y;
    float z;
    uint8_t pad6c[0xc0];
    uint32_t red;
    uint32_t green;
    uint32_t blue;
    float radius;
    float linearAttenuation;
    float quadraticAttenuation;
    float dimmer;
};

struct Object5
{
    virtual void Destroy();
    virtual void DeleteThis();

    long refs;
};

struct Object6
{
    virtual void Destroy();
    virtual void DeleteThis();

    long refs;
};

struct LightParams
{
    int type;
    uint8_t pad4[0x14];
    Object6* otherLight;
    Object5* pointLight;
};

struct LightArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

Object2* FUN_141ba87c0(void*);
uint32_t FUN_140aebc70(LightArray*, const LightParams&);

namespace Interface3D
{
class Renderer
{
public:
    void FUN_140ae5f80(NiPoint3 aTranslation, NiColor aDiffuse, float aRadius, float afDimmerVal);
};
}

void Interface3D::Renderer::FUN_140ae5f80(
    NiPoint3 aTranslation, NiColor aDiffuse, float aRadius, float afDimmerVal)
{
    LightParams params;
    void* memory = MemoryManager::Instance().Allocate(0x190, 0x10, true);
    Object2* light;
    if (memory)
        light = FUN_141ba87c0(memory);
    else
        light = 0;

    __m128 x = _mm_load_ss(&aTranslation.x);
    __m128 y = _mm_load_ss(&aTranslation.y);
    __m128 z = _mm_load_ss(&aTranslation.z);
    params.otherLight = 0;
    params.type = 2;
    _mm_store_ss(&light->x, x);
    _mm_store_ss(&light->y, y);
    _mm_store_ss(&light->z, z);

    uint32_t red = aDiffuse.r;
    __m128 zero = _mm_setzero_ps();
    light->red = red;
    light->green = aDiffuse.g;
    uint32_t blue = aDiffuse.b;
    light->radius = aRadius;
    _mm_store_ss(&light->linearAttenuation, zero);
    _mm_store_ss(&light->quadraticAttenuation, zero);
    light->blue = blue;
    _mm_store_ss(&light->dimmer, _mm_load_ss(&afDimmerVal));

    _InterlockedIncrement(&light->refs);
    params.pointLight = reinterpret_cast<Object5*>(light);
    LightArray* lights = reinterpret_cast<LightArray*>((uint8_t*)this + 0x1c8);
    FUN_140aebc70(lights, params);
    bool& NeedsLightSetup = *reinterpret_cast<bool*>((uint8_t*)this + 0x59);
    NeedsLightSetup = true;

    if (params.pointLight)
    {
        long count = _InterlockedDecrement(&params.pointLight->refs);
        if (count == 0)
            params.pointLight->DeleteThis();
    }
    if (params.otherLight)
    {
        long count = _InterlockedDecrement(&params.otherLight->refs);
        if (count == 0)
            params.otherLight->DeleteThis();
    }
}
}   // namespace f4m_140ae5f80
