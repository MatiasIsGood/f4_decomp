// src/f4staging/f4blk_140000000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14000f080
namespace f4m_14000f080 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 DAT_1436cb580;

// key wrapper built from a request pointer
struct StreamRequestKey_1400f31f0
{
    StreamRequest_1400f31f0* pReq;

    StreamRequestKey_1400f31f0(StreamRequest_1400f31f0* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1400f31f0& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void FUN_14000e120(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x88488];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&DAT_1436cb580);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void FUN_14000f080(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::FUN_14000f080(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    FUN_14000e120(pRoot, apReq, pcurr);
}
}   // namespace f4m_14000f080

// @f4 0x14000f140
namespace f4m_14000f140 {
struct S140 { uint8_t pad[0x2b]; uint8_t flag; };
void FUN_1424891f0(void*);
void FUN_14000f140(S140* self)
{
    uint8_t saved = self->flag;
    FUN_1424891f0(self);
    self->flag = saved;
}
}   // namespace f4m_14000f140

// @f4 0x14000f170
namespace f4m_14000f170 {
struct S170 { uint8_t pad[0x2b]; uint8_t flag; };
void FUN_1424891f0(void*);
void FUN_14000f170(void* p)
{
    S170* self = (S170*)((char*)p + 0x10);
    uint8_t saved = self->flag;
    FUN_1424891f0(self);
    self->flag = saved;
}
}   // namespace f4m_14000f170

// @f4 0x14000f250
namespace f4m_14000f250 {
void* FUN_14000f250(const uint8_t* table, uint64_t key)
{
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(table + 0x884a0);
    uint32_t index = static_cast<uint32_t>(key >> 4) & 0x1fff;
    void* result = 0;
    uint32_t probes = 0x2000;

    while (remaining != 0) {
        if (probes == 0)
            break;

        void* entry = reinterpret_cast<void* const*>(table)[index];
        if (entry == 0) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<void* const*>(table + 0x88498)) {
            if (*reinterpret_cast<const uint64_t*>(static_cast<const uint8_t*>(entry) + 0x38) == key) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }

        index = (index * 5 + 1) & 0x1fff;
        --probes;
    }

    return result;
}
}   // namespace f4m_14000f250

// @f4 0x14000f2d0
namespace f4m_14000f2d0 {
struct Node {
    char pad0[0x30];
    Node** slot;
    uint64_t hash;
};

struct Table {
    Node* buckets[8192];
    char pad[0x88498 - 0x10000];
    Node* sentinel;
    uint32_t count;
};

void FUN_14000f2d0(Table* table, Node* node) {
    uint32_t index = (uint32_t)((node->hash >> 4) & 0x1fff);
    uint32_t found = 0x2000;
    for (uint32_t i = 0x2000; found == 0x2000 && i; --i) {
        Node* b = table->buckets[index];
        if (!b || b == table->sentinel)
            found = index;
        index = (index * 5 + 1) & 0x1fff;
    }
    Node** slot = &table->buckets[found];
    node->slot = slot;
    *slot = node;
    ++table->count;
}
}   // namespace f4m_14000f2d0

// @f4 0x14000f340
namespace f4m_14000f340 {
struct Node {
    char pad0[0x30];
    Node** slot;
    uint64_t hash;
};

struct Table {
    Node* buckets[8192];
    char pad[0x88498 - 0x10000];
    Node* sentinel;
    uint32_t count;
};

void FUN_14000f340(Table* table, Node* node) {
    *node->slot = table->sentinel;
    node->slot = nullptr;
    --table->count;
}
}   // namespace f4m_14000f340

// @f4 0x14000f360
namespace f4m_14000f360 {
struct Sf360 { char pad[0x88490]; void* p; };
void* FUN_14000cc80(void*);
void FUN_14000ecd0(void*);
void FUN_14000f360(Sf360* self, void* p)
{
    if (p == self->p) self->p = FUN_14000cc80(p);
    FUN_14000ecd0(p);
}
}   // namespace f4m_14000f360

