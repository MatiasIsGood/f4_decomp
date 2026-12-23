// src/f4staging/f4blk_140e80000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x140e87020
namespace f4m_140e87020 {
// Tuning constants shared by the movement sampler.  src: reasoned name
extern "C" float DAT_143719758;
extern "C" float DAT_143719770;
extern "C" float DAT_143719788;
extern "C" float DAT_1437197a0;
extern "C" float DAT_1437197b8;
extern "C" const float DAT_142c81a7c;
extern "C" const char DAT_142c49190[];

float FUN_14123ba50(float a, float b, float c, float d, float e);

// Four state floats sampled from the moving target.  src: reasoned name
struct SampleSource {
    char pad000[0x12c];
    float f12c;
    float f130;
    float f134;
    float f138;
};

// Per-node sampling state; only active nodes are sampled.  src: reasoned name
struct SampleNode {
    uint8_t active;
    char pad001[3];
    float limit;
    char pad008[0x18];
    SampleSource* source;
};

// Link from the root to a sample node.  src: reasoned name
struct ChainLink {
    char pad000[0x28];
    SampleNode* node;
};

// Root of the sampling chain.  src: reasoned name
struct ChainRoot {
    char pad000[0x20];
    ChainLink* link;
};

// Adds one movement sample to the accumulated value.  src: reasoned name
int FUN_140e87020(float** accum, ChainRoot* root)
{
    SampleNode* node = root->link->node;
    if (!node)
        return 1;

    SampleSource* src = node->source;
    if (!src)
        return 1;

    // Inactive nodes are skipped unless they are still closer than the limit.
    if (!node->active) {
        float limit = -DAT_143719758;
        if (limit >= node->limit)
            return 1;
    }

    float* dst = *accum;
    float a = src->f12c;
    float b = src->f130;
    float c = src->f134;
    *dst += FUN_14123ba50(src->f138, DAT_143719770, DAT_143719788, DAT_1437197a0, DAT_1437197b8)
            * ((b + a + c) * DAT_142c81a7c);
    return 1;
}
}   // namespace f4m_140e87020

// @f4 0x140e87420
namespace f4m_140e87420 {
struct Arg1;
struct Object;
struct Type2_0;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	unsigned int u0;
};

unsigned __int64 FUN_140c4eb80(unsigned __int64);
unsigned int FUN_14007bdb0(unsigned __int64);

unsigned int FUN_140e87420(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 r0 = FUN_140c4eb80(apArg1->u0);
	unsigned __int64 v0 = r0;
	unsigned int r1 = FUN_14007bdb0(v0);
	apThis->p0->u0 = apThis->p0->u0 | (unsigned int)r1;
	return 1;
}
}   // namespace f4m_140e87420

// @f4 0x140e87570
namespace f4m_140e87570 {
struct Ref {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125();
    virtual bool IsRestricted();                    // +0x3f0
};
struct Obj {
    char pad0[16];
    unsigned int flags;                             // +0x10
    char pad14[204];
    __int64 location;                               // +0xe0
};
struct Query {
    Ref* ref;                                       // +0x00
    char set[32];                                   // +0x08
    bool strict;                                    // +0x28
};

bool FUN_14023ec30(void*, Obj**);
bool FUN_1403150f0(__int64);
bool FUN_140315110(__int64);
__int64 FUN_14040f1d0(void*);
bool FUN_14047c3f0(Obj*, int);
bool FUN_14047c9a0(Obj*);
bool FUN_14047f770(Obj*, Ref*, bool, int);
bool FUN_140da7680(Ref*, Obj*);
bool FUN_140e8af10(void*, Obj**);

bool FUN_140e87570(Obj* obj, Query* q)
{
    Obj* self = obj;     // obj's own slot is address-taken below
    if (q == 0)
        return false;
    if (self == 0)
        return false;
    unsigned int flags = self->flags;
    if ((unsigned char)(flags >> 5) & 1)
        return false;
    if ((unsigned char)(flags >> 14) & 1)
        return false;
    if ((unsigned char)(flags >> 11) & 1)
        return false;
    if (q->ref->IsRestricted() && !FUN_140da7680(q->ref, self))
        return false;
    if (FUN_140e8af10(q->set, &obj))
        return false;
    if (!FUN_14047c9a0(self) || !FUN_14047c3f0(self, 0) || !FUN_14047f770(self, q->ref, true, 0))
        return false;
    __int64 refCell = FUN_14040f1d0(q->ref);
    if (FUN_14040f1d0(self) != refCell)
        return false;
    __int64 loc = self->location;
    if (q->strict) {
        if (FUN_1403150f0(loc))
            goto add;
        if (q->strict)
            return false;
    }
    if (!FUN_140315110(loc))
        return false;
add:
    FUN_14023ec30(q->set, &obj);
    return false;
}
}   // namespace f4m_140e87570

