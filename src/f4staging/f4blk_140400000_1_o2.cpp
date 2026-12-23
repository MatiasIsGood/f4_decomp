// src/f4staging/f4blk_140400000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140401050
namespace f4m_140401050 {
struct Owner140401050 {
    void* unk00;
    void* member08;
};

void FUN_14041d3f0(void** member, Owner140401050* owner);

// Hands the owner's second member, together with the owner, to the shared helper.
void FUN_140401050(Owner140401050* owner)
{
    FUN_14041d3f0(&owner->member08, owner);
}
}   // namespace f4m_140401050

// @f4 0x140401070
namespace f4m_140401070 {
struct RepeatSource
{
    void* unk00;
    void* unk08;
    RepeatSource* next;
    void* unk18;
    uint32_t unk20;
    uint8_t flags;
};

struct RepeatCounter
{
    void* unk00;
    uint32_t remaining;
    bool stopped;

    int FUN_140401070(const RepeatSource* source);
};

// Uses up one repeat; with none left (or unlimited), records whether the source is finished and keeps going only
// while an unlimited counter's source is not finished.
int RepeatCounter::FUN_140401070(const RepeatSource* source)
{
    int result = 1;
    bool unlimited = remaining == 0xFFFFFFFF;
    if (!unlimited && remaining != 0) {
        --remaining;
    } else {
        stopped = (source->flags & 7) != 0;
        if (stopped || !unlimited)
            result = 0;
    }
    return result;
}
}   // namespace f4m_140401070

// @f4 0x1404010b0
namespace f4m_1404010b0 {
// A keyed list walk: verify the key, then step the list while a counter drains.  src: reasoned name
struct Node {
    char unknown000[0x10];
    Node* next;
    char unknown018[0x0c];
    unsigned mask;
};

struct Holder {
    void* key;
    int count;
    bool flag;
};

struct Entry {
    void* key;
    Node* node;
};

int FUN_1404010b0(Holder* a_holder, Entry* a_entry)
{
    if (a_entry->key == a_holder->key)
    {
        Node* node = a_entry->node;
        int keep = 1;
        do
        {
            if (!node)
                return 0;
            int count = a_holder->count;
            bool atEnd = (count == -1);
            keep = 1;
            if (atEnd || count == 0)
            {
                bool set = (node->mask & 7) != 0;
                a_holder->flag = set;
                if (set || !atEnd)
                    keep = 0;
            }
            else
            {
                a_holder->count = count - 1;
            }
            node = node->next;
        } while (keep == 1);
        return 0;
    }
    return 1;
}
}   // namespace f4m_1404010b0