// @f4 0x14000f410
namespace f4m_14000f410 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14000f410(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14000f410

// @f4 0x14000f460
namespace f4m_14000f460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14000f460(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14000f460

// @f4 0x14000f4b0
namespace f4m_14000f4b0 {
class BGSProcedureHeadtrack;

unsigned int FUN_14000f4b0(const BGSProcedureHeadtrack*)
{
    return 0x5u;
}
}   // namespace f4m_14000f4b0

// @f4 0x14000f870
namespace f4m_14000f870 {
class BGSProcedureHeadtrack; // src: RTTI
class IProcedure;            // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>    ProcedureHeadtrackCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_1458cd178;
extern "C" uint64_t      DAT_1458cd198;
extern "C" uint32_t      DAT_1458cd1a0;
extern "C" void          DAT_142b51a00();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureHeadtrackFactory() // src: RTTI
{
    DAT_1458cd178.Assign( "Headtrack" );

    if ( ( DAT_1458cd1a0 & 1 ) == 0 )
    {
        DAT_1458cd1a0 |= 1;
        void* self = new ( &DAT_1458cd198 )
            AutoRegisterFactory<ProcedureHeadtrackCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_1458cd178.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_1458cd178, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_1458cd198 ) AutoRegisterCreator<BGSProcedureHeadtrack, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142b51a00 );
    }
}
}   // namespace f4m_14000f870

// @f4 0x14000f9a0
namespace f4m_14000f9a0 {
extern char DAT_142c49c48;
void* FUN_14000f9a0(void* self) {
    void** p = (void**)self;
    *p++ = &DAT_142c49c48;
    *(float*)p = -3.402823466e38f;
    *((char*)p + 4) = 0;
    return self;
}
}   // namespace f4m_14000f9a0

// @f4 0x14000f9c0
namespace f4m_14000f9c0 {
// Object whose vtable is installed here (src: RTTI IProcedureTreeExecState).
struct IProcedureTreeExecState {
    const void* const* vtable;
};

// vtable of IProcedureTreeExecState (src: RTTI .?AVIProcedureTreeExecState@@)
extern const void* const DAT_142c49808[];

// src: RTTI (constructor of IProcedureTreeExecState with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIProcedureTreeExecState_14000f9c0(IProcedureTreeExecState* object)
{
    object->vtable = DAT_142c49808;
}
}   // namespace f4m_14000f9c0

// @f4 0x14000f9e0
namespace f4m_14000f9e0 {
// BGSProcedureHeadtrackExecState vtable slot 2 (RTTI): an empty handler that does nothing and returns.
void FUN_14000f9e0()
{
}
}   // namespace f4m_14000f9e0

// @f4 0x14000f9f0
namespace f4m_14000f9f0 {
extern "C" void FUN_140e45650(void*, void*, uint32_t);
struct T_f9f0 {
    char pad[0x2d0];
    uint32_t flags;
    char pad2[0x2c];
    void* p300;
};
void FUN_14000f9f0(int a1, T_f9f0** a2)
{
    T_f9f0* t = *a2;
    if (t->p300) {
        FUN_140e45650(t->p300, t, 0);
        t->flags &= 0xffbfffffu;
    }
}
}   // namespace f4m_14000f9f0

// @f4 0x14000fa30
namespace f4m_14000fa30 {
extern "C" void FUN_140e8f180(void*);
extern "C" void FUN_140d0a110(void*, uint32_t);

struct Src_fa30 { char pad[0xc]; uint8_t val; };
struct Arr_fa30 { char pad[8]; uint8_t* data; uint32_t cap; uint32_t pos; };

void FUN_14000fa30(Src_fa30* src, Arr_fa30* arr)
{
    FUN_140e8f180((char*)src + 8);
    uint8_t v = src->val;
    uint32_t n = arr->pos + 1;
    if (n > arr->cap)
        FUN_140d0a110(arr, n);
    arr->data[arr->pos] = v;
    arr->pos = n;
}
}   // namespace f4m_14000fa30

