// src/f4staging/f4blk_1412d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x1412d4040
namespace f4m_1412d4040 {
struct HashMap_1412d4040
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1412ced10(HashMap_1412d4040* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1412d3150(HashMap_1412d4040* map);

void FUN_1412d4040(HashMap_1412d4040* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1412ced10(map, map->entries, keyHash, key, value, &result))
        FUN_1412d3150(map);
}
}   // namespace f4m_1412d4040

// @f4 0x1412d4220
namespace f4m_1412d4220 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);
void FUN_141b41d70(void* string, const void* source);

// The thread scrap-heap STL allocator the function object is built with.
struct AnimEventScrapAllocator {
    AnimEventScrapAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// vtable of std::_Func_impl<_Callable_obj<GameScript::AnimationEventArguments>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d8e138;

// GameScript::AnimationEventArguments, the callable the function object holds.
struct AnimationEventArguments {
    void* handle;
    void* eventName;
    void* scriptObject;
};

struct AnimationEventFuncImpl {
    const void* vtable;
    AnimationEventArguments callable;
    AnimEventScrapAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<GameScript::AnimationEventArguments>, ...>::_Copy): clones the callable
// into the given storage or a new block from the thread's scrap heap
AnimationEventFuncImpl* FUN_1412d4220(const AnimationEventFuncImpl* self, void* where)
{
    AnimEventScrapAllocator allocator;
    AnimationEventFuncImpl* copy = static_cast<AnimationEventFuncImpl*>(where);
    if (!copy) {
        copy = static_cast<AnimationEventFuncImpl*>(allocator.allocate(sizeof(AnimationEventFuncImpl)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8e138;
        copy->callable.handle = self->callable.handle;
        FUN_141b41d70(&copy->callable.eventName, &self->callable.eventName);
        copy->callable.scriptObject = self->callable.scriptObject;
    }
    return copy;
}
}   // namespace f4m_1412d4220

// @f4 0x1412d42c0
namespace f4m_1412d42c0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<AnimationEventArguments>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct AnimationEventArgumentsFuncImpl
{
    virtual AnimationEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual AnimationEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~AnimationEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void AnimationEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1412d42c0

// @f4 0x1412d4320
namespace f4m_1412d4320 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1412d0ce0(void*);

void FUN_1412d4320(Object* apArg1)
{
    FUN_1412d0ce0(&apArg1->m8);
}
}   // namespace f4m_1412d4320

// @f4 0x1412d4330
namespace f4m_1412d4330 {
// Returns the object it was given (src: reasoned name).
void* FUN_1412d4330(void* object)
{
    return object;
}
}   // namespace f4m_1412d4330

// @f4 0x1412d4340
namespace f4m_1412d4340 {
// Returns the object it was given (src: reasoned name).
void* FUN_1412d4340(void* object)
{
    return object;
}
}   // namespace f4m_1412d4340

// @f4 0x1412d4350
namespace f4m_1412d4350 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412d4350(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412d4350

// @f4 0x1412d4360
namespace f4m_1412d4360 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);
void FUN_141b41d70(void* string, const void* source);

// The thread scrap-heap STL allocator the function object is built with.
struct AnimEventScrapAllocator {
    AnimEventScrapAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// vtable of std::_Func_impl<_Callable_obj<GameScript::AnimationEventArguments>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d8e138;

// GameScript::AnimationEventArguments, the callable the function object holds.
struct AnimationEventArguments {
    void* handle;
    void* eventName;
    void* scriptObject;
};

struct AnimationEventFuncImpl {
    const void* vtable;
    AnimationEventArguments callable;
    AnimEventScrapAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<GameScript::AnimationEventArguments>, ...>::_Copy): clones the callable
// into the given storage or a new block from the thread's scrap heap
AnimationEventFuncImpl* FUN_1412d4360(const AnimationEventFuncImpl* self, void* where)
{
    AnimEventScrapAllocator allocator;
    AnimationEventFuncImpl* copy = static_cast<AnimationEventFuncImpl*>(where);
    if (!copy) {
        copy = static_cast<AnimationEventFuncImpl*>(allocator.allocate(sizeof(AnimationEventFuncImpl)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8e138;
        copy->callable.handle = self->callable.handle;
        FUN_141b41d70(&copy->callable.eventName, &self->callable.eventName);
        copy->callable.scriptObject = self->callable.scriptObject;
    }
    return copy;
}
}   // namespace f4m_1412d4360

// @f4 0x1412d4400
namespace f4m_1412d4400 {
struct Node
{
    virtual void unknown000() = 0;
    virtual Node* unknownVirtual008(Node* object) = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020(bool flag) = 0;
    uint8_t unknown008[0x10];
    Node* pointer;
};

void FUN_1412d4400(Node* object, Node* source)
{
    Node* ptr = source->pointer;
    if (ptr == NULL)
    {
        object->pointer = ptr;
        return;
    }
    if (ptr == source)
    {
        object->pointer = ptr->unknownVirtual008(object);
        ptr = source->pointer;
        if (ptr != NULL)
        {
            ptr->unknown020(ptr != source);
            source->pointer = NULL;
        }
        return;
    }
    object->pointer = ptr;
    source->pointer = NULL;
}
}   // namespace f4m_1412d4400

// @f4 0x1412d4480
namespace f4m_1412d4480 {
// src: reasoned name

extern unsigned char DAT_14380af50[];

void* FUN_1412d4480()
{
    return DAT_14380af50;
}
}   // namespace f4m_1412d4480

// @f4 0x1412d4490
namespace f4m_1412d4490 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1412d4490(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1412d4490

// @f4 0x1412d4520
namespace f4m_1412d4520 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_1412d4520(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_1412d4520

// @f4 0x1412d45e0
namespace f4m_1412d45e0 {
// The destructor of GameScript::DelayFunctor: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace GameScript {
// src: RTTI
class DelayFunctor {
public:
    virtual ~DelayFunctor();
};
}

GameScript::DelayFunctor::~DelayFunctor()
{
}
}   // namespace f4m_1412d45e0

// @f4 0x1412d4600
namespace f4m_1412d4600 {
// Always false (a trivial override).
bool FUN_1412d4600()
{
    return false;
}
}   // namespace f4m_1412d4600

// @f4 0x1412d4610
namespace f4m_1412d4610 {
struct Cursor_1412d4610
{
    uint8_t  unk00[0x10];
    uint8_t* position; // 0x10
};

// A save buffer: writes go straight into memory when it has a cursor, otherwise through the virtual writer.
struct Buffer_1412d4610
{
    virtual void     unk00();
    virtual void     unk01();
    virtual void     unk02();
    virtual void     unk03();
    virtual void     unk04();
    virtual uint32_t WriteBytes(uint32_t size, const void* data); // slot 5

    uint32_t FUN_140466520(uint32_t size); // reserves room; nonzero on failure

    template <class T>
    __forceinline uint32_t Write(T value)
    {
        if (direct && cursor)
        {
            uint32_t error = FUN_140466520(sizeof(T));
            if (error)
            {
                return error;
            }
            Cursor_1412d4610* target = cursor;
            *reinterpret_cast<T*>(target->position) = value;
            target->position += sizeof(T);
            return 0;
        }
        return WriteBytes(sizeof(T), &value);
    }

    uint64_t          unk08;
    Cursor_1412d4610* cursor; // 0x10
    bool              direct; // 0x18
};

struct Object_1412d4610
{
    virtual void    unk00();
    virtual void    unk01();
    virtual void    unk02();
    virtual void    unk03();
    virtual uint8_t GetType();                        // slot 4
    virtual bool    SaveData(Buffer_1412d4610* buffer); // slot 5

    bool FUN_1412d4610(Buffer_1412d4610* buffer);

    uint32_t unk08;
    uint32_t id; // 0x0C
};

// Writes the object's type byte and id, then its own data.
bool Object_1412d4610::FUN_1412d4610(Buffer_1412d4610* buffer)
{
    uint8_t type = GetType();
    if (type < 0x1F && !buffer->Write(type) && !buffer->Write(id) && SaveData(buffer))
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1412d4610

// @f4 0x1412d4710
namespace f4m_1412d4710 {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t position);
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, unsigned char* destination) const;
};

class BSIntrusiveRefCounted
{
public:
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Detach(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    void reset()
    {
        T* old = pPtr;
        if (old) {
            pPtr = 0;
            RefCount::Detach(old);
        }
    }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

private:
    T* pPtr;
};

namespace GameScript
{
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~DelayFunctor();
        static bool LoadAndCreate(const BSStorage& aStorage, unsigned int aScriptSaveVersion,
            BSTSmartPointer<DelayFunctor>& arspNewFunctor, bool& arDataValid);

    private:
        bool Load(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool& arDataValid);
        unsigned int uiStackID;
    };

    class DelayFunctorFactory
    {
    public:
        virtual ~DelayFunctorFactory();
        virtual void Create(BSTSmartPointer<DelayFunctor>& arspNewFunctor) const;
    };
}

extern bool DAT_145adc900;
extern const GameScript::DelayFunctorFactory* DAT_145adc910[31];

namespace GameScript
{
    // src: PC_PDB_2019 0x1412d4710
    bool DelayFunctor::LoadAndCreate(const BSStorage& aStorage, unsigned int aScriptSaveVersion,
        BSTSmartPointer<DelayFunctor>& arspNewFunctor, bool& arDataValid)
    {
        arspNewFunctor.reset();
        unsigned char type;
        bool loaded = false;
        if (aStorage.Read(sizeof(type), &type) == BSStorageDefs::kSuccess && type < 31) {
            const DelayFunctorFactory* factory = 0;
            const int index = type;
            if (!DAT_145adc900) {
                memset(DAT_145adc910, 0, sizeof(DAT_145adc910));
                DAT_145adc900 = true;
            }
            if (index < 31) {
                factory = DAT_145adc910[index];
            }
            loaded = factory != 0;
            if (loaded) {
                factory->Create(arspNewFunctor);
                if (arspNewFunctor) {
                    loaded = arspNewFunctor->Load(aStorage, aScriptSaveVersion, arDataValid);
                }
            }
        }
        return loaded && arspNewFunctor;
    }
}
}   // namespace f4m_1412d4710

// @f4 0x1412d4820
namespace f4m_1412d4820 {
class Stream_1412d4820
{
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual int Read(uint32_t size, void* out);
};

class Object_1412d4820
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual bool Load(Stream_1412d4820* stream, uint32_t arg, void* extra);

    bool FUN_1412d4820(Stream_1412d4820* stream, uint32_t arg, void* extra);

    char pad08[4];
    uint32_t value;     // 0x0c
};

bool Object_1412d4820::FUN_1412d4820(Stream_1412d4820* stream, uint32_t arg, void* extra)
{
    uint32_t v;
    if (stream->Read(4, &v) == 0)
    {
        value = v;
        if (Load(stream, arg, extra))
            return true;
    }
    return false;
}
}   // namespace f4m_1412d4820

// @f4 0x1412d48a0
namespace f4m_1412d48a0 {
// The destructor of GameScript::DelayFunctorFactory: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace GameScript {
// src: RTTI
class DelayFunctorFactory {
public:
    virtual ~DelayFunctorFactory();
};
}

GameScript::DelayFunctorFactory::~DelayFunctorFactory()
{
}
}   // namespace f4m_1412d48a0

// @f4 0x1412d48c0
namespace f4m_1412d48c0 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t size);
extern "C" char DAT_145adc900;
extern "C" void* DAT_145adc910;

extern "C" void* FUN_1412d48c0(int index)
{
    if (DAT_145adc900 == 0) {
        FUN_142936d38(&DAT_145adc910, 0, 0xF8);
        DAT_145adc900 = 1;
    }
    if (index < 0x1F) {
        return (&DAT_145adc910)[index];
    }
    return nullptr;
}
}   // namespace f4m_1412d48c0

