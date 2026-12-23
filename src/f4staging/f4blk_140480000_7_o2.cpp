// src/f4staging/f4blk_140480000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1404870c0
namespace f4m_1404870c0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1404870c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1404854e0(HashMap_1404870c0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140486ab0(HashMap_1404870c0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1404870c0(HashMap_1404870c0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1404854e0(map, map->entries, hash, key, value, &existed))
    {
        FUN_140486ab0(map);
    }
}
}   // namespace f4m_1404870c0

// @f4 0x140487150
namespace f4m_140487150 {
struct HashMap_140487150
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140485650(HashMap_140487150* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140486b80(HashMap_140487150* map);

void FUN_140487150(HashMap_140487150* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140485650(map, map->entries, keyHash, key, value, &result))
        FUN_140486b80(map);
}
}   // namespace f4m_140487150

// @f4 0x1404872b0
namespace f4m_1404872b0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404872b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404872b0

// @f4 0x140487300
namespace f4m_140487300 {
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

bool FUN_140487300(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140487300

// @f4 0x140487350
namespace f4m_140487350 {
struct HandleBase_140487350
{
    virtual ~HandleBase_140487350() throw();
    virtual void deleteThis() throw();
    long refs;                  // 0x08
    void release()
    {
        if (!(_InterlockedDecrement(&refs) & 0x3ff))
            deleteThis();
    }
};

class Named_140487350
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void* GetName();    // slot 4 (+0x20)
};

class Target_140487350
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual void Dummy70();
    virtual void Dummy71();
    virtual void Dummy72();
    virtual void Dummy73();
    virtual void Dummy74();
    virtual void Dummy75();
    virtual void Dummy76();
    virtual void Dummy77();
    virtual void Dummy78();
    virtual void Dummy79();
    virtual void Dummy80();
    virtual void Dummy81();
    virtual void Dummy82();
    virtual void Dummy83();
    virtual void Dummy84();
    virtual void Dummy85();
    virtual void Dummy86();
    virtual void Dummy87();
    virtual void Dummy88();
    virtual void Dummy89();
    virtual void Dummy90();
    virtual void Dummy91();
    virtual void Dummy92();
    virtual void Dummy93();
    virtual void Dummy94();
    virtual void Dummy95();
    virtual void Dummy96();
    virtual void Dummy97();
    virtual void Dummy98();
    virtual void Dummy99();
    virtual void Dummy100();
    virtual void Dummy101();
    virtual void Dummy102();
    virtual void Dummy103();
    virtual void Dummy104();
    virtual void Dummy105();
    virtual void Dummy106();
    virtual void Dummy107();
    virtual void Dummy108();
    virtual void Dummy109();
    virtual void Dummy110();
    virtual void Dummy111();
    virtual void Dummy112();
    virtual void Dummy113();
    virtual void Dummy114();
    virtual void Dummy115();
    virtual void Dummy116();
    virtual void Dummy117();
    virtual void Dummy118();
    virtual void Dummy119();
    virtual void Dummy120();
    virtual void Dummy121();
    virtual void Dummy122();
    virtual void Dummy123();
    virtual void Dummy124();
    virtual void Dummy125();
    virtual void Dummy126();
    virtual void Dummy127();
    virtual void Dummy128();
    virtual void Dummy129();
    virtual void Dummy130();
    virtual void Dummy131();
    virtual void Dummy132();
    virtual void Dummy133();
    virtual void Dummy134();
    virtual void Dummy135();
    virtual void Dummy136();
    virtual void Dummy137();
    virtual void Dummy138();
    virtual void Dummy139();
    virtual Named_140487350* GetNamed();
    char pad08[0x18];
    HandleBase_140487350 handle;
};

extern const char DAT_145c08db0[];

void FUN_14000ab60(void* handle, Target_140487350** out) throw();

struct Owner_140487350
{
    void FUN_140487350(void* handle, Named_140487350* named);
    void FUN_140487410(Target_140487350* target, void* name, const char* text, bool flag);
};

void Owner_140487350::FUN_140487350(void* handle, Named_140487350* named)
{
    void* name = 0;
    Target_140487350* found = 0;
    FUN_14000ab60(handle, &found);
    Target_140487350* target = found;
    Named_140487350* source = named;
    if (!source && target)
        source = target->GetNamed();
    if (source)
        name = source->GetName();
    FUN_140487410(target, name, DAT_145c08db0, named == 0);
    if (target)
        target->handle.release();
}
}   // namespace f4m_140487350

// @f4 0x140487410
namespace f4m_140487410 {
class NiAVObject;
class NiTransform;

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiHandle(0) {}

