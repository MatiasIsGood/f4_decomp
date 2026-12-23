// src/f4staging/f4blk_140f30000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>

// @f4 0x140f3f050
namespace f4m_140f3f050 {
struct Holder
{
    uint8_t unknown000[0x20];
    uint8_t unknown020;
    uint8_t unknown021[0x7];
    void* unknown028;
};

class Listener
{
public:
    virtual void unknown000();
    virtual void unknown008(const unsigned char* global, uint8_t* field);
};

extern unsigned char DAT_145ad3bc0[];

void FUN_140f3f050(Holder* holder, Listener* listener)
{
    holder->unknown028 = listener;
    listener->unknown008(DAT_145ad3bc0, &holder->unknown020);
}
}   // namespace f4m_140f3f050

// @f4 0x140f3f080
namespace f4m_140f3f080 {
// src: reasoned layout from this function: the held object (slot 4 takes a key)
class KeyedReleaseTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04(const void* key);
};

// src: reasoned layout from this function: the owner (the held object at +0x28)
struct KeyedReleaseOwner {
    uint8_t unk00[0x28];
    KeyedReleaseTarget* target;   // 28
};

extern uint8_t DAT_145ad3bc0;   // the key

// src: the function's name is not known. Passes DAT_145ad3bc0 to the held object's slot 4 and forgets the object.
void FUN_140f3f080(KeyedReleaseOwner* owner)
{
    if (owner->target) {
        owner->target->v04(&DAT_145ad3bc0);
        owner->target = 0;
    }
}
}   // namespace f4m_140f3f080

// @f4 0x140f3f0c0
namespace f4m_140f3f0c0 {
extern int DAT_145ad3bf8;
extern unsigned char DAT_145ad3bf0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be57d0();

void* FUN_140f3f0c0()
{
    if ((DAT_145ad3bf8 & 1) == 0)
    {
        DAT_145ad3bf8 = DAT_145ad3bf8 | 1;
        FUN_141b41d40(DAT_145ad3bf0, "Node Follower");
        FUN_142936bcc(FUN_142be57d0);
    }
    return DAT_145ad3bf0;
}
}   // namespace f4m_140f3f0c0

// @f4 0x140f3f120
namespace f4m_140f3f120 {
extern int DAT_145ad3bf8;
extern unsigned char DAT_145ad3bf0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be57d0();

void* FUN_140f3f120()
{
    if ((DAT_145ad3bf8 & 1) == 0)
    {
        DAT_145ad3bf8 = DAT_145ad3bf8 | 1;
        FUN_141b41d40(DAT_145ad3bf0, "Node Follower");
        FUN_142936bcc(FUN_142be57d0);
    }
    return DAT_145ad3bf0;
}
}   // namespace f4m_140f3f120

// @f4 0x140f3f180
namespace f4m_140f3f180 {
unsigned char FUN_140f3f180()
{
    return 0x8d;
}
}   // namespace f4m_140f3f180

// @f4 0x140f3f190
namespace f4m_140f3f190 {
// Returns a fixed one-byte code.
unsigned char FUN_140f3f190()
{
    return 0x8D;
}
}   // namespace f4m_140f3f190

// @f4 0x140f3f360
namespace f4m_140f3f360 {
class MovementTweenerAgentNodeFollower;

// src: RTTI (slot 11 of MovementTweenerAgentNodeFollower's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f3f360(MovementTweenerAgentNodeFollower* object)
{
}
}   // namespace f4m_140f3f360

// @f4 0x140f3f370
namespace f4m_140f3f370 {
class MovementTweenerAgentNodeFollower;

// src: RTTI (slot 12 of MovementTweenerAgentNodeFollower's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f3f370(MovementTweenerAgentNodeFollower* object)
{
}
}   // namespace f4m_140f3f370

