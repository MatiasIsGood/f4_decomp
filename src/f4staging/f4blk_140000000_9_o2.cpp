// src/f4staging/f4blk_140000000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"

// @f4 0x140009230
namespace f4m_140009230 {
// FUN_140009230: returns the 32-bit handle at +0x08 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140009230 {
    Handle_140009230(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140009230 {
    uint64_t unk00;  // 00
    uint32_t handle;  // 08

    Handle_140009230 FUN_140009230();
};

Handle_140009230 Object_140009230::FUN_140009230()
{
    return Handle_140009230(handle);
}
}   // namespace f4m_140009230

// @f4 0x140009240
namespace f4m_140009240 {
extern float DAT_14371c308, DAT_1436cb314;

// Angle tolerance in radians, from a base value the base class stores in degrees.
float FUN_140009240()
{
    return (DAT_1436cb314 * DAT_14371c308);
}
}   // namespace f4m_140009240

// @f4 0x140009260
namespace f4m_140009260 {
extern float DAT_1438487e0;
extern float DAT_1438487e4;
extern float DAT_1438487e8;

struct Counter {
    virtual void Func0() throw();
    virtual void Func1() throw();
    long count;
};

struct Obj {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    Counter counter;
};

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Result {
    Vec3 v;
    uint8_t padc[0x4];
    void* q;
};

struct Ptr {
    Obj* ptr;
    Ptr(Obj* p) throw() : ptr(p) {}
    ~Ptr() throw() {
        if (ptr) {
            Counter* c = &ptr->counter;
            if ((_InterlockedDecrement(&c->count) & 0x3ff) == 0) {
                c->Func1();
            }
        }
    }
};

void FUN_14000ac90(void* self, Obj** out) throw();
Result* FUN_14040bcb0(Obj* obj, Result* tmp) throw();

class Target {
public:
    bool FUN_140009260(Result& out);
};

bool Target::FUN_140009260(Result& out)
{
    Obj* raw = nullptr;
    FUN_14000ac90((uint8_t*)this + 8, &raw);
    Ptr h(raw);
    Result tmp;
    Result tmp2;
    Result* src;
    if (h.ptr) {
        src = FUN_14040bcb0(h.ptr, &tmp2);
    } else {
        tmp.v.x = DAT_1438487e0;
        tmp.v.y = DAT_1438487e4;
        tmp.v.z = DAT_1438487e8;
        tmp.q = nullptr;
        src = &tmp;
    }
    out.v = src->v;
    out.q = src->q;
    return h.ptr != nullptr;
}
}   // namespace f4m_140009260

// @f4 0x140009330
namespace f4m_140009330 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    volatile uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t HandleIndex() const { return refCount >> 11; }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
    uint32_t Index() const { return value & ((1u << IndexBits) - 1); }
    bool SameAge(const BSUntypedPointerHandle& other) const
    {
        return ((value ^ other.value) & (((1u << AgeBits) - 1) << IndexBits)) == 0;
    }
};

typedef BSUntypedPointerHandle<21, 5> UntypedHandle;
template <class T, class Handle = UntypedHandle> class BSPointerHandle : public Handle {};

struct HandleEntry {
    enum { kInUse = 1u << 26 };
    UntypedHandle handle;
    BSHandleRefObject* object;
};

extern "C" HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool IsValid(const BSPointerHandle<T>& handle)
    {
        const uint32_t index = handle.Index();
        const HandleEntry& entry = DAT_1438cd030[index];
        bool valid = false;
        if ((entry.handle.value & HandleEntry::kInUse) && entry.handle.SameAge(handle))
            valid = entry.object->HandleIndex() == index;
        return valid;
    }
};

class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class NiPoint3;
class BGSWorldLocation;

// Interface prefix through IsValid. The unnamed accessors are identified by
// their implementations in the two reference-backed location classes.
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual bool IsRefInSameCellOrWorld(TESObjectREFR* ref) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR* ref) const;
    virtual bool IsRefAt(TESObjectREFR* ref) const;
    virtual float GetHeading() const;
    virtual const NiPoint3& GetPosition() const;
    virtual TESObjectCELL* GetCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual float GetRadius() const;
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual bool UsesMinimumRadius() const;
    virtual float GetAngleTolerance() const;
    virtual bool GetWorldLocation(BGSWorldLocation& location) const;
    virtual bool IsRadiusLocation() const;
    virtual BSPointerHandle<TESObjectREFR> GetRefHandle() const;
    virtual bool IsValid() const;
};

