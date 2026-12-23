// src/f4staging/f4blk_1400b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSSimpleList.h"

// @f4 0x1400be080
namespace f4m_1400be080 {
extern "C" {
extern const uintptr_t DAT_142c52648[];
extern const uintptr_t DAT_142c4bdf0[];
}

// src: reasoned name from ExtraPackageData and BSExtraData vtables
void DestroyExtraPackageData(void* self)
{
    const uintptr_t** vtable = static_cast<const uintptr_t**>(self);
    *vtable = DAT_142c52648;

    void* packageData = *reinterpret_cast<void**>(static_cast<unsigned char*>(self) + 0x18);
    if (packageData) {
        typedef void* (*DeletingDestructor)(void*, uint32_t);
        DeletingDestructor destroy = (*static_cast<DeletingDestructor**>(packageData))[0];
        destroy(packageData, 1);
    }

    *vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400be080

// @f4 0x1400be0c0
namespace f4m_1400be0c0 {
struct Object
{
    uint8_t unknown000[0x18];
    uint32_t* unknown018;
};

bool FUN_1400be0c0(const Object* left, const Object* right)
{
    if (left->unknown018 == nullptr && right->unknown018 == nullptr)
        return false;
    if (left->unknown018 == nullptr || right->unknown018 == nullptr)
        return true;
    if (*left->unknown018 != *right->unknown018)
        return true;
    return false;
}
}   // namespace f4m_1400be0c0

// @f4 0x1400be150
namespace f4m_1400be150 {
extern void FUN_141b10fc0(BSTArrayBase* base) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();

struct GuardedRefArray {
    ~GuardedRefArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint64_t type;
};

// src: RTTI
class ExtraGuardedRefData : public BSExtraData {
public:
    virtual ~ExtraGuardedRefData() throw();

    GuardedRefArray guardedRefs;
};

// src: RTTI (ExtraGuardedRefData destructor)
ExtraGuardedRefData::~ExtraGuardedRefData() throw()
{
}
}   // namespace f4m_1400be150

// @f4 0x1400be3b0
namespace f4m_1400be3b0 {
struct Obj {
    char m_pad_0x0[0x28];
    int m_value;
};

bool FUN_1400be3b0(Obj* self) { return self->m_value == 0; }
}   // namespace f4m_1400be3b0

// @f4 0x1400be3c0
namespace f4m_1400be3c0 {
struct Form;
struct ActorState;
struct UpdateContext;

struct FormVTable
{
    void* inheritedMethods[51];
    Form* (*AsReference)(Form* form);
};

struct Form
{
    const FormVTable* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;
};

struct Actor : Form
{
    uint64_t referenceState[92];
    ActorState* state;
};

struct PendingActorUpdate
{
    uint32_t formId;
    uint64_t timestamp;
    bool forceUpdate;
};

struct PendingActorUpdateStorage
{
    void* allocator;
    PendingActorUpdate* entries;
    uint32_t capacity;
};

struct PendingActorUpdates
{
    void* vtable;
    void* context;
    PendingActorUpdateStorage storage;
    uint32_t count;
};

extern uint64_t DAT_145b5b6d8;

Form* FUN_140152c90(uint32_t formId);
void FUN_140e44930(ActorState* state, Actor* actor, Form* target, UpdateContext* context, bool forceUpdate);

void FUN_1400be3c0(const PendingActorUpdates* updates, UpdateContext* context, Form* target)
{
    for (uint32_t index = 0; index < updates->count; ++index)
    {
        const PendingActorUpdate& update = updates->storage.entries[index];
        if (update.timestamp - DAT_145b5b6d8 < 500 || update.forceUpdate)
        {
            Form* form = FUN_140152c90(update.formId);
            if (form)
            {
                Form* reference = form->vtable->AsReference(form);
                if (reference)
                {
                    const uint8_t actorFormType = 0x41;
                    Actor* actor = reference->formType == actorFormType ? static_cast<Actor*>(reference) : 0;
                    if (actor && actor->state)
                    {
                        FUN_140e44930(actor->state, actor, target, context, update.forceUpdate);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1400be3c0

// @f4 0x1400be490
namespace f4m_1400be490 {
struct SaveReader;
void FUN_140d06bc0(SaveReader* reader, uint32_t* formId);
void FUN_140d06e20(SaveReader* reader, void* destination, uint32_t bytes, uint32_t fieldSize);

struct SavedFormEntry
{
    uint32_t formId;
    uint64_t value;
    uint8_t flags;

    void FUN_1400be490(SaveReader* reader);
};

void SavedFormEntry::FUN_1400be490(SaveReader* reader)
{
    FUN_140d06bc0(reader, &formId);
    FUN_140d06e20(reader, &value, sizeof(value), sizeof(value));
    return FUN_140d06e20(reader, &flags, sizeof(flags), sizeof(flags));
}
}   // namespace f4m_1400be490

// @f4 0x1400be4f0
namespace f4m_1400be4f0 {
struct SaveBuffer;

void FUN_140d09a20(SaveBuffer* buffer, uint32_t formId, uint32_t options);
void FUN_140d0a110(SaveBuffer* buffer, uint32_t required);

struct SaveBuffer
{
    void* dispatch;
    uint8_t* bytes;
    uint32_t capacity;
    uint32_t length;

    template <class T>
    void Write(T value)
    {
        const uint32_t newLength = length + sizeof(value);
        if (newLength > capacity)
            FUN_140d0a110(this, newLength);
        memcpy(bytes + length, &value, sizeof(value));
        length = newLength;
    }
};

struct SavedReference
{
    uint32_t formId;
    uint64_t handle;
    uint8_t flags;
};

void FUN_1400be4f0(const SavedReference* reference, SaveBuffer* buffer)
{
    FUN_140d09a20(buffer, reference->formId, 0);
    buffer->Write(reference->handle);
    buffer->Write(reference->flags);
}
}   // namespace f4m_1400be4f0

// @f4 0x1400be580
namespace f4m_1400be580 {
bool FUN_1400be580(const unsigned int* left, const unsigned int* right)
{
    return *left == *right;
}
}   // namespace f4m_1400be580

// @f4 0x1400be590
namespace f4m_1400be590 {
// src: PC_PDB_2019 0x1400be590

// One guard of a guarded reference: the form it names, the form it resolves to
// and the guard's flags.
struct GuardInfo
{
    uint32_t uiFormID;   // 0x00
    void*    pForm;      // 0x08
    uint8_t  ucFlags;    // 0x10
};

// The engine's dynamic array: the heap block and its capacity come from the
// allocator, the element count follows them.
template <class T>
class BSTArray : public BSTArrayHeapAllocator
{
public:
    uint32_t size;       // 0x10

    T*       GetData()       { return static_cast<T*>(data); }
    const T* GetData() const { return static_cast<const T*>(data); }
};

// The base of every extra data object a reference carries.
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;      // 0x08
    uint16_t     usFlags;    // 0x10
    uint8_t      cEtype;     // 0x12
};

// The guards of a reference.
class ExtraGuardedRefData : public BSExtraData
{
public:
    virtual bool CompareImpl(BSExtraData const& arCompare) const;

    BSTArray<GuardInfo> Guards;   // 0x18
};

// True when this extra data differs from arCompare: both have to hold the same
// number of guards and every guard here has to appear in arCompare.
bool ExtraGuardedRefData::CompareImpl(BSExtraData const& arCompare) const
{
    const ExtraGuardedRefData& compare = static_cast<const ExtraGuardedRefData&>(arCompare);

    if (compare.Guards.size != Guards.size)
        return true;

    const uint32_t& compareCount = compare.Guards.size;

    for (uint32_t i = 0; i < Guards.size; i++)
    {
        const GuardInfo* guard = Guards.GetData() + i;
        int32_t found = -1;

        for (uint32_t j = 0; j < compareCount && found == -1; j++)
        {
            const GuardInfo* theirs = compare.Guards.GetData() + j;

            if (theirs->uiFormID == guard->uiFormID &&
                theirs->pForm == guard->pForm &&
                theirs->ucFlags == guard->ucFlags)
                found = static_cast<int32_t>(j);
        }

        if (found == -1)
            return true;
    }

    return false;
}
}   // namespace f4m_1400be590

// @f4 0x1400be640
namespace f4m_1400be640 {
struct Object;
struct Result1;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned short u10;
	unsigned char u12;
	char pad13[0x5];
	Result1* p18;
};

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c538f0[];
void FUN_141b0f450(void*, void*);

Object* FUN_1400be640(Object* apThis)
{
	apThis->u12 = 0x6f;
	apThis->pVtable = DAT_142c538f0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->u0 = 0;
	r1->u8 = 0;
	apThis->p18 = r1;
	return apThis;
	}
	apThis->p18 = 0;
	return apThis;
}
}   // namespace f4m_1400be640

// @f4 0x1400be6d0
namespace f4m_1400be6d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* mgr, int* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct TopicNode {
    void* item;
    TopicNode* next;
};

struct ExtraDataBase {
    virtual void Vfunc0();
    void* link;
    uint16_t flags;
    uint8_t type;
};

struct ExtraSayTopicInfoOnceADay : ExtraDataBase {
    TopicNode* topics;
    ExtraSayTopicInfoOnceADay(void* topic);
    virtual void Vfunc0();
};

inline TopicNode* NewNode() {
    TopicNode* node = (TopicNode*)GetMemoryManager()->Allocate(sizeof(TopicNode), 0, false);
    if (node) {
        node->item = 0;
        node->next = 0;
        return node;
    }
    return 0;
}

ExtraSayTopicInfoOnceADay::ExtraSayTopicInfoOnceADay(void* topic) {
    link = 0;
    flags = 0;
    type = 0x6f;
    topics = NewNode();
    if (topic) {
        TopicNode* head = topics;
        if (head->item) {
            TopicNode* copy = (TopicNode*)GetMemoryManager()->Allocate(sizeof(TopicNode), 0, false);
            if (copy) {
                copy->item = head->item;
                copy->next = 0;
            } else {
                copy = 0;
            }
            copy->next = head->next;
            head->next = copy;
        }
        head->item = topic;
    }
}
}   // namespace f4m_1400be6d0

// @f4 0x1400be910
namespace f4m_1400be910 {
// src: PC_PDB_2019 0x1400be910 (class layouts from the same build)
class TESTopic;
class DialogueItem;
class BGSDialogueBranch;
class BGSSoundOutput;
class BGSSoundCategory;
class NiControllerSequence;

class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

class BSSoundHandle
{
public:
    BSSoundHandle() : unk00(0xffffffff), unk04(false), unk05(0) {}

    uint32_t unk00;    // 00
    bool unk04;   // 04
    int8_t unk05;         // 05
};

struct RHandleType
{
    RHandleType() : unk00(0) {}

    void* unk00;   // 00
};

class ExtraSayToTopicInfo : public BSExtraData
{
public:
    ExtraSayToTopicInfo();

    TESTopic* pTopic;                          // 18
    DialogueItem* pItem;                       // 20
    BGSDialogueBranch* pExclusiveBranch;       // 28
    BSSoundHandle SoundHandle;                 // 30
    const BGSSoundOutput* pSoundOutput;        // 38
    const BGSSoundCategory* pCategory;         // 40
    float fVoiceTimer;                         // 48
    float fVoiceLengthTotal;                   // 4C
    bool bVoicePaused;                         // 50
    bool bVoiceDone;                           // 51
    unsigned int SoundID;                      // 54
    NiControllerSequence* pTalkingSequence;    // 58
    RHandleType hLipFile;                      // 60
};

ExtraSayToTopicInfo::ExtraSayToTopicInfo()
    : BSExtraData(0x71), pTopic(0), pItem(0), pExclusiveBranch(0), pSoundOutput(0), pCategory(0), fVoiceTimer(0.0f),
      fVoiceLengthTotal(0.0f), bVoicePaused(false), bVoiceDone(true), SoundID(0), pTalkingSequence(0)
{
}
}   // namespace f4m_1400be910

// @f4 0x1400be970
namespace f4m_1400be970 {
// src: PC_PDB_2019 0x1400be970 (class layouts from the same build)
class TESTopic;
class DialogueItem;
class BGSDialogueBranch;
class BGSSoundOutput;
class BGSSoundCategory;
class NiControllerSequence;

class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

class BSSoundHandle
{
public:
    BSSoundHandle() : unk00(0xffffffff), unk04(false), unk05(0) {}

    uint32_t unk00;    // 00
    bool unk04;   // 04
    int8_t unk05;         // 05
};

struct RHandleType
{
    RHandleType() : unk00(0) {}

    void* unk00;   // 00
};

class ExtraSayToTopicInfo : public BSExtraData
{
public:
    ExtraSayToTopicInfo(DialogueItem* apItem, const BGSSoundOutput* apOutput, const BGSSoundCategory* apCategory);

    TESTopic* pTopic;                          // 18
    DialogueItem* pItem;                       // 20
    BGSDialogueBranch* pExclusiveBranch;       // 28
    BSSoundHandle SoundHandle;                 // 30
    const BGSSoundOutput* pSoundOutput;        // 38
    const BGSSoundCategory* pCategory;         // 40
    float fVoiceTimer;                         // 48
    float fVoiceLengthTotal;                   // 4C
    bool bVoicePaused;                         // 50
    bool bVoiceDone;                           // 51
    unsigned int SoundID;                      // 54
    NiControllerSequence* pTalkingSequence;    // 58
    RHandleType hLipFile;                      // 60
};

ExtraSayToTopicInfo::ExtraSayToTopicInfo(DialogueItem* apItem, const BGSSoundOutput* apOutput, const BGSSoundCategory* apCategory)
    : BSExtraData(0x71), pTopic(0), pItem(apItem), pExclusiveBranch(0), pSoundOutput(apOutput), pCategory(apCategory),
      fVoiceTimer(0.0f), fVoiceLengthTotal(0.0f), bVoicePaused(false), bVoiceDone(true), SoundID(0), pTalkingSequence(0)
{
}
}   // namespace f4m_1400be970

// @f4 0x1400bea70
namespace f4m_1400bea70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_1400bea70(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_1400bea70

// @f4 0x1400bea80
namespace f4m_1400bea80 {
void FUN_1400bea80(unsigned char* owner, unsigned char value)
{
    owner[0x51] = value;
}
}   // namespace f4m_1400bea80

// @f4 0x1400bea90
namespace f4m_1400bea90 {
class ExtraIgnoredBySandbox {
public:
    virtual ~ExtraIgnoredBySandbox();
    void* unk08;
    uint16_t unk10;
    uint8_t type12;
};

ExtraIgnoredBySandbox* FUN_1400bea90(ExtraIgnoredBySandbox* self)
{
    self->type12 = 0x7c;
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->ExtraIgnoredBySandbox::ExtraIgnoredBySandbox();
    return self;
}
}   // namespace f4m_1400bea90

// @f4 0x1400beac0
namespace f4m_1400beac0 {
void* FUN_1400beac0(void* owner)
{
    return owner;
}
}   // namespace f4m_1400beac0

// @f4 0x1400bead0
namespace f4m_1400bead0 {
// Does nothing (an empty override or callback).
void FUN_1400bead0()
{
}
}   // namespace f4m_1400bead0

// @f4 0x1400beae0
namespace f4m_1400beae0 {
// src: PC_PDB_2019 0x1400beae0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class ExtraFollowerSwimBreadcrumb;

class BSExtraData
{
public:
    BSExtraData() : unk08(0), unk10(0), unk12((uint8_t)0x87) {}
    virtual ~BSExtraData();

    uint64_t unk08;   // 08
    uint16_t unk10;   // 10
    uint8_t unk12;   // 12
    uint8_t pad13[0x5];
};

struct BREADCRUMB_STATE
{
    BREADCRUMB_STATE() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

extern NiPoint3 DAT_145c08da0;

class ExtraFollowerSwimBreadcrumbs : public BSExtraData
{
public:
    ExtraFollowerSwimBreadcrumbs();

    BREADCRUMB_STATE eLeaderState;   // 18 BREADCRUMB_STATE
    NiPoint3 LeaderLocation;   // 1C NiPoint3
    unsigned int LeaderNavMeshID;   // 28
    BSSimpleList<ExtraFollowerSwimBreadcrumb*> CrumbList;   // 30
};

ExtraFollowerSwimBreadcrumbs::ExtraFollowerSwimBreadcrumbs()
    : eLeaderState(), LeaderLocation(DAT_145c08da0), LeaderNavMeshID(0)
{
    CrumbList.m_item = 0;
    CrumbList.m_pkNext = 0;
}
}   // namespace f4m_1400beae0

// @f4 0x1400beb40
namespace f4m_1400beb40 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned) throw();

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

struct SwimBreadcrumb;

// Singly linked list whose head node is stored inline (BSSimpleList).
struct BreadcrumbList
{
    SwimBreadcrumb* item;
    BreadcrumbList* next;  // 0x08
};

void FUN_1400aa6f0(BreadcrumbList* list) throw();

// Base of every extra-data entry attached to a reference.
class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;  // 0x08
    uint8_t pad10[0x20];
};

// Breadcrumb trail a follower leaves while swimming.
class ExtraFollowerSwimBreadcrumbs : public BSExtraData
{
public:
    __forceinline ~ExtraFollowerSwimBreadcrumbs()
    {
        for (BreadcrumbList* node = &breadcrumbs; node; node = node->next)
        {
            if (node->item)
                GameHeapFree(node->item);
        }
        FUN_1400aa6f0(&breadcrumbs);
    }

    void FUN_1400beb40();

    BreadcrumbList breadcrumbs;  // 0x30
};

// Destructor: frees every breadcrumb, then the list nodes.
void ExtraFollowerSwimBreadcrumbs::FUN_1400beb40()
{
    this->ExtraFollowerSwimBreadcrumbs::~ExtraFollowerSwimBreadcrumbs();
}
}   // namespace f4m_1400beb40

// @f4 0x1400bebe0
namespace f4m_1400bebe0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();

class MemoryManager
{
public:
    void* Allocate(size_t aSize, uint32_t auiAlignment, bool abAlignmentRequired) throw();
};

static __forceinline void* HeapAllocate(size_t aSize) throw()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)&DAT_1438cc980)->Allocate(aSize, 0, false);
}

class NiPoint3
{
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
};

enum BREADCRUMB_STATE
{
    BREADCRUMB_STATE_NONE = 0,
    BREADCRUMB_STATE_ONE = 1,
    BREADCRUMB_STATE_TWO = 2
};

struct ExtraFollowerSwimBreadcrumb
{
    NiPoint3 StartLocation;
    unsigned int StartNavMeshID;
    NiPoint3 EndLocation;
    unsigned int EndNavMeshID;
    bool bSwimming;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    uint32_t pad10;
    uint32_t pad14;
};

static __forceinline BSSimpleList<ExtraFollowerSwimBreadcrumb*>* MakeNode(BSSimpleList<ExtraFollowerSwimBreadcrumb*>* node, ExtraFollowerSwimBreadcrumb* item) throw()
{
    node->m_item = item;
    node->m_pkNext = 0;
    return node;
}

static __forceinline void AddTail(BSSimpleList<ExtraFollowerSwimBreadcrumb*>* apList, ExtraFollowerSwimBreadcrumb* apItem) throw()
{
    BSSimpleList<ExtraFollowerSwimBreadcrumb*>* last = apList;
    while (last->m_pkNext)
        last = last->m_pkNext;
    if (last->m_item) {
        BSSimpleList<ExtraFollowerSwimBreadcrumb*>* node = (BSSimpleList<ExtraFollowerSwimBreadcrumb*>*)HeapAllocate(sizeof(BSSimpleList<ExtraFollowerSwimBreadcrumb*>));
        last->m_pkNext = node ? MakeNode(node, apItem) : 0;
    } else {
        last->m_item = apItem;
    }
}

class ExtraFollowerSwimBreadcrumbs : public BSExtraData
{
public:
    bool UpdateLeaderInfo(BREADCRUMB_STATE aeLeaderState, NiPoint3 aLeaderLocation, unsigned int aLeaderNavMeshID);

