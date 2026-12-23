// src/f4staging/f4blk_140f30000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x140f39020
namespace f4m_140f39020 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f39020(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f39020

// @f4 0x140f39040
namespace f4m_140f39040 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f39040(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f39040

// @f4 0x140f39090
namespace f4m_140f39090 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f39090 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f39090 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f39090* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140f39090* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f39090(void* context, Entry140f39090** item)
{
    EntryManager140f39090* manager = DAT_1438ccfd0;
    Entry140f39090* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f39090

// @f4 0x140f390e0
namespace f4m_140f390e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f390e0(ManagedObject* const& object)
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
}   // namespace f4m_140f390e0

// @f4 0x140f39140
namespace f4m_140f39140 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentPlayerControlsActionTrigger;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent > {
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
class AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_140f39140

// @f4 0x140f39190
namespace f4m_140f39190 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentPlayerControlsActionTrigger;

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
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_140f39190

// @f4 0x140f391e0
namespace f4m_140f391e0 {
class BSFixedString;
class MovementAgent;
class MovementHandlerAgentPlayerControlsActionTrigger;
template <class Derived, class Base>
struct BSTDerivedCreator;

// Keeps the factories of one object family by id.  src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager {
public:
    typedef Key KeyType;
    typedef Base BaseType;

    // The id-to-factory table.
    struct Table {
        void FUN_140282840(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* FUN_140282470();

    void* unk00;
    Table factories;
};

// A factory that adds itself to its manager when it is built.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const typename Manager::KeyType& key)
    {
        void* self = this;
        Manager::FUN_140282470()->factories.FUN_140282840(key, self);
    }

    virtual typename Manager::BaseType* Create() = 0;
};

void FUN_1424e6dc0(bool flag, const BSFixedString& name);

// The self-registering factory of one movement agent type.  src: RTTI
template <class Type>
class AutoRegisterMovementAgentCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Type, MovementAgent>,
                                 BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> > {
public:
    AutoRegisterMovementAgentCreator(const BSFixedString& name, bool flag);

    virtual MovementAgent* Create();
};

// Registers the factory under its name, then reports the name and flag to the movement system.
// src: RTTI (the two vtables this constructor installs)
template <class Type>
AutoRegisterMovementAgentCreator<Type>::AutoRegisterMovementAgentCreator(const BSFixedString& name, bool flag)
    : AutoRegisterFactory<BSTDerivedCreator<Type, MovementAgent>,
                          BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> >(name)
{
    FUN_1424e6dc0(flag, name);
}

template AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>::
    AutoRegisterMovementAgentCreator(const BSFixedString& name, bool flag);
}   // namespace f4m_140f391e0

// @f4 0x140f392b0
namespace f4m_140f392b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentPlayerControlsActionTrigger;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f392b0

// @f4 0x140f39300
namespace f4m_140f39300 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentPlayerControlsActionTrigger;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f39300

// @f4 0x140f39350
namespace f4m_140f39350 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentPlayerControlsActionTrigger;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger> : public AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f39350

// @f4 0x140f393a0
namespace f4m_140f393a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentPlayerControlsActionTrigger;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f393a0

// @f4 0x140f393f0
namespace f4m_140f393f0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// MovementHandlerAgentPlayerControlsActionTrigger (src: RTTI)
struct MovementHandlerAgentPlayerControlsActionTrigger {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// src: RTTI vtable ??_7MovementHandlerAgentPlayerControlsActionTrigger@@6B@
extern const void* const DAT_142d47d68[];
// src: RTTI vtable ??_7MovementHandlerAgentPlayerControlsActionTrigger@@6BIMovementHandlerAgent@@@
extern const void* const DAT_142d47de0[];
void FUN_1424e84c0(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementHandlerAgentPlayerControlsActionTrigger vtable)
MovementHandlerAgentPlayerControlsActionTrigger* MovementHandlerAgentPlayerControlsActionTrigger_ScalarDeletingDestructor(MovementHandlerAgentPlayerControlsActionTrigger* object, uint32_t flags)
{
    object->vtable = DAT_142d47d68;
    object->vtableIMovementHandlerAgent = DAT_142d47de0;
    FUN_1424e84c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140f393f0

// @f4 0x140f39460
namespace f4m_140f39460 {
// BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>::Create: allocates the
// 0x28-byte agent from the engine heap, runs the MovementHandlerAgent base constructor, installs the derived
// primary and secondary vtables, then zeroes the agent's own trailing field.
// src: reasoned name unknown; kept as the placeholder.

extern uint8_t DAT_1438cc980[];   // the engine heap
extern int32_t DAT_1438cce00;     // its initialisation state (2 = ready)

void FUN_141b0f450(void* heap, int32_t* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
void FUN_1424e8480(void* agent) throw();   // MovementHandlerAgent base constructor

extern const uint8_t DAT_142d47d68[];   // MovementHandlerAgentPlayerControlsActionTrigger primary vtable
extern const uint8_t DAT_142d47de0[];   // its secondary vtable

// The MovementHandlerAgent part with the derived vtables installed.
struct AgentBase140f39460 {
    AgentBase140f39460()
    {
        FUN_1424e8480(this);
        vtable = DAT_142d47d68;
        vtable18 = DAT_142d47de0;
    }

    const void* vtable;     // 00
    uint8_t unk08[0x10];    // 08
    const void* vtable18;   // 18
};

// Zero-initialised 32-bit field owned by the derived agent.
struct Field140f39460 {
    Field140f39460() : value(0) {}

    uint32_t value;
};

struct Agent140f39460 : public AgentBase140f39460 {
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
    }

    Field140f39460 unk20;   // 20
};

struct Creator140f39460 {
    Agent140f39460* FUN_140f39460();
};

Agent140f39460* Creator140f39460::FUN_140f39460()
{
    return new Agent140f39460;
}
}   // namespace f4m_140f39460

// @f4 0x140f394e0
namespace f4m_140f394e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementHandlerAgentPlayerControlsActionTrigger;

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

// src: RTTI (slot 2 of BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>* creator, MovementAgent* object)
{
    delete object;
}
}   // namespace f4m_140f394e0

// @f4 0x140f39500
namespace f4m_140f39500 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140f39500(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140f39500

// @f4 0x140f39520
namespace f4m_140f39520 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140f39520(void **item);
};

bool HolderStub::FUN_140f39520(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140f39520

// @f4 0x140f39560
namespace f4m_140f39560 {
struct Pair140f39560 { int value; };

Pair140f39560* FUN_140f39560(Pair140f39560* self, Pair140f39560* other)
{
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f39560

// @f4 0x140f39570
namespace f4m_140f39570 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f39570(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f39570

// @f4 0x140f395c0
namespace f4m_140f395c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f395c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f395c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f395c0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140f395c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f395c0(void* context, Entry140f395c0** item)
{
    EntryManager140f395c0* manager = DAT_1458cd0a0;
    Entry140f395c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f395c0

// @f4 0x140f39610
namespace f4m_140f39610 {
extern "C" void FUN_1424e8480(void* self);
extern "C" void* DAT_142d47ff8;
extern "C" void* DAT_142d48070;
extern "C" void* DAT_142d48098;

struct MovementHandlerAgentSprintActionTrigger_140f39610 {
    void* vtable0;
    uint64_t unk08;
    uint64_t unk10;
    void* vtable18;
    void* vtable20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint16_t unk3c;
    uint16_t unk3e;
};

extern "C" MovementHandlerAgentSprintActionTrigger_140f39610* FUN_140f39610(MovementHandlerAgentSprintActionTrigger_140f39610* self)
{
    FUN_1424e8480(self);
    self->vtable0 = &DAT_142d47ff8;
    self->vtable18 = &DAT_142d48070;
    self->vtable20 = &DAT_142d48098;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk3c = 0;
    return self;
}
}   // namespace f4m_140f39610

// @f4 0x140f39660
namespace f4m_140f39660 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	void** pVtable20;
};
extern void* DAT_142d47ff8[];
extern void* DAT_142d48070[];
extern void* DAT_142d47fc8[];
void FUN_1424ef0d0(void* apThis);
void FUN_1424e84c0(Object* apThis);

void FUN_140f39660(Object* apThis)
{
	apThis->pVtable = DAT_142d47ff8;
	apThis->pVtable18 = DAT_142d48070;
	apThis->pVtable20 = DAT_142d47fc8;
	FUN_1424ef0d0(&apThis->pVtable20);
	FUN_1424e84c0(apThis);
}
}   // namespace f4m_140f39660

// @f4 0x140f396b0
namespace f4m_140f396b0 {
extern int DAT_145ad3a98;
extern unsigned char DAT_145ad3a90[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be53b0();

void* FUN_140f396b0()
{
    if ((DAT_145ad3a98 & 1) == 0)
    {
        DAT_145ad3a98 = DAT_145ad3a98 | 1;
        FUN_141b41d40(DAT_145ad3a90, "Sprint Action Trigger");
        FUN_142936bcc(FUN_142be53b0);
    }
    return DAT_145ad3a90;
}
}   // namespace f4m_140f396b0

// @f4 0x140f39710
namespace f4m_140f39710 {
extern int DAT_145ad3a98;
extern unsigned char DAT_145ad3a90[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be53b0();

void* FUN_140f39710()
{
    if ((DAT_145ad3a98 & 1) == 0)
    {
        DAT_145ad3a98 = DAT_145ad3a98 | 1;
        FUN_141b41d40(DAT_145ad3a90, "Sprint Action Trigger");
        FUN_142936bcc(FUN_142be53b0);
    }
    return DAT_145ad3a90;
}
}   // namespace f4m_140f39710

// @f4 0x140f39770
namespace f4m_140f39770 {
uint8_t FUN_140f39770()
{
    return 0x86;
}
}   // namespace f4m_140f39770

// @f4 0x140f39780
namespace f4m_140f39780 {
uint8_t FUN_140f39780()
{
    return 0x86;
}
}   // namespace f4m_140f39780

// @f4 0x140f39790
namespace f4m_140f39790 {
class IMovementControllerRegisterInterface;
class BSFixedString;

class IMovementControllerRegisterInterface
{
public:
    virtual void Unknown00();
    virtual void Register(BSFixedString* apName, void* apData);
};

struct MovementSetSprinting
{
    uint8_t unk00[0x20];
    void* pData;       // +0x20
    uint8_t unk28[0x8];
    IMovementControllerRegisterInterface* pRegisterInterface; // +0x30
};

extern char DAT_145ad3030[];
extern uint32_t DAT_145ad3038;
extern char DAT_142d47948[];
extern void DAT_142be5170();

void FUN_141b41d40(BSFixedString* apString, const char* apText);
void FUN_142936bcc(void (*apFunction)());

// src: PC_PDB_2019 0x140f39790
void FUN_140f39790(MovementSetSprinting* self, IMovementControllerRegisterInterface* pRegisterInterface)
{
    self->pRegisterInterface = pRegisterInterface;
    void* outParam = &self->pData;
    uint32_t flags = DAT_145ad3038;
    if ((flags & 1) == 0)
    {
        DAT_145ad3038 = flags | 1;
        FUN_141b41d40((BSFixedString*)DAT_145ad3030, DAT_142d47948);
        FUN_142936bcc(DAT_142be5170);
    }
    self->pRegisterInterface->Register((BSFixedString*)DAT_145ad3030, outParam);
}
}   // namespace f4m_140f39790

// @f4 0x140f39800
namespace f4m_140f39800 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*);
};

extern int DAT_145ad3038;
extern unsigned char DAT_145ad3030[];
void* FUN_141b41d40(void*, const char*);
void* FUN_142936bcc(void (*)());
void FUN_142be5170();

void FUN_140f39800(Object* apArg1)
{
    if (apArg1->m30 != 0)
    {
        if ((DAT_145ad3038 & 1) == 0)
        {
            DAT_145ad3038 = DAT_145ad3038 | 1;
            FUN_141b41d40(DAT_145ad3030, "IMovementSetSprinting");
            FUN_142936bcc(FUN_142be5170);
        }
        apArg1->m30->vf4(DAT_145ad3030);
        apArg1->m30 = 0;
    }
}
}   // namespace f4m_140f39800

// @f4 0x140f39870
namespace f4m_140f39870 {
struct Source {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(uint32_t& result);
};

struct Destination {
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

void FUN_140f39870(Destination* object, Source* source)
{
    uint32_t result;
    source->unknown020(result);
    object->unknown038 = result;
}
}   // namespace f4m_140f39870

// @f4 0x140f398a0
namespace f4m_140f398a0 {
struct Object;
class Type1_10;
struct Result1;
struct Local8;
struct Result2;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	char pad18[0x10];
	unsigned int u28;
	unsigned int u2c;
};

class Type1_10
{

public:
	virtual void V0();
	virtual unsigned int V1();
};

struct Result1
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Local8
{
	char pad00[0x8];
};

struct Result2
{
	unsigned int u0;
};

Result1* FUN_140152c90(unsigned int);
Result2* FUN_140d89690(Result1*, void*);

void FUN_140f398a0(Object* apThis)
{
	Local8 kLocal8;
	unsigned int r0 = apThis->p10->V1();
	unsigned int v0 = (unsigned int)r0;
	apThis->u28 = (unsigned int)r0;
	Result1* r1 = FUN_140152c90(v0);
	if (r1)
	{
	if (r1->u1a == 0x41)
	{
	Result2* r2 = FUN_140d89690(r1, &kLocal8);
	apThis->u2c = r2->u0;
	}
	}
}
}   // namespace f4m_140f398a0

// @f4 0x140f39da0
namespace f4m_140f39da0 {
class MovementHandlerAgentSprintActionTrigger;

// src: RTTI (slot 3 of MovementHandlerAgentSprintActionTrigger's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f39da0(MovementHandlerAgentSprintActionTrigger* object)
{
}
}   // namespace f4m_140f39da0

// @f4 0x140f39db0
namespace f4m_140f39db0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    unsigned char unk1c;
};
void FUN_140f39db0(UnknownRecord* record, unsigned char value)
{
    record->unk1c = value;
}
}   // namespace f4m_140f39db0

// @f4 0x140f39dc0
namespace f4m_140f39dc0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    unsigned char unk1c;
    unsigned char unk1d;
};
void FUN_140f39dc0(UnknownRecord* record, unsigned char value)
{
    record->unk1d = value;
}
}   // namespace f4m_140f39dc0

// @f4 0x140f39dd0
namespace f4m_140f39dd0 {
// FUN_140f39dd0: calls virtual function 31 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_140f39dd0 {
public:
    virtual void Unk00();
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
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();  // F8
};

struct Object_140f39dd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140f39dd0* inner;  // 10

    void FUN_140f39dd0();
};

void Object_140f39dd0::FUN_140f39dd0()
{
    inner->Unk1F();
}
}   // namespace f4m_140f39dd0

