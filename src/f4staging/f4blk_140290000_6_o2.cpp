// src/f4staging/f4blk_140290000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1402960c0
namespace f4m_1402960c0 {
class TESBoundObject : public TESForm {};

struct RegionObjectList;

struct RegionObject
{
    void* vtable;
    TESForm* form;
    float density;
    uint8_t clustering;
    uint8_t minimumSlope;
    uint8_t maximumSlope;
    uint8_t placementFlags;
    uint16_t radiusRelativeToParent;
    uint16_t radius;
    float minimumHeight;
    float maximumHeight;
    float sink;
    float sinkVariance;
    float sizeVariance;
    uint16_t angleVarianceX;
    uint16_t angleVarianceY;
    uint16_t angleVarianceZ;
    uint32_t vertexColor;
    RegionObjectList* children;
    RegionObject* parent;
};

struct RegionObjectNode
{
    RegionObject* object;
    RegionObjectNode* next;
};

struct RegionObjectList
{
    void* vtable;
    RegionObjectNode head;
};

RegionObject* FUN_1402960c0(const RegionObjectList* objects, const RegionObject* parent)
{
    const RegionObjectNode* node = objects ? &objects->head : 0;
    while (node)
    {
        RegionObject* object = node->object;
        if (!object)
            break;

        if (object->form && dynamic_cast<TESBoundObject*>(object->form))
        {
            if (object->radius == 0 ||
                (parent && parent->form && dynamic_cast<TESBoundObject*>(parent->form) &&
                 object->radiusRelativeToParent == 0))
            {
                return object;
            }
        }

        if (object->children)
        {
            RegionObject* match = FUN_1402960c0(object->children, object);
            if (match)
                return match;
        }
        node = node->next;
    }
    return 0;
}
}   // namespace f4m_1402960c0