class BGSAIWorldLocation : public IAIWorldLocation {};
template <class T, class Base> class BGSTypedItem : public Base {};

class BGSPrimitive;

class BGSAIWorldLocationPrimitive : public BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation> {
public:
    virtual bool IsValid() const;
private:
    BSPointerHandle<TESObjectREFR> refHandle;
    BGSPrimitive* primitive;
};

// src: PC_PDB_2019 0x140009330
bool BGSAIWorldLocationPrimitive::IsValid() const
{
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(refHandle) &&
        (GetWorldSpace() || GetCell()) && primitive;
}
}   // namespace f4m_140009330

// @f4 0x1400093c0
namespace f4m_1400093c0 {
// Always false (a trivial override).
bool FUN_1400093c0()
{
    return false;
}
}   // namespace f4m_1400093c0

// @f4 0x1400093d0
namespace f4m_1400093d0 {
// Always reports true; BGSAIWorldLocationPrimitive virtual slot 14.
bool FUN_1400093d0()
{
	return true;
}
}   // namespace f4m_1400093d0

// @f4 0x140009510
namespace f4m_140009510 {
extern "C" {
void FUN_140009f10(void* context, void* member);
void FUN_140d06e20(void* context, void* member, uint32_t first, uint32_t second);
}

void FUN_140009f10_wrapper(uint8_t* self, void* context)
{
    FUN_140009f10(context, self + 0x08);
    FUN_140d06e20(context, self + 0x70, 1, 1);
}
}   // namespace f4m_140009510

// @f4 0x140009560
namespace f4m_140009560 {
extern "C" void FUN_1400095c0(void* self);

// src: PC_PDB_2019 0x140009560
void FUN_140009560(void* self, void* aBuffer)
{
    FUN_1400095c0(self);
}
}   // namespace f4m_140009560

// @f4 0x140009570
namespace f4m_140009570 {
struct ObjectRefHandle
{
	uint32_t handle;  // 00
};

class TESObjectREFR
{
public:
	ObjectRefHandle* FUN_140411410(ObjectRefHandle* a_out) throw();  // the reference's handle
};

struct HandleTask
{
	void FUN_1400095c0() throw();  // queue

	uint64_t        unk00;   // 00
	ObjectRefHandle target;  // 08
};

class ITaskFactory
{
public:
	virtual void Unk00();
	virtual HandleTask* Create();  // 08
};

extern ITaskFactory* DAT_1438cd010;

// src: reasoned - creates a task aimed at the reference and queues it.
struct TaskRequest
{
	HandleTask* FUN_140009570();

	TESObjectREFR* ref;  // 00
};

HandleTask* TaskRequest::FUN_140009570()
{
	HandleTask* task = DAT_1438cd010->Create();
	ObjectRefHandle handle;
	task->target = *ref->FUN_140411410(&handle);
	task->FUN_1400095c0();
	return task;
}
}   // namespace f4m_140009570

