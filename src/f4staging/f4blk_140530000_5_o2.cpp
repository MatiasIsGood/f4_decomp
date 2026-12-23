// src/f4staging/f4blk_140530000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <memory>

// @f4 0x140535000
namespace f4m_140535000 {
// Same code as 0x1400e33f0 (matched). Original name unknown.

extern void* DAT_1458e0ae0;
void FUN_141262e90(void*, void*);

void FUN_140535000(void* apArg1)
{
    FUN_141262e90(DAT_1458e0ae0, apArg1);
}
}   // namespace f4m_140535000

// @f4 0x140535050
namespace f4m_140535050 {
struct SceneObject;
struct SceneDispatch {
    void (*otherMethods[45])();
    void (*setVisible)(SceneObject*, bool);
};

struct SceneObject {
    SceneDispatch* dispatch;
    uint64_t state;
    const char* name;
};

struct MarkerSettings {
    uint32_t mode;
};

extern const char* FUN_141b41fe0(const char* const*);
extern const void* FUN_140053f30(const char*, const char*);
extern void FUN_142822030(SceneObject*, void*, bool);
extern void FUN_1428224b0(SceneObject*);

struct MarkerVisitor {
    const MarkerSettings* settings;
    void* hiddenMaterial;
    void* alternateMaterial;

    void FUN_140535050(SceneObject* object);
};

void MarkerVisitor::FUN_140535050(SceneObject* object)
{
    const char* name = FUN_141b41fe0(&object->name);
    if (name && FUN_140053f30(name, "EditorMarker")) {
        return;
    }

    object->dispatch->setVisible(object, false);
    switch (settings->mode) {
    case 2:
        return FUN_142822030(object, alternateMaterial, true);
    case 1:
        FUN_142822030(object, hiddenMaterial, false);
        return object->dispatch->setVisible(object, true);
    case 0:
        FUN_1428224b0(object);
        break;
    }
}
}   // namespace f4m_140535050

// @f4 0x140535330
namespace f4m_140535330 {
void FUN_140545fb0(void*, void*);

int FUN_140535330(void* apArg1, void* apArg2)
{
    FUN_140545fb0(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace f4m_140535330

// @f4 0x140535370
namespace f4m_140535370 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void FUN_140535050(unsigned __int64);

unsigned int FUN_140535370(Object* apThis)
{
	FUN_140535050(apThis->u0);
	return 0;
}
}   // namespace f4m_140535370

// @f4 0x140535660
namespace f4m_140535660 {
uint64_t FUN_1407f9480(uint64_t, uint64_t);

extern uint64_t DAT_1458d0778;

uint32_t FUN_140535660(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0xf4);
    if ((value1 & 1) != 0) {
        return 1;
    }
    const uint64_t value2 = DAT_1458d0778;
    FUN_1407f9480(value2, arg1);
    return 1;
}
}   // namespace f4m_140535660

// @f4 0x140535690
namespace f4m_140535690 {
// src: modding community (BSTArray over the shared allocator and base, with its iterator)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESQuest;

// src: PC_PDB_2019 (TESQuestStage)
class TESQuestStage
{
public:
    bool SetDone(TESQuest* apQuest, bool abDone);
};

enum QUEST_OBJECTIVE_STATE
{
    QUEST_OBJECTIVE_STATE_DORMANT = 0,
    QUEST_OBJECTIVE_STATE_DISPLAYED = 1,
    QUEST_OBJECTIVE_STATE_COMPLETED = 2,
    QUEST_OBJECTIVE_STATE_COMPLETED_DISPLAYED = 3,
};

// src: PC_PDB_2019 (BGSQuestObjective)
class BGSQuestObjective
{
public:
    void SetState(QUEST_OBJECTIVE_STATE aeState);
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
};

// src: PC_PDB_2019 (TESQuest: its stages at 0x100, its objectives at 0x118)
class TESQuest : public TESForm
{
public:
    char cData008[0x100 - 0x08];
    BSTArray<TESQuestStage*> StagesA;          // 0x100
    BSTArray<BGSQuestObjective*> ObjectivesA;  // 0x118
};

namespace
{
    // Marks every stage of a quest done and shows every objective completed.
    // src: PC_PDB_2019 0x140535690
    BSContainer::ForEachResult CompleteAllQuestStagesFunctor(TESForm* apForm)
    {
        TESQuest* pQuest = static_cast<TESQuest*>(apForm);
        for (BSTArray<TESQuestStage*>::iterator it = pQuest->StagesA.begin(), itEnd = pQuest->StagesA.end(); it != itEnd; ++it)
            (*it)->SetDone(pQuest, true);
        for (BSTArray<BGSQuestObjective*>::iterator it = pQuest->ObjectivesA.begin(), itEnd = pQuest->ObjectivesA.end(); it != itEnd; ++it)
        {
            BGSQuestObjective* pObjective = *it;
            pObjective->SetState(QUEST_OBJECTIVE_STATE_DISPLAYED);
            pObjective->SetState(QUEST_OBJECTIVE_STATE_COMPLETED_DISPLAYED);
        }
        return BSContainer::Continue;
    }
}
}   // namespace f4m_140535690

// @f4 0x140535770
namespace f4m_140535770 {
extern "C" {
    void FUN_1405f90b0(void* param_rcx, void* param_rdx, uint8_t param_r8);
}

int32_t FUN_140535770(void* param_rcx, void* param_rdx)
{
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_rdx_val = param_rdx;

    FUN_1405f90b0(param_rdx_val, param_rcx_deref, 1);

    return 1;
}
}   // namespace f4m_140535770

// @f4 0x1405357b0
namespace f4m_1405357b0 {
void FUN_140577840(void*, int);

int FUN_1405357b0(void* apArg1, void* apArg2)
{
    FUN_140577840(apArg2, 1);
    FUN_140577840(apArg2, 3);
    return 1;
}
}   // namespace f4m_1405357b0

// @f4 0x1405357f0
namespace f4m_1405357f0 {
void FUN_140623660(void*);

int FUN_1405357f0(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_140623660(apArg1);
    }
    return 1;
}
}   // namespace f4m_1405357f0

