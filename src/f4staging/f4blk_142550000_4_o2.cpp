// src/f4staging/f4blk_142550000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142554060
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142554060 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_142554060(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142554060
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142554080
namespace f4m_142554080 {
struct Object
{
    uint8_t unknown000[0xac];
    uint8_t flag0ac;
    uint8_t unknown0ad[3];
    uint32_t value0b0;
    uint32_t value0b4;
    uint8_t unknown0b8;
    uint8_t flag0b9;
    uint8_t unknown0ba[2];
    uint32_t value0bc;
    uint32_t value0c0;
};

bool FUN_142554080(Object* object, uint32_t* first, uint32_t* second)
{
    bool result;
    if (object->flag0b9)
    {
        uint32_t value = object->value0c0;
        result = true;
        *first = value;
        *second = object->value0bc;
    }
    else if (object->flag0ac)
    {
        *first = object->value0b4;
        *second = object->value0b0;
        result = true;
    }
    else
        result = false;
    return result;
}
}   // namespace f4m_142554080

// @f4 0x1425540c0
namespace f4m_1425540c0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d48458[];
}

void FUN_1425540c0(void* self)
{
    *(void**)self = DAT_142d48458;
}
}   // namespace f4m_1425540c0

// @f4 0x1425540e0
namespace f4m_1425540e0 {
class MovementMessage;

// src: RTTI (slot 5 of MovementMessage's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_1425540e0(MovementMessage* object)
{
}
}   // namespace f4m_1425540e0

// @f4 0x1425540f0
namespace f4m_1425540f0 {
class MovementMessage;

int FUN_1425540f0(const MovementMessage*)
{
    return 0;
}
}   // namespace f4m_1425540f0

// @f4 0x142554100
namespace f4m_142554100 {
extern char DAT_142d48458[];
extern char DAT_143035c58[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_142554100(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_143035c58;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>(arg0) = DAT_142d48458;
}
}   // namespace f4m_142554100

// @f4 0x142554150
namespace f4m_142554150 {
class MovementMessagePathEvent;

struct Receiver_142554150 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Receive(void* event);
};

// src: RTTI (slot 3 of MovementMessagePathEvent's vtable, shared by its path-complete, failed and cleared messages); the
// function's name is not known. Hands the message's data (at +0x10) to the receiver's thirteenth virtual function.
void FUN_142554150(MovementMessagePathEvent* object, Receiver_142554150* receiver)
{
    receiver->Receive(reinterpret_cast<char*>(object) + 0x10);
}
}   // namespace f4m_142554150

// @f4 0x142554170
namespace f4m_142554170 {
class MovementMessagePathEvent;

struct Receiver_142554170 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Receive(void* event);
};

// src: RTTI (slot 4 of MovementMessagePathEvent's vtable, shared by its path-complete, failed and cleared messages); the
// function's name is not known. Hands the message's data (at +0x10) to the receiver's fourteenth virtual function.
void FUN_142554170(MovementMessagePathEvent* object, Receiver_142554170* receiver)
{
    receiver->Receive(reinterpret_cast<char*>(object) + 0x10);
}
}   // namespace f4m_142554170

// @f4 0x142554190
namespace f4m_142554190 {
class MovementMessageNewPath;

// src: RTTI (slot 5 of MovementMessageNewPath's vtable, shared with 5 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_142554190(MovementMessageNewPath* object)
{
}
}   // namespace f4m_142554190

// @f4 0x1425541a0
namespace f4m_1425541a0 {
struct RC { unsigned int rc; RC() : rc(0) {} };
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct MovementMessagePathEvent : RC { virtual ~MovementMessagePathEvent(); W<void*> m10; MovementMessagePathEvent(); };
// src: RTTI
MovementMessagePathEvent::MovementMessagePathEvent() : m10(0) {}
}   // namespace f4m_1425541a0

// @f4 0x1425541c0
namespace f4m_1425541c0 {
struct RefObj8 { void* vt; volatile long refCount; };
struct PathEventPtr { RefObj8* p; PathEventPtr(const PathEventPtr& o) : p(o.p) { if (o.p) _InterlockedIncrement(&o.p->refCount); } };
class MovementMessage { public: MovementMessage() : refCount(0) {} virtual ~MovementMessage(); uint32_t refCount; };
class MovementMessagePathEvent : public MovementMessage { public: MovementMessagePathEvent(const PathEventPtr& d); virtual ~MovementMessagePathEvent(); PathEventPtr door; };
MovementMessagePathEvent::MovementMessagePathEvent(const PathEventPtr& d) : door(d) {}
}   // namespace f4m_1425541c0

