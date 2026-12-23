// src/f4staging/f4blk_141210000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14121c070
namespace f4m_14121c070 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
void* FUN_14249c410(void* mem);
void FUN_14249c4f0(void* obj);
extern void* DAT_1458ceb18;
extern void* DAT_145a5c770;
}

struct _14121c070_Node {
    long refCount;
};

struct _14121c070_NodePtr {
    _14121c070_Node* ptr;
    _14121c070_NodePtr(_14121c070_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c070_NodePtr() {
        _14121c070_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, p, false);
        }
    }
};

struct _14121c070_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c070_RefPtr {
    _14121c070_Ref* ptr;
    _14121c070_RefPtr(_14121c070_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c070_RefPtr() {
        _14121c070_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool FUN_14248c870(void* map, const _14121c070_RefPtr& a, _14121c070_NodePtr* n);
bool FUN_1411debe0(void* map, void* k, const _14121c070_RefPtr& a, _14121c070_NodePtr* n);
}

// Allocates a tracking node and registers it in both global tables.
// src: reasoned name
bool RegisterTrackingNode_14121c070(_14121c070_Ref** self, void* arg2) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0xb0, 0, false);
    _14121c070_NodePtr node(mem ? (_14121c070_Node*)FUN_14249c410(mem) : 0);
    bool ok = FUN_14248c870(DAT_1458ceb18, *self, &node);
    return ok ? FUN_1411debe0(DAT_145a5c770, arg2, *self, &node) : false;
}
}   // namespace f4m_14121c070

// @f4 0x14121c1e0
namespace f4m_14121c1e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
void* FUN_14249c410(void* mem);
void FUN_14249c4f0(void* obj);
extern void* DAT_1458ceb18;
extern void* DAT_145a5c770;
}

struct _14121c1e0_Node {
    long refCount;
};

struct _14121c1e0_NodePtr {
    _14121c1e0_Node* ptr;
    _14121c1e0_NodePtr(_14121c1e0_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c1e0_NodePtr() {
        _14121c1e0_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, p, false);
        }
    }
};

struct _14121c1e0_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c1e0_RefPtr {
    _14121c1e0_Ref* ptr;
    _14121c1e0_RefPtr(_14121c1e0_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c1e0_RefPtr() {
        _14121c1e0_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool FUN_14248c870(void* map, const _14121c1e0_RefPtr& a, _14121c1e0_NodePtr* n);
bool FUN_1411debe0(void* map, void* k, const _14121c1e0_RefPtr& a, _14121c1e0_NodePtr* n);
}

// Allocates a tracking node and registers it in both global tables.
// src: reasoned name
bool RegisterTrackingNode_14121c1e0(_14121c1e0_Ref** self, void* arg2) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0xb0, 0, false);
    _14121c1e0_NodePtr node(mem ? (_14121c1e0_Node*)FUN_14249c410(mem) : 0);
    bool ok = FUN_14248c870(DAT_1458ceb18, *self, &node);
    return ok ? FUN_1411debe0(DAT_145a5c770, arg2, *self, &node) : false;
}
}   // namespace f4m_14121c1e0

// @f4 0x14121c350
namespace f4m_14121c350 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
void* FUN_14249c410(void* mem);
void FUN_14249c4f0(void* obj);
void FUN_1424c22b0(void* obj, void* sub);
extern void* DAT_1458ceb18;
extern void* DAT_145a5c770;
}

struct _14121c350_Node {
    long refCount;
};

struct _14121c350_NodePtr {
    _14121c350_Node* ptr;
    _14121c350_NodePtr(_14121c350_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c350_NodePtr() {
        _14121c350_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, p, false);
        }
    }
};

struct _14121c350_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c350_Owner {
    uint8_t pad00[0x168];
    _14121c350_Ref* sub;
};

struct _14121c350_OwnerPtr {
    _14121c350_Owner* ptr;
};