// @f4 0x140535810
namespace f4m_140535810 {
// src: reasoned name. A node with a BSTArray of child nodes at +0x50.
class TreeNode {
public:
    static uint32_t FUN_1405357f0(TreeNode* node);  // visits one child (null-safe), returns 1 to go on
    static uint32_t FUN_140535810(TreeNode* node);

    char unk00[0x50];
    TreeNode** children;     // 50
    uint32_t childCapacity;  // 58
    uint32_t pad5c;          // 5c
    uint32_t childCount;     // 60
};

// Visits the node's children until one asks to stop; a null node is skipped.
uint32_t TreeNode::FUN_140535810(TreeNode* node)
{
    if (node) {
        uint32_t i = 0;
        uint32_t result;
        do {
            if (i >= node->childCount) {
                break;
            }
            result = FUN_1405357f0(node->children[i]);
            ++i;
        } while (result == 1);
    }
    return 1;
}
}   // namespace f4m_140535810

// @f4 0x140535860
namespace f4m_140535860 {
struct ReadWriteLock;
struct Notifier;
struct FlagSet;

// Shared record guarded by its lock.
struct GuardedRecord
{
    void* vtable;
    uint8_t flags[0x18];  // 0x08
    uint64_t lock;        // 0x20
};

// Reference whose record and notifier this function touches.
struct RecordOwner
{
    uint8_t headerData[0x100];
    GuardedRecord* record;  // 0x100
    uint8_t ownerData[0x1f8];
    Notifier* notifier;     // 0x300
};

void FUN_140e3b320(Notifier* notifier, bool value);
void FUN_141b109b0(ReadWriteLock* lock);
void FUN_141b10c00(ReadWriteLock* lock);
void FUN_1400804c0(FlagSet* flags, uint8_t flag) throw();

// Holds the write lock for the scope.
struct AutoWriteLock
{
    ReadWriteLock* lock;

    explicit AutoWriteLock(ReadWriteLock* l) : lock(l) { FUN_141b109b0(lock); }
    ~AutoWriteLock()
    {
        if (lock)
            FUN_141b10c00(lock);
    }
};

// Resets the owner's notifier and sets flag 0x6f on its record under the record's write lock.
void FUN_140535860(void* context, RecordOwner* owner)
{
    if (owner->notifier)
        FUN_140e3b320(owner->notifier, false);

    GuardedRecord* record = owner->record;
    AutoWriteLock guard(reinterpret_cast<ReadWriteLock*>(&record->lock));
    FUN_1400804c0(reinterpret_cast<FlagSet*>(record->flags), 0x6f);
}
}   // namespace f4m_140535860

