// src/f4staging/f4blk_1406e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1406eb000
namespace f4m_1406eb000 {
extern "C" void* FUN_140005480();
extern "C" void* FUN_140004370(void* a, void* b);

struct Obj_1406e5ff0 {
    uint64_t unk00;
    void* unk08;
};

extern "C" void FUN_1406eb000(Obj_1406e5ff0* self)
{
    void* p = self->unk08;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void* (*FnB8)(void*);
        void* r = reinterpret_cast<FnB8>(vtable[0x17])(p);
        void* a = FUN_140005480();
        void* b = FUN_140004370(a, r);
        if (b != nullptr) {
            void** vt = *reinterpret_cast<void***>(b);
            typedef void (*Fn10)(void*, void*);
            reinterpret_cast<Fn10>(vt[2])(b, p);
        }
        self->unk08 = nullptr;
    } else {
        self->unk08 = nullptr;
    }
}
}   // namespace f4m_1406eb000

// @f4 0x1406eb080
namespace f4m_1406eb080 {
// addr: 0x1406eb080
// src: public symbol name, PC_PDB_2019 0x1406eb080 BGSProcedureOrbitExecState::SaveGame

class BSFixedString_1406eb080
{
public:
    const char* FUN_141b41fe0() const;   // QString
};

class BGSSaveGameBuffer_1406eb080
{
public:
    void FUN_140d09b30(const char* apString, unsigned int auiLength);   // SaveString

    template <class T>
    void Put(T aValue, unsigned int auiSize)
    {
        unsigned int uiNewOffset = uiOffset + auiSize;
        if (uiNewOffset > uiSize)
            FUN_140d0a110(uiNewOffset);
        *(T*)(pBuffer + uiOffset) = aValue;
        uiOffset = uiNewOffset;
    }

    void SaveData(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        if (auiSize == 1)
            Put(*(const unsigned char*)apData, auiSize);
        else
            FUN_140d09d10(apData, auiSize, auiType, auiMeta);
    }

    void FUN_140d09d10(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta);   // SaveDataEndian

protected:
    void FUN_140d0a110(unsigned int auiNewSize);   // ExpandBuffer

    void* pVtbl;
    char* pBuffer;
    unsigned int uiSize;
    unsigned int uiOffset;
};

class IAIWorldLocation_1406eb080
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22();
    virtual const BSFixedString_1406eb080& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveGameBuffer_1406eb080* apSaveGameBuffer) const;
};

class BGSProcedureOrbitExecState_1406eb080
{
public:
    virtual void FUN_1406eb080(BGSSaveGameBuffer_1406eb080* apSaveGameBuffer, void* __formal);

    const IAIWorldLocation_1406eb080* pTargetLocation;
    void* spPathingRequest;
    bool bInitInFlight;
    bool bHasPathingRequest;
};

// Writes the in-flight flag, the target location (if any) and the pathing request flag.
void BGSProcedureOrbitExecState_1406eb080::FUN_1406eb080(BGSSaveGameBuffer_1406eb080* apSaveGameBuffer, void* __formal)
{
    apSaveGameBuffer->Put(bInitInFlight, sizeof(bool));
    bool bhasTargetLocation = pTargetLocation != 0;
    apSaveGameBuffer->SaveData(&bhasTargetLocation, sizeof(bool), 2, 0);
    if (bhasTargetLocation) {
        apSaveGameBuffer->FUN_140d09b30(pTargetLocation->GetSaveTypeName().FUN_141b41fe0(), 0);
        pTargetLocation->SaveGame(apSaveGameBuffer);
    }
    bHasPathingRequest = spPathingRequest != 0;
    apSaveGameBuffer->Put(bHasPathingRequest, sizeof(bool));
}
}   // namespace f4m_1406eb080

// @f4 0x1406eb180
namespace f4m_1406eb180 {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void FUN_141b41ca0();       // constructor (empty string)
    void FUN_141b41e60();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void FUN_140d06d40(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class CustomActorPackageData;

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    void reset()
    {
        T* pointer = m_pointer;
        if (pointer) {
            m_pointer = 0;
            if (_InterlockedDecrement(&pointer->m_refCount) == 0)
                delete pointer;
        }
    }

    T* m_pointer;
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

// src: PC_PDB_2019 (BGSProcedureOrbitExecState)
class BGSProcedureOrbitExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pTargetLocation;            // 08
    BSTSmartPointer<BSPathingRequest> spPathRequest;    // 10
    bool bInitInFlight;                                 // 18
    bool bHasPathingRequest;                            // 19
};

// src: PC_PDB_2019 0x1406eb180
void BGSProcedureOrbitExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    apLoadGameBuffer->LoadDataEndian(&bInitInFlight, sizeof(bInitInFlight), sizeof(bInitInFlight));
    bool bhasTargetLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasTargetLocation, sizeof(bhasTargetLocation), sizeof(bhasTargetLocation));
    if (bhasTargetLocation) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pTargetLocation = location;
        string.FUN_141b41e60();
    }
    apLoadGameBuffer->LoadDataEndian(&bHasPathingRequest, sizeof(bHasPathingRequest), sizeof(bHasPathingRequest));
    spPathRequest.reset();
}
}   // namespace f4m_1406eb180

