// src/f4staging/f4blk_1409c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x1409c6010
namespace f4m_1409c6010 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    unsigned char m14; // +0x14
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void* vf13(unsigned int);
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* FUN_14000ac90(void*, void*);
void* FUN_1400997c0(void*, void*);
void* FUN_1400998b0(void*, void*);

void FUN_1409c6010(Object* apArg1, Object2* apArg2)
{
    Object3* tmp;
    int tmp2;
    tmp = 0;
    FUN_14000ac90(&apArg1->m14, &tmp);
    void* value12 = tmp;
    if (tmp != 0)
    {
        Object4* value7;
        if (apArg2->m0 != 0)
        {
            void* value2 = tmp;
            FUN_1400997c0(tmp->m100, apArg2);
            value7 = (Object4*)value2;
        }
        else
        {
            tmp2 = apArg1->m10;
            void* value4 = tmp;
            FUN_1400998b0(tmp->m100, &tmp2);
            value7 = (Object4*)value4;
        }
        value7->vf13(0x80000000);
        Object5* sub = (Object5*)&value7->m20;
        long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value12 = value7;
    }
}
}   // namespace f4m_1409c6010

// @f4 0x1409c6510
namespace f4m_1409c6510 {
struct PassengerInteraction;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct PassengerInteraction
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x20];
    volatile uint8_t m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
    ~Object6() {}
};


extern void* DAT_1459d6fd0;
void* FUN_140023740(void*, void*);
void* FUN_140d73a00(void*);
Object2* FUN_140dadbf0(void*);
unsigned char FUN_140f1c960(void*, void*);
void* FUN_140f28c40(void*);
void* FUN_141d9b6c0(void*, unsigned char);

__forceinline void Help_1(Object6*& sub2)
{
    sub2->vf1();
}

static __forceinline void Help_2(Object6*& sub2, unsigned __int64 value16)
{
    long result10 = _InterlockedDecrement((long*)&sub2->m8);
    if (((result10) & 0x3ff) == 0)
    {
        Help_1(sub2);
    }
    value16 = result10;
}

void FUN_1409c6510(PassengerInteraction* apThis)
{
    union { Object3* tmp2; unsigned char pad_1[4]; };
    
    void* tmp;
    
    tmp = 0;
    FUN_140023740(&apThis->m10, &tmp);
    tmp2 = 0;
    
    void* value17 = tmp;
    unsigned __int64 value16 = (unsigned __int64)apThis;
    if (tmp != 0)
    {
        void* value2 = tmp;
        unsigned char result2 = FUN_140f1c960(apThis, &tmp2);
        if (0 != result2)
        {
            void* result3 = FUN_140d73a00(value2);
            if (result3 != 0)
            {
                FUN_141d9b6c0(result3, 1);
            }
            if ((void*)value2 != (void*)DAT_1459d6fd0)
            {
                if (((Object2*)FUN_140dadbf0(value2))->m0 != 0)
                {
                    Object2* result6 = (Object2*)FUN_140dadbf0(value2);
                    FUN_140f28c40((&result6->m0)[0]);
                }
            }
        }
        Object5* __restrict value12 = (Object5*)value2;
        if (tmp2 != 0)
        {
            Object4* sub = (Object4*)&tmp2->m20;
            long result8 = _InterlockedDecrement((long*)&sub->m8);
            if (0 == ((result8) & 0x3ff))
            {
                sub->vf1();
            }
            value12 = (Object5*)tmp;
        }
        Object6* sub2 = (Object6*)&value12->m20;
        Help_2(sub2, value16);
        value17 = value12;
    }
}
}   // namespace f4m_1409c6510

// @f4 0x1409c6760
namespace f4m_1409c6760 {
class VisitedItem;

void FUN_140011500(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_1409c6760(VisitedItem* const& item)
{
    FUN_140011500(item);
    return 1;
}
}   // namespace f4m_1409c6760

// @f4 0x1409c6790
namespace f4m_1409c6790 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_1409c6790(VisitedItem* const& item)
{
    FUN_1400115b0(item);
    return 1;
}
}   // namespace f4m_1409c6790

// @f4 0x1409c67c0
namespace f4m_1409c67c0 {
class HandleManager;
class TESObjectCELL;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    void* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: RTTI (MagicTarget, the base sub-object of Actor at 110)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
};

// src: RTTI (ActorState, the base sub-object of Actor at 128; its IMovementState base is folded in)
class ActorState
{
public:
    virtual ~ActorState();      // 00

    uint32_t uiFlags08;         // 08
    uint32_t uiFlags0C;         // 0c
};

// src: PC_PDB_2019 (Actor: its base sub-objects; none of its own members is used here)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (RefrInteraction, held by BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>)
// src: reasoned name (the members: the reference count, then the actor handle at 10 that this callback looks up)
class RefrInteraction
{
public:
    virtual ~RefrInteraction();             // 00