// @f4 0x1405358c0
namespace f4m_1405358c0 {
uint64_t FUN_14067abf0(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t, uint8_t, uint32_t, uint64_t);

extern unsigned char DAT_142c9ee58[];

uint64_t FUN_1405358c0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg3);
    outputValue1 = value1;
    FUN_14067abf0(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1), arg4, 1, static_cast<uint8_t>(0), 0, static_cast<uint64_t>(0));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c9ee58);
    return arg1;
}
}   // namespace f4m_1405358c0

// @f4 0x140535910
namespace f4m_140535910 {
struct Actor;
struct ActorProcess;
struct ActorUpdate;
struct SceneObject;
struct SceneOwner;

struct ReferenceCount
{
    virtual void Retain();
    virtual void DeleteThis();

    long countAndFlags;

    void Release()
    {
        if ((_InterlockedDecrement(&countAndFlags) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct ObjectReference
{
    void* operations;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t formType;
    uint8_t formState;
    uint32_t changeFlags;
    ReferenceCount lifetime;

    Actor* AsActor()
    {
        return formType == 0x41 ? reinterpret_cast<Actor*>(this) : 0;
    }
};

struct ActorOperations
{
    void* referenceOperations[130];
    SceneObject* (*GetAttachment)(Actor* actor);
    void* actorOperations[9];
    SceneObject* (*GetSceneRoot)(Actor* actor);
};

struct Actor
{
    ActorOperations* operations;
    uint64_t actorState[95];
    ActorProcess* process;
};

struct SceneObjectOperations
{
    void* objectOperations[4];
    void* (*GetSceneNode)(SceneObject* object);
};

struct SceneOwnerOperations
{
    void* ownerOperations[61];
    void (*RemoveAttachment)(SceneOwner* owner, SceneObject* object);
};

struct SceneOwner
{
    SceneOwnerOperations* operations;
};

struct SceneObject
{
    SceneObjectOperations* operations;
    uint64_t objectState[4];
    SceneOwner* owner;
};

struct SceneUpdate
{
    float time;
    void* camera;
    void* context;
    uint32_t flags;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct ActorUpdate
{
    uint64_t updateState[13];
    ReferenceHandle actorHandle;
};

bool FUN_14000ac90(const ReferenceHandle* handle, ObjectReference** result);
void FUN_141bbfa70(SceneObject* attachment, SceneObject* replacement);
void FUN_140e78a30(ActorProcess* process, SceneObject* replacement);
void FUN_14067adc0(ActorUpdate* update, ObjectReference* reference);
void FUN_141ba3be0(SceneObject* root, SceneUpdate* update);

void FUN_140535910(ActorUpdate* update)
{
    ReferenceHandle handle = update->actorHandle;
    ObjectReference* resolved = 0;
    FUN_14000ac90(&handle, &resolved);
    ObjectReference* reference = resolved;
    if (reference)
    {
        Actor* typed = resolved->AsActor();
        if (typed)
        {
            Actor* actor = reference->AsActor();
            ActorProcess* process = actor->process;
            SceneObject* root = actor->operations->GetSceneRoot(actor);
            if (root && root->operations->GetSceneNode(root))
            {
                SceneObject* attachment = actor->operations->GetAttachment(actor);
                if (attachment && attachment->owner)
                {
                    FUN_141bbfa70(attachment, 0);
                    FUN_140e78a30(process, 0);
                    attachment->owner->operations->RemoveAttachment(attachment->owner, attachment);
                }
            }

            FUN_14067adc0(update, reference);
            if (root)
            {
                SceneUpdate scene;
                scene.time = 0.0f;
                scene.camera = 0;
                scene.context = 0;
                scene.flags = 0;
                FUN_141ba3be0(root, &scene);
            }
        }
        reference->lifetime.Release();
    }
}
}   // namespace f4m_140535910

// @f4 0x140535a60
namespace f4m_140535a60 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ResourceStream
{
    typedef void (*DeleteFn)(ResourceStream*, uint32_t);

    DeleteFn* dispatch;
    size_t position;
    void* resource;
    void* readBuffer;
    size_t length;
    uint32_t openResult;
};

ResourceStream* FUN_141b93740(ResourceStream* stream, const char* path, bool writable,
                              const char* root, bool useBufferedReads);
uint32_t FUN_141b7d520(const char* path, void* location, bool writable);

inline ResourceStream* AllocateResourceStream()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<ResourceStream*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(ResourceStream), 0, false));
}

ResourceStream* FUN_140535a60(const char* path)
{
    ResourceStream* memory = AllocateResourceStream();
    ResourceStream* stream = memory ? FUN_141b93740(memory, path, false, 0, false) : 0;
    if (stream->openResult == 1 && FUN_141b7d520(path, 0, false) == 0)
    {
        stream->dispatch[0](stream, 1);
        ResourceStream* replacement = AllocateResourceStream();
        if (replacement)
            return FUN_141b93740(replacement, path, false, 0, false);
        return 0;
    }
    return stream;
}
}   // namespace f4m_140535a60

// @f4 0x140535b60
namespace f4m_140535b60 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern char DAT_142c9c148[];
extern class UIMessageQueue* DAT_1458d0ac8;

class BSFixedString;
enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_ZERO = 0 };