// @f4 0x1406eb3b0
namespace f4m_1406eb3b0 {
// src: reasoned (a reference-counted object, deleting destructor in slot 0)
struct Object_1406eb3b0
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

// src: reasoned (the actor; slot 140 returns its current package data)
class Actor_1406eb3b0
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void* GetPackageData(); // slot 140
};

bool FUN_140d71a40(Actor_1406eb3b0* actor);
void FUN_140dac770(Actor_1406eb3b0* actor, int32_t mode);

// src: RTTI
class BGSProcedureOrbitExecState
{
public:
    void FUN_1406eb3b0(Actor_1406eb3b0** actor);

    uint8_t           unk00[0x10];
    Object_1406eb3b0* target; // 0x10
    bool              active; // 0x18
};

// Virtual slot 1: ends the orbit for a ready actor: resets it (mode 2) and drops the target.
void BGSProcedureOrbitExecState::FUN_1406eb3b0(Actor_1406eb3b0** actorRef)
{
    Actor_1406eb3b0* actor = *actorRef;
    if (FUN_140d71a40(actor) && active && actor->GetPackageData())
    {
        active = false;
        FUN_140dac770(actor, 2);
        Object_1406eb3b0* old = target;
        if (old)
        {
            target = NULL;
            if (_InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
    }
}
}   // namespace f4m_1406eb3b0

// @f4 0x1406eb440
namespace f4m_1406eb440 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406eb440(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406eb440

// @f4 0x1406eb470
namespace f4m_1406eb470 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406eb470(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406eb470

// @f4 0x1406eb4a0
namespace f4m_1406eb4a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406eb4a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406eb4a0

// @f4 0x1406eb520
namespace f4m_1406eb520 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406eb520(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406eb520

// @f4 0x1406eb5d0
namespace f4m_1406eb5d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406eb5d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406eb5d0

// @f4 0x1406eb5f0
namespace f4m_1406eb5f0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406eb5f0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406eb5f0

// @f4 0x1406eb640
namespace f4m_1406eb640 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1406eb640 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1406eb640 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1406eb640* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1406eb640* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1406eb640(void* context, Entry1406eb640** item)
{
    EntryManager1406eb640* manager = DAT_1438ccfd0;
    Entry1406eb640* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1406eb640

// @f4 0x1406eb690
namespace f4m_1406eb690 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406eb690(ManagedObject* const& object)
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
}   // namespace f4m_1406eb690

// @f4 0x1406eb710
namespace f4m_1406eb710 {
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
int FUN_1406eb710(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406eb710

// @f4 0x1406eb750
namespace f4m_1406eb750 {
void FUN_1400115b0(void* apArg1);

int FUN_1406eb750(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406eb750

// @f4 0x1406eb790
namespace f4m_1406eb790 {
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
int FUN_1406eb790(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406eb790

// @f4 0x1406eb800
namespace f4m_1406eb800 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_1406eb800(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_1406eb800

// @f4 0x1406eb840
namespace f4m_1406eb840 {
class BGSProcedureOrbit;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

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
    bool FUN_140012820(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140012080();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureOrbit, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        FUN_140012080()->creators.FUN_140012820(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureOrbit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureOrbit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406eb840

// @f4 0x1406eb890
namespace f4m_1406eb890 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf7578;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406eb890(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf7578;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406eb890

// @f4 0x1406eb8e0
namespace f4m_1406eb8e0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureOrbitParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406eb8e0 {
    ParamArray_1406eb8e0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406eb8e0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406eb8e0 {
    ParamList_1406eb8e0() { flag = false; }

    ParamArray_1406eb8e0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406eb8e0  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406eb8e0

// @f4 0x1406eb970
namespace f4m_1406eb970 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureOrbit)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureOrbit : public BGSProcedureBase
{
public:
    BGSProcedureOrbit();
};

BGSProcedureOrbit::BGSProcedureOrbit()
{
}
}   // namespace f4m_1406eb970

// @f4 0x1406eba60
namespace f4m_1406eba60 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406eba60(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406eba60

// @f4 0x1406ebab0
namespace f4m_1406ebab0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406ebab0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406ebab0

// @f4 0x1406ebb00
namespace f4m_1406ebb00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406ebb00(void* apArg1, int apArg2)
{
    FUN_140010cf0(apArg1, apArg2);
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
}   // namespace f4m_1406ebb00

// @f4 0x1406ebb60
namespace f4m_1406ebb60 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406ebb60(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406ebb60

// @f4 0x1406ebbb0
namespace f4m_1406ebbb0 {
class IProcedure;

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
//   BSTDerivedCreator<BGSProcedureOrbit, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureOrbit_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406ebbb0

// @f4 0x1406ebc00
namespace f4m_1406ebc00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureOrbit, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureOrbit
{
public:
	virtual ~BGSProcedureOrbit() { FUN_140010cf0(this); }

	void* FUN_1406ebc00(unsigned int flags);
};

void* BGSProcedureOrbit::FUN_1406ebc00(unsigned int flags)
{
	this->BGSProcedureOrbit::~BGSProcedureOrbit();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406ebc00

// @f4 0x1406ebc60
namespace f4m_1406ebc60 {
struct OrbitTarget;
struct SharedOrbitData;
typedef void (*DeleteOrbitData)(SharedOrbitData*, uint32_t);

struct SharedOrbitDispatch
{
    DeleteOrbitData destroy;
};

struct SharedOrbitData
{
    const SharedOrbitDispatch* dispatchTable;
    volatile long references;
};

struct OrbitExecutionState
{
    const void* dispatchTable;
    OrbitTarget* target;
    SharedOrbitData* sharedData;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142cf74d8[];
extern const void* const DAT_142c49808[];
void FUN_1406eb000(OrbitExecutionState* state);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

OrbitExecutionState* FUN_1406ebc60(OrbitExecutionState* state, uint32_t flags)
{
    state->dispatchTable = DAT_142cf74d8;
    FUN_1406eb000(state);
    SharedOrbitData* shared = state->sharedData;
    if (shared && !_InterlockedDecrement(&shared->references))
        shared->dispatchTable->destroy(shared, 1);

    state->dispatchTable = DAT_142c49808;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, state, false);
    }
    return state;
}
}   // namespace f4m_1406ebc60

// @f4 0x1406ebda0
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406ebda0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406ebda0(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406ebda0
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406ebdc0
namespace f4m_1406ebdc0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373fae0[];

uint8_t FUN_1406ebdc0(const void*, uint32_t index)
{
    return DAT_14373fae0[index].type;
}
}   // namespace f4m_1406ebdc0

// @f4 0x1406ebde0
namespace f4m_1406ebde0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373fae0[];

const char* FUN_1406ebde0(const void*, uint32_t index)
{
    return DAT_14373fae0[index].name;
}
}   // namespace f4m_1406ebde0

// @f4 0x1406ebe00
namespace f4m_1406ebe00 {
extern "C" {
    extern void* DAT_14373fae8[];
}

extern "C" void* FUN_1406ebe00(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373fae8[index];
}
}   // namespace f4m_1406ebe00

// @f4 0x1406ebe20
namespace f4m_1406ebe20 {
// FUN_1406ebe20: calls virtual function 1 of the object in entry a_index of the table DAT_14373fae8.
// src: reasoned (name unknown)
class Inner_1406ebe20 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406ebe20 {
    Inner_1406ebe20* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406ebe20 DAT_14373fae8[];

struct Object_1406ebe20 {
    uint64_t unk00;  // 00

    void FUN_1406ebe20(uint32_t a_index);
};

void Object_1406ebe20::FUN_1406ebe20(uint32_t a_index)
{
    DAT_14373fae8[a_index].object->Unk01();
}
}   // namespace f4m_1406ebe20

// @f4 0x1406ebe40
namespace f4m_1406ebe40 {
class BSFixedString;
extern BSFixedString DAT_145a031b0;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureOrbitParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes> {
public:
    virtual const BSFixedString& FUN_1406ebe40() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureOrbitParamTypes>::FUN_1406ebe40() const
{
    return DAT_145a031b0;
}
}   // namespace f4m_1406ebe40

// @f4 0x1406ebe50
namespace f4m_1406ebe50 {
class BSFixedString;
extern BSFixedString DAT_145a031b8;

class BGSProcedureOrbitExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureOrbitExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406ebe50() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureOrbitExecState, IProcedureTreeExecState>::FUN_1406ebe50() const
{
    return DAT_145a031b8;
}
}   // namespace f4m_1406ebe50

// @f4 0x1406ebe60
namespace f4m_1406ebe60 {
// Returns the address of the static data object bound at this address.
extern "C" const char DAT_145a031b0;

const char* FUN_1406ebe60()
{
    return &DAT_145a031b0;
}
}   // namespace f4m_1406ebe60

// @f4 0x1406ebe70
namespace f4m_1406ebe70 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1406ebe70(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_1406ebe70

// @f4 0x1406ebe90
namespace f4m_1406ebe90 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406ebe90(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406ebe90

// @f4 0x1406ebeb0
namespace f4m_1406ebeb0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406ebeb0(void **item);
};

bool HolderStub::FUN_1406ebeb0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406ebeb0

// @f4 0x1406ebef0
namespace f4m_1406ebef0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406ebef0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406ebef0

// @f4 0x1406ebf00
namespace f4m_1406ebf00 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406ebf00(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406ebf00

// @f4 0x1406ebf50
namespace f4m_1406ebf50 {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool FUN_1406ebf50(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406ebf50

// @f4 0x1406ebfb0
namespace f4m_1406ebfb0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406ebfb0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406ebfb0

// @f4 0x1406ebfe0
namespace f4m_1406ebfe0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406ebfe0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406ebfe0