    // src: reasoned name (the handle of the actor taking part in the interaction)
    BSPointerHandle<Actor> GetActorHandle() const { return hActor; }

    uint32_t uiRefCount;                    // 08
    uint32_t unk0C;                         // 0c
    BSPointerHandle<Actor> hActor;          // 10
};

// src: PC_PDB_2019 (BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>: the pointer only)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;               // 00
};

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/PassengerInteraction.cpp: one flag captured by reference)
struct lambda_dbc67aaad4fa36487a8649231cc60bc6
{
    bool& bFound;

    BSContainer::ForEachResult operator()(const BSTSmartPointer<RefrInteraction>& arspInteraction) const;
};

// src: PC_PDB_2019 0x1409c67c0
BSContainer::ForEachResult lambda_dbc67aaad4fa36487a8649231cc60bc6::operator()(
    const BSTSmartPointer<RefrInteraction>& arspInteraction) const
{
    // Look up the actor of this interaction; the reference is dropped at the end.
    // Q14: the lookup goes through an inline helper that returns the pointer; filling a plain pointer here and
    // handing it to the holder zeroes the pointer before the handle is read instead of after.
    BSScopedHandleRef<Actor> spactor(LookupActorByHandle(arspInteraction->GetActorHandle()));
    // Once one actor has flag 0x40000 of its actor state set, the flag stays set.
    if (spactor)
        bFound = bFound || (spactor->uiFlags0C & 0x40000) != 0;
    // Go on with the next interaction.
    return BSContainer::kContinue;
}
}   // namespace f4m_1409c67c0

// @f4 0x1409c6930
namespace f4m_1409c6930 {
extern void* DAT_145ac64f0;  // the target

void FUN_140d589f0(void* target, void* first, void* second, bool flag1, bool flag2);  // the call

// src: reasoned name (the first parameter is the unused owner). Forwards both arguments to 0x140d589f0 on the
// global target with true and false.
void FUN_1409c6930(void* owner, void* first, void* second)
{
    FUN_140d589f0(DAT_145ac64f0, first, second, true, false);
}
}   // namespace f4m_1409c6930

// @f4 0x1409c6960
namespace f4m_1409c6960 {
class EventSource;
class EventSink;
class EventManager;

extern EventManager* DAT_145ac64f0;  // the manager singleton

void FUN_140d589f0(EventManager* manager, EventSource* source, EventSink* sink, bool add, bool flag);

// src: reasoned name. Registers the sink for the source with the manager (add = true, flag = false).
void FUN_1409c6960(EventSource* source, EventSink* sink)
{
    FUN_140d589f0(DAT_145ac64f0, source, sink, true, false);
}
}   // namespace f4m_1409c6960

// @f4 0x1409c69c0
namespace f4m_1409c69c0 {
// addr: 0x1409c69c0
// src: reasoned from PC_PDB_2019 0x1409c69c0
// PassengerInteraction lambda operator()

struct TESForm_1409c69c0
{
    char pad00[0x1A];
    unsigned char formType;
};

extern "C" TESForm_1409c69c0* FUN_140152d40(const void* editorID);

struct NamedObject_1409c69c0
{
    char pad00[0x10];
    void* editorID;
};

struct SmartPtr_1409c69c0
{
    NamedObject_1409c69c0* ptr;

    operator bool() const { return ptr != 0; }
    NamedObject_1409c69c0* operator->() const { return ptr; }
};

struct Finder_1409c69c0
{
    TESForm_1409c69c0** form;
};

extern "C" void FUN_1409c7760(void* list, Finder_1409c69c0* finder);

struct Lambda_1409c69c0
{
    TESForm_1409c69c0** form;
    void* list;

    unsigned int FUN_1409c69c0(const SmartPtr_1409c69c0& arspParent) const;
};

static inline TESForm_1409c69c0* CastKeyword_1409c69c0(TESForm_1409c69c0* form)
{
    if (!form)
        return 0;
    return form->formType == 4 ? form : 0;
}

unsigned int Lambda_1409c69c0::FUN_1409c69c0(const SmartPtr_1409c69c0& arspParent) const
{
    unsigned int result = 1;
    TESForm_1409c69c0* found = 0;
    if (arspParent)
        found = FUN_140152d40(&arspParent->editorID);
    *form = CastKeyword_1409c69c0(found);
    if (*form)
    {
        Finder_1409c69c0 finder;
        finder.form = form;
        FUN_1409c7760(list, &finder);
        if (*form)
            result = 0;
    }
    return result;
}
}   // namespace f4m_1409c69c0

