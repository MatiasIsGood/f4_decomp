// src/f4staging/f4blk_1407f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1407f20b0
namespace f4m_1407f20b0 {
struct TESFile;
struct BGSStoryManagerBranchNode;

struct BGSStoryManagerNodeBase
{
    uint8_t pad0[0x10];
    uint32_t formFlags;
    uint8_t pad14[0x6];
    uint8_t formType;
    uint8_t pad1b[0xd];
    BGSStoryManagerBranchNode* pParent;
    BGSStoryManagerNodeBase* pPrevSibling;
    uint32_t iMaxQuests;
    uint32_t iFlags;
    uint8_t Conditions;

    void FUN_1407f20b0();
};

struct BGSStoryManagerBranchNode
{
    uint8_t pad0[0x48];
    BSTArrayHeapAllocator ChildrenAlloc;
    BSTArrayBase ChildrenBase;
};

extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436d5680[];
extern unsigned char DAT_1436d56b0[];

void FUN_14072aae0(void*, BGSStoryManagerNodeBase*);
void FUN_140153d70(void*, unsigned char);
extern "C" TESFile* FUN_140153690(void*, int);
void FUN_1401549f0(uint32_t&, TESFile*);
void* FUN_140152c90(uint32_t);
void FUN_140152bc0(void*);
void FUN_1407f1170(BGSStoryManagerBranchNode*, BGSStoryManagerNodeBase*, int, bool);
bool FUN_140154210(void*);

void BGSStoryManagerNodeBase::FUN_1407f20b0()
{
    if (((uint8_t)(this->formFlags >> 3) & 1) == 0)
    {
        FUN_14072aae0(&this->Conditions, this);
        FUN_140153d70(this, 1);

        uint32_t iparentID = *(uint32_t*)&this->pParent;
        uint32_t isiblingID = *(uint32_t*)&this->pPrevSibling;

        if (iparentID != 0)
        {
            TESFile* file = FUN_140153690(this, -1);
            FUN_1401549f0(iparentID, file);
            void* form = FUN_140152c90(iparentID);
            this->pParent = (BGSStoryManagerBranchNode*)__RTDynamicCast(form, 0, DAT_1436cb140, DAT_1436d5680, 0);
        }

        if (isiblingID != 0)
        {
            TESFile* file = FUN_140153690(this, -1);
            FUN_1401549f0(isiblingID, file);
            void* form = FUN_140152c90(isiblingID);
            this->pPrevSibling = (BGSStoryManagerNodeBase*)__RTDynamicCast(form, 0, DAT_1436cb140, DAT_1436d56b0, 0);
        }

        if (this->pParent != 0)
        {
            FUN_140152bc0(this->pParent);
        }

        if (this->pPrevSibling != 0)
        {
            FUN_140152bc0(this->pPrevSibling);
        }

        BGSStoryManagerBranchNode* parent = this->pParent;
        if (parent != 0)
        {
            if (this->formType != 0x76)
            {
                int idx = -1;
                uint32_t i = 0;
                do
                {
                    if (i >= parent->ChildrenBase.size)
                    {
                        break;
                    }
                    BGSStoryManagerNodeBase** items = (BGSStoryManagerNodeBase**)parent->ChildrenAlloc.data;
                    if (this->pPrevSibling == items[i])
                    {
                        idx = (int)(i + 1);
                    }
                    ++i;
                } while (idx == -1);

                if (idx == -1)
                {
                    FUN_1407f1170(parent, this, -1, false);
                }
                else
                {
                    FUN_1407f1170(parent, this, idx, false);
                }
            }
        }
        else if (iparentID == 0)
        {
            FUN_140154210(this);
        }
    }
}
}   // namespace f4m_1407f20b0