// @f4 0x140401120
namespace f4m_140401120 {
extern "C" int FUN_14008b800(void* self);

struct Cls_140401120 {
    uint32_t unk00;
    uint8_t unk04[0x4];
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

struct Cls_140401120_arg {
    uint8_t unk00[0x18];
    void* unk18;
    uint32_t unk20;
};

extern "C" int FUN_140401120(Cls_140401120* self, Cls_140401120_arg* arg)
{
    int result = FUN_14008b800(arg->unk18);
    if (result == static_cast<int>(self->unk00)) {
        void** p = static_cast<void**>(self->unk10);
        self->unk08 = *p;
        self->unk1c = arg->unk20;
        return 0;
    }
    self->unk08 = nullptr;
    self->unk18++;
    self->unk1c = 0;
    return 1;
}
}   // namespace f4m_140401120

// @f4 0x140401180
namespace f4m_140401180 {
extern "C" void FUN_140421930(void* self, void* param);

struct FUN_140401180_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" uint32_t FUN_140401180(FUN_140401180_Struct* self, void* param)
{
    uint32_t result;
    self->unk10 = (uint64_t)param;
    self->unk18 = 0;
    FUN_140421930(param, self);
    result = (self->unk08 == 0) ? 1 : 0;
    return result;
}
}   // namespace f4m_140401180

// @f4 0x1404011c0
namespace f4m_1404011c0 {
void FUN_140c8d200(unsigned char);

void* FUN_1404011c0(void* apArg1)
{
    FUN_140c8d200(1);
    return apArg1;
}
}   // namespace f4m_1404011c0

// @f4 0x1404011e0
namespace f4m_1404011e0 {
extern void FUN_140c8d200(unsigned int value);
void FUN_1404011e0()
{
    FUN_140c8d200(0);
}
}   // namespace f4m_1404011e0

// @f4 0x1404011f0
namespace f4m_1404011f0 {
struct FUN_1404011f0_Object
{
    uint8_t unk00[0xe0];
    void* unk_e0;
};

extern "C" int32_t FUN_140154b60(void* rcx, int32_t edx);

extern "C" int32_t FUN_1404011f0(FUN_1404011f0_Object* self)
{
    void* target = self->unk_e0;

    if (target != nullptr)
    {
        return FUN_140154b60(target, 0x544e4343);
    }

    return 0;
}
}   // namespace f4m_1404011f0

// @f4 0x140401210
namespace f4m_140401210 {
struct EntryRecord {
    uint32_t type;
    void* key;
    void* value;
};

struct EntryRecordList {
    void* unk00;
    EntryRecord** data;
    uint32_t size;
};

struct EntryVisitContext {
    void* owner;
    void* userData;
    uint32_t flags;
};

void FUN_1404298a0(EntryVisitContext* context, void* key, uint32_t type, void* value, void* userData, uint32_t flags,
                   void* extra);

// src: reasoned name (visits every record of a list with the same context)
void EntryRecordList_VisitAll(void* owner, EntryRecordList* list, void* userData, uint32_t flags) {
    if (list) {
        EntryVisitContext context = {owner, userData, flags};
        for (uint32_t i = 0; i < list->size; ++i) {
            EntryRecord* record = list->data[i];
            FUN_1404298a0(&context, record->key, record->type, record->value, context.userData, context.flags, 0);
        }
    }
}
}   // namespace f4m_140401210

// @f4 0x1404012a0
namespace f4m_1404012a0 {
struct WorldReference;
struct Actor;

struct ReferenceState
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint32_t pendingCount;
};

struct WorldReference
{
    typedef void (*StateFinished)(WorldReference*);
    StateFinished* virtualFunctions;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t formRevision;
    uint8_t formType;

    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknowna0;
    uint64_t unknowna8;
    uint64_t unknownb0;
    uint64_t unknownb8;
    uint64_t unknownc0;
    uint64_t unknownc8;
    uint64_t unknownd0;
    uint64_t unknownd8;
    uint64_t unknowne0;
    uint64_t unknowne8;
    uint64_t unknownf0;
    ReferenceState* state;

    void FUN_1404012a0();
};

bool FUN_1409cc980(Actor* actor);
void FUN_1409ce320(Actor* actor, bool enabled);
void FUN_1401ac2b0(ReferenceState* state);

void WorldReference::FUN_1404012a0()
{
    if (state)
    {
        Actor* actor = formType == 0x41 ? reinterpret_cast<Actor*>(this) : 0;
        if (actor && FUN_1409cc980(actor))
        {
            FUN_1409ce320(actor, true);
        }

        FUN_1401ac2b0(state);
        if (state->pendingCount == 0)
        {
            return virtualFunctions[0xa8](this);
        }
    }
}
}   // namespace f4m_1404012a0

// @f4 0x140401320
namespace f4m_140401320 {
class NiAVObject;
struct BSExtraData;
class BGSLocationRefType;

enum ENUM_FORM_ID
{
    kFormType_STAT = 0x24,
    kFormType_SCOL = 0x25
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t aucType);
    bool HasExtra(uint8_t aucType) const;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    bool HasAnimationGraphManager() const;
};