    BREADCRUMB_STATE eLeaderState;                         // 0x18
    NiPoint3 LeaderLocation;                               // 0x1c
    unsigned int LeaderNavMeshID;                          // 0x28
    BSSimpleList<ExtraFollowerSwimBreadcrumb*> CrumbList;  // 0x30
};

// src: PC_PDB_2019 0x1400bebe0
bool ExtraFollowerSwimBreadcrumbs::UpdateLeaderInfo(BREADCRUMB_STATE aeLeaderState, NiPoint3 aLeaderLocation, unsigned int aLeaderNavMeshID)
{
    ScopedMemoryContext scope(0x5e);
    if (aeLeaderState == BREADCRUMB_STATE_NONE)
        return false;
    bool bAdded = false;
    if (aeLeaderState != eLeaderState && eLeaderState != BREADCRUMB_STATE_NONE) {
        ExtraFollowerSwimBreadcrumb* pCrumb = (ExtraFollowerSwimBreadcrumb*)HeapAllocate(sizeof(ExtraFollowerSwimBreadcrumb));
        pCrumb->StartLocation = LeaderLocation;
        pCrumb->StartNavMeshID = LeaderNavMeshID;
        pCrumb->EndLocation = aLeaderLocation;
        pCrumb->EndNavMeshID = aLeaderNavMeshID;
        pCrumb->bSwimming = aeLeaderState == BREADCRUMB_STATE_TWO;
        AddTail(&CrumbList, pCrumb);
        bAdded = true;
    }
    LeaderLocation = aLeaderLocation;
    LeaderNavMeshID = aLeaderNavMeshID;
    eLeaderState = aeLeaderState;
    return bAdded;
}
}   // namespace f4m_1400bebe0