// @f4 0x1407f2240
namespace f4m_1407f2240 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407f2240(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407f2240

// @f4 0x1407f22d0
namespace f4m_1407f22d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407f22d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407f22d0

// @f4 0x1407f22f0
namespace f4m_1407f22f0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407f22f0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407f22f0

// @f4 0x1407f23a0
namespace f4m_1407f23a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407f23a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407f23a0

// @f4 0x1407f23f0
namespace f4m_1407f23f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407f23f0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407f23f0

// @f4 0x1407f2440
namespace f4m_1407f2440 {
class TESObjectREFR;
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    void *SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

class BGSStoryEvent;
class BGSStoryManagerBranchNode;
class BGSStoryManagerQuestNode;
class TESQuest;
class PeriodicUpdateTimer;
class BGSStoryManagerNodeBase;
class BGSStoryManagerTreeForm;

struct ConditionCheckParams {
    TESObjectREFR *actionRef;
    TESObjectREFR *targetRef;
    const void *scopeQuest;
    const BGSStoryEvent *scopeEvent;
    void *rest[10];
    ConditionCheckParams(TESObjectREFR *a, TESObjectREFR *b, const TESForm *c);
};

class TESCondition {
public:
    bool IsTrue(ConditionCheckParams &aParamData) const;
    void *pHead;
};

template <class T> class BSTArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    T &operator[](unsigned i) { return ((T *)allocator.data)[i]; }
};

class BGSStoryManagerTreeVisitor {
public:
    enum VisitControl { kStop = 0, kSkip = 1, kContinue = 2 };
    virtual ~BGSStoryManagerTreeVisitor();
    virtual VisitControl VisitBranchNode(BGSStoryManagerBranchNode &aNode) = 0;
    virtual VisitControl VisitQuestNode(BGSStoryManagerQuestNode &aNode, bool abCanReset) = 0;
    virtual VisitControl VisitQuest(TESQuest &aQuest) = 0;
    virtual void Revert() = 0;
    PeriodicUpdateTimer *timer;
    int currentCursorDepth;
    BGSStoryManagerQuestNode *lastQuestParent;
    BSTArray<BGSStoryManagerTreeForm *> cursorAncestry;
    unsigned queryID;
};

class BGSStoryManagerTreeForm : public TESForm {
public:
    virtual unsigned QChildCount() const;
    virtual BGSStoryManagerTreeForm *GetChild(unsigned aIndex) const;
    virtual TESCondition *QConditions() = 0;
    virtual BGSStoryManagerTreeVisitor::VisitControl AcceptVisitor(BGSStoryManagerTreeVisitor &aVisitor) = 0;
    unsigned lastVisitorID;
};

class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm {
public:
    virtual unsigned GetQuestsStarted() const = 0;
    BGSStoryManagerBranchNode *parent;
    BGSStoryManagerNodeBase *prevSibling;
    unsigned maxQuests;
    unsigned flags;
    TESCondition conditions;
};

class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase {
public:
    BSTArray<BGSStoryManagerNodeBase *> children;
};

class BGSStoryManager {
public:
    enum LOG_ENTRY_TYPE { kEntry3 = 3, kEntry4 = 4 };
    void AddLogEntry(LOG_ENTRY_TYPE aeType, const BGSStoryEvent *apEvent, BGSStoryManagerTreeForm *apForm, BGSStoryManagerNodeBase *apParentForm, bool abConsumedEvent, float afTimePassed, float afTimeUntilReset);
};

namespace BSRandom {
int Int(int aMin, int aMax);
}

extern TESObjectREFR *DAT_145aa4388;
extern BGSStoryManager *DAT_1458d32f8;

class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
    VisitControl VisitBranchNode(BGSStoryManagerBranchNode &aNode);
    unsigned uiEventID;
    const BGSStoryEvent *pEvent;
};

// src: PC_PDB_2019 0x1407f2440
BGSStoryManagerTreeVisitor::VisitControl BGSStoryManagerQuestFinder::VisitBranchNode(BGSStoryManagerBranchNode &aNode) {
    VisitControl result = kContinue;
    if (currentCursorDepth >= 0) {
        BGSStoryManagerTreeForm *cursor = cursorAncestry[currentCursorDepth--];
        result = cursor->AcceptVisitor(*this);
    }
    if (result == kContinue) {
        ConditionCheckParams paramdata(DAT_145aa4388, DAT_145aa4388, 0);
        paramdata.scopeEvent = pEvent;
        unsigned maxQuests;
        if (aNode.QConditions()->IsTrue(paramdata) &&
            ((maxQuests = aNode.maxQuests) == 0 || aNode.GetQuestsStarted() < maxQuests)) {
            DAT_1458d32f8->AddLogEntry(BGSStoryManager::kEntry3, pEvent, &aNode, aNode.parent, false, 0.0f, 0.0f);
            unsigned count = aNode.children.count.size;
            if (aNode.flags & 1) {
                unsigned remaining = count;
                for (unsigned i = 0; i < count; ++i) {
                    BGSStoryManagerNodeBase *child = aNode.children[i];
                    if (child->lastVisitorID == queryID || child->IsDeleted())
                        --remaining;
                }

                while (result == kContinue && remaining) {
                    int pick = BSRandom::Int(0, remaining);
                    for (unsigned i = 0; i < count; ++i) {
                        BGSStoryManagerNodeBase *child = aNode.children[i];
                        if (child->lastVisitorID != queryID && !child->IsDeleted()) {
                            if (pick == 0) {
                                result = child->AcceptVisitor(*this);
                                --remaining;
                                break;
                            }
                            --pick;
                        }
                    }
                }
            } else {
                unsigned i = 0;
                do {
                    if (i >= count)
                        break;
                    BGSStoryManagerNodeBase *child = aNode.children[i];
                    if (child->lastVisitorID != queryID && !child->IsDeleted())
                        result = child->AcceptVisitor(*this);
                    ++i;
                } while (result == kContinue);
            }
        } else {
            DAT_1458d32f8->AddLogEntry(BGSStoryManager::kEntry4, pEvent, &aNode, aNode.parent, false, 0.0f, 0.0f);
        }
    }
    if (result != kSkip)
        aNode.lastVisitorID = queryID;
    return result;
}
}   // namespace f4m_1407f2440