// @f4 0x140009c40
namespace f4m_140009c40 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140009c40(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140009c40

// @f4 0x140009cc0
namespace f4m_140009cc0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140009cc0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140009cc0

// @f4 0x140009d90
namespace f4m_140009d90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140009d90(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140009d90

// @f4 0x140009de0
namespace f4m_140009de0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140009de0(ManagedObject* const& object)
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
}   // namespace f4m_140009de0

// @f4 0x140009e60
namespace f4m_140009e60 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140009e60(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140009e60

// @f4 0x140009e80
namespace f4m_140009e80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140009e80(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140009e80

// @f4 0x140009eb0
namespace f4m_140009eb0 {
// RTTI type descriptors present in the executable; stand-in class shapes only
// need to be polymorphic for the dynamic_cast.  src: RTTI (type descriptors)
class TESForm {
public:
    virtual void v00();
};

// Stand-in owner of FUN_140009eb0.  src: reasoned (staging file, no RTTI for it yet)
class ResolveHelper {
public:
    bool FUN_140009eb0(TESObjectREFR** out);
};

// Placeholder callees (Q9 debt): bound by address, signatures inferred from this call site.
extern bool     FUN_140d06bc0(ResolveHelper* helper, uint32_t* outHandle);
extern TESForm* FUN_140152c90(uint32_t handle);

bool ResolveHelper::FUN_140009eb0(TESObjectREFR** out)
{
    uint32_t handle = 0;
    bool ok = FUN_140d06bc0(this, &handle);
    TESForm* form = FUN_140152c90(handle);
    *out = dynamic_cast<TESObjectREFR*>(form);
    return ok;
}
}   // namespace f4m_140009eb0

// @f4 0x140009f10
namespace f4m_140009f10 {
struct TESForm;

// The reference the cast produces; only the flag word at +0x28 is looked at.
struct TESObjectREFR_140009f10
{
    char unk00[0x28];
    unsigned int flags28;
};

// The game's own type descriptors: TESForm (the source type) and the target type.
extern "C" const unsigned char DAT_1436cb140[];
extern "C" const unsigned char DAT_1436cb328[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
// Value written when the object carries none of the flags below.
extern "C" int DAT_1438cce04;
extern "C" bool FUN_140d06bc0(void* a_object, int* a_id);
extern "C" TESForm* FUN_140152c90(int a_id);
extern "C" void FUN_14000a8a0(int* a_out, void* a_ref);

// Writes the value that goes with this object into a_out; a_id comes back from the object.
bool FUN_140009f10(void* a_object, int* a_out)
{
    int* dst = a_out;
    int id = 0;
    bool ok = FUN_140d06bc0(a_object, &id);
    TESObjectREFR_140009f10* ref = (TESObjectREFR_140009f10*)FUN_142936c62(
        FUN_140152c90(id), 0, (const void*)DAT_1436cb140, (const void*)DAT_1436cb328, 0);
    if (ref && (ref->flags28 & 0x3ff) == 0) {
        *dst = DAT_1438cce04;
        return ok;
    }
    int value;
    FUN_14000a8a0(&value, ref);
    *dst = value;
    return ok;
}
}   // namespace f4m_140009f10

// @f4 0x140009fb0
namespace f4m_140009fb0 {
class HandleManager;

class TESForm {
public:
	virtual ~TESForm();
};

// Intrusive handle-ref base at +0x20 in TESObjectREFR.  src: PC_PDB_2019 0x140009fb0
class BSHandleRefObject {
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();

	uint32_t m_uiRefCount;
};

class TESObjectREFR : public TESForm {
public:
	char _pad[0x18];
	BSHandleRefObject handleRef;
};

template <class T>
class NiPointer {
public:
	T* m_pObject;
};

template <uint32_t FREE, uint32_t AGE>
class BSUntypedPointerHandle {
public:
	// Non-trivial copy forces MSVC x64 to pass this UDT by invisible reference.
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_bits(other.m_bits) {}

	uint32_t m_bits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
	// noalias: Library L0335 — game treats the out-pointer as not escaping.
	__declspec(noalias) static bool GetSmartPointer(
		BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
		NiPointer<T>& aspPointer);
};

// src: PC_PDB_2019 0x140009fb0
class BGSSaveGameBuffer {
public:
	virtual ~BGSSaveGameBuffer();

	void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

	template <class T, class Handle>
	void SaveFormID(BSPointerHandle<T, Handle> ahHandle, unsigned int aiUnusuedMetaDataArg);

	char Buffer[8];
	unsigned int iBufferSize;
	unsigned int iBufferPosition;
};

// Resolves the handle to a smart pointer, writes its form id, then releases.
// src: PC_PDB_2019 0x140009fb0
template <>
void BGSSaveGameBuffer::SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahHandle,
	unsigned int aiUnusuedMetaDataArg)
{
	NiPointer<TESObjectREFR> spForm;
	spForm.m_pObject = 0;
	BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spForm);
	TESObjectREFR* pObject = spForm.m_pObject;
	SaveFormID(pObject, aiUnusuedMetaDataArg);
	if (pObject) {
		BSHandleRefObject* pRef = &pObject->handleRef;
		uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pRef->m_uiRefCount));
		if ((uiNewRefCount & 0x3FF) == 0) {
			pRef->DeleteThis();
		}
	}
}
}   // namespace f4m_140009fb0