// @f4 0x140f39df0
namespace f4m_140f39df0 {
struct Self140f39df0 {
    void* f00;
    void* f08;
    void* f10;
    char f18;
    char f19;
    char f1a;
    char f1b;
    char f1c;
    char value;
};

// src: reasoned — tests a byte field for zero
bool FUN_140f39df0(Self140f39df0* self)
{
    return !self->value;
}
}   // namespace f4m_140f39df0

// @f4 0x140f39e00
namespace f4m_140f39e00 {
struct VTable_140f39e00 {
    uint64_t unk_field_1[4];
    void (*func20)(void* self, uint32_t value);
    uint64_t unk_field_2[5];
    void (*func50)(void* self, uint8_t value);
};

struct Obj_140f39e00 {
    uint64_t unk_field_3[7];
    uint32_t field38;
    uint8_t field3c;
    uint8_t field3d;
};

extern "C" void FUN_140f39e00(Obj_140f39e00* self, void* target)
{
    VTable_140f39e00* vtbl = *reinterpret_cast<VTable_140f39e00**>(target);
    vtbl->func20(target, self->field38);
    VTable_140f39e00* vtbl2 = *reinterpret_cast<VTable_140f39e00**>(target);
    vtbl2->func50(target, self->field3c);
    VTable_140f39e00* vtbl3 = *reinterpret_cast<VTable_140f39e00**>(target);
    vtbl3->func50(target, self->field3d);
}
}   // namespace f4m_140f39e00