class TESForm
{
public:
    virtual ~TESForm();
    uint8_t pad08[0x08];
    uint32_t uiFormFlags;
    uint8_t pad14[0x06];
    uint8_t cFormType;

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
    bool IsDisabled() const { return ((uiFormFlags >> 11) & 1) != 0; }
    bool IsNonOccluderOrCollected() const { return ((uiFormFlags >> 22) & 1) != 0; }
};

class TESBoundObject : public TESForm
{
};

class BGSDestructibleObjectForm
{
public:
    static bool IsDestructible(TESForm* apForm);
};

class TESObjectREFR;

namespace Workshop
{
    bool HasRecipe(const TESObjectREFR& arRef);
    TESObjectREFR* FindNearestValidWorkshop(const TESObjectREFR& arRef);
}

namespace TESHavokUtilities
{
    bool Should3DRagDoll(const TESObjectREFR* apRef, NiAVObject* apObj);
}

bool FUN_140418290(const ExtraDataList& arList);
void FUN_1404230b0(NiAVObject* apObj, void* apVisitor);

class TESObjectREFR : public TESForm
{
public:
    virtual void v008(); virtual void v010(); virtual void v018();
    virtual void v020(); virtual void v028(); virtual void v030(); virtual void v038();
    virtual void v040(); virtual void v048(); virtual void v050(); virtual void v058();
    virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
    virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098();
    virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
    virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8();
    virtual void v0e0(); virtual void v0e8(); virtual void v0f0(); virtual void v0f8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208(); virtual void v210(); virtual void v218();
    virtual void v220(); virtual void v228(); virtual void v230(); virtual void v238();
    virtual void v240(); virtual void v248(); virtual void v250(); virtual void v258();
    virtual void v260(); virtual void v268(); virtual void v270(); virtual void v278();
    virtual void v280(); virtual void v288(); virtual void v290(); virtual void v298();
    virtual void v2a0(); virtual void v2a8(); virtual void v2b0(); virtual void v2b8();
    virtual void v2c0(); virtual void v2c8(); virtual void v2d0(); virtual void v2d8();
    virtual void v2e0(); virtual void v2e8(); virtual void v2f0(); virtual void v2f8();
    virtual void v300(); virtual void v308(); virtual void v310(); virtual void v318();
    virtual void v320(); virtual void v328(); virtual void v330(); virtual void v338();
    virtual void v340(); virtual void v348(); virtual void v350(); virtual void v358();
    virtual void v360(); virtual void v368(); virtual void v370(); virtual void v378();
    virtual void v380(); virtual void v388(); virtual void v390(); virtual void v398();
    virtual void v3a0(); virtual void v3a8(); virtual void v3b0(); virtual void v3b8();
    virtual void v3c0(); virtual void v3c8(); virtual void v3d0(); virtual void v3d8();
    virtual void v3e0(); virtual void v3e8(); virtual void v3f0(); virtual void v3f8();
    virtual void v400(); virtual void v408(); virtual void v410(); virtual void v418();
    virtual void v420(); virtual void v428(); virtual void v430(); virtual void v438();
    virtual void v440(); virtual void v448(); virtual void v450(); virtual void v458();
    virtual NiAVObject* Get3D() const;

    uint8_t pad20[0x28];
    IAnimationGraphManagerHolder AnimGraphHolder;
    uint8_t pad50[0x90];
    TESBoundObject* pBaseObject;
    uint8_t padE8[0x18];
    ExtraDataList* spExtraList;

    bool IsSkyStaticRef() const;
    bool IsMarker() const;
    BGSLocationRefType* GetBaseLocationRefType() const;

    // src: PC_PDB_2019 0x140401320
    bool CanCollectObject() const;
};

