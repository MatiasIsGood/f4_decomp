// src/f4staging/f4blk_1411b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x1411b6120
namespace f4m_1411b6120 {
struct Ref {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    Ref* ptr;
    SmartPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        Ref* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* DAT_145a5c770;
extern "C" bool FUN_1411de900(void*, void*, const SmartPtr& p);
bool FUN_1411b6120(Ref** self, void* arg2) {
    return FUN_1411de900(DAT_145a5c770, arg2, SmartPtr(*self));
}
}   // namespace f4m_1411b6120

// @f4 0x1411b6170
namespace f4m_1411b6170 {
struct Ref {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    Ref* ptr;
    SmartPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        Ref* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* DAT_145a5c770;
extern "C" bool FUN_1411de900(void*, void*, const SmartPtr& p);
bool FUN_1411b6170(Ref** self, void* arg2) {
    return FUN_1411de900(DAT_145a5c770, arg2, SmartPtr(*self));
}
}   // namespace f4m_1411b6170

// @f4 0x1411b61c0
namespace f4m_1411b61c0 {
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>>::Queue  // src: PDB 1.10.155

extern unsigned __int64 DAT_145a5c770;

struct PathRequestObject  // src: PDB 1.10.155
{
    virtual ~PathRequestObject() {}  // vtable slot 0: scalar deleting destructor
    volatile long m_uiRefCount;      // 0x08
};

extern bool FUN_1411de900(unsigned __int64 manager, void* path, PathRequestObject** request);

struct CombatPathRequest  // src: PDB 1.10.155
{
    PathRequestObject* spRequestPtr;  // 0x00: spRequest.pPtr
};

bool FUN_1411b61c0(CombatPathRequest* self, void* apPath)
{
    PathRequestObject* request = self->spRequestPtr;
    PathRequestObject* held = request;
    if (request != nullptr)
        _InterlockedIncrement(&request->m_uiRefCount);

    bool queued = FUN_1411de900(DAT_145a5c770, apPath, &held);

    PathRequestObject* release = held;
    bool result = queued;
    if (release != nullptr && _InterlockedDecrement(&release->m_uiRefCount) == 0)
        delete release;

    return result;
}
}   // namespace f4m_1411b61c0

// @f4 0x1411b6210
namespace f4m_1411b6210 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1411b6210(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411b6210

// @f4 0x1411b6270
namespace f4m_1411b6270 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1411b6270(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411b6270

// @f4 0x1411b62d0
namespace f4m_1411b62d0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1411b62d0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411b62d0

// @f4 0x1411b6330
namespace f4m_1411b6330 {
// Reference-counted path request object.
class CombatPathRequest
{
public:
    virtual ~CombatPathRequest();

    long refCount;
};

// Intrusive smart pointer to a path request.
class CombatPathRequestPtr
{
public:
    explicit CombatPathRequestPtr(CombatPathRequest* object) : ptr(object)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~CombatPathRequestPtr()
    {
        CombatPathRequest* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    CombatPathRequest* ptr;
};

struct CombatPath {
    const void* const* vtable;
    uint8_t unknown08[0x90];
    CombatPathRequest* request;
};

extern void* DAT_145a5c770;

bool FUN_1411de900(void* manager, CombatPath* path, CombatPathRequestPtr* request) throw();

// src: reasoned name (hands the path and its current request to the global pathing manager)
bool FUN_1411b6330(CombatPath* path)
{
    CombatPathRequestPtr request(path->request);
    return FUN_1411de900(DAT_145a5c770, path, &request);
}
}   // namespace f4m_1411b6330

// @f4 0x1411b6390
namespace f4m_1411b6390 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1411b6390(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411b6390

// @f4 0x1411b63f0
namespace f4m_1411b63f0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1411b63f0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411b63f0

// @f4 0x1411b6450
namespace f4m_1411b6450 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1411b6450(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411b6450

// @f4 0x1411b64b0
namespace f4m_1411b64b0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1411b64b0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411b64b0

// @f4 0x1411b6510
namespace f4m_1411b6510 {
// CombatPathT<...>::QueueRequest  // src: PDB 1.10.155

extern unsigned __int64 DAT_145a5c770;

struct PathRequestObject  // src: PDB 1.10.155
{
    virtual ~PathRequestObject() {}  // vtable slot 0: scalar deleting destructor
    volatile long m_uiRefCount;      // 0x08
};

extern bool FUN_1411de900(unsigned __int64 manager, void* path, PathRequestObject** request);

struct CombatPath  // src: PDB 1.10.155
{
    char pad[0x78];
    PathRequestObject* spRequestPtr;  // 0x78: spRequest.pPtr
};

bool FUN_1411b6510(CombatPath* self)
{
    PathRequestObject* request = self->spRequestPtr;
    PathRequestObject* held = request;
    if (request != nullptr)
        _InterlockedIncrement(&request->m_uiRefCount);

    bool queued = FUN_1411de900(DAT_145a5c770, self, &held);

    PathRequestObject* release = held;
    bool result = queued;
    if (release != nullptr && _InterlockedDecrement(&release->m_uiRefCount) == 0)
        delete release;

    return result;
}
}   // namespace f4m_1411b6510

// @f4 0x1411b6570
namespace f4m_1411b6570 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1411b6570(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411b6570

// @f4 0x1411b65d0
namespace f4m_1411b65d0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1411b65d0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411b65d0

// @f4 0x1411b6630
namespace f4m_1411b6630 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1411b6630(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411b6630

// @f4 0x1411b6700
namespace f4m_1411b6700 {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void FUN_141196280(void* element, void* arg);

// Resolves the source's element and forwards it.
void FUN_1411b6700(void* unused, LookupSource* source, void* arg)
{
    FUN_141196280(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_1411b6700

// @f4 0x1411b6720
namespace f4m_1411b6720 {
struct SaveBuffer
{
	void FUN_14108bbf0(void* a_value);
};

struct SearchState
{
	void FUN_140e8f060(SaveBuffer* a_buffer);  // save
};

struct SearchNodeData
{
	void*       target;  // 00
	SearchState state;   // 08
};

struct BehaviorContext
{
	uint8_t* stack;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint32_t frame;  // 120
};

// src: RTTI owner (CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>, virtual function slot 6) - saves node data
class CombatBehaviorTreeNodeSearch
{
public:
	void FUN_1411b6720(BehaviorContext* a_context, SaveBuffer* a_buffer);
};

void CombatBehaviorTreeNodeSearch::FUN_1411b6720(BehaviorContext* a_context, SaveBuffer* a_buffer)
{
	SearchNodeData* data = reinterpret_cast<SearchNodeData*>(a_context->stack + a_context->frame);
	a_buffer->FUN_14108bbf0(data->target);
	data->state.FUN_140e8f060(a_buffer);
}
}   // namespace f4m_1411b6720

// @f4 0x1411b6760
namespace f4m_1411b6760 {
void FUN_14108bbf0(void* apA, void* apB);

void FUN_1411b6760(void* apUnused, char* apThis, void* apArg)
{
	FUN_14108bbf0(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_1411b6760

// @f4 0x1411b6780
namespace f4m_1411b6780 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_1411990b0(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_1411b6780(Context* context, Blob* blob, Arg* arg)
{
    FUN_1411990b0(blob->base + blob->offset, arg);
}
}   // namespace f4m_1411b6780

// @f4 0x1411b67a0
namespace f4m_1411b67a0 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class CombatBehaviorIdle {
public:
    // CombatBehaviorIdle::SaveGame  // src: modding community (Buffout 4 PDB)
    void FUN_1410c50d0(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void FUN_14108bbf0(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorSearchInvestigateFromCover {
public:
    CombatBehaviorIdle combatBehaviorIdle00;
    CombatObject* combatObject08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorSearchInvestigateFromCover's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorSearchInvestigateFromCover* object = thread->GetObject<CombatBehaviorSearchInvestigateFromCover>();
    object->combatBehaviorIdle00.FUN_1410c50d0(buffer);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::FUN_14108bbf0(buffer, object->combatObject08);
}
}   // namespace f4m_1411b67a0

// @f4 0x1411b67e0
namespace f4m_1411b67e0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_141198380(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_1411b67e0(Context* context, Blob* blob, Arg* arg)
{
    FUN_141198380(blob->base + blob->offset, arg);
}
}   // namespace f4m_1411b67e0

// @f4 0x1411b6800
namespace f4m_1411b6800 {
struct SaveContext;
struct SaveStream;
struct SavedObject;

struct SavedObjectRecord
{
    SavedObject* object;
    SavedObject* parent;
    SavedObject* owner;
    SavedObject* target;
    SavedObject* attachment;
    float angle;
};

struct SaveRecordLocation
{
    uint32_t offset;
};

struct RecordStorage
{
    uint8_t* data;

    const SavedObjectRecord& Record() const
    {
        const SaveRecordLocation& location =
            *reinterpret_cast<const SaveRecordLocation*>(reinterpret_cast<const uint8_t*>(this) + 0x120);
        return *reinterpret_cast<const SavedObjectRecord*>(data + location.offset);
    }
};

void FUN_14108bbf0(SaveStream* stream, SavedObject* object);
void FUN_140e8f060(const float* angle, SaveStream* stream);

void FUN_1411b6800(SaveContext* context, const RecordStorage& storage, SaveStream* stream)
{
    const SavedObjectRecord& record = storage.Record();
    FUN_14108bbf0(stream, record.object);
    FUN_14108bbf0(stream, record.parent);
    FUN_14108bbf0(stream, record.owner);
    FUN_14108bbf0(stream, record.target);
    FUN_14108bbf0(stream, record.attachment);
    FUN_140e8f060(&record.angle, stream);
}
}   // namespace f4m_1411b6800

// @f4 0x1411b6870
namespace f4m_1411b6870 {
void FUN_14108bbf0(void* apA, void* apB);

void FUN_1411b6870(void* apUnused, char* apThis, void* apArg)
{
	FUN_14108bbf0(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_1411b6870

// @f4 0x1411b6890
namespace f4m_1411b6890 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void FUN_140f3fe10(Handler* handler);
void FUN_140f3fe30(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void FUN_1411b6890(Holder* holder)
{
    Handler handler;
    FUN_140f3fe10(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_140f3fe30(&handler);
}
}   // namespace f4m_1411b6890

// @f4 0x1411b68f0
namespace f4m_1411b68f0 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void FUN_140f3fe10(Handler* handler);
void FUN_140f3fe30(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void FUN_1411b68f0(Holder* holder)
{
    Handler handler;
    FUN_140f3fe10(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_140f3fe30(&handler);
}
}   // namespace f4m_1411b68f0

// @f4 0x1411b6950
namespace f4m_1411b6950 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void FUN_140f3fe10(Handler* handler);
void FUN_140f3fe30(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void FUN_1411b6950(Holder* holder)
{
    Handler handler;
    FUN_140f3fe10(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_140f3fe30(&handler);
}
}   // namespace f4m_1411b6950

// @f4 0x1411b6a70
namespace f4m_1411b6a70 {
struct SaveBuffer;
struct SavedRoute;
struct SavedPathingState;

struct PathingObject
{
    virtual void Destroy(uint32_t flags);
    long referenceCount;
};

struct PathingObjectPtr
{
    PathingObject* object;

    void Acquire(PathingObject* source)
    {
        object = source;
        if (source)
            _InterlockedIncrement(&source->referenceCount);
    }

    void Release()
    {
        PathingObject* source = object;
        if (source && _InterlockedDecrement(&source->referenceCount) == 0)
            source->Destroy(1);
    }
};

struct PathingStream
{
    typedef void (*WriteObject)(PathingStream*, PathingObjectPtr*);
    static const size_t WriteObjectSlot = 0x60 / sizeof(WriteObject);
    const WriteObject* vtable;
    SaveBuffer* buffer;
};

void FUN_140f3fe10(PathingStream* stream, SaveBuffer* buffer);
void FUN_140f3fe30(PathingStream& stream);
void FUN_14119b7a0(SavedRoute* route, SaveBuffer* buffer);
void FUN_1411ece80(SavedPathingState* state, SaveBuffer* buffer);

struct PathingSaveRecord
{
    static const size_t RouteOffset = 8;
    static const size_t StateOffset = 0x58;
    PathingObject* object;

    void FUN_1411b6a70(SaveBuffer* buffer);
};

void PathingSaveRecord::FUN_1411b6a70(SaveBuffer* buffer)
{
    {
        PathingStream stream;
        FUN_140f3fe10(&stream, buffer);
        PathingObjectPtr savedObject;
        savedObject.Acquire(object);
        stream.vtable[PathingStream::WriteObjectSlot](&stream, &savedObject);
        savedObject.Release();
        FUN_140f3fe30(stream);
    }

    char* storage = reinterpret_cast<char*>(this);
    FUN_14119b7a0(reinterpret_cast<SavedRoute*>(storage + RouteOffset), buffer);
    return FUN_1411ece80(reinterpret_cast<SavedPathingState*>(storage + StateOffset), buffer);
}
}   // namespace f4m_1411b6a70

// @f4 0x1411b6b90
namespace f4m_1411b6b90 {
extern "C" {
void FUN_14087bfb0(void* p, void* arg);
void FUN_1411b69b0(void* p, void* arg);
void FUN_1411dd550(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_1411b6b90(uint8_t* self, void* arg)
{
    FUN_14087bfb0(self, arg);
    FUN_1411b69b0(self + 208, arg);
    FUN_1411dd550(self + 304, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_1411b6b90

// @f4 0x1411b6c70
namespace f4m_1411b6c70 {
extern "C" {
void FUN_14087bfb0(void* p, void* arg);
void FUN_1411b6a70(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_1411b6c70(uint8_t* self, void* arg)
{
    FUN_14087bfb0(self, arg);
    FUN_1411b6a70(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_1411b6c70

// @f4 0x1411b6d40
namespace f4m_1411b6d40 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// The reference-counted path data handed out by the path manager.
struct SharedPath_1411b6d40
{
    void FUN_14249c4f0(); // destructor

    volatile long refCount; // 0x00
};

struct Buffer_1411b6d40;

// A stream wrapped around the buffer for the length of the call.
struct Stream_1411b6d40
{
    void FUN_140f3fe10(Buffer_1411b6d40* buffer); // constructor
    void FUN_140f3fe30();                         // destructor

    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void Transfer(SharedPath_1411b6d40** path); // slot 13

    uint64_t field08;
};

struct PathManager_1411b6d40
{
    void FUN_1411decc0(void* owner, SharedPath_1411b6d40** path);
};

extern PathManager_1411b6d40* DAT_145a5c770;

struct Request_1411b6d40
{
    void FUN_1411b6b00(Buffer_1411b6d40* buffer);
};

struct Path_1411b6d40
{
    void FUN_14087bfb0(Buffer_1411b6d40* buffer);
    void FUN_1411b6d40(Buffer_1411b6d40* buffer);

    uint8_t           unk00[0xB8];
    uint32_t          state;   // 0xB8
    uint8_t           unkBC[0x14];
    Request_1411b6d40 request; // 0xD0
};

// Transfers the base path and its request through the buffer, then, for a path in state 8, the shared path
// the path manager holds for it.
void Path_1411b6d40::FUN_1411b6d40(Buffer_1411b6d40* buffer)
{
    FUN_14087bfb0(buffer);
    request.FUN_1411b6b00(buffer);
    if (state == 8)
    {
        // The stream's constructor has no name to call it by yet, so it is run by address on raw storage.
        uint64_t storage[sizeof(Stream_1411b6d40) / sizeof(uint64_t)];
        Stream_1411b6d40* stream = reinterpret_cast<Stream_1411b6d40*>(storage);
        stream->FUN_140f3fe10(buffer);
        SharedPath_1411b6d40* path = NULL;
        DAT_145a5c770->FUN_1411decc0(this, &path);
        stream->Transfer(&path);
        SharedPath_1411b6d40* released = path;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
        {
            released->FUN_14249c4f0();
            FUN_141b0f2e0(&MemoryManager::GetSingleton(), released, false);
        }
        stream->FUN_140f3fe30();
    }
}
}   // namespace f4m_1411b6d40

// @f4 0x1411b6e10
namespace f4m_1411b6e10 {
extern "C" {
void FUN_14087c1b0(void* p, void* arg);
void FUN_1411b69b0(void* p, void* arg);
void FUN_1411dd550(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_1411b6e10(uint8_t* self, void* arg)
{
    FUN_14087c1b0(self, arg);
    FUN_1411b69b0(self + 152, arg);
    FUN_1411dd550(self + 248, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_1411b6e10

// @f4 0x1411b6ef0
namespace f4m_1411b6ef0 {
extern "C" {
void FUN_14087c1b0(void* p, void* arg);
void FUN_1411b6a70(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_1411b6ef0(uint8_t* self, void* arg)
{
    FUN_14087c1b0(self, arg);
    FUN_1411b6a70(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_1411b6ef0

// @f4 0x1411b6fc0
namespace f4m_1411b6fc0 {
extern "C" {
void FUN_14087c1b0(void* p, void* arg);
void FUN_1411b6b00(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_1411b6fc0(uint8_t* self, void* arg)
{
    FUN_14087c1b0(self, arg);
    FUN_1411b6b00(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_1411b6fc0