    unsigned int m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) { this->m_uiHandle = arOther.m_uiHandle; }
};

// Only Get3D is used; the earlier slots are placeholders that keep the vtable offsets.
// MSVC places the later-declared overload first, so Get3D(bool) lands at 0x458 and Get3D() at 0x460.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void UnknownVirtual8(); virtual void UnknownVirtual10(); virtual void UnknownVirtual18();
    virtual void UnknownVirtual20(); virtual void UnknownVirtual28(); virtual void UnknownVirtual30();
    virtual void UnknownVirtual38(); virtual void UnknownVirtual40(); virtual void UnknownVirtual48();
    virtual void UnknownVirtual50(); virtual void UnknownVirtual58(); virtual void UnknownVirtual60();
    virtual void UnknownVirtual68(); virtual void UnknownVirtual70(); virtual void UnknownVirtual78();
    virtual void UnknownVirtual80(); virtual void UnknownVirtual88(); virtual void UnknownVirtual90();
    virtual void UnknownVirtual98(); virtual void UnknownVirtualA0(); virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0(); virtual void UnknownVirtualB8(); virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8(); virtual void UnknownVirtualD0(); virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0(); virtual void UnknownVirtualE8(); virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8(); virtual void UnknownVirtual100(); virtual void UnknownVirtual108();
    virtual void UnknownVirtual110(); virtual void UnknownVirtual118(); virtual void UnknownVirtual120();
    virtual void UnknownVirtual128(); virtual void UnknownVirtual130(); virtual void UnknownVirtual138();
    virtual void UnknownVirtual140(); virtual void UnknownVirtual148(); virtual void UnknownVirtual150();
    virtual void UnknownVirtual158(); virtual void UnknownVirtual160(); virtual void UnknownVirtual168();
    virtual void UnknownVirtual170(); virtual void UnknownVirtual178(); virtual void UnknownVirtual180();
    virtual void UnknownVirtual188(); virtual void UnknownVirtual190(); virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0(); virtual void UnknownVirtual1A8(); virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(); virtual void UnknownVirtual1C0(); virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0(); virtual void UnknownVirtual1D8(); virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(); virtual void UnknownVirtual1F0(); virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200(); virtual void UnknownVirtual208(); virtual void UnknownVirtual210();
    virtual void UnknownVirtual218(); virtual void UnknownVirtual220(); virtual void UnknownVirtual228();
    virtual void UnknownVirtual230(); virtual void UnknownVirtual238(); virtual void UnknownVirtual240();
    virtual void UnknownVirtual248(); virtual void UnknownVirtual250(); virtual void UnknownVirtual258();
    virtual void UnknownVirtual260(); virtual void UnknownVirtual268(); virtual void UnknownVirtual270();
    virtual void UnknownVirtual278(); virtual void UnknownVirtual280(); virtual void UnknownVirtual288();
    virtual void UnknownVirtual290(); virtual void UnknownVirtual298(); virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8(); virtual void UnknownVirtual2B0(); virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0(); virtual void UnknownVirtual2C8(); virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8(); virtual void UnknownVirtual2E0(); virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0(); virtual void UnknownVirtual2F8(); virtual void UnknownVirtual300();
    virtual void UnknownVirtual308(); virtual void UnknownVirtual310(); virtual void UnknownVirtual318();
    virtual void UnknownVirtual320(); virtual void UnknownVirtual328(); virtual void UnknownVirtual330();
    virtual void UnknownVirtual338(); virtual void UnknownVirtual340(); virtual void UnknownVirtual348();
    virtual void UnknownVirtual350(); virtual void UnknownVirtual358(); virtual void UnknownVirtual360();
    virtual void UnknownVirtual368(); virtual void UnknownVirtual370(); virtual void UnknownVirtual378();
    virtual void UnknownVirtual380(); virtual void UnknownVirtual388(); virtual void UnknownVirtual390();
    virtual void UnknownVirtual398(); virtual void UnknownVirtual3A0(); virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0(); virtual void UnknownVirtual3B8(); virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8(); virtual void UnknownVirtual3D0(); virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0(); virtual void UnknownVirtual3E8(); virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8(); virtual void UnknownVirtual400(); virtual void UnknownVirtual408();
    virtual void UnknownVirtual410(); virtual void UnknownVirtual418(); virtual void UnknownVirtual420();
    virtual void UnknownVirtual428(); virtual void UnknownVirtual430(); virtual void UnknownVirtual438();
    virtual void UnknownVirtual440(); virtual void UnknownVirtual448(); virtual void UnknownVirtual450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // parameter name is a guess

    BSPointerHandle<TESObjectREFR> GetHandle();
};