// src: PC_PDB_2019 0x140401320
bool TESObjectREFR::CanCollectObject() const
{
    bool bcollectable = false;
    switch (pBaseObject->GetFormType())
    {
    case kFormType_STAT:
    case kFormType_SCOL:
        if (Get3D() && !IsDisabled() && !AnimGraphHolder.HasAnimationGraphManager() && !IsSkyStaticRef() && !IsMarker())
        {
            bcollectable = (!IsNonOccluderOrCollected() && !pBaseObject->IsNonOccluderOrCollected());
            bcollectable = bcollectable && (spExtraList->GetByType(0x6d) == nullptr);
            bcollectable = bcollectable && (!spExtraList->HasExtra(0x8b) && !GetBaseLocationRefType());
            bcollectable = bcollectable && FUN_140418290(*spExtraList);
            bcollectable = bcollectable && !spExtraList->HasExtra(0x36);
            bcollectable = bcollectable && (!spExtraList->HasExtra(0xac) && !spExtraList->HasExtra(0xad));
            bcollectable = bcollectable && !spExtraList->HasExtra(0x63);
            bcollectable = bcollectable && !BGSDestructibleObjectForm::IsDestructible(pBaseObject);
            bcollectable = bcollectable && !(Workshop::HasRecipe(*this) && Workshop::FindNearestValidWorkshop(*this));
            bcollectable = bcollectable && !TESHavokUtilities::Should3DRagDoll(this, Get3D());
            if (bcollectable)
            {
                bool bfoundtrishape = false;
                struct ScenegraphVisitor
                {
                    bool* pbCollectable;
                    bool* pbFoundTriShape;
                } kVisitor = { &bcollectable, &bfoundtrishape };
                FUN_1404230b0(Get3D(), &kVisitor);
                bcollectable = (bcollectable && bfoundtrishape);
            }
        }
        break;
    default:
        break;
    }
    return bcollectable;
}
}   // namespace f4m_140401320

// @f4 0x140401940
namespace f4m_140401940 {
struct FUN_140401940_Form;
bool FUN_1403b34c0(FUN_140401940_Form* other, FUN_140401940_Form* form);

// Reasoned: whether the other form is from the same file (top byte of the id at 0x14) and passes the check.
struct FUN_140401940_Form
{
    bool FUN_140401940(FUN_140401940_Form* other);

    uint8_t  unk00[0x14];
    uint32_t formID; // 0x14
};

bool FUN_140401940_Form::FUN_140401940(FUN_140401940_Form* other)
{
    if (other && ((other->formID ^ formID) & 0xff000000) == 0)
        return FUN_1403b34c0(other, this);
    return false;
}
}   // namespace f4m_140401940

// @f4 0x140401b90
namespace f4m_140401b90 {
class TESBoundObject;
class TESForm;
class ExtraDataList { public: long references; };
struct ExtraPointer {
    ExtraDataList* ptr;
    ExtraPointer(const ExtraPointer& other) : ptr(other.ptr) {
        if (ptr) _InterlockedIncrement(&ptr->references);
    }
    void Release();
};
class HandleRef {
public:
    virtual ~HandleRef();
    virtual void DeleteThis();
    long count;
    void Release() { if (!(_InterlockedDecrement(&count) & 0x3ff)) DeleteThis(); }
};
class TESObjectREFR {
public:
    char formData[0x14];
    unsigned formID;
    void* formState;
    HandleRef handle;
    void IncRefCount() { _InterlockedIncrement(&handle.count); }
    void DecRefCount() { handle.Release(); }
    char referenceData[0xd0];
    ExtraDataList* extraList;
    void FUN_140401b90(TESBoundObject* object, ExtraPointer& extra, int count, TESObjectREFR* previous, int reason);
};
class Actor : public TESObjectREFR {};
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            if (pObject)
                pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int BITS, int GEN>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;
};

struct BSHandleEntry {
    uint32_t uiHandleBits;
    uint32_t uiPad;
    HandleRef* pObject;
};

extern BSHandleEntry DAT_1438cd030[];

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arPointer)
    {
        const uint32_t uiBits = arHandle.handle.uiHandle;
        if (uiBits) {
            const uint32_t uiIndex = uiBits & 0x1fffff;
            BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arPointer = rEntry.pObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(rEntry.pObject) - 0x20) : 0;
            if ((rEntry.uiHandleBits & 0x4000000) == 0 || (rEntry.uiHandleBits & 0x3e00000) != (uiBits & 0x3e00000)
                || (static_cast<uint32_t>(arPointer.m_pObject->handle.count) >> 11) != uiIndex)
                arPointer = 0;
        } else {
            arPointer = 0;
        }
        return arPointer.m_pObject != 0;
    }
};