// @f4 0x14000fa90
namespace f4m_14000fa90 {
extern "C" void FUN_140e8f200(void*);
extern "C" void FUN_140d06e20(void*, void*, uint32_t, uint32_t);

struct Src_fa90 { char pad[0xc]; uint8_t val; };

void FUN_14000fa90(Src_fa90* src, void* arr)
{
    FUN_140e8f200((char*)src + 8);
    FUN_140d06e20(arr, (char*)src + 0xc, 1, 1);
}
}   // namespace f4m_14000fa90

// @f4 0x14000fad0
namespace f4m_14000fad0 {
// Does nothing (an empty override or callback).
void FUN_14000fad0()
{
}
}   // namespace f4m_14000fad0

// @f4 0x14000fae0
namespace f4m_14000fae0 {
void* FUN_14000fae0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14000fae0

// @f4 0x14000faf0
namespace f4m_14000faf0 {
extern "C" void FUN_140011500(void*);
uint32_t FUN_14000faf0(void** p)
{
    FUN_140011500(*p);
    return 1;
}
}   // namespace f4m_14000faf0

// @f4 0x14000fb20
namespace f4m_14000fb20 {
extern "C" void FUN_1400115b0(void*);
uint32_t FUN_14000fb20(void** p)
{
    FUN_1400115b0(*p);
    return 1;
}
}   // namespace f4m_14000fb20

// @f4 0x14000fb40
namespace f4m_14000fb40 {
struct BSFixedString_14000fb40 {
    const char* data;
};

struct _Obj_14000fb40 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_14000fb40 {
    void** vtbl;
    _Obj_14000fb40* GetObj() {
        typedef _Obj_14000fb40* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_14000fb40 {
    const char* key;
    _Val_14000fb40* val;
    _Entry_14000fb40* next;
};

extern "C" {
    extern BSFixedString_14000fb40 DAT_1458cd178;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_14000fb40 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_14000fb40* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_14000fb40* entries;

    _Entry_14000fb40* Find(uint32_t h, const BSFixedString_14000fb40& key) {
        _Entry_14000fb40* res = 0;
        if (entries) {
            _Entry_14000fb40* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_14000fb40* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_14000fb40() {
    _Table_14000fb40* tbl = FUN_140012080();
    const BSFixedString_14000fb40& k = DAT_1458cd178;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_14000fb40* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_14000fb40* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_14000fb40

// @f4 0x14000fc00
namespace f4m_14000fc00 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14000fc00(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14000fc00

// @f4 0x14000fc80
namespace f4m_14000fc80 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14000fc80(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14000fc80

// @f4 0x14000fd30
namespace f4m_14000fd30 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14000fd30(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14000fd30

// @f4 0x14000fd50
namespace f4m_14000fd50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14000fd50(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14000fd50

// @f4 0x14000fda0
namespace f4m_14000fda0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14000fda0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14000fda0

// @f4 0x14000fdf0
namespace f4m_14000fdf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14000fdf0(ManagedObject* const& object)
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
}   // namespace f4m_14000fdf0

// @f4 0x14000fe70
namespace f4m_14000fe70 {
// A form visitor: adds each visited form whose form type is the wanted one to a list. Always asks to continue.

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

class TESForm  // src: RTTI; a private stand-in until include/ has the type
{
public:
    unsigned char unknown000[0x1A];
    uint8_t formType;  // src: modding community (TESForm::formType at +0x1A)
};

class FormList;
void FUN_140011500(FormList* list, TESForm* const& form);  // appends a form

class FormTypeCollector
{
public:
    uint32_t FUN_14000fe70(TESForm* const& form);

    const uint8_t* wantedType;
    FormList** list;
};

uint32_t FormTypeCollector::FUN_14000fe70(TESForm* const& form)
{
    if (form->formType == *wantedType)
        FUN_140011500(*list, form);
    return 1;
}
}   // namespace f4m_14000fe70

// @f4 0x14000feb0
namespace f4m_14000feb0 {
struct Node
{
    Node* next;
};

void FUN_1400115b0(Node* node);

int FUN_14000feb0(Node* node)
{
    FUN_1400115b0(node->next->next);
    return 1;
}
}   // namespace f4m_14000feb0

// @f4 0x14000fef0
namespace f4m_14000fef0 {
struct Form14000fef0 {
    char pad00[0x1a];
    uint8_t formType;  // 1A
};
// Handle a form of the wanted type.
void FUN_1400115b0(void* target, Form14000fef0* const* form);

// Visitor functor: pass every form of the wanted type to the target; always continue.
struct Visitor14000fef0 {
    const uint8_t* formType;  // 00
    void** const* target;     // 08

    uint32_t FUN_14000fef0(Form14000fef0* const* form);
};

uint32_t Visitor14000fef0::FUN_14000fef0(Form14000fef0* const* form)
{
    if ((*form)->formType == *formType)
    {
        FUN_1400115b0(**target, form);
    }
    return 1;
}
}   // namespace f4m_14000fef0

// @f4 0x14000ff60
namespace f4m_14000ff60 {
class BGSEquipSlot;
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance;
extern void FUN_1402f7bf0(BGSObjectInstance*, const BGSObjectInstance&) throw();
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(const BGSObjectInstance& other) { FUN_1402f7bf0(this, other); }
};
class EquippedItemData {
public:
    virtual ~EquippedItemData();
    long refCount;
};
template<class T>
class NiPointer {
    T* pointer;
public:
    NiPointer(const NiPointer& other) : pointer(other.pointer) {
        T* object = other.pointer;
        if (object)
            _InterlockedIncrement(&object->refCount);
        pointer = object;
    }
};
class EquippedItem {
public:
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned equipIndex;
    NiPointer<EquippedItemData> data;
};
class ScrapHeap;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned, unsigned, Arg);
};
template<> template<>
// src: PC_PDB_2019 0x14000ff60
void BSTArray<EquippedItem,BSScrapArrayAllocator>::ConstructItems<const EquippedItem&>(
    unsigned aiStartIndex, unsigned aiCount, const EquippedItem& aP0)
{
    EquippedItem* next = static_cast<EquippedItem*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) EquippedItem(aP0);
}
}   // namespace f4m_14000ff60

// @f4 0x14000ffe0
namespace f4m_14000ffe0 {
class BGSEquipSlot;
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance;
extern void FUN_1402f7bf0(BGSObjectInstance*, const BGSObjectInstance&) throw();
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(const BGSObjectInstance& other) { FUN_1402f7bf0(this, other); }
};
class EquippedWeaponData {
public:
    virtual ~EquippedWeaponData();
    long refCount;
};
template<class T>
class NiPointer {
    T* pointer;
public:
    NiPointer(const NiPointer& other) : pointer(other.pointer) {
        T* object = other.pointer;
        if (object)
            _InterlockedIncrement(&object->refCount);
        pointer = object;
    }
};
class EquippedWeapon {
public:
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned equipIndex;
    NiPointer<EquippedWeaponData> data;
};
class ScrapHeap;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned, unsigned, Arg);
};
template<> template<>
// src: PC_PDB_2019 0x14000ffe0
void BSTArray<EquippedWeapon,BSScrapArrayAllocator>::ConstructItems<const EquippedWeapon&>(
    unsigned aiStartIndex, unsigned aiCount, const EquippedWeapon& aP0)
{
    EquippedWeapon* next = static_cast<EquippedWeapon*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) EquippedWeapon(aP0);
}
}   // namespace f4m_14000ffe0