struct _14121c350_RefPtr {
    _14121c350_Ref* ptr;
    _14121c350_RefPtr(_14121c350_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c350_RefPtr() {
        _14121c350_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool FUN_14248c870(void* map, const _14121c350_RefPtr& a, _14121c350_NodePtr* n);
bool FUN_1411debe0(void* map, void* k, const _14121c350_RefPtr& a, _14121c350_NodePtr* n);
}

// Attaches owner sub-reference and registers tracking node in both global tables.
// src: reasoned name
bool RegisterOwnerTrackingNode_14121c350(_14121c350_OwnerPtr* owner, void* arg2) {
    _14121c350_Ref* r = owner->ptr->sub;
    _14121c350_RefPtr sub(r);
    FUN_1424c22b0(owner->ptr, r);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0xb0, 0, false);
    _14121c350_NodePtr node(mem ? (_14121c350_Node*)FUN_14249c410(mem) : 0);
    bool ok = FUN_14248c870(DAT_1458ceb18, r, &node);
    return ok ? FUN_1411debe0(DAT_145a5c770, arg2, r, &node) : false;
}
}   // namespace f4m_14121c350

// @f4 0x14121c4f0
namespace f4m_14121c4f0 {
// A reference-counted object whose count sits at 0x08.  src: RTTI layout of NiRefObject (modding community)
class Unknown14121c4f0Object {
public:
    virtual ~Unknown14121c4f0Object();

    int unk08;
};

// Holds a reference to an Unknown14121c4f0Object.
class Unknown14121c4f0Ref {
public:
    Unknown14121c4f0Ref(Unknown14121c4f0Object* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
        }
    }
    Unknown14121c4f0Ref(const Unknown14121c4f0Ref& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
        }
    }
    ~Unknown14121c4f0Ref()
    {
        Unknown14121c4f0Object* held = object;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->unk08))) {
            delete held;
        }
    }

    Unknown14121c4f0Object* object;
};

// A block whose reference count sits at 0x00.
class Unknown14121c4f0Data {
public:
    int unk00;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

Unknown14121c4f0Data* FUN_14249c410(void* memory);
void FUN_14249c4f0(Unknown14121c4f0Data* data);

// Holds a reference to an Unknown14121c4f0Data.
class Unknown14121c4f0DataRef {
public:
    explicit Unknown14121c4f0DataRef(Unknown14121c4f0Data* data) : data(data)
    {
        if (data) {
            _InterlockedIncrement(reinterpret_cast<long*>(&data->unk00));
        }
    }
    ~Unknown14121c4f0DataRef()
    {
        Unknown14121c4f0Data* held = data;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->unk00))) {
            FUN_14249c4f0(held);
            GetMemoryManager().Deallocate(held, false);
        }
    }

    Unknown14121c4f0Data* data;
};

class Unknown14121c4f0Arg;

class Unknown14121c4f0Source {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    Unknown14121c4f0Object* unk168;
};

class Unknown1458ceb18;
extern Unknown1458ceb18* DAT_1458ceb18;
class Unknown145a5c770;
extern Unknown145a5c770* DAT_145a5c770;

void FUN_1424c22b0(Unknown14121c4f0Source* source, Unknown14121c4f0Object* object);
bool FUN_14248c870(Unknown1458ceb18* manager, const Unknown14121c4f0Ref& ref, Unknown14121c4f0DataRef* data);
bool FUN_1411debe0(Unknown145a5c770* owner, Unknown14121c4f0Arg* arg, const Unknown14121c4f0Ref& ref, Unknown14121c4f0DataRef* data);

class Unknown14121c4f0 {
public:
    Unknown14121c4f0Source* unk00;

    bool FUN_14121c4f0(Unknown14121c4f0Arg* arg);
};