struct Handle { unsigned bits; };
struct ScrapAllocator {
    void* heap;
    Handle* data;
    unsigned capacity;
};
struct ScrapArray : ScrapAllocator {
    BSTArrayBase base;
};
extern TESForm* FUN_14008afa0(ExtraDataList*);
extern TESForm* FUN_14047ed20(TESObjectREFR*);
extern bool FUN_140094860(ExtraDataList*);
typedef BSPointerHandle<TESObjectREFR> RefHandle;
extern RefHandle* FUN_14008b620(ExtraDataList*, RefHandle*);
extern bool FUN_14000ac90(const Handle*, TESObjectREFR**);
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b114b0(ScrapArray*);
extern void* DAT_1458cee98;
extern void FUN_140f069f0(void*, unsigned, TESObjectREFR*, ScrapArray*);
extern bool FUN_140023740(Handle*, Actor**);
extern Handle* FUN_140d7f750(Actor*, Handle*);
extern void FUN_140d7f6f0(Actor*, TESObjectREFR*);
extern unsigned DAT_1438cce04;
extern Handle* FUN_14000a8a0(Handle*, TESObjectREFR*);
extern void FUN_140087dd0(ExtraDataList*, Handle*);
extern void FUN_1403f9750(TESObjectREFR*, TESBoundObject*, ExtraPointer&, int, TESObjectREFR*);
extern void FUN_140080790(ExtraDataList*);
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980;
extern void FUN_141b0f450(char*, unsigned*);
extern void FUN_141b0f2e0(char*, void*, bool);

inline void ExtraPointer::Release() {
    ExtraDataList* released = ptr;
    if (released && !_InterlockedDecrement(&released->references)) {
        FUN_140080790(released);
        if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, released, false);
    }
}

// src: PC_PDB_2019
void TESObjectREFR::FUN_140401b90(TESBoundObject* object, ExtraPointer& extra, int count, TESObjectREFR* previous, int reason) {
    if (extra.ptr) {
        if (FUN_14008afa0(extra.ptr) && FUN_14008afa0(extra.ptr) == FUN_14047ed20(this))
            FUN_140094860(extra.ptr);
        RefHandle originalHandle;
        const RefHandle* handleValue = FUN_14008b620(extra.ptr, &originalHandle);
        NiPointer<TESObjectREFR> original;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(*handleValue, original);
        if (original) {
            unsigned id = original->formID;
            ScrapArray targets;
            targets.heap = 0;
            targets.data = 0;
            targets.capacity = 0;
            FUN_141b10d00(&targets.base);
            FUN_140f069f0(DAT_1458cee98, id, this, &targets);
            const unsigned size = targets.base.size;
            for (unsigned i = 0; i < size; ++i) {
                Actor* actor = 0;
                FUN_140023740(&targets.data[i], &actor);
                Actor* resolved = actor;
                Handle target;
                FUN_140d7f6f0(resolved, resolved && FUN_140d7f750(resolved, &target)->bits ? this : 0);
                if (resolved) resolved->handle.Release();
            }
            Handle container;
            if (this && !(handle.count & 0x3ff)) container.bits = DAT_1438cce04;
            else FUN_14000a8a0(&container, this);
            TESObjectREFR* reference = original;
            FUN_140087dd0(reference->extraList, &container);
            if (targets.data) {
                FUN_141b114b0(&targets);
                targets.base.size = 0;
            }
            FUN_141b10fc0(&targets.base);
            reference->handle.Release();
        }
    }
    ExtraPointer copy(extra);
    FUN_1403f9750(this, object, copy, count, previous);
    extra.Release();
}
}   // namespace f4m_140401b90
