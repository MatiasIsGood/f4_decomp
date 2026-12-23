// src/f4staging/f4blk_1403f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1403fb0e0
namespace f4m_1403fb0e0 {
// Does nothing (an empty override or callback).
void FUN_1403fb0e0()
{
}
}   // namespace f4m_1403fb0e0

// @f4 0x1403fb0f0
namespace f4m_1403fb0f0 {
// Does nothing (an empty override or callback).
void FUN_1403fb0f0()
{
}
}   // namespace f4m_1403fb0f0

// @f4 0x1403fb100
namespace f4m_1403fb100 {
struct Inner {
    uint8_t pad[1];
};

struct Query {
    void* key;
    int result;
    int extra;
};

struct Owner {
    uint8_t data[0xf8];
};

struct Holder {
    uint8_t pad[0x58];
    uint8_t member58[0x20];
    uint8_t lock78[1];
};

struct Object {
    uint8_t pad0[0xf8];
    Holder* holder;
    bool FUN_1403fb100(void* key, uint32_t* out);
};

void FUN_141b10930(void*);
void FUN_14041b930(void*, void*);
void FUN_141b10bf0(void*);

bool Object::FUN_1403fb100(void* key, uint32_t* out)
{
    Query q;
    q.result = -1;
    q.key = key;
    Holder* __restrict h = this->holder;
    (&q.extra)[0] = 0;
    if (h) {
        Query* qp;
        qp = &q;
        auto t1 = (uint8_t*)h;
        void* lock = (t1) + 0x78;
        FUN_141b10930(lock);
        FUN_14041b930(((uint8_t*)h) + 0x58, &qp);
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
    uint32_t r;
    r = q.result;
    if (out) {
        if (r != -1) {
            *out = r;
        }
    }
    return r != -1;
}
}   // namespace f4m_1403fb100

// @f4 0x1403fb380
namespace f4m_1403fb380 {
extern "C" void* FUN_140154b60(void* self, uint32_t type);
extern "C" void FUN_14042d9a0(void* self, void* param);

struct FUN_1403f0390_Struct
{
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
};

extern "C" void FUN_1403fb380(FUN_1403f0390_Struct* self, void* param_rdx)
{
    if (self->unkF8 == 0)
    {
        void* obj = (void*)self->unkE0;
        if (obj != nullptr)
        {
            void* result = FUN_140154b60(obj, 0x544e4343);
            if (result != nullptr)
            {
                void** vtable = (void**)self->unk00;
                typedef void (*FUN_VTABLE_FUNC)(void*, void*);
                FUN_VTABLE_FUNC func = (FUN_VTABLE_FUNC)vtable[0xA7];
                func(self, result);
            }
        }
    }

    void* target = (void*)self->unkF8;
    if (target != nullptr)
    {
        FUN_14042d9a0(target, param_rdx);
    }
}
}   // namespace f4m_1403fb380

// @f4 0x1403fb3f0
namespace f4m_1403fb3f0 {
struct Part;
void FUN_14042f480(Part* part);

// An object with an optional part at +0xf8.  src: reasoned name
struct Owner {
    char unknown000[0xf8];
    Part* part;

    void FUN_1403fb3f0();
};

// Hands the part on when there is one.
void Owner::FUN_1403fb3f0()
{
    if (part)
        FUN_14042f480(part);
}
}   // namespace f4m_1403fb3f0

// @f4 0x1403fb410
namespace f4m_1403fb410 {
// FUN_1403fb410: passes the call on to the object held at +0xF8.
// src: reasoned (name unknown)
struct Inner_1403fb410 {
    uint64_t unk00;  // 00

    void FUN_1401ac610();
};

struct Object_1403fb410 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    Inner_1403fb410* inner;  // F8

    void FUN_1403fb410();
};

void Object_1403fb410::FUN_1403fb410()
{
    inner->FUN_1401ac610();
}
}   // namespace f4m_1403fb410