// @f4 0x1425541f0
namespace f4m_1425541f0 {
class MovementMessageNewPath;

struct Receiver_1425541f0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void ReceivePath(void* path);
    virtual void ReceiveData(void* data);
};

// src: RTTI (slot 3 of the vtables of MovementMessageNewPath and MovementMessageUpdateRequestImmediate); the
// function's name is not known. Hands the message's path (+0x10) and data (+0x18) to the receiver.
void FUN_1425541f0(MovementMessageNewPath* object, Receiver_1425541f0* receiver)
{
    char* bytes = reinterpret_cast<char*>(object);
    receiver->ReceivePath(bytes + 0x10);
    receiver->ReceiveData(bytes + 0x18);
}
}   // namespace f4m_1425541f0

// @f4 0x142554230
namespace f4m_142554230 {
struct Stream_142554230
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void Serialize1(void* field);    // slot 13 (0x68)
    virtual void Serialize2(void* field);    // slot 14 (0x70)
};

class MovementMessageNewPath
{
public:
    void FUN_142554230(Stream_142554230* stream);

    char pad[0x10];
    uint64_t first;     // 0x10
    uint64_t second;    // 0x18
};

void MovementMessageNewPath::FUN_142554230(Stream_142554230* stream)
{
    stream->Serialize1(&first);
    stream->Serialize2(&second);
}
}   // namespace f4m_142554230

// @f4 0x1425542a0
namespace f4m_1425542a0 {
// src: Bethesda's BSTSmartPointer (intrusive count at the given offset)
struct MovementPathRef_1425542a0
{
    uint64_t      unk00;
    volatile long refCount; // 0x08
};

struct MovementOwnerRef_1425542a0
{
    volatile long refCount; // 0x00
};

template <class T>
struct SmartPtr_1425542a0
{
    SmartPtr_1425542a0(const SmartPtr_1425542a0& rhs) : ptr(rhs.ptr)
    {
        if (rhs.ptr)
            _InterlockedIncrement(&rhs.ptr->refCount);
    }
    T* ptr;
};

// src: Bethesda's intrusive reference count base
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI
class MovementMessagePathEvent : public BSIntrusiveRefCounted
{
public:
    MovementMessagePathEvent(const SmartPtr_1425542a0<MovementPathRef_1425542a0>& path) : path(path) {}
    virtual ~MovementMessagePathEvent();

    SmartPtr_1425542a0<MovementPathRef_1425542a0> path; // 0x10
};

// src: RTTI
class MovementMessagePathComplete : public MovementMessagePathEvent
{
public:
    MovementMessagePathComplete(const SmartPtr_1425542a0<MovementPathRef_1425542a0>& path,
                                const SmartPtr_1425542a0<MovementOwnerRef_1425542a0>& owner)
        : MovementMessagePathEvent(path), owner(owner)
    {
    }
    virtual ~MovementMessagePathComplete();

    MovementMessagePathComplete* FUN_1425542a0(const SmartPtr_1425542a0<MovementPathRef_1425542a0>& path,
                                               const SmartPtr_1425542a0<MovementOwnerRef_1425542a0>& owner);

    SmartPtr_1425542a0<MovementOwnerRef_1425542a0> owner; // 0x18
};

// Constructor.
MovementMessagePathComplete* MovementMessagePathComplete::FUN_1425542a0(
    const SmartPtr_1425542a0<MovementPathRef_1425542a0>& path, const SmartPtr_1425542a0<MovementOwnerRef_1425542a0>& owner)
{
    this->MovementMessagePathComplete::MovementMessagePathComplete(path, owner);
    return this;
}
}   // namespace f4m_1425542a0