// @f4 0x1412d4920
namespace f4m_1412d4920 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);
extern "C" char DAT_145adc900;
extern "C" char DAT_145adc910;

extern "C" void FUN_1412d4920(int index, void* value)
{
    if (DAT_145adc900 == 0) {
        FUN_142936d38(&DAT_145adc910, 0, 0xF8);
        DAT_145adc900 = 1;
    }
    if (index < 0x1F) {
        reinterpret_cast<void**>(&DAT_145adc910)[index] = value;
    }
}
}   // namespace f4m_1412d4920

// @f4 0x1412d4980
namespace f4m_1412d4980 {
extern uint8_t DAT_145adc900;
extern void* DAT_145adc910[31];

void FUN_1412d4980(int index)
{
    if (!DAT_145adc900)
    {
        memset(DAT_145adc910, 0, sizeof(DAT_145adc910));
        DAT_145adc900 = 1;
    }

    if (index < 0x1f)
        DAT_145adc910[index] = 0;
}
}   // namespace f4m_1412d4980

// @f4 0x1412d49d0
namespace f4m_1412d49d0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_1412d49d0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_1412d49d0(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_1412d49d0

// @f4 0x1412d4a40
namespace f4m_1412d4a40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVDelayFunctor@GameScript@@)
namespace GameScript {
    class DelayFunctor : public BSIntrusiveRefCounted {
    public:
        virtual ~DelayFunctor() {}
    };
}