// @f4 0x1403fb430
namespace f4m_1403fb430 {
struct Holder {
    uint8_t pad0[0xf8];
    void* inner;
};

void FUN_1401ac7f0(void* inner, void* a, void* b, void* c, void* d, uint8_t flag);

void FUN_1403fb430(Holder* holder, void* a, void* b, void* c, void* d, uint8_t flag)
{
    if (holder->inner) {
        FUN_1401ac7f0(holder->inner, a, b, c, d, flag);
    }
}
}   // namespace f4m_1403fb430

// @f4 0x1403fb460
namespace f4m_1403fb460 {
// The object holding the wrapped component.  src: reasoned name
struct ComponentHolder
{
    uint8_t m_auGap00[0xf8];  // 0x00
    void* m_pComponent;       // 0xf8
};

extern "C" void FUN_1401ac880(void* component, void* a2, void* a3, bool a4);

// Forwards the call to the wrapped component when there is one.
// src: reasoned name
void FUN_1403fb460(ComponentHolder* self, void* a2, void* a3, bool a4)
{
    if (self->m_pComponent != NULL)
        FUN_1401ac880(self->m_pComponent, a2, a3, a4);
}
}   // namespace f4m_1403fb460

// @f4 0x1403fb480
namespace f4m_1403fb480 {
// The owner searched for a conversion target.  src: reasoned name
struct Owner {
    char pad00[0xe0];
    void* converter;     // +0xe0
    char padE8[0x10];
    void* direct;        // +0xf8
};

extern "C" void* FUN_1401abb40(void* converter, void* arg);
extern "C" void* FUN_140154b60(void* converter, uint32_t type);
extern "C" void* FUN_14014f110(void* converter, void* arg);

// Resolves the argument through the owner's converter, or through the typed
// converter when the direct one is absent.  src: reasoned name
void* FUN_1403fb480(Owner* self, void* arg)
{
    if (arg == NULL)
        return NULL;

    if (self->direct != NULL)
        return FUN_1401abb40(self->direct, arg);

    if (self->converter != NULL) {
        void* typed = FUN_140154b60(self->converter, 0x544e4343);
        if (typed != NULL)
            return FUN_14014f110(typed, arg);
    }

    return NULL;
}
}   // namespace f4m_1403fb480

// @f4 0x1403fb4e0
namespace f4m_1403fb4e0 {
struct TESObjectREFR;
struct Object2;

struct TESObjectREFR
{
    uint8_t pad0[0xe0];
    void* me0;
    uint8_t pade8[0x10];
    Object2* pInventoryList;
};

struct Object2
{
    uint8_t pad0[0x58];
    unsigned char m58;
    uint8_t pad59[0x1f];
    unsigned char m78;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

struct StackObj20
{
    void* m0;
    int m8;
    unsigned char mc;
    unsigned char md;
};

extern "C" void* FUN_140154b60(void*, int);
extern "C" void* FUN_1401a5f80();
extern "C" void* FUN_14041c980(void*, void*);
extern "C" void* FUN_14041e0f0(void*, void*);
extern "C" void* FUN_141b10930(void*);
extern "C" void* FUN_141b10bf0(void*);

int FUN_1403fb4e0(TESObjectREFR* apThis, unsigned char abPlayableCount, unsigned char abEquippedCount)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    if (apThis->me0 != 0)
    {
        void* result = FUN_140154b60(apThis->me0, 0x544e4343);
        if (result != 0)
        {
            tmp.md = abEquippedCount;
            Object2* value2 = apThis->pInventoryList;
            tmp.m0 = 0;
            tmp.m8 = 0;
            tmp.mc = abPlayableCount;
            if (value2 != 0)
            {
                void* lock = &value2->m78;
                FUN_141b10930(lock);
                FUN_14041c980(&value2->m58, &tmp);
                if (lock != 0)
                {
                    FUN_141b10bf0(lock);
                }
            }
            else
            {
                void* value9 = apThis;
                if (apThis->me0 != 0)
                {
                    void* result5 = FUN_140154b60(apThis->me0, 0x544e4343);
                    if (result5 != 0)
                    {
                        void* result6 = FUN_1401a5f80();
                        tmp2.m0 = result6;
                        tmp2.m8 = &tmp;
                        FUN_14041e0f0(result5, &tmp2);
                    }
                    value9 = result5;
                }
            }
            return tmp.m8;
        }
    }
    return -1;
}
}   // namespace f4m_1403fb4e0