// @f4 0x1425542f0
namespace f4m_1425542f0 {
struct MemoryManager;
struct MessageOperations;

struct NavmeshBounds
{
    long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const MessageOperations DAT_143035c98;
extern const MessageOperations DAT_143035c58;
extern const MessageOperations DAT_142d48458;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_14249c4f0(NavmeshBounds* bounds);

inline void FreeMessageData(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

inline void ReleaseBounds(NavmeshBounds* bounds)
{
    if (bounds && _InterlockedDecrement(&bounds->referenceCount) == 0)
    {
        FUN_14249c4f0(bounds);
        FreeMessageData(bounds);
    }
}

class PathRequest
{
public:
    virtual ~PathRequest();

    long referenceCount;
};

struct MovementMessage
{
    const MessageOperations* operations;
    uint32_t messageType;
    uint32_t senderId;
};

struct MovementMessagePathEvent : MovementMessage
{
    PathRequest* pathRequest;

    void Destroy()
    {
        PathRequest* request = pathRequest;
        operations = &DAT_143035c58;
        if (request && _InterlockedDecrement(&request->referenceCount) == 0)
            delete request;
        operations = &DAT_142d48458;
    }
};

struct MovementMessagePathComplete : MovementMessagePathEvent
{
    NavmeshBounds* bounds;

    void FUN_1425542f0();
};

void MovementMessagePathComplete::FUN_1425542f0()
{
    NavmeshBounds* previousBounds = bounds;
    operations = &DAT_143035c98;
    ReleaseBounds(previousBounds);
    Destroy();
}
}   // namespace f4m_1425542f0

// @f4 0x1425543d0
namespace f4m_1425543d0 {
extern uint8_t DAT_143035c58[];
extern uint8_t DAT_143035cd8[];

uint64_t * FUN_1425543d0(uint64_t *argument1,int64_t *argument2,uint64_t *argument3)

{
  int *value1;
  
  *(uint32_t *)(argument1 + 1) = 0;
  *argument1 = (uint64_t)DAT_143035c58;
  argument1[2] = *argument2;
  if (*argument2 != 0) {
    value1 = (int *)(*argument2 + 8);
    _InterlockedIncrement((long *)(value1));
  }
  *argument1 = (uint64_t)DAT_143035cd8;
  argument1[3] = *argument3;
  value1 = (int *)*argument3;
  if (value1 != (int *)0x0) {
        _InterlockedIncrement((long *)(value1));
  }
  return argument1;
}
}   // namespace f4m_1425543d0

// @f4 0x142554420
namespace f4m_142554420 {
class BSPathingSolution;

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_14249c4f0(BSPathingSolution* solution) throw();
void FUN_141b0f450(void* pool, unsigned int* initFlag) throw();
void FUN_141b0f2e0(void* pool, void* block, unsigned int flags) throw();

class BSPathingSolution
{
public:
    volatile long refCount;  // 00
};

class PathEventPayload
{
public:
    virtual void DeleteThis(unsigned int flags) throw() = 0;

    volatile long refCount;  // 08
};

// Intrusive pointer to the pathing solution; the last release destroys it and frees it to the pool.
class PathingSolutionPtr
{
public:
    ~PathingSolutionPtr() throw()
    {
        BSPathingSolution* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            FUN_14249c4f0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }

    BSPathingSolution* ptr;
};

class PathEventPayloadPtr
{
public:
    ~PathEventPayloadPtr() throw()
    {
        PathEventPayload* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }

    PathEventPayload* ptr;
};

class MovementMessage
{
public:
    virtual ~MovementMessage() throw() {}

    unsigned long long unk08;  // 08
};

class MovementMessagePathEvent : public MovementMessage
{
public:
    virtual ~MovementMessagePathEvent() throw() {}

    PathEventPayloadPtr payload;  // 10
};

class MovementMessagePathFailed : public MovementMessagePathEvent
{
public:
    virtual ~MovementMessagePathFailed() throw();

    PathingSolutionPtr solution;  // 18
};

// src: RTTI MovementMessagePathFailed (destructor)
MovementMessagePathFailed::~MovementMessagePathFailed() throw()
{
}
}   // namespace f4m_142554420

// @f4 0x142554500
namespace f4m_142554500 {
extern uint8_t DAT_143035c58[];
extern uint8_t DAT_143035d18[];

uint64_t * FUN_142554500(uint64_t *argument1,int64_t *argument2,uint64_t *argument3)

{
  int *value1;
  
  *(uint32_t *)(argument1 + 1) = 0;
  *argument1 = (uint64_t)DAT_143035c58;
  argument1[2] = *argument2;
  if (*argument2 != 0) {
    value1 = (int *)(*argument2 + 8);
    _InterlockedIncrement((long *)(value1));
  }
  *argument1 = (uint64_t)DAT_143035d18;
  argument1[3] = *argument3;
  value1 = (int *)*argument3;
  if (value1 != (int *)0x0) {
        _InterlockedIncrement((long *)(value1));
  }
  return argument1;
}
}   // namespace f4m_142554500

// @f4 0x142554550
namespace f4m_142554550 {
class BSPathingSolution;

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_14249c4f0(BSPathingSolution* solution) throw();
void FUN_141b0f450(void* pool, unsigned int* initFlag) throw();
void FUN_141b0f2e0(void* pool, void* block, unsigned int flags) throw();

class BSPathingSolution
{
public: // members
    volatile long refCount;  // 00
};

class PathEventPayload
{
public: // members
    virtual void DeleteThis(unsigned int flags) throw() = 0;