// @f4 0x140e876b0
namespace f4m_140e876b0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned); // src: symbol map (MemoryManager::Allocate)

struct FormData_140e876b0 {
	uint8_t unk00[0x1a];
	uint8_t type; // 1a
};

struct Form_140e876b0 {
	uint8_t unk00[0x10];
	uint32_t flags; // 10
	uint8_t unk14[0xcc];
	FormData_140e876b0* data; // e0
};

struct Node_140e876b0 {
	Node_140e876b0(Form_140e876b0* item) : form(item), next(0) {}
	Form_140e876b0* form; // 00
	Node_140e876b0* next; // 08
};

extern Form_140e876b0* DAT_145ac7998;
extern Node_140e876b0* DAT_145ac79a0;

void* FUN_14047fc20(Form_140e876b0* form);

bool FUN_140e876b0(Form_140e876b0* form)
{
	if (form && !((uint8_t)(form->flags >> 5) & 1) && !((uint8_t)(form->flags >> 14) & 1) &&
	    form->data->type == 0x20 && FUN_14047fc20(form)) {
		if (DAT_145ac7998) {
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, false);
			Node_140e876b0* node = memory ? new (memory) Node_140e876b0(DAT_145ac7998) : 0;
			node->next = DAT_145ac79a0;
			DAT_145ac79a0 = node;
		}
		DAT_145ac7998 = form;
	}
	return false;
}
}   // namespace f4m_140e876b0

// @f4 0x140e87960
namespace f4m_140e87960 {
// src: reasoned layout from this function: the object whose +0x28 value is released
struct ReleasedValueHolder {
    uint8_t unk00[0x28];
    void* value;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct ReleasedValueEvent {
    uint8_t unk00[0x20];
    ReleasedValueHolder* holder;   // 20
};

void FUN_140d24430(void* value);   // releases the value

// src: the function's name is not known. Releases the holder's +0x28 value (FUN_140d24430), clears it and returns 1.
uint32_t FUN_140e87960(void* owner, ReleasedValueEvent* event)
{
    ReleasedValueHolder* holder = event->holder;
    FUN_140d24430(holder->value);
    holder->value = 0;
    return 1;
}
}   // namespace f4m_140e87960

// @f4 0x140e87990
namespace f4m_140e87990 {
uint64_t FUN_140d24430(uint64_t);

uint32_t FUN_140e87990(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x28);
    FUN_140d24430(value2);
    *reinterpret_cast<uint64_t*>(value1 + 0x28) = 0;
    return 1;
}
}   // namespace f4m_140e87990

// @f4 0x140e879f0
namespace f4m_140e879f0 {
uint64_t FUN_141b97a10(uint64_t, uint64_t);
uint64_t FUN_140e8e6e0(uint64_t);

extern unsigned char DAT_146544208[];

uint32_t FUN_140e879f0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141b97a10(arg2, reinterpret_cast<uintptr_t>(DAT_146544208));
    if (callResult1 == 0) {
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t callResult2 = FUN_140e8e6e0(value2);
    if (callResult2 == 0) {
        return 0;
    }
    *reinterpret_cast<uint64_t*>(callResult2) = callResult1;
    return 0;
}
}   // namespace f4m_140e879f0

// @f4 0x140e87a50
namespace f4m_140e87a50 {
// The third argument's record; only the pointer at +0x30 is used.
// src: reasoned name
struct TargetRecord {
    char pad00[0x30];  // +0x00
    void* target;      // +0x30
};

// The holder whose first field is the value to report.  src: reasoned name
struct ValueHolder {
    void* value;  // +0x00
};

// Reports a value to the target.  src: reasoned name
extern "C" void FUN_140e8b0b0(void* target, void** value);

// Reports the holder's value through the record's target.  src: reasoned name
bool ReportValue(ValueHolder* self, void* unused, TargetRecord* record)
{
    void* value = self->value;
    FUN_140e8b0b0(record->target, &value);
    return true;
}
}   // namespace f4m_140e87a50