// @f4 0x1403fb5f0
namespace f4m_1403fb5f0 {
// Stand-in for the object whose 0x68 member is read.
struct SubObj68 {
    char pad[0x68];
    uint32_t value;
};

// Stand-in for the object whose 0x10 member is read.
struct SubObj10 {
    char pad[0x10];
    uint32_t value;
};

// Stand-in for the enclosing object with member pointers at 0xe0 and 0xf8.
struct OuterObj {
    char pad0[0xe0];
    void* field_e0;
    char pad1[0x10];
    void* field_f8;
};

extern "C" void* FUN_140154b60(void* obj, uint32_t key);

int FUN_1403fb5f0(OuterObj* obj) {
    SubObj68* first = (SubObj68*)obj->field_f8;
    if (first) {
        return (int)first->value;
    }
    void* second = obj->field_e0;
    if (second) {
        SubObj10* found = (SubObj10*)FUN_140154b60(second, 0x544e4343u);
        if (found) {
            return (int)found->value;
        }
    }
    return 0;
}
}   // namespace f4m_1403fb5f0

// @f4 0x1403fb640
namespace f4m_1403fb640 {
// Intrusive reference-counted object: vtable at +0, reference count at +8.
struct RefCounted {
    void (**vtbl)(RefCounted*, int);
    long refCount;
};

// Temporary filled by the lookup helper: a counted reference plus a result and a success flag.
struct PendingRef {
    uint64_t reserved;
    RefCounted* ref;
    int32_t result;
    bool done;
};

bool FUN_14014f2a0(RefCounted* ref);
int32_t FUN_14013f710(RefCounted** slot, void* ctx);
void FUN_1402f7bf0(PendingRef* pending, RefCounted** slot);
void FUN_14041f770(void* out, PendingRef* pending);

bool FUN_1403fb640(void* out, RefCounted** slot, void* ctx)
{
    RefCounted* ref = *slot;
    bool ok = ref != nullptr;
    if (ok && FUN_14014f2a0(ref)) {
        int32_t result = FUN_14013f710(slot, ctx);
        PendingRef pending;
        FUN_1402f7bf0(&pending, slot);
        pending.result = result;
        pending.done = true;
        FUN_14041f770(out, &pending);

        ok = pending.done;
        RefCounted* held = pending.ref;
        if (held != nullptr && _InterlockedDecrement(&held->refCount) == 0)
            held->vtbl[0](held, 1);
    }
    return ok;
}
}   // namespace f4m_1403fb640

// @f4 0x1403fb6f0
namespace f4m_1403fb6f0 {
uint64_t FUN_14041f920(uint64_t, uint64_t);

uint32_t FUN_1403fb6f0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint8_t value3;
    };
    LocalHelperState1 localState1;
    localState1.value1 = arg2;
    localState1.value2 = static_cast<uint32_t>(arg3);
    localState1.value3 = 0;
    FUN_14041f920(arg1, reinterpret_cast<uintptr_t>(&localState1));
    const uint8_t value5 = localState1.value3;
    return static_cast<uint32_t>(value5);
}
}   // namespace f4m_1403fb6f0