bool Unknown14121c4f0::FUN_14121c4f0(Unknown14121c4f0Arg* arg)
{
    Unknown14121c4f0Ref object(unk00->unk168);
    FUN_1424c22b0(unk00, object.object);
    void* memory = GetMemoryManager().Allocate(0xb0, 0, false);
    Unknown14121c4f0DataRef data(memory ? FUN_14249c410(memory) : nullptr);
    bool added = FUN_14248c870(DAT_1458ceb18, Unknown14121c4f0Ref(object), &data);
    return added ? FUN_1411debe0(DAT_145a5c770, arg, object.object, &data) : false;
}
}   // namespace f4m_14121c4f0

// @f4 0x14121c690
namespace f4m_14121c690 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
void* FUN_14249c410(void* mem);
void FUN_14249c4f0(void* obj);
void FUN_1424c22b0(void* obj, void* sub);
extern void* DAT_1458ceb18;
extern void* DAT_145a5c770;
}

struct _14121c690_Node {
    long refCount;
};

struct _14121c690_NodePtr {
    _14121c690_Node* ptr;
    _14121c690_NodePtr(_14121c690_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c690_NodePtr() {
        _14121c690_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, p, false);
        }
    }
};

struct _14121c690_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c690_Owner {
    uint8_t pad00[0x168];
    _14121c690_Ref* sub;
};

struct _14121c690_OwnerPtr {
    _14121c690_Owner* ptr;
};

struct _14121c690_RefPtr {
    _14121c690_Ref* ptr;
    _14121c690_RefPtr(_14121c690_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c690_RefPtr() {
        _14121c690_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool FUN_14248c870(void* map, const _14121c690_RefPtr& a, _14121c690_NodePtr* n);
bool FUN_1411debe0(void* map, void* k, const _14121c690_RefPtr& a, _14121c690_NodePtr* n);
}

// Attaches owner sub-reference and registers tracking node in both global tables.
// src: reasoned name
bool RegisterOwnerTrackingNode_14121c690(_14121c690_OwnerPtr* owner, void* arg2) {
    _14121c690_Ref* r = owner->ptr->sub;
    _14121c690_RefPtr sub(r);
    FUN_1424c22b0(owner->ptr, r);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0xb0, 0, false);
    _14121c690_NodePtr node(mem ? (_14121c690_Node*)FUN_14249c410(mem) : 0);
    bool ok = FUN_14248c870(DAT_1458ceb18, r, &node);
    return ok ? FUN_1411debe0(DAT_145a5c770, arg2, r, &node) : false;
}
}   // namespace f4m_14121c690

// @f4 0x14121c830
namespace f4m_14121c830 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
void* FUN_14249c410(void* mem);
void FUN_14249c4f0(void* obj);
void FUN_1424c22b0(void* obj, void* sub);
extern void* DAT_1458ceb18;
extern void* DAT_145a5c770;
}

struct _14121c830_Node {
    long refCount;
};

struct _14121c830_NodePtr {
    _14121c830_Node* ptr;
    _14121c830_NodePtr(_14121c830_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c830_NodePtr() {
        _14121c830_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, p, false);
        }
    }
};

struct _14121c830_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c830_Owner {
    uint8_t pad00[0x168];
    _14121c830_Ref* sub;
};

struct _14121c830_OwnerPtr {
    _14121c830_Owner* ptr;
};

struct _14121c830_RefPtr {
    _14121c830_Ref* ptr;
    _14121c830_RefPtr(_14121c830_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c830_RefPtr() {
        _14121c830_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool FUN_14248c870(void* map, const _14121c830_RefPtr& a, _14121c830_NodePtr* n);
bool FUN_1411debe0(void* map, void* k, const _14121c830_RefPtr& a, _14121c830_NodePtr* n);
}

// Attaches owner sub-reference and registers tracking node in both global tables.
// src: reasoned name
bool RegisterOwnerTrackingNode_14121c830(_14121c830_OwnerPtr* owner, void* arg2) {
    _14121c830_Ref* r = owner->ptr->sub;
    _14121c830_RefPtr sub(r);
    FUN_1424c22b0(owner->ptr, r);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0xb0, 0, false);
    _14121c830_NodePtr node(mem ? (_14121c830_Node*)FUN_14249c410(mem) : 0);
    bool ok = FUN_14248c870(DAT_1458ceb18, r, &node);
    return ok ? FUN_1411debe0(DAT_145a5c770, arg2, r, &node) : false;
}
}   // namespace f4m_14121c830