// @f4 0x140e87a90
namespace f4m_140e87a90 {
class NiExtraData;
class BSClothExtraData;

class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
};

class NiAVObject : public NiObjectNET
{
};

enum BSVisitControl
{
    BSVISIT_CONTINUE = 0,
    BSVISIT_STOP = 1
};

class lambda_6edc271223f5d7331bb7f2dac675c051;

struct BSTObjectArenaScrapAlloc
{
    void* pAllocator;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(T* apCur, Page* apPage) : pCur(apCur), pPage(apPage) {}
        iterator(const iterator& aRhs) : pCur(aRhs.pCur), pPage(aRhs.pPage) {}
        T& operator*() const { return *pCur; }
        bool operator==(const iterator& aRhs) const { return pCur == aRhs.pCur; }
        bool operator!=(const iterator& aRhs) const { return pCur != aRhs.pCur; }
        iterator& operator++()
        {
            ++pCur;
            if (pCur >= pPage->kItems + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pCur = pPage->kItems;
            }
            return *this;
        }

        T* pCur;
        Page* pPage;
    };

    T* NormalizedEnd() const
    {
        T* pEnd = pWrite;
        if (pTail && pEnd >= pTail->kItems + N && pTail->pNext)
            pEnd = pTail->pNext->kItems;
        return pEnd;
    }

    iterator end() const { return iterator(NormalizedEnd(), 0); }
    iterator begin() const
    {
        return pRead == pWrite ? end() : iterator(pHead ? pRead : 0, pHead);
    }

    __forceinline unsigned int Find(const T aItem) const
    {
        unsigned int uiIndex = 0;
        iterator it = begin();
        iterator itEnd = end();
        for (; it != itEnd; ++uiIndex, ++it) {
            if (*it == aItem)
                return uiIndex;
        }
        return (unsigned int)-1;
    }

private:
    friend class lambda_6edc271223f5d7331bb7f2dac675c051;
    void* Reserve();
public:

    Page* pHead;     // +0x08
    void* pUnk10;    // +0x10
    Page* pTail;     // +0x18
    void* pUnk20;    // +0x20
    T* pWrite;       // +0x28
    T* pRead;        // +0x30
};

extern BSFixedString DAT_146544208;

class lambda_6edc271223f5d7331bb7f2dac675c051
{
public:
    BSVisitControl operator()(NiAVObject* apObj) const;

    BSTObjectArena<BSClothExtraData*, BSTObjectArenaScrapAlloc, 32>& kArena;
};

// src: PC_PDB_2019 0x140e87a90
BSVisitControl lambda_6edc271223f5d7331bb7f2dac675c051::operator()(NiAVObject* apObj) const
{
    BSClothExtraData* pExtra = (BSClothExtraData*)apObj->GetExtraData(DAT_146544208);
    if (pExtra && kArena.Find(pExtra) == (unsigned int)-1) {
        void* pSlot = kArena.Reserve();
        if (pSlot)
            *(BSClothExtraData**)pSlot = pExtra;
    }
    return BSVISIT_CONTINUE;
}
}   // namespace f4m_140e87a90

// @f4 0x140e87bb0
namespace f4m_140e87bb0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140e87bb0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140e87bb0

// @f4 0x140e87c30
namespace f4m_140e87c30 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e87c30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e87c30

// @f4 0x140e87cb0
namespace f4m_140e87cb0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e87cb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e87cb0

// @f4 0x140e87d60
namespace f4m_140e87d60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e87d60(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e87d60

// @f4 0x140e87db0
namespace f4m_140e87db0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e87db0(ManagedObject* const& object)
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
}   // namespace f4m_140e87db0

// @f4 0x140e87e30
namespace f4m_140e87e30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140e87e30(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e87e30

// @f4 0x140e87e50
namespace f4m_140e87e50 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140e87e50(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e87e50

// @f4 0x140e87e80
namespace f4m_140e87e80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e87e80(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e87e80

// @f4 0x140e87ed0
namespace f4m_140e87ed0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e87ed0(ManagedObject* const& object)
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
}   // namespace f4m_140e87ed0

// @f4 0x140e87f90
namespace f4m_140e87f90 {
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
int FUN_140e87f90(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140e87f90

// @f4 0x140e87fd0
namespace f4m_140e87fd0 {
void FUN_1400115b0(void* apArg1);

int FUN_140e87fd0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140e87fd0