// @f4 0x140f39e50
namespace f4m_140f39e50 {
// src: reasoned layout from this function: the load stream's virtual readers
class SprintLoadStream {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void ReadUInt32(uint32_t* value);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void ReadBool(bool* value);
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual uint32_t GetVersion();
};

// src: RTTI (.?AVMovementHandlerAgentSprintActionTrigger@@); fields from this function
struct SprintActionTriggerLoadView {
    uint8_t unk00[0x38];
    uint32_t unk38;   // 38
    bool unk3C;       // 3C
    bool unk3D;       // 3D
};

// src: RTTI (slot 12 of MovementHandlerAgentSprintActionTrigger's vtable); the function's name is not known. Reads
// the value at +0x38 and the flags at +0x3C and +0x3D; saves older than version 0x24 hold one more flag, skipped.
void FUN_140f39e50(SprintActionTriggerLoadView* agent, SprintLoadStream* stream)
{
    {
        uint32_t value;
        stream->ReadUInt32(&value);
        agent->unk38 = value;
        stream->ReadBool(&agent->unk3C);
        if (stream->GetVersion() < 0x24) {
            stream->ReadBool(reinterpret_cast<bool*>(&value));   // the old flag, read into the spent value and dropped
        }
    }
    stream->ReadBool(&agent->unk3D);
}
}   // namespace f4m_140f39e50

