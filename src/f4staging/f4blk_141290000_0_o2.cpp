// src/f4staging/f4blk_141290000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141290030
namespace f4m_141290030 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141290030(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141290030

// @f4 0x1412900b0
namespace f4m_1412900b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412900b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412900b0

// @f4 0x141290120
namespace f4m_141290120 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141290120(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141290120

// @f4 0x141290170
namespace f4m_141290170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141290170(ManagedObject* const& object)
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
}   // namespace f4m_141290170

// @f4 0x1412901d0
namespace f4m_1412901d0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1412901d0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1412901d0

// @f4 0x1412901f0
namespace f4m_1412901f0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* owner, void* entry);

bool FUN_1412901f0(void* entry)
{
    FUN_1400ee6d0(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_1412901f0

// @f4 0x141290220
namespace f4m_141290220 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_141290220(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_141290220

// @f4 0x141290240
namespace f4m_141290240 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* owner, void* entry);

bool FUN_141290240(void* entry)
{
    FUN_140109b50(DAT_1458cf070, entry);
    return true;
}
}   // namespace f4m_141290240

// @f4 0x141290290
namespace f4m_141290290 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141290290(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141290290

// @f4 0x1412902b0
namespace f4m_1412902b0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1412902b0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412902b0

// @f4 0x141290300
namespace f4m_141290300 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141290300(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141290300

// @f4 0x141290350
namespace f4m_141290350 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141290350(ManagedObject* const& object)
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
}   // namespace f4m_141290350

// @f4 0x141290520
namespace f4m_141290520 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* FUN_14003ca20(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t FUN_14128ef00(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = FUN_14128ef00(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t FUN_141290520(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::FUN_141290520(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_141290520

// @f4 0x1412905a0
namespace f4m_1412905a0 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* FUN_14003ca20(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t FUN_14128fc50(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = FUN_14128fc50(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t FUN_1412905a0(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::FUN_1412905a0(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1412905a0

// @f4 0x141290610
namespace f4m_141290610 {
// src: PC_PDB_2019 0x141290610
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
};

class NiQuaternion
{
public:
    float w, x, y, z;
    void Slerp(float t, const NiQuaternion& p, const NiQuaternion& q);
};

struct RotationPositionInfo
{
    NiPoint3 kPosition;
    NiQuaternion kRotation;
};

template <class T> class GetCurrentRotationPositionFunctor
{
public:
    template <class U> void operator()(U& afCurrent, U afStart, U afFinish, float afPercent) const
    {
        afCurrent.kRotation.Slerp(afPercent, afStart.kRotation, afFinish.kRotation);
        afCurrent.kPosition = afStart.kPosition + (afFinish.kPosition - afStart.kPosition) * afPercent;
    }
};

template void GetCurrentRotationPositionFunctor<RotationPositionInfo>::operator()<RotationPositionInfo>(RotationPositionInfo&, RotationPositionInfo, RotationPositionInfo, float) const;
}   // namespace f4m_141290610

// @f4 0x141290d10
namespace f4m_141290d10 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_141290d10: hash a 64-bit value with the supplied seed.
uint32_t FUN_141290d10(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141290d10

// @f4 0x141290d30
namespace f4m_141290d30 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_141290d30(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_141290d30

// @f4 0x141290d50
namespace f4m_141290d50 {
struct ScatterTableEntry141290d50
{
    uint64_t key;
    ScatterTableEntry141290d50* next;
};

struct ScatterTable141290d50
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141290d50* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_141290d50(ScatterTable141290d50* table, ScatterTableEntry141290d50* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141290d50* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141290d50* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141290d50* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141290d50

// @f4 0x141290e10
namespace f4m_141290e10 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry141290e10
{
    BSFixedString key;
    ScatterTableEntry141290e10* next;
};

struct ScatterTable141290e10
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141290e10* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_141290e10(ScatterTable141290e10* table, ScatterTableEntry141290e10* entries, uint32_t hash, const BSFixedString* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141290e10* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141290e10* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141290e10* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141290e10

// @f4 0x141290f00
namespace f4m_141290f00 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct Elem_141290f00
{
    char pad[0xa0];
};

struct Obj_141290f00
{
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Holder_141290f00
{
    Elem_141290f00* elems;
};

struct Ref_141290f00
{
    Obj_141290f00* p;
};

void FUN_141289dc0(Elem_141290f00* elem, void* a, void* b, Ref_141290f00* ref, float f, void* c, void* d);

void FUN_141290f00(Holder_141290f00* self, uint32_t index, uint32_t count, void* a, void* b, Ref_141290f00* ref, float f, void* c, void* d)
{
    Elem_141290f00* elem = &self->elems[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (elem)
            FUN_141289dc0(elem, a, b, ref, f, c, d);
        ++elem;
    }
    Obj_141290f00* p = ref->p;
    if (p)
    {
        if (AtomicDecrement(&p->refCount) == 0)
            p->Destroy();
    }
}
}   // namespace f4m_141290f00

// @f4 0x141290ff0
namespace f4m_141290ff0 {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class TESBoundObject {
public:
    void* formComponent;
    void* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;

    bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};

struct LoadedInventoryModel {
    void* spItemBase;
    TESBoundObject* pModelObj;
    unsigned char modelAndInterpolation[120];
    void* pLightOffsetNode;
    unsigned __int64 ItemHash;
    void* pRenderCamera;
};

namespace {
class ModelSearchFunctor {
public:
    unsigned __int64 ItemHash;

    bool operator()(const LoadedInventoryModel& model, TESBoundObject* item) const {
        if (item->cFormType == 0x2b || item->cFormType == 0x1d ||
            (item->cFormType == 0x24 && item->TestFlag(14)) ||
            item->cFormType == 0x2c)
            return model.ItemHash == ItemHash;
        return model.pModelObj == item;
    }
};
}

template<class T, class Functor, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>&, const Value&, unsigned, const Functor&);

// src: PC_PDB_2019 0x141290ff0
template<>
unsigned Find<LoadedInventoryModel, ModelSearchFunctor, BSTArrayHeapAllocator, TESBoundObject*>(
    const BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator>& arArray, TESBoundObject* const& arValue,
    unsigned aiStartIndex, const ModelSearchFunctor& arFunctor) {
    unsigned found = -1;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == -1; ++i) {
        if (arFunctor(static_cast<const LoadedInventoryModel*>(arArray.data)[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace f4m_141290ff0