namespace TESObjectREFRSync {

class REFRSyncController {
public:
    // The last flag is passed on to the controller constructor; its meaning is unknown.
    static REFRSyncController* Add(BSPointerHandle<TESObjectREFR> aTarget, NiAVObject* apTarget3D,
                                   BSPointerHandle<TESObjectREFR> aSource, NiAVObject* apSourceObject,
                                   const NiTransform& arOffsetC, bool abSyncWithRigidBody, bool abUnknown);
};

bool Add(TESObjectREFR* apTarget, TESObjectREFR* apSource, NiAVObject* apSourceObject, const NiTransform& arOffsetC, bool abSyncWithRigidBody);

// src: PC_PDB_2019 0x140487410
// Syncs the target's 3D to the source object; when the target has a separate first-person 3D, that is synced too.
bool Add(TESObjectREFR* apTarget, TESObjectREFR* apSource, NiAVObject* apSourceObject, const NiTransform& arOffsetC, bool abSyncWithRigidBody)
{
    if (!apSource || !apTarget)
        return false;

    NiAVObject* pTarget3D = apTarget->Get3D(false);
    if (pTarget3D) {
        bool bAdded = REFRSyncController::Add(apTarget->GetHandle(), pTarget3D, apSource->GetHandle(), apSourceObject,
                                              arOffsetC, abSyncWithRigidBody, true) != 0;

        NiAVObject* pFirstPerson3D = apTarget->Get3D(true);
        if (pFirstPerson3D && pFirstPerson3D != pTarget3D) {
            if (bAdded && REFRSyncController::Add(apTarget->GetHandle(), pFirstPerson3D, apSource->GetHandle(),
                                                  apSourceObject, arOffsetC, abSyncWithRigidBody, false))
                return true;
            return false;
        }

        return bAdded;
    }

    return false;
}

}  // namespace TESObjectREFRSync
}   // namespace f4m_140487410

// @f4 0x140487570
namespace f4m_140487570 {
class NiRTTI;
class NiTimeController;

class NiAVObject
{
public:
    NiTimeController* FUN_141b97e00(const NiRTTI* type);  // first controller of the given type
    void FUN_141b97c30(NiTimeController* controller);    // detaches a controller
};

extern NiRTTI DAT_1459d9660;

static inline void RemoveController(NiAVObject* root)
{
    if (root)
    {
        NiTimeController* controller = root->FUN_141b97e00(&DAT_1459d9660);
        if (controller)
            root->FUN_141b97c30(controller);
    }
}

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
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
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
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
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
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
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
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
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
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
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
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
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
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
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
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
    virtual void Unk08A();
    virtual NiAVObject* Get3D(bool firstPerson);

    void FUN_140487570();
};

// Removes the controller of that type from both the third- and first-person 3D of the reference.
void TESObjectREFR::FUN_140487570()
{
    RemoveController(Get3D(false));
    RemoveController(Get3D(true));
}
}   // namespace f4m_140487570

// @f4 0x140487600
namespace f4m_140487600 {
void FUN_140487620();
void FUN_140488100(void*, void (*)());

void FUN_140487600(void* apArg1)
{
    FUN_140488100(apArg1, FUN_140487620);
}
}   // namespace f4m_140487600

// @f4 0x140487620
namespace f4m_140487620 {
extern char DAT_1459d9660;
extern void* FUN_141b97e00(void*, void*);
extern void FUN_141b97c30(void*, void*);
int FUN_140487620(void* p1)
{
    bool ok = false;
    if (p1 != 0) {
        void* r = FUN_141b97e00(p1, &DAT_1459d9660);
        if (r != 0) {
            ok = true;
            FUN_141b97c30(p1, r);
        }
    }
    return ok != false;
}
}   // namespace f4m_140487620