// @f4 0x140f39ec0
namespace f4m_140f39ec0 {
class MovementHandlerAgentSprintActionTrigger
{
public:
    void DoSprintAction(bool abSprint);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t hActor;
};

struct Provider_140f39ec0
{
    uint64_t unk00[0x3b];
    void* entries[2];
};

struct ResultShared_140f39ec0
{
    virtual void unk00() {}
    virtual void release() {}
    long refCount;
};

struct ResultObject_140f39ec0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ResultShared_140f39ec0 shared;
};

struct FixedString_140f39ec0
{
    void* data;
};

struct ActionData_140f39ec0
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    FixedString_140f39ec0 name1;
    FixedString_140f39ec0 name2;
    uint32_t unk38;
    uint32_t unk3c;
    __m128i unk40;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
};

extern void* DAT_142c4a2a8;
extern void* DAT_142c4a270;

Provider_140f39ec0* FUN_14006b2a0();
void FUN_140023740(uint32_t* inner, void** result);
bool FUN_140df76c0(ResultObject_140f39ec0* object);
void FUN_141b41ca0(FixedString_140f39ec0* str);
void FUN_141b41e60(FixedString_140f39ec0* str);
struct ActionInputData { float value; };
void FUN_14016a990(ActionData_140f39ec0* action, int kind, ResultObject_140f39ec0* object, void* selected, void* unused, ActionInputData input);
void FUN_140f1e880(ActionData_140f39ec0* action);
void FUN_14016a880(ActionData_140f39ec0* action);