// @f4 0x1403fb720
namespace f4m_1403fb720 {
extern void FUN_1401abde0(void*, void* key, bool immediate);

// src: REASONED forwards the consumed call arguments only when the child reference is present.
void DispatchToOptionalChild(void* const* fields, void* key, bool immediate) {
    if (void* child = fields[31]) {
        FUN_1401abde0(child, key, immediate);
    }
}
}   // namespace f4m_1403fb720

// @f4 0x1403fb8b0
namespace f4m_1403fb8b0 {
extern "C" void FUN_140097c20(void* self, uint16_t* id, uint32_t* count);
extern "C" uint64_t FUN_14008b620(void* self, void* out);
extern "C" bool FUN_14000ac90(uint64_t handle, void* out);

struct ResolvedSmartPtr {
    void* ptr;
    inline void* get() const { return ptr; }
};

struct BigVTable {
    char gap[0x398];
    void (*Send)(void* self, void* oldContainer, void* newContainer, void* base,
                 int count, uint32_t formId, uint16_t uniqueId);
};

// src: PC_PDB_2019 0x1403fb8b0
void FUN_1403fb8b0(void* self, void* extra, void* oldContainer, void* newContainer,
                   void* base, int count)
{
    uint16_t uniqueId = 0;
    uint32_t extraCount;
    uint32_t handleOut;
    ResolvedSmartPtr resolved;
    uint32_t formId = 0;

    if (extra) {
        extraCount = 0;
        FUN_140097c20(extra, &uniqueId, &extraCount);
        uint64_t handle = FUN_14008b620(extra, &handleOut);
        resolved.ptr = 0;
        FUN_14000ac90(handle, &resolved);
        void* originalRef = resolved.get();
        if (originalRef) {
            formId = *(uint32_t*)((char*)originalRef + 0x14);
            void* obj = (char*)originalRef + 0x20;
            long* counter = (long*)((char*)obj + 8);
            long previous = _InterlockedExchangeAdd(counter, -1);
            if (((previous - 1) & 0x3ff) == 0) {
                void** vt = *(void***)obj;
                ((void (__stdcall*)(void*))vt[1])(obj);
            }
        }
    }

    BigVTable* vt = *(BigVTable**)self;
    vt->Send(self, oldContainer, newContainer, base, count, formId, uniqueId);
}
}   // namespace f4m_1403fb8b0

// @f4 0x1403fb990
namespace f4m_1403fb990 {
// Common base of object references and bound objects; the form ID lives at 0x14.
struct TESForm
{
	char padding[0x14];
	unsigned int iFormID; // 0x14
};

struct TESBoundObject : TESForm
{
};

// Sends the container-change event to the game's event sinks.
extern void FUN_140435500(unsigned int oldContainerFormID, unsigned int newContainerFormID,
                          unsigned int baseObjectFormID, int count,
                          unsigned int referenceFormID, unsigned short uniqueID);

struct TESObjectREFR : TESForm
{
	// Sends the container-change event to the listeners registered for this reference.
	void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer,
	                               const TESBoundObject* apBaseObject, int aiCount,
	                               unsigned int auiReferenceFormID, unsigned short ausUniqueID);
};

// TESObjectREFR::SendContainerChangedEvent  // src: PDB 1.10.155
void TESObjectREFR::SendContainerChangedEvent(const TESObjectREFR* apOldContainer,
                                              const TESObjectREFR* apNewContainer,
                                              const TESBoundObject* apBaseObject, int aiCount,
                                              unsigned int auiReferenceFormID, unsigned short ausUniqueID)
{
	unsigned int baseObjectFormID = apBaseObject != nullptr ? apBaseObject->iFormID : 0;
	unsigned int oldContainerFormID = 0;
	unsigned int newContainerFormID = apNewContainer != nullptr ? apNewContainer->iFormID : 0;
	if (apOldContainer != nullptr)
		oldContainerFormID = apOldContainer->iFormID;
	FUN_140435500(oldContainerFormID, newContainerFormID, baseObjectFormID, aiCount,
	              auiReferenceFormID, ausUniqueID);
}
}   // namespace f4m_1403fb990