// @f4 0x140487760
namespace f4m_140487760 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141ba6410(void* a, void* b, void* c) throw();

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_140487760
{
    explicit ScopedMemoryContext_140487760(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140487760() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_140487760(void* a, void* b, void* c)
{
    ScopedMemoryContext_140487760 context(0x74);
    FUN_141ba6410(a, b, c);
}
}   // namespace f4m_140487760

// @f4 0x140487c40
namespace f4m_140487c40 {
class TESObjectREFR;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle(const BSUntypedPointerHandle &rhs) throw()
      : iBits(rhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
};
class bhkNPCollisionObject {
public:
  hknpBodyId GetBodyId() const throw();
  bool IsTrigger() const throw();
};
class NiRTTI;
class NiTimeController;
class NiObjectNET {
public:
  NiTimeController *GetController(const NiRTTI *pkRTTI) const throw();
  void RemoveController(NiTimeController *pkControl) throw();
};
class NiAVObject : public NiObjectNET {};
class NiTimeController : public NiRefObject {
public:
  unsigned short m_uFlags;
  float m_fFrequency, m_fPhase, m_fLoKeyTime, m_fHiKeyTime;
  float m_fStartTime, m_fLastTime, m_fWeightedLastTime, m_fScaledTime;
  NiObjectNET *m_pkTarget;
  NiTimeController *m_spNext;
};
class NiTransform {
public:
  float m_Rotate[3][4];
  NiPoint3 m_Translate;
  float m_fScale;
};
inline void *AllocateDefaultAlignedBytes(size_t size) throw() {
  return MemoryManager::Instance().Allocate(size, 0, false);
}
extern NiRTTI DAT_1459d9660;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned context) throw() : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContext() throw() { DAT_146a8c9c0 = previous; }
};
namespace bhkUtilFunctions {
bhkNPCollisionObject *FindFirstCollisionObject(NiAVObject *) throw();
}
namespace TESObjectREFRSync {
class __declspec(align(16)) REFRSyncController : public NiTimeController {
public:
  REFRSyncController(RefHandle ahSource, NiAVObject *apSourceObject,
                     bhkNPCollisionObject *apSource, RefHandle ahTarget,
                     NiAVObject *apTarget, const NiTransform &arTrans,
                     bool abSyncTranslation) throw();
  static bool Remove(NiAVObject *apTarget) throw() {
    if (apTarget) {
      NiTimeController *controller = apTarget->GetController(&DAT_1459d9660);
      if (controller) {
        apTarget->RemoveController(controller);
        return true;
      }
    }
    return false;
  }
  static REFRSyncController *Add(RefHandle ahTarget, NiAVObject *apTarget,
                                 RefHandle ahSource, NiAVObject *apSource,
                                 const NiTransform &arOffsetC,
                                 bool abSyncRigidBody, bool abSyncTranslation);
  RefHandle hTarget, hSource;
  NiAVObject *spSourceObject;
  bhkNPCollisionObject *spSource;
  NiTransform ExtraTrans;
  bool bSyncTranslation;
};
} // namespace TESObjectREFRSync
// src: PC_PDB_2019 0x140487c40
TESObjectREFRSync::REFRSyncController *
TESObjectREFRSync::REFRSyncController::Add(
    RefHandle ahTarget, NiAVObject *apTarget, RefHandle ahSource,
    NiAVObject *apSource, const NiTransform &arOffsetC, bool abSyncRigidBody,
    bool abSyncTranslation) {
  REFRSyncController *result = 0;
  if (apSource) {
    if (abSyncRigidBody) {
      bhkNPCollisionObject *collision =
          bhkUtilFunctions::FindFirstCollisionObject(apSource);
      if (collision &&
          collision->GetBodyId().m_value != hknpBodyId::InvalidValue &&
          !collision->IsTrigger()) {
        MemoryContext scope(116);
        Remove(apTarget);
        result = new (AllocateDefaultAlignedBytes(sizeof(REFRSyncController)))
            REFRSyncController(ahSource, apSource, collision, ahTarget,
                               apTarget, arOffsetC, abSyncTranslation);
      }
    } else {
      MemoryContext scope(116);
      Remove(apTarget);
      result = new (AllocateDefaultAlignedBytes(sizeof(REFRSyncController)))
          REFRSyncController(ahSource, apSource, 0, ahTarget, apTarget,
                             arOffsetC, abSyncTranslation);
    }
  }
  return result;
}
}   // namespace f4m_140487c40

// @f4 0x140487e80
namespace f4m_140487e80 {
extern unsigned char DAT_1459d9660[];

void FUN_141b97c30(void*, void*);
void* FUN_141b97e00(void*, void*);

bool FUN_140487e80(void* object)
{
    if (object != 0) {
        void* result = FUN_141b97e00(object, DAT_1459d9660);
        if (result != 0) {
            FUN_141b97c30(object, result);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140487e80

// @f4 0x140487ed0
namespace f4m_140487ed0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140487ed0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140487ed0

// @f4 0x140487f50
namespace f4m_140487f50 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140487f50(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140487f50

// @f4 0x140487fe0
namespace f4m_140487fe0 {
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

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140487fe0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140487fe0
