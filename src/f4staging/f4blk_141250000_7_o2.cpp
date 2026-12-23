// src/f4staging/f4blk_141250000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x1412571b0
namespace f4m_1412571b0 {
// src: REASONED copies the observed fields in order.
void CopyDword3CTo0And40To4And44To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[15];
    dest[1] = src[16];
    dest[2] = src[17];
}
}   // namespace f4m_1412571b0

// @f4 0x1412571d0
namespace f4m_1412571d0 {
struct FUN_1412571d0_Param
{
    uint64_t unk00[6];
};

void FUN_1412571d0(FUN_1412571d0_Param* self, float val1, float val2, float val3)
{
    float* out = (float*)&self->unk00[6];
    out[0] = val1;
    out[1] = val2;
    out[2] = val3;
}
}   // namespace f4m_1412571d0

// @f4 0x1412571f0
namespace f4m_1412571f0 {
// src: REASONED copies the observed fields in order.
void CopyDword0To3CAnd4To40And8To44(uint32_t* dest, const uint32_t* src) {
    dest[15] = src[0];
    dest[16] = src[1];
    dest[17] = src[2];
}
}   // namespace f4m_1412571f0

// @f4 0x141257210
namespace f4m_141257210 {
void* FUN_141257210(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_141257210

// @f4 0x141257220
namespace f4m_141257220 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141257220(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_141257220

// @f4 0x141257250
namespace f4m_141257250 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141257250(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_141257250

// @f4 0x141257280
namespace f4m_141257280 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141257280(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141257280

// @f4 0x141257300
namespace f4m_141257300 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141257300(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141257300

// @f4 0x1412573b0
namespace f4m_1412573b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412573b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412573b0

// @f4 0x1412573d0
namespace f4m_1412573d0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1412573d0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412573d0

// @f4 0x141257420
namespace f4m_141257420 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141257420(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141257420

// @f4 0x141257470
namespace f4m_141257470 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141257470(ManagedObject* const& object)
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
}   // namespace f4m_141257470

// @f4 0x1412574f0
namespace f4m_1412574f0 {
struct EntryFilter1412574f0 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_1412574f0(const EntryFilter1412574f0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1412574f0

// @f4 0x141257530
namespace f4m_141257530 {
struct EntryArray;
struct ArrayEntry;

uint32_t FUN_1400115b0(EntryArray* array, const ArrayEntry& entry);

struct EntryDestination
{
    EntryArray* array;
};

struct AppendEntryVisitor
{
    EntryDestination* destination;

    int32_t FUN_141257530(const ArrayEntry& entry);
};

int32_t AppendEntryVisitor::FUN_141257530(const ArrayEntry& entry)
{
    FUN_1400115b0(destination->array, entry);
    return 1;
}
}   // namespace f4m_141257530

// @f4 0x141257570
namespace f4m_141257570 {
struct Form_141257570
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141257570
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_141257570** form);

struct Functor_141257570
{
    const uint8_t* formType;
    Collector_141257570** collector;

    uint32_t operator()(Form_141257570** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_141257570(Functor_141257570* self, Form_141257570** form)
{
    return (*self)(form);
}
}   // namespace f4m_141257570

// @f4 0x1412575a0
namespace f4m_1412575a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member28
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
};
extern void* DAT_142d85088[];
void FUN_1408245e0(void* apThis);
extern void* DAT_142c5fba8[];

Object* FUN_1412575a0(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d85088;
	FUN_1408245e0(&apThis->k28);
	apThis->pVtable = DAT_142c5fba8;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1412575a0

// @f4 0x141257680
namespace f4m_141257680 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141257680(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141257680

// @f4 0x1412576d0
namespace f4m_1412576d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412576d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412576d0

// @f4 0x141257890
namespace f4m_141257890 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*);

// src: modding community, the mutable string stores 16-bit length and capacity.
struct BSString {
    char* data;
    uint16_t length;
    uint16_t capacity;


};

// src: modding community, the interface uses Scaleform values for movie objects.
namespace Scaleform {
namespace GFx {
struct Value {
    ~Value();

    void* objectInterface;
    uint32_t type;
    uint64_t value;
};

struct Movie;
}
}

void FUN_142114350(Scaleform::GFx::Value*);
inline Scaleform::GFx::Value::~Value() {
    FUN_142114350(this);
}

void FUN_141b10fc0(BSTArrayBase*);
void FUN_141b11250(BSTArrayHeapAllocator*);

// src: reasoned name, holds the values exposed to the book movie.
struct BookPageArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() {
        Scaleform::GFx::Value* page = static_cast<Scaleform::GFx::Value*>(data);
        if (page) {
            uint32_t count = size;
            if (count) {
                size_t remaining = count;
                do {
                    page->~Value();
                    ++page;
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
    }

    void Destroy() {
        Clear();
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

// src: RTTI and modding community.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct NiPointer {
    NiRefObject* object;

    void Reset() {
        NiRefObject* previous = object;
        if (previous) {
            object = nullptr;
            if (AtomicDecrement(&previous->refCount) == 0) {
                previous->DeleteThis();
            }
        }
    }

    void Release() {
        NiRefObject* previous = object;
        if (previous && AtomicDecrement(&previous->refCount) == 0) {
            previous->DeleteThis();
        }
    }
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

struct MenuVTable;

// src: RTTI.
class SWFToCodeFunctionHandler {
public:
    const MenuVTable* menuVTable;

    uint32_t refCount;
};

class BSInputEventUser {
public:
    const MenuVTable* inputVTable;
    bool inputEnabled;
    uint32_t inputContextState;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    struct MenuObject {
        void* objectInterface;
        uint32_t type;
        uint64_t value;
        void* displayObject;
    };

    MenuObject menuObject;
    Scaleform::GFx::Movie* movie;
    const char* customRendererName;
    const char* menuName;
    uint32_t menuFlags;
    uint32_t advancesWithoutRender;
    uint32_t depthPriority;
    uint32_t inputContext;
    void* menuViewport;
};

class GameMenuBase;
void FUN_140b325a0(GameMenuBase*);

class GameMenuBase : public IMenu {
protected:

    BSTArrayHeapAllocator shaderTargetAllocator;
    BSTArrayBase shaderTargetCount;
    void* shaderFilters;
    void* buttonHintBar;
    void* menuDisplay;
    float viewportLeft;
    float viewportRight;
    float viewportTop;
    float viewportBottom;
    void* screenFilter;
    void* colorFilter;
    void* menuRenderTarget;
    void* menuEffect;
    void* filterHolder;
    void* displayState;
};

class SimpleAnimationGraphManagerHolder;
void FUN_140821720(SimpleAnimationGraphManagerHolder*);

class SimpleAnimationGraphManagerHolder {
public:
    const MenuVTable* animationVTable;

    void* animationGraphManager;
    void* animationGraphOwner;
};

struct BSAnimationGraphEvent;
template <class Event>
class BSTEventSink {
public:
    const MenuVTable* eventVTable;
};

struct MenuGraphics;
struct AnimationManager;
struct MenuEventSource;
struct MenuEvent;
struct BookMenuRuntime {
    std::aligned_storage<0x1B0, 8>::type runtimeState;
    uint32_t openBookCount;
};

class BookMenu : public GameMenuBase,
                 public SimpleAnimationGraphManagerHolder,
                 public BSTEventSink<BSAnimationGraphEvent> {
public:
    ~BookMenu();

private:
    BookPageArray pages;
    NiPointer bookScene;
    NiPointer pageScene;
};

extern const MenuVTable DAT_142d852c8;
extern const MenuVTable DAT_142d85378;
extern const MenuVTable DAT_142d853c8;
extern const MenuVTable DAT_142d854a8;
extern const MenuVTable DAT_142c879f0;

extern BookMenu* DAT_145adb180;
extern void* DAT_145adb188;
extern void* DAT_145adb190;
extern BSString DAT_145adb1c8;
extern TESObjectREFR* DAT_145adb1d8;
extern AnimationManager* DAT_145aa4730;
extern MenuGraphics* DAT_1459d9dd0;
extern BookMenuRuntime* DAT_1467220e8;
extern MenuEventSource* DAT_1458d0ac8;

void FUN_1412b67e0(AnimationManager*, NiRefObject*, unsigned int);
void FUN_1412b6940(AnimationManager*, unsigned int);
void* FUN_140ae5ca0(const char**);
void FUN_140ae5ad0(void*);
void* FUN_140a4fd80();
void FUN_140ae2030(void*);
void FUN_140c1f950(MenuGraphics*);
MenuEvent* FUN_14204c930();
void FUN_14204cb90(MenuEventSource*, MenuEvent*, unsigned int);

// src: RTTI, the destructor restores the BookMenu vtables before tearing down the book.
BookMenu::~BookMenu() {
    menuVTable = &DAT_142d852c8;
    inputVTable = &DAT_142d85378;
    animationVTable = &DAT_142d853c8;
    eventVTable = &DAT_142d854a8;
    DAT_145adb180 = nullptr;
    pages.Clear();
    {
        BSString& text = DAT_145adb1c8;
        char* buffer = text.data;
        size_t required = 1;
        char* previous = buffer;
        if (static_cast<uint16_t>(required) > text.capacity) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            buffer = static_cast<char*>(DAT_1438cc980.Allocate(required, 0, false));
            text.data = buffer;
            size_t allocated = buffer ? required : 0;
            text.capacity = allocated <= UINT16_MAX ? static_cast<uint16_t>(allocated) : UINT16_MAX;
            if (text.capacity < required) {
                required = text.capacity;
            }
        }
        if (buffer) {
            if (required) {
                buffer[0] = '\0';
                text.length = 0;
            } else {
                text.length = 0;
                text.capacity = 0;
                text.data = nullptr;
            }
            if (previous != text.data && previous) {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(previous, false);
            }
        }
    }
    DAT_145adb188 = nullptr;
    DAT_145adb190 = nullptr;
    FUN_1412b67e0(DAT_145aa4730, bookScene.object, 3);
    bookScene.Reset();
    TESObjectREFR* book = DAT_145adb1d8;
    if (book) {
        DAT_145adb1d8 = nullptr;
        book->DecRefCount();
    }
    FUN_1412b6940(DAT_145aa4730, 3);
    void* renderer = FUN_140ae5ca0(&customRendererName);
    if (renderer) {
        FUN_140ae5ad0(renderer);
    }
    FUN_140ae2030(FUN_140a4fd80());
    if (DAT_1459d9dd0) {
        FUN_140c1f950(DAT_1459d9dd0);
    }
    --DAT_1467220e8->openBookCount;
    MenuEventSource* eventSource = DAT_1458d0ac8;
    FUN_14204cb90(eventSource, FUN_14204c930(), 3);

    pageScene.Release();
    bookScene.Release();
    pages.Destroy();
    eventVTable = &DAT_142c879f0;
    FUN_140821720(this);
    FUN_140b325a0(this);
}
}   // namespace f4m_141257890