// src: RTTI (slot 0 of GameScript::DelayFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GameScript::DelayFunctor* object, unsigned int flags)
{
    object->GameScript::DelayFunctor::~DelayFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1412d4a40

// @f4 0x1412d4a90
namespace f4m_1412d4a90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVDelayFunctorFactory@GameScript@@)
namespace GameScript {
    class DelayFunctorFactory {
    public:
        virtual ~DelayFunctorFactory() {}
    };
}

// src: RTTI (slot 0 of GameScript::DelayFunctorFactory's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GameScript::DelayFunctorFactory* object, unsigned int flags)
{
    object->GameScript::DelayFunctorFactory::~DelayFunctorFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1412d4a90

// @f4 0x1412d4af0
namespace f4m_1412d4af0 {
void FUN_142936d38(char*, uint32_t, uint32_t);
extern char DAT_145adc910[];
extern uint8_t DAT_145adc900;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412d4af0()
{
    uint8_t value1 = DAT_145adc900;
    if (value1 == 0) {
        FUN_142936d38(DAT_145adc910, 0, 0xF8);
        DAT_145adc900 = 1;
    }
}
}   // namespace f4m_1412d4af0

// @f4 0x1412d4f20
namespace f4m_1412d4f20 {
struct BSFixedString_1412d4f20 {
    const char* pData;
};

extern "C" {
    extern uint8_t DAT_1438cc980;
    extern uint32_t DAT_1438cce00;
    extern BSFixedString_1412d4f20 DAT_1458d4170;
    extern uint32_t DAT_1458d4178;
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
    void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
    void FUN_141b41d40(BSFixedString_1412d4f20* dst, const char* str);
    BSFixedString_1412d4f20& FUN_141b41ed0(BSFixedString_1412d4f20* dst, const BSFixedString_1412d4f20* src);
    void FUN_142b57d10();
    int atexit(void (*func)(void));
    void FUN_1412df4e0(const uint32_t& k, const void* v);
    void FUN_1412df4f0(const uint32_t& k, const void* v);
    void FUN_1412d9ee0(void* tbl, void (*fn)(const uint32_t&, const void*), bool freeBuf);
    void FUN_1412d9dc0(void* tbl, void (*fn)(const uint32_t&, const void*), bool freeBuf);
    void FUN_141b41e60(void* str);
}

struct InnerObj_1412d4f20 {
    volatile long refCount;
    uint32_t pad04;
    BSFixedString_1412d4f20 scriptName;
    BSFixedString_1412d4f20 funcName;

    __forceinline void Destroy() {
        FUN_141b41e60(&funcName);
        FUN_141b41e60(&scriptName);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
};

template <class T>
struct SmartPtrXAdd_1412d4f20 {
    T* ptr;
    __forceinline SmartPtrXAdd_1412d4f20() : ptr(0) {}
    __forceinline ~SmartPtrXAdd_1412d4f20() {
        if (ptr && (_InterlockedExchangeAdd(&ptr->refCount, -1) - 1) == 0) {
            ptr->Destroy();
        }
    }
};

template <class T>
struct SmartPtrDec_1412d4f20 {
    T* ptr;
    __forceinline SmartPtrDec_1412d4f20() : ptr(0) {}
    __forceinline ~SmartPtrDec_1412d4f20() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
};

template <class V>
struct MapEntry_1412d4f20 {
    uint32_t key;
    uint32_t pad04;
    V* val;
    MapEntry_1412d4f20* next;
};

template <class V, class SP>
struct FragMap_1412d4f20 {
    uint8_t pad00[0x0c];
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    MapEntry_1412d4f20<V>* sentinel;
    uint64_t pad20;
    MapEntry_1412d4f20<V>* entries;

    __forceinline bool Find(uint32_t key, SP& out) const {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        const MapEntry_1412d4f20<V>* buckets = entries;
        const MapEntry_1412d4f20<V>* found = 0;
        if (buckets) {
            const MapEntry_1412d4f20<V>* cur = buckets + static_cast<size_t>(hash & (size - 1));
            if (cur && cur->next) {
                do {
                    if (cur->key == key) {
                        found = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) {
            V* p = found->val;
            if (p) {
                out.ptr = p;
                _InterlockedIncrement(&p->refCount);
            }
        }
        return ok;
    }
};

struct MidObj_1412d4f20 {
    volatile long refCount;
    uint32_t pad04;
    FragMap_1412d4f20<InnerObj_1412d4f20, SmartPtrXAdd_1412d4f20<InnerObj_1412d4f20> > subMap;

    __forceinline void Destroy() {
        FUN_1412d9dc0(reinterpret_cast<uint8_t*>(this) + 0x10, FUN_1412df4e0, true);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
};

struct OuterObj_1412d4f20 {
    volatile long refCount;
    uint32_t pad04;
    FragMap_1412d4f20<MidObj_1412d4f20, SmartPtrXAdd_1412d4f20<MidObj_1412d4f20> > subMap;

    __forceinline void Destroy() {
        FUN_1412d9ee0(reinterpret_cast<uint8_t*>(this) + 0x10, FUN_1412df4f0, true);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
};

static __forceinline const BSFixedString_1412d4f20& GetEmptyString_1412d4f20() {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

struct FragmentSystem_1412d4f20 {
    FragMap_1412d4f20<OuterObj_1412d4f20, SmartPtrDec_1412d4f20<OuterObj_1412d4f20> > fragMap;
    mutable BSSpinLock lock;

    // Looks up a nested script fragment entry under the fragment system spinlock.
    // src: PC_PDB_2019 0x1412d4f20
    bool GetQuestFragment(uint32_t formId, uint32_t stageId, uint32_t itemId, BSFixedString_1412d4f20& outScriptName, BSFixedString_1412d4f20& outFuncName) const;
};

bool FragmentSystem_1412d4f20::GetQuestFragment(uint32_t formId, uint32_t stageId, uint32_t itemId, BSFixedString_1412d4f20& outScriptName, BSFixedString_1412d4f20& outFuncName) const {
    BSAutoLock<BSSpinLock> guard(lock);
    SmartPtrDec_1412d4f20<OuterObj_1412d4f20> outer;
    bool hasOuter = fragMap.Find(formId, outer) && outer.ptr;
    SmartPtrXAdd_1412d4f20<MidObj_1412d4f20> mid;
    bool hasMid = hasOuter && outer.ptr->subMap.Find(stageId, mid) && mid.ptr;
    SmartPtrXAdd_1412d4f20<InnerObj_1412d4f20> inner;
    bool ok = hasMid && mid.ptr->subMap.Find(itemId, inner) && inner.ptr;
    FUN_141b41ed0(&outScriptName, ok ? &inner.ptr->scriptName : &GetEmptyString_1412d4f20());
    FUN_141b41ed0(&outFuncName, ok ? &inner.ptr->funcName : &GetEmptyString_1412d4f20());
    return ok;
}
}   // namespace f4m_1412d4f20