// @f4 0x1402961d0
namespace f4m_1402961d0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_1402961d0(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_1402961d0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1402961d0

// @f4 0x140296270
namespace f4m_140296270 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_140296600(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140296270 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140296270* FUN_140296270(int flags);
};

Cls140296270* Cls140296270::FUN_140296270(int flags)
{
    FUN_140296600(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140296270

// @f4 0x1402962d0
namespace f4m_1402962d0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

// Stand-in for the member; its destructor is FUN_1402961d0.
class Member_FUN_1402961d0
{
public:
    ~Member_FUN_1402961d0() throw();

    char data[0x18];
};

// src: RTTI
class TESRegionObjectList
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }

    virtual ~TESRegionObjectList() throw()
    {
        FUN_140295c10();
    }

    void FUN_140295c10() throw();
    void* FUN_1402962d0(uint32_t flags);

    Member_FUN_1402961d0 objects;   // 0x08
};

void* TESRegionObjectList::FUN_1402962d0(uint32_t flags)
{
    this->TESRegionObjectList::~TESRegionObjectList();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1402962d0

// @f4 0x140296340
namespace f4m_140296340 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode140296340 {
    explicit ListNode140296340(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode140296340* next;  // 08

    void FUN_140296340(void* const& value, ListNode140296340* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode140296340::FUN_140296340(void* const& value, ListNode140296340* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode140296340* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode140296340), 0, false);
        node->next = memory ? new (memory) ListNode140296340(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_140296340

// @f4 0x140296430
namespace f4m_140296430 {
struct TESForm;

// The game's own type descriptors: TESBoundObject (the target) and TESForm (the source).
extern "C" const unsigned char DAT_1436cecb8[];
extern "C" const unsigned char DAT_1436cb140[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* from,
                               const void* to, int flags);

// Something the game keeps a TESForm pointer in; the function only ever reads the form.
struct FormHolder_140296430
{
    void* unk0;
    TESForm* form;
};

// True when the form this holder points at is a TESBoundObject.
bool FUN_140296430(FormHolder_140296430* a_self)
{
    TESForm* form = a_self->form;
    bool found = false;
    if (form) {
        found = FUN_142936c62(form, 0, (const void*)DAT_1436cb140,
                             (const void*)DAT_1436cecb8, 0) != nullptr;
    }
    return found;
}
}   // namespace f4m_140296430

// @f4 0x140296470
namespace f4m_140296470 {
struct TESForm;

// The game's own type descriptors: TESLandTexture (the target) and TESForm (the source).
extern "C" const unsigned char DAT_1436df928[];
extern "C" const unsigned char DAT_1436cb140[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* from,
                               const void* to, int flags);

// Something the game keeps a TESForm pointer in; the function only ever reads the form.
struct FormHolder_140296470
{
    void* unk0;
    TESForm* form;
};

// True when the form this holder points at is a TESLandTexture.
bool FUN_140296470(FormHolder_140296470* a_self)
{
    TESForm* form = a_self->form;
    bool found = false;
    if (form) {
        found = FUN_142936c62(form, 0, (const void*)DAT_1436cb140,
                             (const void*)DAT_1436df928, 0) != nullptr;
    }
    return found;
}
}   // namespace f4m_140296470

// @f4 0x1402964d0
namespace f4m_1402964d0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void FUN_140296600(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_1402964d0(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                FUN_140296600(second, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            FUN_140296600(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_1402964d0

// @f4 0x140296600
namespace f4m_140296600 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140296600(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    FUN_140296600(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_140296600

// @f4 0x1402966d0
namespace f4m_1402966d0 {
struct ListNode
{
    void* value;
    ListNode* next;
};

struct MemoryManager;

typedef void (*DisposeNode)(ListNode* node, void* context);

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140296600(ListNode* node, DisposeNode dispose, void* context);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

void FUN_1402966d0(ListNode* head, DisposeNode dispose, void* context)
{
    ListNode* next = head->next;
    if (next)
    {
        head->next = next->next;
        head->value = next->value;
        next->next = 0;
        if (dispose)
        {
            return dispose(next, context);
        }

        FUN_140296600(next, 0, 0);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0f2e0(&DAT_1438cc980, next, false);
    }
    head->value = 0;
}
}   // namespace f4m_1402966d0

// @f4 0x140296780
namespace f4m_140296780 {
struct Record_140296780
{
    unsigned int first;
    unsigned int second;
};

// src: reasoned - clears both record fields and returns the record.
Record_140296780* ClearRecordFields(Record_140296780* record)
{
    record->first = 0;
    record->second = 0;
    return record;
}
}   // namespace f4m_140296780

// @f4 0x140296790
namespace f4m_140296790 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4_140296790(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace f4m_140296790

// @f4 0x1402967b0
namespace f4m_1402967b0 {
struct Object_1402967b0
{
    Object_1402967b0& FUN_1402967b0(const Object_1402967b0& other);

    void* value; // 0x00
};

// Assignment.
Object_1402967b0& Object_1402967b0::FUN_1402967b0(const Object_1402967b0& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1402967b0

// @f4 0x1402967c0
namespace f4m_1402967c0 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4_1402967c0(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace f4m_1402967c0

// @f4 0x1402967e0
namespace f4m_1402967e0 {
struct FloatPair {
    float x;
    float y;
};

FloatPair* FUN_1402967e0(FloatPair* point, float x, float y)
{
    point->x = x;
    point->y = y;
    return point;
}
}   // namespace f4m_1402967e0

// @f4 0x140296800
namespace f4m_140296800 {
struct S {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

S* FUN_140296800(const S* src, S* dst)
{
    uint32_t a = src->a;
    dst->c = 0;
    dst->a = a;
    dst->b = src->b;
    return dst;
}
}   // namespace f4m_140296800

// @f4 0x140296820
namespace f4m_140296820 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4_140296820(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace f4m_140296820

// @f4 0x140296840
namespace f4m_140296840 {
struct Object_140296840
{
    Object_140296840& FUN_140296840(const Object_140296840& other);

    void* value; // 0x00
};

// Assignment.
Object_140296840& Object_140296840::FUN_140296840(const Object_140296840& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140296840

// @f4 0x140296850
namespace f4m_140296850 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4_140296850(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}
}   // namespace f4m_140296850

// @f4 0x140296870
namespace f4m_140296870 {
extern float DAT_142c4b194;

struct V2 {
    float x;
    float y;
};

bool FUN_140296870(V2* a, V2* b)
{
    float bx = b->x;
    float ax = a->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= DAT_142c4b194);
    else
        xok = !((bx - ax) >= DAT_142c4b194);
    if (xok) {
        float by = b->y;
        float ay = a->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= DAT_142c4b194);
        else
            yok = !((by - ay) >= DAT_142c4b194);
        if (yok)
            return true;
    }
    return false;
}
}   // namespace f4m_140296870

// @f4 0x1402968d0
namespace f4m_1402968d0 {
extern float DAT_142c4b194;

struct V2 {
    float x;
    float y;
};

bool FUN_1402968d0(V2* a, V2* b)
{
    float ax = a->x;
    float bx = b->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= DAT_142c4b194);
    else
        xok = !((bx - ax) >= DAT_142c4b194);
    if (xok) {
        float ay = a->y;
        float by = b->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= DAT_142c4b194);
        else
            yok = !((by - ay) >= DAT_142c4b194);
        if (yok)
            return true;
    }
    return false;
}
}   // namespace f4m_1402968d0

// @f4 0x140296930
namespace f4m_140296930 {
extern float DAT_142c4b194;

struct V2 {
    float x;
    float y;
};

bool FUN_140296930(V2* a, V2* b)
{
    float ax = a->x;
    float bx = b->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= DAT_142c4b194);
    else
        xok = !((bx - ax) >= DAT_142c4b194);
    if (xok) {
        float ay = a->y;
        float by = b->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= DAT_142c4b194);
        else
            yok = !((by - ay) >= DAT_142c4b194);
        if (yok)
            return true;
    }
    return false;
}
}   // namespace f4m_140296930

// @f4 0x140296990
namespace f4m_140296990 {
// Two-component float vector (NiPoint2 layout).
struct Point2
{
    float x;
    float y;
};

// Tolerance for treating two coordinates as the same.
const float CoordinateTolerance = 0.001f;

// True when a and b differ by less than the tolerance.
inline bool NearlyEqual(float a, float b)
{
    bool close;
    if (a > b)
        close = !(a - b >= CoordinateTolerance);
    else
        close = !(b - a >= CoordinateTolerance);
    return close;
}

// Inequality with tolerance: true unless both coordinates match.
bool FUN_140296990(const Point2* point, const Point2* other)
{
    return !(NearlyEqual(point->x, other->x) && NearlyEqual(point->y, other->y));
}
}   // namespace f4m_140296990

// @f4 0x1402969f0
namespace f4m_1402969f0 {
extern float DAT_142c4b194;

struct V2 {
    float x;
    float y;
};

bool FUN_1402969f0(V2* a, V2* b)
{
    float ax = a->x;
    float bx = b->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= DAT_142c4b194);
    else
        xok = !((bx - ax) >= DAT_142c4b194);
    if (xok) {
        float ay = a->y;
        float by = b->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= DAT_142c4b194);
        else
            yok = !((by - ay) >= DAT_142c4b194);
        if (yok)
            return false;
    }
    return true;
}
}   // namespace f4m_1402969f0

// @f4 0x140296a50
namespace f4m_140296a50 {
extern float DAT_142c4b194;

struct V2 {
    float x;
    float y;
};

bool FUN_140296a50(V2* a, V2* b)
{
    float ax = a->x;
    float bx = b->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= DAT_142c4b194);
    else
        xok = !((bx - ax) >= DAT_142c4b194);
    if (xok) {
        float ay = a->y;
        float by = b->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= DAT_142c4b194);
        else
            yok = !((by - ay) >= DAT_142c4b194);
        if (yok)
            return false;
    }
    return true;
}
}   // namespace f4m_140296a50

// @f4 0x140296ab0
namespace f4m_140296ab0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct IdPair {
    uint32_t first;
    uint32_t second;
    IdPair() : first(0), second(0) {}
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
};

IdPair* FUN_140296ab0(const IdPair* source, IdPair* dest)
{
    IdPair* target = dest ? dest : new IdPair();
    target->first = source->first;
    target->second = source->second;
    return target;
}
}   // namespace f4m_140296ab0

// @f4 0x140296b70
namespace f4m_140296b70 {
extern float DAT_142c4b1f0;

struct V2 {
    float x;
    float y;
};

float FUN_140296b70(const V2* a, const V2* b)
{
    if (!b)
        return DAT_142c4b1f0;
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    return dy * dy + dx * dx;
}
}   // namespace f4m_140296b70

// @f4 0x140296c10
namespace f4m_140296c10 {
struct V2 {
    float x;
    float y;
};

float FUN_140296c10(const V2* a, const V2* b, float t)
{
    if (!a || !b)
        return 0.0f;
    float bx = b->x;
    float by = b->y;
    float ax = a->x;
    float ay = a->y;
    float dx = ax - bx;
    float dy = ay - by;
    float dt = by - t;
    return bx - dx / dy * dt;
}
}   // namespace f4m_140296c10

// @f4 0x140296fa0
namespace f4m_140296fa0 {
extern float DAT_142c4b194;
extern bool FUN_140296870(void* a, void* b);

struct FloatRangeNode {
    int unk00;
    int unk04;
    float value08;
};

bool FUN_140296fa0(FloatRangeNode* self, void* other, float value)
{
    if (other == 0) {
        return false;
    }
    bool inRange;
    if (value > self->value08) {
        float diff = value - self->value08;
        inRange = !(diff >= DAT_142c4b194);
    } else {
        float diff = self->value08 - value;
        inRange = !(diff >= DAT_142c4b194);
    }
    if (inRange) {
        if (FUN_140296870(other, self)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140296fa0