// @f4 0x140f3f380
namespace f4m_140f3f380 {
// FUN_140f3f380: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self140f3f380 { int value; };
Self140f3f380* FUN_140f3f380(Self140f3f380* self, Self140f3f380* other) {
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f3f380

// @f4 0x140f3f390
namespace f4m_140f3f390 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f3f390(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3f390

// @f4 0x140f3f410
namespace f4m_140f3f410 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f3f410(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3f410

// @f4 0x140f3f4a0
namespace f4m_140f3f4a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f3f4a0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f3f4a0

// @f4 0x140f3f4c0
namespace f4m_140f3f4c0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f3f4c0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f3f4c0

// @f4 0x140f3f510
namespace f4m_140f3f510 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f3f510(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f3f510

// @f4 0x140f3f560
namespace f4m_140f3f560 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f3f560(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f3f560

// @f4 0x140f3f5c0
namespace f4m_140f3f5c0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementTweenerAgentNodeFollower;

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
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        FUN_140282470()->creators.FUN_140282840(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_140f3f5c0

// @f4 0x140f3f610
namespace f4m_140f3f610 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementTweenerAgentNodeFollower;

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
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_140f3f610

// @f4 0x140f3f660
namespace f4m_140f3f660 {
class MovementAgent;
class MovementTweenerAgentNodeFollower;
class BSFixedString;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The key-to-creator map; its layout is not known yet.
struct CreatorMap_140f3f660
{
    uint64_t unk00;
};

// src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager
{
public:
    uint64_t             unk00;
    CreatorMap_140f3f660 creators; // 0x08
};

typedef BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> AgentFactory_140f3f660;

AgentFactory_140f3f660* FUN_140282470(); // the movement message factory

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    // Registers this creator with the factory under the given key.
    AutoRegisterFactory(const BSFixedString& key)
    {
        AutoRegisterFactory* self = this;
        FUN_140282840(&FUN_140282470()->creators, key, &self);
    }
    virtual ~AutoRegisterFactory() {}
};

typedef AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, AgentFactory_140f3f660> FollowerRegisterFactory_140f3f660;

void FUN_140282840(CreatorMap_140f3f660* creators, const BSFixedString& key, FollowerRegisterFactory_140f3f660** creator);

void FUN_1424e6dc0(bool flag, const BSFixedString& key) throw(); // records the agent's flag

// src: RTTI
template <class Agent>
class AutoRegisterMovementAgentCreator : public FollowerRegisterFactory_140f3f660
{
public:
    AutoRegisterMovementAgentCreator(const BSFixedString& key, bool flag);
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// Constructor: registers the node-follower agent creator and records its flag.
template <>
AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>::AutoRegisterMovementAgentCreator(const BSFixedString& key, bool flag) :
    FollowerRegisterFactory_140f3f660(key)
{
    FUN_1424e6dc0(flag, key);
}
}   // namespace f4m_140f3f660

// @f4 0x140f3f760
namespace f4m_140f3f760 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementTweenerAgentNodeFollower;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementTweenerAgentNodeFollower@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3f760

// @f4 0x140f3f7b0
namespace f4m_140f3f7b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementTweenerAgentNodeFollower;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3f7b0

// @f4 0x140f3f800
namespace f4m_140f3f800 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementTweenerAgentNodeFollower;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T> struct AutoRegisterMovementAgentCreator;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementTweenerAgentNodeFollower@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementTweenerAgentNodeFollower@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower> : public AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3f800

// @f4 0x140f3f850
namespace f4m_140f3f850 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementTweenerAgentNodeFollower;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3f850

// @f4 0x140f3f8a0
namespace f4m_140f3f8a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (ITweenerNodeFollowerSetup, vtable slot 0 is its scalar deleting destructor)
class ITweenerNodeFollowerSetup
{
public:
	virtual ~ITweenerNodeFollowerSetup() { FUN_1424ef0d0(this); }

	void* FUN_140f3f8a0(unsigned int flags);
};

void* ITweenerNodeFollowerSetup::FUN_140f3f8a0(unsigned int flags)
{
	this->ITweenerNodeFollowerSetup::~ITweenerNodeFollowerSetup();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f3f8a0

// @f4 0x140f3f900
namespace f4m_140f3f900 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementTweenerAgentNodeFollower;

void FUN_140f3ef40(MovementTweenerAgentNodeFollower* object);  // MovementTweenerAgentNodeFollower's destructor

// src: RTTI (slot 0 of MovementTweenerAgentNodeFollower's vtable, .?AVMovementTweenerAgentNodeFollower@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MovementTweenerAgentNodeFollower* object, unsigned int flags)
{
    FUN_140f3ef40(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3f900

// @f4 0x140f3f960
namespace f4m_140f3f960 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class __declspec(novtable) MovementAgent {
public:
    virtual ~MovementAgent();
    unsigned char agentData[16];
};
class __declspec(novtable) IMovementTweenerAgent {
public:
    virtual ~IMovementTweenerAgent();
};
class __declspec(novtable) ITweenerNodeFollowerSetup {
public:
    virtual ~ITweenerNodeFollowerSetup();
};
class MovementTweenerAgent;
void FUN_1424f7330(MovementTweenerAgent*) throw();
class __declspec(novtable) MovementTweenerAgent : public MovementAgent, public IMovementTweenerAgent {
public:
    MovementTweenerAgent() { FUN_1424f7330(this); }
};
struct BSReadWriteLock {
    unsigned uiWriterThread;
    volatile unsigned uiLock;
    BSReadWriteLock() {}
};
BSReadWriteLock FUN_141b10910() throw();
extern unsigned DAT_1438cce04;
class IMovementControllerRegisterInterface;
class NiAVObject;
class Actor;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(DAT_1438cce04) {}
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
template <class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};
class MovementTweenerAgentNodeFollower : public MovementTweenerAgent, public ITweenerNodeFollowerSetup {
    IMovementControllerRegisterInterface* pRegisterInterface;
    unsigned MyID;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    NiPointer<NiAVObject> spNodeToFollow;
    BSReadWriteLock Lock;
public:
    virtual ~MovementTweenerAgentNodeFollower();
    MovementTweenerAgentNodeFollower() : pRegisterInterface(0), MyID(0), Lock(FUN_141b10910()) {}
};

template <class Base> class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};
template <class Derived, class Base> class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x140f3f960
MovementAgent* BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>::Create() const
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(MovementTweenerAgentNodeFollower), 0, false);
    return new (storage) MovementTweenerAgentNodeFollower;
}
}   // namespace f4m_140f3f960

// @f4 0x140f3fa00
namespace f4m_140f3fa00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementTweenerAgentNodeFollower;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVMovementAgent@@)
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>* creator, MovementAgent* object)
{
    delete object;
}
}   // namespace f4m_140f3fa00

// @f4 0x140f3fa20
namespace f4m_140f3fa20 {
struct Obj {
    void* m_vt;
    void* m_arg;
};

extern "C" char DAT_142d48de8;
Obj* FUN_140f3fa20(Obj* self, void* v) { self->m_arg = v; self->m_vt = &DAT_142d48de8; return self; }
}   // namespace f4m_140f3fa20

// @f4 0x140f3fa40
namespace f4m_140f3fa40 {
// src: RTTI
class BSPathingStreamRead
{
public:
    BSPathingStreamRead() {}
    virtual ~BSPathingStreamRead();

    void FUN_140f3fa40();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSPathingStreamRead::FUN_140f3fa40()
{
    this->BSPathingStreamRead::BSPathingStreamRead();
}
}   // namespace f4m_140f3fa40

// @f4 0x140f3fa60
namespace f4m_140f3fa60 {
extern int DAT_145ad3c10;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140f3fa60()
{
    if (DAT_145ad3c10 == 0)
    {
        FUN_141b10470(&DAT_145ad3c10, "PathingStreamLoadGame", 0, 0);
    }
    return DAT_145ad3c10;
}
}   // namespace f4m_140f3fa60

// @f4 0x140f3faa0
namespace f4m_140f3faa0 {
extern int DAT_145ad3c10;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140f3faa0()
{
    if (DAT_145ad3c10 == 0)
    {
        FUN_141b10470(&DAT_145ad3c10, "PathingStreamLoadGame", 0, 0);
    }
    return DAT_145ad3c10;
}
}   // namespace f4m_140f3faa0

// @f4 0x140f3fae0
namespace f4m_140f3fae0 {
class PathingStreamLoadGame;

int FUN_140f3fae0(const PathingStreamLoadGame*)
{
    return 0;
}
}   // namespace f4m_140f3fae0

// @f4 0x140f3faf0
namespace f4m_140f3faf0 {
class FUN_140f3faf0_Check
{
public:
    virtual void Unk00();
    virtual bool Passes(); // 0x08
};

// Reasoned: the check at 0x08, as 0 or 1.
struct FUN_140f3faf0_Owner
{
    uint32_t FUN_140f3faf0();

    uint64_t              unk00;
    FUN_140f3faf0_Check* check; // 0x08
};

uint32_t FUN_140f3faf0_Owner::FUN_140f3faf0()
{
    return check->Passes();
}
}   // namespace f4m_140f3faf0

// @f4 0x140f3fb10
namespace f4m_140f3fb10 {
// Read from the save file: buffer, element size, element count.
void FUN_140d06e20(void* loadGame, void* buffer, uint32_t size, uint32_t count);

// Stand-in for PathingStreamLoadGame.
struct PathingStreamLoadGame140f3fb10 {
    void* vftable;   // 00
    void* loadGame;  // 08

    bool FUN_140f3fb10(void* buffer);
};

// src: RTTI - PathingStreamLoadGame, virtual function slot 10: read one byte from the save.
bool PathingStreamLoadGame140f3fb10::FUN_140f3fb10(void* buffer)
{
    FUN_140d06e20(loadGame, buffer, 1, 1);
    return true;
}
}   // namespace f4m_140f3fb10

// @f4 0x140f3fb40
namespace f4m_140f3fb40 {
// Read from the save file: buffer, element size, element count.
void FUN_140d06e20(void* loadGame, void* buffer, uint32_t size, uint32_t count);

// Stand-in for PathingStreamLoadGame.
struct PathingStreamLoadGame140f3fb40 {
    void* vftable;   // 00
    void* loadGame;  // 08

    bool FUN_140f3fb40(void* buffer);
};

// src: RTTI - PathingStreamLoadGame, virtual function slot 10: read one byte from the save.
bool PathingStreamLoadGame140f3fb40::FUN_140f3fb40(void* buffer)
{
    FUN_140d06e20(loadGame, buffer, 1, 1);
    return true;
}
}   // namespace f4m_140f3fb40

// @f4 0x140f3fb70
namespace f4m_140f3fb70 {
// Read from the save file: buffer, element size, element count.
void FUN_140d06e20(void* loadGame, void* buffer, uint32_t size, uint32_t count);

// Stand-in for PathingStreamLoadGame.
struct PathingStreamLoadGame140f3fb70 {
    void* vftable;   // 00
    void* loadGame;  // 08

    bool FUN_140f3fb70(void* buffer);
};

// src: RTTI - PathingStreamLoadGame, virtual function slot 10: read one byte from the save.
bool PathingStreamLoadGame140f3fb70::FUN_140f3fb70(void* buffer)
{
    FUN_140d06e20(loadGame, buffer, 1, 1);
    return true;
}
}   // namespace f4m_140f3fb70

// @f4 0x140f3fba0
namespace f4m_140f3fba0 {
extern void FUN_140d06e20(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read2BytesFromBoundStream(void* const* stream, void* destination) {
    FUN_140d06e20(stream[1], destination, 2, 2);
    return true;
}
}   // namespace f4m_140f3fba0

// @f4 0x140f3fbd0
namespace f4m_140f3fbd0 {
extern void FUN_140d06e20(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read2BytesFromBoundStream_140f3fbd0(void* const* stream, void* destination) {
    FUN_140d06e20(stream[1], destination, 2, 2);
    return true;
}
}   // namespace f4m_140f3fbd0

// @f4 0x140f3fc00
namespace f4m_140f3fc00 {
extern void FUN_140d06e20(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read4BytesFromBoundStream(void* const* stream, void* destination) {
    FUN_140d06e20(stream[1], destination, 4, 4);
    return true;
}
}   // namespace f4m_140f3fc00

// @f4 0x140f3fc30
namespace f4m_140f3fc30 {
extern void FUN_140d06e20(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read4BytesFromBoundStream_140f3fc30(void* const* stream, void* destination) {
    FUN_140d06e20(stream[1], destination, 4, 4);
    return true;
}
}   // namespace f4m_140f3fc30

// @f4 0x140f3fc60
namespace f4m_140f3fc60 {
extern void FUN_140d06e20(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read8BytesFromBoundStream(void* const* stream, void* destination) {
    FUN_140d06e20(stream[1], destination, 8, 8);
    return true;
}
}   // namespace f4m_140f3fc60

// @f4 0x140f3fc90
namespace f4m_140f3fc90 {
extern void FUN_140d06e20(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read8BytesFromBoundStream_140f3fc90(void* const* stream, void* destination) {
    FUN_140d06e20(stream[1], destination, 8, 8);
    return true;
}
}   // namespace f4m_140f3fc90

// @f4 0x140f3fcc0
namespace f4m_140f3fcc0 {
extern void FUN_140d06e20(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read4BytesFromBoundStream_140f3fcc0(void* const* stream, void* destination) {
    FUN_140d06e20(stream[1], destination, 4, 4);
    return true;
}
}   // namespace f4m_140f3fcc0

// @f4 0x140f3fcf0
namespace f4m_140f3fcf0 {
// FUN_140f3fcf0: 20 bytes.
// Forwarder on PathingStreamLoadGame (src: RTTI): passes the pointer stored
// at offset 8 of the object on to the callee. Always returns true.
// Only that pointer field is modelled; the shared headers do not define
// the class yet.

struct PathingStreamLoadGameTarget;

struct PathingStreamLoadGame
{
    void* vtable;
    PathingStreamLoadGameTarget* linked;
};

void FUN_140d06bc0(PathingStreamLoadGameTarget* object);

bool FUN_140f3fcf0(PathingStreamLoadGame* object)
{
    FUN_140d06bc0(object->linked);
    return true;
}
}   // namespace f4m_140f3fcf0

// @f4 0x140f3fd10
namespace f4m_140f3fd10 {
uint64_t FUN_140d06bc0(uint64_t);

uint8_t FUN_140f3fd10(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t callResult1 = FUN_140d06bc0(value1);
    *reinterpret_cast<uint8_t*>(arg3) = static_cast<uint8_t>(callResult1);
    return 1;
}
}   // namespace f4m_140f3fd10

// @f4 0x140f3fd40
namespace f4m_140f3fd40 {
// FUN_140f3fd40: 20 bytes.
// Forwarder on PathingStreamLoadGame (src: RTTI): passes the pointer stored
// at offset 8 of the object on to the callee. Always returns true.
// Only that pointer field is modelled; the shared headers do not define
// the class yet.

struct PathingStreamLoadGameTarget;

struct PathingStreamLoadGame
{
    void* vtable;
    PathingStreamLoadGameTarget* linked;
};

void FUN_140d06d40(PathingStreamLoadGameTarget* object);

bool FUN_140f3fd40(PathingStreamLoadGame* object)
{
    FUN_140d06d40(object->linked);
    return true;
}
}   // namespace f4m_140f3fd40

// @f4 0x140f3fd60
namespace f4m_140f3fd60 {
extern unsigned DAT_1467347b4;                     // _tls_index  // src: PDB 1.10.155

// Thread-local pathing request map at .tls offset 0x8d8.
extern __declspec(thread) void* DAT_146a8c8d8;

// BSTPathingSmartPointerMap::Read  // src: PDB 1.10.155
extern "C" bool __fastcall FUN_140f41740(void* apMap, void* apStream, void* apRetRequest);

struct PathingStreamLoadGame
{
    bool __fastcall DoReadPathingRequest(void* aspRetRequest);  // src: PDB 1.10.155
};

bool __fastcall PathingStreamLoadGame::DoReadPathingRequest(void* aspRetRequest)
{
    void* pRequestMap = DAT_146a8c8d8;
    return FUN_140f41740(pRequestMap, this, aspRetRequest);
}
}   // namespace f4m_140f3fd60

// @f4 0x140f3fd90
namespace f4m_140f3fd90 {
// Target types (private stand-ins; the shared headers do not define these).
class BSPathingSolution {};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class R> class BSTSmartPointer {};
class BSPathingStreamRead {};
template<class T, int N> class BSTSmartPointerPathingFactoryManager {};
class BSScrapArrayAllocator {};

template<class T, class F, class A>
class BSTPathingSmartPointerMap {
public:
    bool Read(BSPathingStreamRead& stream,
              BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& solution);
};

struct PathingManagerData {
    void* allocator;
    void* factory;
    void* lock;
    void* context;
    BSTPathingSmartPointerMap<BSPathingSolution,
        BSTSmartPointerPathingFactoryManager<BSPathingSolution, 0x40>,
        BSScrapArrayAllocator> solutions;
};

extern __declspec(thread) PathingManagerData* DAT_146a8c8d8;

bool FUN_140f3fd90(BSPathingStreamRead* self,
                   BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& solution)
{
    PathingManagerData* manager = DAT_146a8c8d8;
    return manager->solutions.Read(*self, solution);
}
}   // namespace f4m_140f3fd90

// @f4 0x140f3fdd0
namespace f4m_140f3fdd0 {
// Engine types not yet present in the shared headers.  Private stand-ins are
// accepted while the headers are being built.
class BSPathingStreamRead {
};

class IMovementPlayIdleResult;
struct IMovementPlayIdleResultDummyFactory;
class BSScrapArrayAllocator;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;
};

template <class T, class Factory, class Allocator>
class BSTPathingSmartPointerMap {
public:
    bool Read(BSPathingStreamRead& reader, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& result);
};

// The thread's pathing data lives in the TLS block at offset 0x8d8.  The map
// used by the game's load path is a member at offset 0x40 of that block.
struct PathingThreadData {
    char reserved[0x40];
    BSTPathingSmartPointerMap<IMovementPlayIdleResult, IMovementPlayIdleResultDummyFactory, BSScrapArrayAllocator> playIdleMap;
};

extern __declspec(thread) PathingThreadData* DAT_146a8c8d8;

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
    bool DoReadPlayIdleResult(BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>& result);
};

// PathingStreamLoadGame::DoReadPlayIdleResult  // src: PDB 1.10.155
bool PathingStreamLoadGame::DoReadPlayIdleResult(BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>& result)
{
    PathingThreadData* threadData = DAT_146a8c8d8;
    return threadData->playIdleMap.Read(*this, result);
}
}   // namespace f4m_140f3fdd0

// @f4 0x140f3fe10
namespace f4m_140f3fe10 {
struct Obj {
    void* m_vt;
    void* m_arg;
};

extern "C" char DAT_142d48e98;
Obj* FUN_140f3fe10(Obj* self, void* v) { self->m_arg = v; self->m_vt = &DAT_142d48e98; return self; }
}   // namespace f4m_140f3fe10

// @f4 0x140f3fe30
namespace f4m_140f3fe30 {
// src: RTTI
class BSPathingStreamWrite
{
public:
    BSPathingStreamWrite() {}
    virtual ~BSPathingStreamWrite();

    void FUN_140f3fe30();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSPathingStreamWrite::FUN_140f3fe30()
{
    this->BSPathingStreamWrite::BSPathingStreamWrite();
}
}   // namespace f4m_140f3fe30

// @f4 0x140f3fe50
namespace f4m_140f3fe50 {
extern int DAT_145ad3c14;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140f3fe50()
{
    if (DAT_145ad3c14 == 0)
    {
        FUN_141b10470(&DAT_145ad3c14, "PathingStreamSaveGame", 0, 0);
    }
    return DAT_145ad3c14;
}
}   // namespace f4m_140f3fe50

// @f4 0x140f3fe90
namespace f4m_140f3fe90 {
extern int DAT_145ad3c14;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140f3fe90()
{
    if (DAT_145ad3c14 == 0)
    {
        FUN_141b10470(&DAT_145ad3c14, "PathingStreamSaveGame", 0, 0);
    }
    return DAT_145ad3c14;
}
}   // namespace f4m_140f3fe90

// @f4 0x140f3fed0
namespace f4m_140f3fed0 {
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Container_140f3fed0 {
    uint64_t unk00;
    void* inner;
};

struct Inner_140f3fed0 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool FUN_140f3fed0(Container_140f3fed0* self, uint8_t value)
{
    Inner_140f3fed0* inner = static_cast<Inner_140f3fed0*>(self->inner);
    uint32_t newSize = inner->size + 1;
    if (newSize > inner->capacity) {
        FUN_140d0a110(inner, newSize);
    }
    inner->data[inner->size] = value;
    inner->size = newSize;
    return true;
}
}   // namespace f4m_140f3fed0

// @f4 0x140f3ff20
namespace f4m_140f3ff20 {
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Container_140f3fed0 {
    uint64_t unk00;
    void* inner;
};

struct Inner_140f3fed0 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool FUN_140f3ff20(Container_140f3fed0* self, uint8_t value)
{
    Inner_140f3fed0* inner = static_cast<Inner_140f3fed0*>(self->inner);
    uint32_t newSize = inner->size + 1;
    if (newSize > inner->capacity) {
        FUN_140d0a110(inner, newSize);
    }
    inner->data[inner->size] = value;
    inner->size = newSize;
    return true;
}
}   // namespace f4m_140f3ff20

// @f4 0x140f3ff70
namespace f4m_140f3ff70 {
// src: reasoned name. Appends a byte to a dynamically sized buffer.
void FUN_140d0a110(void* arr, uint32_t newCount);

struct Buffer
{
    uint8_t pad0[8];      // 0x00
    unsigned char* data;  // 0x08
    uint32_t capacity;    // 0x10
    uint32_t count;       // 0x14
};
struct Owner { uint8_t pad[8]; Buffer* buf; };

bool FUN_140f3ff70(Owner* self, unsigned char value)
{
    Buffer* b = self->buf;
    uint32_t n = b->count + 1;
    if (n > b->capacity)
        FUN_140d0a110(b, n);
    uint32_t pos = b->count;
    b->data[pos] = value;
    b->count = n;
    return true;
}
}   // namespace f4m_140f3ff70

// @f4 0x140f3ffc0
namespace f4m_140f3ffc0 {
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Container_140f3ffc0 {
    uint64_t unk00;
    void* inner;
};

struct Inner_140f3ffc0 {
    uint64_t unk00;
    uint16_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool FUN_140f3ffc0(Container_140f3ffc0* self, uint16_t value)
{
    Inner_140f3ffc0* inner = static_cast<Inner_140f3ffc0*>(self->inner);
    uint32_t newSize = inner->size + 2;
    if (newSize > inner->capacity) {
        FUN_140d0a110(inner, newSize);
    }
    uint32_t size = inner->size;
    uint16_t* data = inner->data;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(data) + size) = value;
    inner->size = newSize;
    return true;
}
}   // namespace f4m_140f3ffc0