// @f4 0x1403fb9f0
namespace f4m_1403fb9f0 {
class TESForm;
class TESContainer;
class BGSInventoryList;
class HandleManager;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : iBits(arRhs.iBits) {}

    unsigned int iBits;   // 0x0
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

extern ObjectRefHandle DAT_1438cce04;   // the null handle

class BGSInventoryItem {
public:
    class StackDataCompareFunctor {
    public:
        virtual bool CompareData(const void* apStack);
    };

    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor(bool abShouldSplitStacks, bool abTransferEquipped) : bShouldSplitStacks(abShouldSplitStacks), bTransferEquippedToSplitStack(abTransferEquipped) {}
        virtual void WriteDataImpl(void* apStack);

        bool bShouldSplitStacks;              // 0x8
        bool bTransferEquippedToSplitStack;   // 0x9
    };

    class CheckStackIDFunctor : public StackDataCompareFunctor {
    public:
        CheckStackIDFunctor(unsigned int auiTargetIndex) : uiTargetIndex(auiTargetIndex) {}
        virtual bool CompareData(const void* apStack);

        unsigned int uiTargetIndex;   // 0x8
    };

    class SetFlagFunctor : public StackDataWriteFunctor {
    public:
        SetFlagFunctor(unsigned int auiFlag, bool abSet) : StackDataWriteFunctor(true, false), uiFlag(auiFlag), bSetFlag(abSet) {}
        virtual void WriteDataImpl(void* apStack);

        unsigned int uiFlag;   // 0x10
        bool bSetFlag;         // 0x14
    };

    bool FindAndWriteStackData(StackDataCompareFunctor& arCompare, StackDataWriteFunctor& arWrite, bool abSplit, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner);
};

class BGSInventoryList {
public:
    void AddItem(const BGSInventoryItem& arItem);
};

void* FUN_140154b60(TESForm* apForm, unsigned int auiType);   // TESForm::GetFormComponent

class TESObjectREFR {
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
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void InitInventoryIfRequired(TESContainer* apContainer);   // slot 167 (+0x538)

    void AddTemporaryInventoryItem(BGSInventoryItem& arItem);
    bool HasHandle() const { return (uiHandleRefCount & 0x3ff) != 0; }
    ObjectRefHandle GetHandle()
    {
        if (!this || HasHandle()) {
            ObjectRefHandle hNew = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
            return hNew;
        }
        return DAT_1438cce04;
    }

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    void* pHandleRefVtable;   // 0x20 (BSHandleRefObject)
    unsigned int uiHandleRefCount;   // 0x28
    unsigned int uiUnk2C;   // 0x2c
    uint64_t uiUnk30[22];   // 0x30
    TESForm* pBaseObject;   // 0xe0 (data.objectReference)
    uint64_t uiUnkE8;   // 0xe8
    uint64_t uiUnkF0;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
};

extern TESObjectREFR* DAT_1459d6fd0;   // PlayerCharacter singleton

// src: PC_PDB_2019 0x1403fb9f0
void TESObjectREFR::AddTemporaryInventoryItem(BGSInventoryItem& arItem)
{
    BGSInventoryItem::CheckStackIDFunctor kCompare(0);
    BGSInventoryItem::SetFlagFunctor kWrite(5, true);
    arItem.FindAndWriteStackData(kCompare, kWrite, false, this == DAT_1459d6fd0 ? GetHandle() : DAT_1438cce04);
    if (!pInventoryList && pBaseObject) {
        TESContainer* pContainer = static_cast<TESContainer*>(FUN_140154b60(pBaseObject, 0x544e4343));
        if (pContainer)
            InitInventoryIfRequired(pContainer);
    }
    if (pInventoryList)
        pInventoryList->AddItem(arItem);
}
}   // namespace f4m_1403fb9f0