// @f4 0x1400bed90
namespace f4m_1400bed90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* FUN_1400bed90(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_1400bed90

// @f4 0x1400befd0
namespace f4m_1400befd0 {
// src: PC_PDB_2019 0x1400befd0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and static names, bases, layouts, the save helpers' layering)

class TESForm;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveData overload
// used here and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any
// other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0, SaveSimpleData<unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (the virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();
};

// src: PDB 1.10.155 (base)
class TESQuest : public TESForm
{
};

// src: PDB 1.10.155 (the virtual destructor, member, QID, the static uiInvalidAliasIDC; its value from the game's
// code; the size, 0x28)
class BGSBaseAlias
{
public:
    static const unsigned int uiInvalidAliasIDC = 0xFFFFFFFF;

    virtual ~BGSBaseAlias();

    unsigned int QID() const { return uiAliasID; }

private:
    uint8_t unknown008[0x10];
    unsigned int uiAliasID;
    uint8_t unknown01c[0xC];
};

// src: PDB 1.10.155 (base)
class BGSRefAlias : public BGSBaseAlias
{
};

// src: PDB 1.10.155 (members, SaveGame; the size, 0x18)
struct BGSRefAliasInstanceData
{
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    uint8_t unknown010[0x8];
};

// Saves the quest, then the alias's id, or the invalid id when there is no alias. The metadata argument is unused by
// these writes and the game's code shows no value for it: written 0.
void BGSRefAliasInstanceData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(pQuest, 0);
    unsigned int iid = pAlias ? pAlias->QID() : BGSBaseAlias::uiInvalidAliasIDC;
    apSaveGameBuffer->SaveData(&iid, sizeof(iid), 0);
}
}   // namespace f4m_1400befd0