// src: PC_PDB_2019 0x140f39ec0
void MovementHandlerAgentSprintActionTrigger::DoSprintAction(bool abSprint)
{
    Provider_140f39ec0* provider = FUN_14006b2a0();
    uint8_t flag = (uint8_t)abSprint;
    void* selected = provider->entries[flag ? -1 : 0];

    void* rawResult = 0;
    FUN_140023740(&hActor, &rawResult);
    ResultObject_140f39ec0* result = (ResultObject_140f39ec0*)rawResult;

    if (result != 0)
    {
        if (!abSprint || !FUN_140df76c0(result))
        {
            ActionInputData input = {0.0f};
            ActionData_140f39ec0 action;

            FUN_14016a990(&action, 2, result, selected, 0, input);
            FUN_141b41ca0(&action.name1);
            FUN_141b41ca0(&action.name2);

            action.unk38 = 0;
            action.unk40 = _mm_setzero_si128();
            action.unk50 = 0;
            action.unk58 = 0;
            action.vtable = &DAT_142c4a2a8;

            FUN_140f1e880(&action);

            action.vtable = &DAT_142c4a270;
            FUN_141b41e60(&action.name2);
            FUN_141b41e60(&action.name1);
            FUN_14016a880(&action);
        }

        ResultShared_140f39ec0* shared = &result->shared;
        if ((_InterlockedExchangeAdd(&shared->refCount, -1) - 1 & 0x3ff) == 0)
            shared->release();
    }
}
}   // namespace f4m_140f39ec0