// @f4 0x14121c9d0
namespace f4m_14121c9d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
void* FUN_14249c410(void* mem);
void FUN_14249c4f0(void* obj);
void FUN_1424c22b0(void* obj, void* sub);
extern void* DAT_1458ceb18;
extern void* DAT_145a5c770;
}

struct _14121c9d0_Node {
    long refCount;
};

struct _14121c9d0_NodePtr {
    _14121c9d0_Node* ptr;
    _14121c9d0_NodePtr(_14121c9d0_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c9d0_NodePtr() {
        _14121c9d0_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, p, false);
        }
    }
};

struct _14121c9d0_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c9d0_Owner {
    uint8_t pad00[0x168];
    _14121c9d0_Ref* sub;
};

struct _14121c9d0_OwnerPtr {
    _14121c9d0_Owner* ptr;
};

struct _14121c9d0_RefPtr {
    _14121c9d0_Ref* ptr;
    _14121c9d0_RefPtr(_14121c9d0_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c9d0_RefPtr() {
        _14121c9d0_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool FUN_14248c870(void* map, const _14121c9d0_RefPtr& a, _14121c9d0_NodePtr* n);
bool FUN_1411debe0(void* map, void* k, const _14121c9d0_RefPtr& a, _14121c9d0_NodePtr* n);
}

// Attaches owner sub-reference and registers tracking node in both global tables.
// src: reasoned name
bool RegisterOwnerTrackingNode_14121c9d0(_14121c9d0_OwnerPtr* owner, void* arg2) {
    _14121c9d0_Ref* r = owner->ptr->sub;
    _14121c9d0_RefPtr sub(r);
    FUN_1424c22b0(owner->ptr, r);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0xb0, 0, false);
    _14121c9d0_NodePtr node(mem ? (_14121c9d0_Node*)FUN_14249c410(mem) : 0);
    bool ok = FUN_14248c870(DAT_1458ceb18, r, &node);
    return ok ? FUN_1411debe0(DAT_145a5c770, arg2, r, &node) : false;
}
}   // namespace f4m_14121c9d0

// @f4 0x14121cb70
namespace f4m_14121cb70 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void FUN_14249c4f0(SharedObject* object);

inline void SharedObject::Destroy()
{
    FUN_14249c4f0(this);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, this, 0);
}

struct SharedPointer {
    SharedObject* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct CountedBase {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int field_08;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&field_08)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    CountedBase* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->field_08));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int FUN_141224e10();
bool FUN_1411ef000(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool FUN_14121cb70(Owner* owner, const CountedPointer& holder, SharedPointer& shared)
{
    bool result;
    if (holder.object && holder.object->GetType() == FUN_141224e10()) {
        CountedPointer local(holder);
        result = FUN_1411ef000(owner->member, CountedPointer(local), shared);
    } else {
        result = false;
    }
    shared.Release();
    return result;
}
}   // namespace f4m_14121cb70

// @f4 0x14121cc70
namespace f4m_14121cc70 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void FUN_14249c4f0(SharedObject* object);

inline void SharedObject::Destroy()
{
    FUN_14249c4f0(this);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, this, 0);
}

struct SharedPointer {
    SharedObject* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct CountedBase {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int field_08;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&field_08)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    CountedBase* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->field_08));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int FUN_141102890();
bool FUN_1411ef000(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool FUN_14121cc70(Owner* owner, const CountedPointer& holder, SharedPointer& shared)
{
    bool result;
    if (holder.object && holder.object->GetType() == FUN_141102890()) {
        CountedPointer local(holder);
        result = FUN_1411ef000(owner->member, CountedPointer(local), shared);
    } else {
        result = false;
    }
    shared.Release();
    return result;
}
}   // namespace f4m_14121cc70