// @f4 0x1409c6ab0
namespace f4m_1409c6ab0 {
// addr: 0x1409c6ab0
// src: reasoned from PC_PDB_2019 0x1409c6ab0
// PassengerInteraction lambda operator()

struct TESForm_1409c6ab0
{
    char pad00[0x1A];
    unsigned char formType;
};

extern "C" TESForm_1409c6ab0* FUN_140152d40(const void* editorID);

struct KeywordForm_1409c6ab0
{
    virtual ~KeywordForm_1409c6ab0();
    virtual bool HasKeyword(const TESForm_1409c6ab0* keyword, const void* instanceData) const;
};

struct Owner_1409c6ab0
{
    char pad00[0x50];
    KeywordForm_1409c6ab0 keywords;
};

struct NamedObject_1409c6ab0
{
    char pad00[0x10];
    void* editorID;
};

struct SmartPtr_1409c6ab0
{
    NamedObject_1409c6ab0* ptr;

    NamedObject_1409c6ab0* operator->() const { return ptr; }
};

struct Lambda_1409c6ab0
{
    Owner_1409c6ab0* owner;
    TESForm_1409c6ab0** form;

    unsigned int FUN_1409c6ab0(const SmartPtr_1409c6ab0& arspParent) const;
};

unsigned int Lambda_1409c6ab0::FUN_1409c6ab0(const SmartPtr_1409c6ab0& arspParent) const
{
    unsigned int result = 1;
    TESForm_1409c6ab0* found = FUN_140152d40(&arspParent->editorID);
    if (found && found->formType == 4 && owner->keywords.HasKeyword(found, 0))
    {
        *form = found;
        result = 0;
    }
    return result;
}
}   // namespace f4m_1409c6ab0

// @f4 0x1409c6b80
namespace f4m_1409c6b80 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409c6b80(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409c6b80

// @f4 0x1409c6c00
namespace f4m_1409c6c00 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409c6c00(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409c6c00

// @f4 0x1409c6c90
namespace f4m_1409c6c90 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1409c6c90(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1409c6c90

// @f4 0x1409c6cb0
namespace f4m_1409c6cb0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409c6cb0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409c6cb0

// @f4 0x1409c6d00
namespace f4m_1409c6d00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409c6d00(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409c6d00

// @f4 0x1409c6d50
namespace f4m_1409c6d50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409c6d50(ManagedObject* const& object)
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
}   // namespace f4m_1409c6d50

// @f4 0x1409c6df0
namespace f4m_1409c6df0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1409c6df0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1409c6df0

// @f4 0x1409c6e30
namespace f4m_1409c6e30 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t FUN_1409c6e30(VisitedItem* const* const& holder)
{
    FUN_1400115b0(*holder);
    return 1;
}
}   // namespace f4m_1409c6e30

// @f4 0x1409c6e60
namespace f4m_1409c6e60 {
// src: reasoned (a reference-counted object: deleting destructor in slot 0, kind in slot 3, owner at 0x20)
struct Object_1409c6e60
{
    virtual void    DeleteThis(uint32_t free); // slot 0
    virtual void    Unk01();
    virtual void    Unk02();
    virtual int32_t GetKind();                  // slot 3

    volatile long refCount; // 0x08
    uint8_t       unk0C[0x14];
    void*         owner;    // 0x20
};

// src: reasoned (a visitor clearing a watched owner)
struct Visitor_1409c6e60
{
    int32_t FUN_1409c6e60(Object_1409c6e60** object);

    void*** watched; // 0x00
};

// Clears the watched owner when a kind-1 object belongs to it; continues while the owner is still set. Releases
// the object reference it was given.
int32_t Visitor_1409c6e60::FUN_1409c6e60(Object_1409c6e60** object)
{
    int32_t result = 1;
    if (*object && (*object)->GetKind() == 1 && *object)
    {
        void*** w = watched;
        void** slot = *w;
        if ((*object)->owner == *slot)
            *slot = NULL;
        result = **w != NULL;
    }
    Object_1409c6e60* held = *object;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        held->DeleteThis(1);
    return result;
}
}   // namespace f4m_1409c6e60

// @f4 0x1409c6f00
namespace f4m_1409c6f00 {
struct Obj {
    long refCount;
    virtual void Destroy(int flag);
    virtual void v1();
    virtual void v2();
    virtual int GetState();
};

struct Inner {
    void** key;
    uint8_t* flag;
};

struct Context {
    Inner* inner;
};

struct Param {
    Obj* ptr;
};

int FUN_1409c6f00(Context* ctx, Param* p)
{
    int result = 1;
    if (p->ptr) {
        if (p->ptr->GetState() == result) {
            Obj* o = p->ptr;
            if (o) {
                Inner* in = ctx->inner;
                if (*(void**)((uint8_t*)o + 0x20) == *in->key) {
                    *in->flag = 0;
                }
                result = (*in->flag != 0) ? 1 : 0;
            }
        }
    }
    Obj* r = p->ptr;
    if (r) {
        if (_InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
    return result;
}
}   // namespace f4m_1409c6f00

// @f4 0x1409c6fb0
namespace f4m_1409c6fb0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1409c6fb0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1409c6fb0
