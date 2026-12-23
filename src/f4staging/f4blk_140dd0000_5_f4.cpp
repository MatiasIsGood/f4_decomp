// src/f4staging/f4blk_140dd0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Actor.h"

// @f4 0x140dd50b0
namespace f4m_140dd50b0 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
uint32_t FUN_1408213f0(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~TagScope() { DAT_146a8c9c0 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void FUN_140dd50b0(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = FUN_1408213f0(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_140dd50b0

// @f4 0x140dd51e0
namespace f4m_140dd51e0 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
uint32_t FUN_140821280(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~TagScope() { DAT_146a8c9c0 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void FUN_140dd51e0(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = FUN_140821280(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_140dd51e0

// @f4 0x140dd5310
namespace f4m_140dd5310 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
uint32_t FUN_1408210c0(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~TagScope() { DAT_146a8c9c0 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void FUN_140dd5310(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = FUN_1408210c0(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_140dd5310

// @f4 0x140dd5440
namespace f4m_140dd5440 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
uint32_t FUN_140821220(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~TagScope() { DAT_146a8c9c0 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void FUN_140dd5440(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = FUN_140821220(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_140dd5440

// @f4 0x140dd5570
namespace f4m_140dd5570 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
uint32_t FUN_140821430(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~TagScope() { DAT_146a8c9c0 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void FUN_140dd5570(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = FUN_140821430(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_140dd5570

// @f4 0x140dd56a0
namespace f4m_140dd56a0 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
uint32_t FUN_140821340(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~TagScope() { DAT_146a8c9c0 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void FUN_140dd56a0(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = FUN_140821340(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_140dd56a0

// @f4 0x140dd57d0
namespace f4m_140dd57d0 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
uint32_t FUN_1408211f0(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~TagScope() { DAT_146a8c9c0 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void FUN_140dd57d0(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = FUN_1408211f0(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_140dd57d0

// @f4 0x140dd5ee0
namespace f4m_140dd5ee0 {
class NiRTTI;
class bhkWorld;
class NiControllerManager;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

class NiAVObject : public NiObject {
public:
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void SetAppCulled(bool abAppCulled);
    unsigned char pad_0010[0x120 - 0x10];
};

class NiNode : public NiAVObject {
public:
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    void* childrenVtable;
    NiAVObject** childrenBase;
    unsigned short childrenMaxSize;
    unsigned short childrenSize;
};

struct ScatterTableBase {
    ScatterTableBase(void* apSentinel) : capacity(0), freeCount(0), lastFree(0), sentinel(apSentinel), entries(0) {}
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    void* sentinel;
    void* allocatorPad;
    void* entries;
};

extern char DAT_1436d8ca8[];
extern char DAT_1436d8cac[];
extern void FUN_1401952f0(ScatterTableBase* self);
extern void FUN_140195230(ScatterTableBase* self);

struct CloneMap {
    CloneMap() : table(DAT_1436d8ca8) {}
    ~CloneMap() { FUN_140195230(&table); }
    void* pad;
    ScatterTableBase table;
};

struct ProcessMap {
    ProcessMap() : table(DAT_1436d8cac) {}
    ~ProcessMap() { FUN_1401952f0(&table); }
    void* pad;
    ScatterTableBase table;
};

extern unsigned int DAT_145c08ea0;
extern char DAT_1438488fc;

class NiCloningProcess {
public:
    NiCloningProcess()
    {
        eCopyType = DAT_145c08ea0;
        cAppendChar = DAT_1438488fc;
        scale.x = scale.y = scale.z = 1.0f;
    }
    CloneMap cloneMap;
    ProcessMap processMap;
    unsigned int eCopyType;
    char cAppendChar;
    NiPoint3 scale;
};

struct BodyPartData {
    unsigned char pad_0000[0x120];
    unsigned char limbIndex;
};

struct CloneVisitor {
    bhkWorld* pWorld;
    NiNode* pParentNode;
    NiNode* pSkeleton;
    NiCloningProcess& cloning;
    void* pData;
};

extern const NiRTTI DAT_145c08f18;
extern bool FUN_140d9cc00(Actor* self, NiAVObject* apSkin, unsigned char acSegmentIndex);
extern NiControllerManager* FUN_141c0f840(const NiAVObject* apObject);
extern void FUN_14055d060(unsigned int auIndex, NiAVObject* apObj);
extern void FUN_14055d120(NiAVObject* apObj, unsigned int aiShowIndex, unsigned int aiShowSubindex, bool abDisableOthers, bool abRecurse);
extern NiObject* FUN_141b94be0(NiObject* self, NiCloningProcess& kCloning);
extern bool FUN_141daaf90(NiAVObject& arObj);
extern bhkWorld* FUN_1403b49a0(const TESObjectCELL* self);
extern void FUN_140dddf00(NiAVObject* apObj, CloneVisitor& arVisitor);
extern void FUN_14055d0e0(unsigned char auIndex, NiAVObject* apObj);
extern void FUN_1401c1d50(NiNode* apSkeleton, NiAVObject* apSkin, NiNode* apParentNode);
extern void FUN_1401c19e0(NiNode* apSkeleton, NiAVObject* apSkin, NiNode* apParentNode, bool abShowWarnings);

struct DismemberClosure {
    NiAVObject*& rpSkipObject;
    Actor* pActor;
    BodyPartData*& rpPartData;
    bool& rbCripple;
    bool& rbExplode;
    int& riMode;
    NiNode*& rpParentNode;
    NiNode*& rpSkeleton;
    void* pData;
};

enum ForEachResult { kStop, kContinue };

static __forceinline bhkWorld* GetbhkWorld(const Actor* apActor)
{
    return apActor->pParentCell ? FUN_1403b49a0(apActor->pParentCell) : 0;
}

static __forceinline ForEachResult DismemberChild(const DismemberClosure& aClosure, NiAVObject* apChild)
{
    if (apChild != aClosure.rpSkipObject && apChild->GetRTTI() != &DAT_145c08f18 &&
        FUN_140d9cc00(aClosure.pActor, apChild, aClosure.rpPartData->limbIndex)) {
        NiControllerManager* pmanager = FUN_141c0f840(apChild);
        if (aClosure.rbCripple) {
            if (aClosure.rbExplode) {
                FUN_14055d060(aClosure.rpPartData->limbIndex, apChild);
                if (aClosure.riMode)
                    FUN_14055d120(apChild, aClosure.rpPartData->limbIndex, 101, false, false);
            }
            if (!aClosure.riMode)
                apChild->SetAppCulled(true);
        } else if (aClosure.rbExplode && !pmanager) {
            NiCloningProcess cloning;
            NiAVObject* pclone = static_cast<NiAVObject*>(FUN_141b94be0(apChild, cloning));
            FUN_141daaf90(*apChild);
            bhkWorld* pworld = GetbhkWorld(aClosure.pActor);
            CloneVisitor visitor = {
                pworld,
                aClosure.rpParentNode, aClosure.rpSkeleton, cloning, aClosure.pData};
            FUN_140dddf00(pclone, visitor);
            FUN_14055d060(aClosure.rpPartData->limbIndex, apChild);
            FUN_14055d0e0(aClosure.rpPartData->limbIndex, pclone);
            FUN_1401c1d50(aClosure.rpSkeleton, pclone, aClosure.rpParentNode);
            aClosure.rpSkeleton->AttachChild(pclone, true);
            FUN_1401c19e0(aClosure.rpSkeleton, pclone, aClosure.rpSkeleton, false);
            FUN_14055d120(pclone, aClosure.rpPartData->limbIndex, 100, false, false);
            FUN_14055d120(apChild, aClosure.rpPartData->limbIndex, 101, false, false);
        }
    }
    return kContinue;
}

struct ChildIterator {
    const NiNode* pNode;
    unsigned int uiIndex;

    explicit ChildIterator(const NiNode* apNode) : pNode(apNode), uiIndex(0) {}
    void Advance() { ++uiIndex; }
    bool Read(NiAVObject*& arpChild) const
    {
        if (uiIndex >= pNode->childrenSize)
            return false;
        arpChild = pNode->childrenBase[uiIndex];
        return true;
    }
};

// src: PC_PDB_2019 0x140dd5ee0
ForEachResult FUN_140dd5ee0(const NiNode* self, const DismemberClosure& aFunctor)
{
    NiAVObject* pchild;
    for (ChildIterator it(self); it.Read(pchild); it.Advance()) {
        if (pchild && DismemberChild(aFunctor, pchild) == kStop)
            return kStop;
    }
    return kContinue;
}
}   // namespace f4m_140dd5ee0
