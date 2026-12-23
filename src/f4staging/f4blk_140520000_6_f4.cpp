// src/f4staging/f4blk_140520000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140526080
namespace f4m_140526080 {
class BSReadWriteLock {
public:
    unsigned state[2];
};
extern void FUN_141b10930(BSReadWriteLock *self);
extern void FUN_141b10bf0(BSReadWriteLock *self);

struct BSAutoReadLock {
    BSReadWriteLock *pLock;
    explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { FUN_141b10930(pLock); }
    ~BSAutoReadLock() {
        if (pLock)
            FUN_141b10bf0(pLock);
    }
};

class VirtualMachine {
public:
    virtual ~VirtualMachine();
    long uiRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T *pOld = pObject;
        if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
            delete pOld;
    }
    BSTSmartPointer &operator=(T *apObject) {
        T *pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            pObject = apObject;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    operator T *() const { return pObject; }
    T *pObject;
};

struct HandlePolicy {
    char data;
};

class GameVM {
public:
    char pad00[0xb0];
    VirtualMachine *pVM;
    char padb8[0x1e0 - 0xb8];
    HandlePolicy handlePolicy;
    static GameVM *GetSingleton();
};
extern GameVM *DAT_1458d3308;
inline GameVM *GameVM::GetSingleton() { return DAT_1458d3308; }

class BGSInventoryItem;
class TESBoundObject;
class TESContainer;

struct InventoryVarsFunctor {
    HandlePolicy &rPolicy;
    BSTSmartPointer<VirtualMachine> &rspVM;
    char (&rBuffer)[0x200];
};
struct StackVarsFunctor {
    TESBoundObject *&rpObject;
    HandlePolicy &rPolicy;
    BSTSmartPointer<VirtualMachine> &rspVM;
    char (&rBuffer)[0x200];
};

class BGSInventoryItem {
public:
    TESBoundObject *pObject;
    void *pStackData;
    static BGSInventoryItem &GetScratchItem();
};
extern BGSInventoryItem &FUN_1401a5f80();

struct BGSInventoryList {
    char events[0x58];
    struct Items : BSTArrayHeapAllocator, BSTArrayBase {
        bool empty() const { return size == 0; }
        BGSInventoryItem *begin() const { return empty() ? 0 : static_cast<BGSInventoryItem *>(data); }
        BGSInventoryItem *end() const { return empty() ? 0 : static_cast<BGSInventoryItem *>(data) + size; }
        struct Iterator {
            BGSInventoryItem *ptr;
            explicit Iterator(BGSInventoryItem *p) : ptr(p) {}
            BGSInventoryItem &operator*() const { return *ptr; }
            void operator++() { ++ptr; }
            bool operator!=(const Iterator &other) const { return ptr != other.ptr; }
        };
    } DataA;
    float fCachedWeight;
    unsigned hOwner;
    BSReadWriteLock RWLock;
};

class TESObjectREFR {
public:
    char pad00[0xf8];
    BGSInventoryList *pInventoryList;
};

struct ContainerVisitor {
    BGSInventoryItem &rScratch;
    const InventoryVarsFunctor &rVisit;
};

extern TESContainer *FUN_1404011f0(const TESObjectREFR *self);
extern void FUN_14053f5d0(TESContainer *apContainer, const ContainerVisitor &arVisitor);
extern void FUN_140540610(BGSInventoryItem *apItem, const StackVarsFunctor &arVisit);

class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
extern bool FUN_1404e37d0(const SCRIPT_PARAMETER *arg0, const char *arg1, unsigned int &arg2, TESObjectREFR *arg3,
                          TESObjectREFR *arg4, Script *arg5, ScriptLocals *arg6, ...);

class Script {
public:
    static bool ShowInventoryVarsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                          TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                          ScriptLocals *apScriptLocals, float &afReturnValue, unsigned &auiOffset);
};

// src: PC_PDB_2019 0x140526080
bool Script::ShowInventoryVarsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                       TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                       ScriptLocals *apScriptLocals, float &afReturnValue, unsigned &auiOffset) {
    char papyrusVarAndScriptName[0x200] = "";
    if (apRefObject &&
        FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                      papyrusVarAndScriptName)) {
        BSTSmartPointer<VirtualMachine> spvm;
        spvm = GameVM::GetSingleton()->pVM;
        InventoryVarsFunctor visit = {GameVM::GetSingleton()->handlePolicy, spvm, papyrusVarAndScriptName};
        BGSInventoryList *list = apRefObject->pInventoryList;
        if (list) {
            BSAutoReadLock lock(list->RWLock);
            for (BGSInventoryList::Items::Iterator it(list->DataA.begin()), end(list->DataA.end()); it != end; ++it) {
                BGSInventoryItem &item = *it;
                TESBoundObject *pObject = item.pObject;
                if (pObject) {
                    StackVarsFunctor stackVisit = {pObject, visit.rPolicy, visit.rspVM, visit.rBuffer};
                    FUN_140540610(&item, stackVisit);
                }
            }
        } else if (TESContainer *container = FUN_1404011f0(apRefObject)) {
            ContainerVisitor v = {FUN_1401a5f80(), visit};
            FUN_14053f5d0(container, v);
        }
    }
    return true;
}
}   // namespace f4m_140526080

// @f4 0x140526c00
namespace f4m_140526c00 {
// src: F03 script command ABI; target BSFixedString constructor/destructor symbols.
struct BSFixedString{const char* value;BSFixedString(const char*);~BSFixedString();};struct Manager{void FUN_14204cb90(const BSFixedString&,unsigned);};extern Manager* DAT_1458d0ac8;extern bool FUN_1404e37d0(void*,void*,unsigned*,void*,void*,void*,void*,...);
bool FUN_140526c00(void* params,void* data,void* object,void* containing,void* script,void* events,double* result,unsigned* offset){char text[0x104];if(!FUN_1404e37d0(params,data,offset,object,containing,script,events,text))return false;Manager* manager=DAT_1458d0ac8;manager->FUN_14204cb90(BSFixedString(text),1);return true;}
}   // namespace f4m_140526c00