void* FUN_140535a60(char const* fileName) throw();
void FUN_14125bde0() throw();
void FUN_141b0f450(char* manager, unsigned int* state) throw();
void* FUN_141b0efd0(void* manager, unsigned long long size, unsigned int alignment, bool aligned) throw();
BSFixedString const& FUN_14204aad0() throw();

class UIMessage
{
protected:
    UIMessage() throw();
public:
    virtual ~UIMessage();

    char pad08[0x10];       // 0x08
};

// src: RTTI
class ConsoleData : public UIMessage
{
public:
    ConsoleData() throw() : type(5), field20(0), field28(0), pData(0) {}
    virtual ~ConsoleData();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
    }

    unsigned int type;      // 0x18
    unsigned int pad1c;
    void* field20;          // 0x20
    unsigned int field28;   // 0x28
    unsigned int pad2c;
    void* pData;            // 0x30
};

class UIMessageQueue
{
public:
    template <class T>
    void AddMessage(BSFixedString const& name, UI_MESSAGE_TYPE type, std::unique_ptr<T>& message) throw();
};

// src: PC_PDB_2019 0x140535b60
void RunBatch(char const* apFileName)
{
    void* pdata = FUN_140535a60(apFileName);
    FUN_14125bde0();
    ConsoleData* p = new ConsoleData;
    p->pData = pdata;
    p->type = 2;
    std::unique_ptr<ConsoleData> message(p);
    UIMessageQueue* queue = DAT_1458d0ac8;
    queue->AddMessage<ConsoleData>(FUN_14204aad0(), UI_MESSAGE_TYPE_ZERO, message);
}
}   // namespace f4m_140535b60

// @f4 0x140535c40
namespace f4m_140535c40 {
struct Target;
void FUN_14053c7b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140535c40(Target** slot)
{
    FUN_14053c7b0(*slot);
    return 1;
}
}   // namespace f4m_140535c40

// @f4 0x140535c70
namespace f4m_140535c70 {
struct Target;
void FUN_14053c7b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140535c70(Target** slot)
{
    FUN_14053c7b0(*slot);
    return 1;
}
}   // namespace f4m_140535c70

// @f4 0x140535f90
namespace f4m_140535f90 {
extern "C" void* DAT_1458e0ae0;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern "C" void FUN_141262e90(void* logger, const char* format, ...);

// The form object's virtual table: the display-name accessor sits at +0xd0.
// src: reasoned name
struct FormVtbl {
    void* unused[0x1a];
    void (*getDisplayName)(void* self, char* buffer, uint32_t size);
};

// Emits one debug line describing a form.  src: reasoned name
int FUN_140535f90(void* unused, uint32_t formId, void* form)
{
    char buffer[0x104];
    memset(buffer, 0, 0x104);

    if (form != NULL) {
        FormVtbl* vtbl = *(FormVtbl**)form;
        vtbl->getDisplayName(form, buffer, 0x104);
    } else {
        FormatTextBuffer(buffer, 0x104, "<UNKNOWN TEMP FORM>");
    }

    FUN_141262e90(DAT_1458e0ae0, "-(%08X) : %s", formId, buffer);
    return 1;
}
}   // namespace f4m_140535f90