    volatile long refCount;  // 08
};

// Intrusive pointer to the pathing solution; the last release destroys it and frees it to the pool.
class PathingSolutionPtr
{
public: // members
    ~PathingSolutionPtr() throw()
    {
        BSPathingSolution* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            FUN_14249c4f0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }

    BSPathingSolution* ptr;
};

class PathEventPayloadPtr
{
public: // members
    ~PathEventPayloadPtr() throw()
    {
        PathEventPayload* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }

    PathEventPayload* ptr;
};

class MovementMessage
{
public: // members
    virtual ~MovementMessage() throw() {}

    unsigned long long unk08;  // 08
};

class MovementMessagePathEvent : public MovementMessage
{
public: // members
    virtual ~MovementMessagePathEvent() throw() {}

    PathEventPayloadPtr payload;  // 10
};

class MovementMessagePathCleared : public MovementMessagePathEvent
{
public: // members
    virtual ~MovementMessagePathCleared() throw();

    PathingSolutionPtr solution;  // 18
};

// src: RTTI MovementMessagePathCleared (destructor)
MovementMessagePathCleared::~MovementMessagePathCleared() throw()
{
}
}   // namespace f4m_142554550

// @f4 0x1425545f0
namespace f4m_1425545f0 {
// src: RTTI — the two vtables in this unit identify AutoRegisterFactory and
// AutoRegisterCreator instantiated for MovementMessageNewPath.
extern "C" {
extern char DAT_143035d78[];
extern char DAT_143035d98[];
void* FUN_140f2f870();
void FUN_140f3bc90(void* manager, void* key, void** result);
}

// AutoRegisterCreator<MovementMessageNewPath, ...> constructor: register the
// movement-message creator with the pathing factory manager.
void* AutoRegisterCreator_MovementMessageNewPath_ctor(void* self, void* key)
{
    *(void**)self = DAT_143035d78;
    void* registered = self;
    void* manager = FUN_140f2f870();
    FUN_140f3bc90((char*)manager + 8, key, &registered);
    *(void**)self = DAT_143035d98;
    return self;
}
}   // namespace f4m_1425545f0

// @f4 0x142554640
namespace f4m_142554640 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessagePathComplete;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140f3bc90(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f870();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathComplete, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<MovementMessagePathComplete, MovementMessage > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<MovementMessage>* creator = this;
        FUN_140f2f870()->creators.FUN_140f3bc90(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathComplete, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathComplete, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace f4m_142554640

// @f4 0x142554690
namespace f4m_142554690 {
// Class and template names from RTTI (the two vtables this constructor stores).
class MovementMessage
{
};

class MovementMessagePathFailed
{
};

template <class Derived, class Base>
struct BSTDerivedCreator
{
};

template <class T, int Size>
class BSTSmartPointerPathingFactoryManager
{
public:
    void* unknown00;
    char factories[0x8];   // 0x08
};

typedef BSTSmartPointerPathingFactoryManager<MovementMessage, 64> MovementMessageFactories_142554690;

MovementMessageFactories_142554690* FUN_140f2f870();
void FUN_140f3bc90(void* factories, const uint32_t& key, void* const& factory);

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const uint32_t& key)
    {
        FUN_140f3bc90(FUN_140f2f870()->factories, key, this);
    }
    virtual ~AutoRegisterFactory();
};

template <class T, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<T, MovementMessage>, Manager>
{
public:
    AutoRegisterCreator(const uint32_t& key);
    virtual ~AutoRegisterCreator();
};

// Registers the MovementMessagePathFailed creator under the key.
template <>
AutoRegisterCreator<MovementMessagePathFailed, MovementMessageFactories_142554690>::AutoRegisterCreator(const uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>, MovementMessageFactories_142554690>(key)
{
}
}   // namespace f4m_142554690

// @f4 0x1425546e0
namespace f4m_1425546e0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageNewPath;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140f3bc90(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f870();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementMessageNewPath, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    FUN_140f2f870()->creators.FUN_140f3bc90(key, creator);
}
}   // namespace f4m_1425546e0

// @f4 0x142554730
namespace f4m_142554730 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessagePathComplete;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140f3bc90(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f870();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathComplete, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    FUN_140f2f870()->creators.FUN_140f3bc90(key, creator);
}
}   // namespace f4m_142554730

// @f4 0x142554780
namespace f4m_142554780 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessagePathFailed;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140f3bc90(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f870();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathFailed, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    FUN_140f2f870()->creators.FUN_140f3bc90(key, creator);
}
}   // namespace f4m_142554780

// @f4 0x1425547d0
namespace f4m_1425547d0 {
extern const uint8_t DAT_143035d78;
extern const uint8_t DAT_143035db8;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_140f2f870();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140f3b270(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_140f3ba80(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_1425547d0(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_143035d78;
    FactoryManager* manager = &FUN_140f2f870()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140f3b270(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_140f3ba80(manager);
    }
    factory->vtable = &DAT_143035db8;
    return factory;
}
}   // namespace f4m_1425547d0

// @f4 0x142554890
namespace f4m_142554890 {
extern const uint8_t DAT_143035df8;
extern const uint8_t DAT_143035e38;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_140f2f870();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140f3b270(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_140f3ba80(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_142554890(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_143035df8;
    FactoryManager* manager = &FUN_140f2f870()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140f3b270(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_140f3ba80(manager);
    }
    factory->vtable = &DAT_143035e38;
    return factory;
}
}   // namespace f4m_142554890

// @f4 0x142554950
namespace f4m_142554950 {
extern const uint8_t DAT_143035e78;
extern const uint8_t DAT_143035eb8;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_140f2f870();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140f3b270(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_140f3ba80(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_142554950(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_143035e78;
    FactoryManager* manager = &FUN_140f2f870()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140f3b270(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_140f3ba80(manager);
    }
    factory->vtable = &DAT_143035eb8;
    return factory;
}
}   // namespace f4m_142554950

// @f4 0x142554b20
namespace f4m_142554b20 {
class MovementMessage;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementMessageNewPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* AutoRegisterCreator_MovementMessageNewPath_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* object, uint32_t flags)
{
    object->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142554b20

// @f4 0x142554b70
namespace f4m_142554b70 {
class MovementMessage;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* AutoRegisterCreator_MovementMessagePathComplete_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_142554b70

// @f4 0x142554bc0
namespace f4m_142554bc0 {
class MovementMessage;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementMessagePathFailed, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* AutoRegisterCreator_MovementMessagePathFailed_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* object, uint32_t flags)
{
    object->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142554bc0

// @f4 0x142554c10
namespace f4m_142554c10 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142554c10(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142554c10(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142554c10

// @f4 0x142554c60
namespace f4m_142554c60 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142554c60(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142554c60(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142554c60

// @f4 0x142554cb0
namespace f4m_142554cb0 {
class MovementMessage;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Creator base for movement message factories: the virtual destructor releases the object when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* FUN_142554cb0(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<MovementMessage>;
}   // namespace f4m_142554cb0

// @f4 0x142554d00
namespace f4m_142554d00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142554d00(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142554d00(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142554d00

// @f4 0x142554d50
namespace f4m_142554d50 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142554d50(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142554d50(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142554d50

// @f4 0x142554da0
namespace f4m_142554da0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142554da0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142554da0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142554da0

// @f4 0x142554df0
namespace f4m_142554df0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142554df0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142554df0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142554df0

// @f4 0x142554e40
namespace f4m_142554e40 {
class MovementMessage;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementMessagePathComplete, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessagePathComplete_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_142554e40

// @f4 0x142554e90
namespace f4m_142554e90 {
class MovementMessage;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessagePathFailed_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_142554e90

// @f4 0x142554ee0
namespace f4m_142554ee0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142554550(void*, int);

void* FUN_142554ee0(void* apArg1, int apArg2)
{
    FUN_142554550(apArg1, apArg2);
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
}   // namespace f4m_142554ee0

// @f4 0x142554f40
namespace f4m_142554f40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1425542f0(void*, int);

void* FUN_142554f40(void* apArg1, int apArg2)
{
    FUN_1425542f0(apArg1, apArg2);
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
}   // namespace f4m_142554f40

// @f4 0x142554fa0
namespace f4m_142554fa0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d48458[];
extern unsigned char DAT_143035c58[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_142554fa0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_143035c58;
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = DAT_142d48458;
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
}   // namespace f4m_142554fa0
