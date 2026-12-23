// src/f4staging/f4blk_140b80000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140b831d0
namespace f4m_140b831d0 {
extern void* DAT_1458d0ac8;
extern unsigned char DAT_145a67e20[];

void FUN_141b41ed0(void*, void*);
void* FUN_14204bcd0();
void FUN_14204cb90(void*, void*, int);

void FUN_140b831d0(void* object)
{
    FUN_141b41ed0(DAT_145a67e20, object);
    void* value = DAT_1458d0ac8;
    FUN_14204cb90(value, FUN_14204bcd0(), 1);
}
}   // namespace f4m_140b831d0

// @f4 0x140b83210
namespace f4m_140b83210 {
extern void* DAT_1458d0ac8;
extern unsigned char DAT_145a67e20[];

void FUN_141b41ed0(void*, void*);
void* FUN_14204c510();
void FUN_14204cb90(void*, void*, int);

void FUN_140b83210(void* object)
{
    FUN_141b41ed0(DAT_145a67e20, object);
    void* value = DAT_1458d0ac8;
    FUN_14204cb90(value, FUN_14204c510(), 1);
}
}   // namespace f4m_140b83210

// @f4 0x140b83250
namespace f4m_140b83250 {
extern "C" void FUN_141b41d40(void* self, const char* str);
extern "C" void FUN_142936bcc(void* self);

extern "C" uint32_t DAT_145a65848;
extern "C" uint64_t DAT_145a65840;
extern "C" uint8_t DAT_142bcaa30;

extern "C" bool FUN_140b83250(void* unused, void* obj)
{
    if ((DAT_145a65848 & 1U) == 0) {
        DAT_145a65848 |= 1U;
        FUN_141b41d40(&DAT_145a65840, "Jump");
        FUN_142936bcc(&DAT_142bcaa30);
    }
    return *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(obj) + 0x28) == DAT_145a65840;
}
}   // namespace f4m_140b83250

// @f4 0x140b833d0
namespace f4m_140b833d0 {
extern "C" bool FUN_14210f6f0(void* self, void* param);

extern "C" bool FUN_140b833d0(uint8_t* self, uint8_t* param)
{
    if (self[0xF1] == 0 || self[0xF0] == 0 || *reinterpret_cast<uint32_t*>(param + 0x10) != 4) {
        if (!FUN_14210f6f0(self, param)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140b833d0

// @f4 0x140b834d0
namespace f4m_140b834d0 {
// src: PC_PDB_2019 0x140b834d0
// HolotapeMenu::ClearSounds
// Releases every registered sound handle and frees the menu's sound list.

class MenuOpenCloseEvent;

// One entry of the menu's sound list.
class BSSoundHandle
{
public:
	bool Release(bool a_fadeOut);

	uint32_t m_handle;   // 0x0
	bool m_playing;      // 0x4
};

// The menu's sound list: element storage from the heap allocator, count in the base.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink();
	virtual void Receive(const Event* a_event);
};

// The menu base: nothing here is used by the sound list, only its extent matters.
class GameMenuBase
{
private:
	unsigned char m_state[224];
};

class HolotapeMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent>
{
protected:
	void ClearSounds();

	BSTArray<BSSoundHandle, BSTArrayHeapAllocator> RegisteredSoundsA;   // 0xe8
	bool bUseOwnCursor;                                                 // 0x100
	bool bIsMinigame;                                                   // 0x101
};

void HolotapeMenu::ClearSounds()
{
	BSTArray<BSSoundHandle, BSTArrayHeapAllocator>& sounds = RegisteredSoundsA;
	BSSoundHandle* pSound = sounds.size == 0 ? 0 : static_cast<BSSoundHandle*>(sounds.data);
	BSSoundHandle* pEnd = sounds.size == 0 ? 0 : static_cast<BSSoundHandle*>(sounds.data) + sounds.size;
	while (pSound != pEnd)
	{
		pSound->Release(false);
		++pSound;
	}
	if (sounds.data)
	{
		sounds.Deallocate();
		sounds.size = 0;
	}
}
}   // namespace f4m_140b834d0

// @f4 0x140b835d0
namespace f4m_140b835d0 {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);
    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
};

struct MovieValue {
    void* objects;
    uint32_t type;
    union {
        uint32_t number;
        void* data;
    } value;
};

void FUN_1420b9c80(void* objects, MovieValue* value, void* data);
TESForm* FUN_140b83550(void* a, void* b);
bool FUN_140131f80(TESFile* file);

void FUN_140b835d0(void* a, void* b, MovieValue* out)
{
    TESForm* form = FUN_140b83550(a, b);
    if (form) {
        TESFile* file = form->GetFile(0);
        uint32_t mask;
        if (file && FUN_140131f80(file))
            mask = 0xfff;
        else
            mask = 0xffffff;
        uint32_t id = form->formID & mask;
        if ((bool)((out->type >> 6) & 1)) {
            FUN_1420b9c80(out->objects, out, out->value.data);
            out->objects = 0;
        }
        out->type = 4;
        out->value.number = id;
    }
}
}   // namespace f4m_140b835d0

// @f4 0x140b83740
namespace f4m_140b83740 {
class Object_140b83740
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Update();      // 0x30
};

struct Visitor_140b83740
{
    uint32_t FUN_140b83740(Object_140b83740* object);
};

// Visit callback: updates the object (if any) and continues (1).
uint32_t Visitor_140b83740::FUN_140b83740(Object_140b83740* object)
{
    if (object)
        object->Update();
    return 1;
}
}   // namespace f4m_140b83740

// @f4 0x140b83770
namespace f4m_140b83770 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140b83770(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140b83770

// @f4 0x140b837c0
namespace f4m_140b837c0 {
void FUN_140097c20(char*, char*, char*);
char* FUN_14008acc0(char*, uint64_t*);
void FUN_14000ac90(char*, char*);
extern char* DAT_145aa4388;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140b837c0(char* arg0, char* arg1)
{
    uint64_t out1;
    char* value1 = DAT_145aa4388;
    char* value2 = *reinterpret_cast<char**>((value1 + 0xA40));
    char* value3 = *reinterpret_cast<char**>(arg1);
    if (value3 == value2) {
        char* value4 = *reinterpret_cast<char**>((arg1 + 0x8));
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value6 = *reinterpret_cast<char**>(arg0);
        char* value7 = *reinterpret_cast<char**>((value4 + 0x18));
        FUN_140097c20(value7, value6, value5);
        char* value9 = *reinterpret_cast<char**>((arg1 + 0x8));
        char* value10 = *reinterpret_cast<char**>((value9 + 0x18));
        char* result11 = FUN_14008acc0(value10, &out1);
        char* value12 = *reinterpret_cast<char**>((arg0 + 0x10));
        FUN_14000ac90(result11, value12);
    }
    char* value15 = *reinterpret_cast<char**>(arg0);
    uint16_t value16 = *reinterpret_cast<uint16_t*>(value15);
    bool value17 = value16 == 0;
    return value17;
}
}   // namespace f4m_140b837c0

// @f4 0x140b83850
namespace f4m_140b83850 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b83850(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b83850

// @f4 0x140b838d0
namespace f4m_140b838d0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b838d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b838d0

// @f4 0x140b83950
namespace f4m_140b83950 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b83950(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b83950

// @f4 0x140b839d0
namespace f4m_140b839d0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b839d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b839d0

// @f4 0x140b83a50
namespace f4m_140b83a50 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b83a50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b83a50

// @f4 0x140b83ae0
namespace f4m_140b83ae0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b83ae0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b83ae0

// @f4 0x140b83b30
namespace f4m_140b83b30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b83b30(ManagedObject* const& object)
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
}   // namespace f4m_140b83b30

// @f4 0x140b83bb0
namespace f4m_140b83bb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b83bb0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b83bb0

// @f4 0x140b83bd0
namespace f4m_140b83bd0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b83bd0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b83bd0

// @f4 0x140b83c20
namespace f4m_140b83c20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b83c20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b83c20

// @f4 0x140b83c70
namespace f4m_140b83c70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b83c70(ManagedObject* const& object)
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
}   // namespace f4m_140b83c70

// @f4 0x140b83cd0
namespace f4m_140b83cd0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140b83cd0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b83cd0

// @f4 0x140b83cf0
namespace f4m_140b83cf0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b83cf0(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b83cf0

// @f4 0x140b83d20
namespace f4m_140b83d20 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140b83d20(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b83d20

// @f4 0x140b83d40
namespace f4m_140b83d40 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b83d40(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b83d40

// @f4 0x140b83e30
namespace f4m_140b83e30 {
class TESObjectREFR;
class TESBoundObject;
class HandleManager;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : m_kHandle(other.m_kHandle) {}

    Handle m_kHandle;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arUniqueID, unsigned int& arBaseID) const;
    BSPointerHandle<TESObjectREFR> GetOriginalReference() const;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        void* unk00;
        uint32_t uiRefCount;
        Stack* pNextStack;
        BSTSmartPointer<ExtraDataList> pExtra;
    };

    TESBoundObject* pObject;
    Stack* pStackData;
};

struct DefaultObjectData_140b83e30
{
    TESBoundObject* GetHolotapeObject() const { return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const uint8_t*>(this) + 0xa40); }
};

extern DefaultObjectData_140b83e30* DAT_145aa4388;

struct HolotapeFinder_140b83e30
{
    unsigned short& uniqueID;
    unsigned int& baseID;
    NiPointer<TESObjectREFR>& reference;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) const
    {
        if (item.pObject == DAT_145aa4388->GetHolotapeObject())
        {
            item.pStackData->pExtra->GetUniqueID(uniqueID, baseID);
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(item.pStackData->pExtra->GetOriginalReference(), reference);
        }
        return static_cast<BSContainer::ForEachResult>(uniqueID == 0);
    }
};

struct InventoryItemArray_140b83e30 : BSTArrayHeapAllocator, BSTArrayBase
{
    const BGSInventoryItem* begin() const { return size == 0 ? 0 : static_cast<const BGSInventoryItem*>(data); }
    const BGSInventoryItem* end() const { return size == 0 ? 0 : static_cast<const BGSInventoryItem*>(data) + size; }

    BSContainer::ForEachResult FUN_140b83e30(const HolotapeFinder_140b83e30& functor) const;
};


// src: PC_PDB_2019 0x140b83e30
BSContainer::ForEachResult InventoryItemArray_140b83e30::FUN_140b83e30(const HolotapeFinder_140b83e30& functor) const
{
    const BGSInventoryItem* it = begin();
    const BGSInventoryItem* last = end();
    if (it != last)
    {
        BSContainer::ForEachResult result;
        do
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
            ++it;
        } while (it != last);
        return result;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140b83e30

// @f4 0x140b83f00
namespace f4m_140b83f00 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b83f00 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140b83f00* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140b83f00* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b83f00 {
    explicit ReadLockGuard140b83f00(ReadWriteLock140b83f00* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140b83f00() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140b83f00* lock;
};

struct Collection140b83f00 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b83f00 lock;  // 78

    void FUN_140b83f00(void* argument);
};
// Work on the items with `argument`.
void FUN_140b83e30(void* items, void* argument) throw();

// Run FUN_140b83e30 on the items under the read lock.
void Collection140b83f00::FUN_140b83f00(void* argument)
{
    ReadLockGuard140b83f00 guard(&lock);
    FUN_140b83e30(items, argument);
}
}   // namespace f4m_140b83f00

// @f4 0x140b83f50
namespace f4m_140b83f50 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESBoundObject {};
class BGSNote : public TESBoundObject {};
class TESObjectREFR;
template <class T> class NiPointer;
class HandleManager;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle&);
    unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>&, NiPointer<T>&);
};

class ExtraDataList {
public:
    void GetUniqueID(unsigned short&, unsigned int&) const;
    BSPointerHandle<TESObjectREFR> GetOriginalReference() const;
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* ptr;
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class PlayerCharacter {
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18; // meaning unknown
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38; // meaning unknown
    uint64_t uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58; // meaning unknown
    uint64_t uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78; // meaning unknown
    uint64_t uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98; // meaning unknown
    uint64_t uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8; // meaning unknown
    uint64_t uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8; // meaning unknown
    uint64_t uiUnknownE0, uiUnknownE8, uiUnknownF0, uiUnknownF8; // meaning unknown
    uint64_t uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118; // meaning unknown
    uint64_t uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138; // meaning unknown
    uint64_t uiUnknown140, uiUnknown148, uiUnknown150, uiUnknown158; // meaning unknown
    uint64_t uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178; // meaning unknown
    uint64_t uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198; // meaning unknown
    uint64_t uiUnknown1A0, uiUnknown1A8, uiUnknown1B0, uiUnknown1B8; // meaning unknown
    uint64_t uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8; // meaning unknown
    uint64_t uiUnknown1E0, uiUnknown1E8, uiUnknown1F0, uiUnknown1F8; // meaning unknown
    uint64_t uiUnknown200, uiUnknown208, uiUnknown210, uiUnknown218; // meaning unknown
    uint64_t uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238; // meaning unknown
    uint64_t uiUnknown240, uiUnknown248, uiUnknown250, uiUnknown258; // meaning unknown
    uint64_t uiUnknown260, uiUnknown268, uiUnknown270, uiUnknown278; // meaning unknown
    uint64_t uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298; // meaning unknown
    uint64_t uiUnknown2A0, uiUnknown2A8, uiUnknown2B0, uiUnknown2B8; // meaning unknown
    uint64_t uiUnknown2C0, uiUnknown2C8, uiUnknown2D0, uiUnknown2D8; // meaning unknown
    uint64_t uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8; // meaning unknown
    uint64_t uiUnknown300, uiUnknown308, uiUnknown310, uiUnknown318; // meaning unknown
    uint64_t uiUnknown320, uiUnknown328, uiUnknown330, uiUnknown338; // meaning unknown
    uint64_t uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358; // meaning unknown
    uint64_t uiUnknown360, uiUnknown368, uiUnknown370, uiUnknown378; // meaning unknown
    uint64_t uiUnknown380, uiUnknown388, uiUnknown390, uiUnknown398; // meaning unknown
    uint64_t uiUnknown3A0, uiUnknown3A8, uiUnknown3B0, uiUnknown3B8; // meaning unknown
    uint64_t uiUnknown3C0, uiUnknown3C8, uiUnknown3D0, uiUnknown3D8; // meaning unknown
    uint64_t uiUnknown3E0, uiUnknown3E8, uiUnknown3F0, uiUnknown3F8; // meaning unknown
    uint64_t uiUnknown400, uiUnknown408, uiUnknown410, uiUnknown418; // meaning unknown
    uint64_t uiUnknown420, uiUnknown428, uiUnknown430, uiUnknown438; // meaning unknown
    uint64_t uiUnknown440, uiUnknown448, uiUnknown450, uiUnknown458; // meaning unknown
    uint64_t uiUnknown460, uiUnknown468, uiUnknown470, uiUnknown478; // meaning unknown
    uint64_t uiUnknown480, uiUnknown488, uiUnknown490, uiUnknown498; // meaning unknown
    uint64_t uiUnknown4A0, uiUnknown4A8, uiUnknown4B0, uiUnknown4B8; // meaning unknown
    uint64_t uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8; // meaning unknown
    uint64_t uiUnknown4E0, uiUnknown4E8, uiUnknown4F0, uiUnknown4F8; // meaning unknown
    uint64_t uiUnknown500, uiUnknown508, uiUnknown510, uiUnknown518; // meaning unknown
    uint64_t uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538; // meaning unknown
    uint64_t uiUnknown540, uiUnknown548, uiUnknown550, uiUnknown558; // meaning unknown
    uint64_t uiUnknown560, uiUnknown568, uiUnknown570, uiUnknown578; // meaning unknown
    uint64_t uiUnknown580, uiUnknown588, uiUnknown590, uiUnknown598; // meaning unknown
    uint64_t uiUnknown5A0, uiUnknown5A8, uiUnknown5B0, uiUnknown5B8; // meaning unknown
    uint64_t uiUnknown5C0, uiUnknown5C8, uiUnknown5D0, uiUnknown5D8; // meaning unknown
    uint64_t uiUnknown5E0, uiUnknown5E8, uiUnknown5F0, uiUnknown5F8; // meaning unknown
    uint64_t uiUnknown600, uiUnknown608, uiUnknown610, uiUnknown618; // meaning unknown
    uint64_t uiUnknown620, uiUnknown628, uiUnknown630, uiUnknown638; // meaning unknown
    uint64_t uiUnknown640, uiUnknown648, uiUnknown650, uiUnknown658; // meaning unknown
    uint64_t uiUnknown660, uiUnknown668, uiUnknown670, uiUnknown678; // meaning unknown
    uint64_t uiUnknown680, uiUnknown688, uiUnknown690, uiUnknown698; // meaning unknown
    uint64_t uiUnknown6A0, uiUnknown6A8, uiUnknown6B0, uiUnknown6B8; // meaning unknown
    uint64_t uiUnknown6C0, uiUnknown6C8, uiUnknown6D0, uiUnknown6D8; // meaning unknown
    uint64_t uiUnknown6E0, uiUnknown6E8, uiUnknown6F0, uiUnknown6F8; // meaning unknown
    uint64_t uiUnknown700, uiUnknown708, uiUnknown710, uiUnknown718; // meaning unknown
    uint64_t uiUnknown720, uiUnknown728, uiUnknown730, uiUnknown738; // meaning unknown
    uint64_t uiUnknown740, uiUnknown748, uiUnknown750, uiUnknown758; // meaning unknown
    uint64_t uiUnknown760, uiUnknown768, uiUnknown770, uiUnknown778; // meaning unknown
    uint64_t uiUnknown780, uiUnknown788, uiUnknown790, uiUnknown798; // meaning unknown
    uint64_t uiUnknown7A0, uiUnknown7A8, uiUnknown7B0, uiUnknown7B8; // meaning unknown
    uint64_t uiUnknown7C0, uiUnknown7C8, uiUnknown7D0, uiUnknown7D8; // meaning unknown
    uint64_t uiUnknown7E0, uiUnknown7E8, uiUnknown7F0, uiUnknown7F8; // meaning unknown
    uint64_t uiUnknown800, uiUnknown808, uiUnknown810, uiUnknown818; // meaning unknown
    uint64_t uiUnknown820, uiUnknown828, uiUnknown830, uiUnknown838; // meaning unknown
    uint64_t uiUnknown840, uiUnknown848, uiUnknown850, uiUnknown858; // meaning unknown
    uint64_t uiUnknown860, uiUnknown868, uiUnknown870, uiUnknown878; // meaning unknown
    uint64_t uiUnknown880, uiUnknown888, uiUnknown890, uiUnknown898; // meaning unknown
    uint64_t uiUnknown8A0, uiUnknown8A8, uiUnknown8B0, uiUnknown8B8; // meaning unknown
    uint64_t uiUnknown8C0, uiUnknown8C8, uiUnknown8D0, uiUnknown8D8; // meaning unknown
    uint64_t uiUnknown8E0, uiUnknown8E8, uiUnknown8F0, uiUnknown8F8; // meaning unknown
    uint64_t uiUnknown900, uiUnknown908, uiUnknown910, uiUnknown918; // meaning unknown
    uint64_t uiUnknown920, uiUnknown928, uiUnknown930, uiUnknown938; // meaning unknown
    uint64_t uiUnknown940, uiUnknown948, uiUnknown950, uiUnknown958; // meaning unknown
    uint64_t uiUnknown960, uiUnknown968, uiUnknown970, uiUnknown978; // meaning unknown
    uint64_t uiUnknown980, uiUnknown988, uiUnknown990, uiUnknown998; // meaning unknown
    uint64_t uiUnknown9A0, uiUnknown9A8, uiUnknown9B0, uiUnknown9B8; // meaning unknown
    uint64_t uiUnknown9C0, uiUnknown9C8, uiUnknown9D0, uiUnknown9D8; // meaning unknown
    uint64_t uiUnknown9E0, uiUnknown9E8, uiUnknown9F0, uiUnknown9F8; // meaning unknown
    uint64_t uiUnknownA00, uiUnknownA08, uiUnknownA10, uiUnknownA18; // meaning unknown
    uint64_t uiUnknownA20, uiUnknownA28, uiUnknownA30, uiUnknownA38; // meaning unknown
    // Current holotape name is a guess.
    BGSNote* pCurrentHolotape;
};
static_assert(offsetof(PlayerCharacter, pCurrentHolotape) == 0xA40, "current holotape offset");
extern PlayerCharacter* DAT_145aa4388;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class ContainerObject {
public:
    unsigned int uiCount;
    TESBoundObject* pObject;
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;

    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);
};

// The caller's own lambda (its type name is not in the symbols); capture names are inferred from the
// inventory and extra-data accesses.
struct HolotapeVisitor {
    unsigned short& uniqueID;
    unsigned int& ownerID;
    NiPointer<TESObjectREFR>& originalReference;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& current) const {
        if (current.pObject == DAT_145aa4388->pCurrentHolotape) {
            current.spStackData->spExtra->GetUniqueID(uniqueID, ownerID);
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                current.spStackData->spExtra->GetOriginalReference(), originalReference);
        }
        return uniqueID == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};

struct lambda_34c92a667274eb1602739241884cb969 {
    BGSInventoryItem& item;
    const HolotapeVisitor& visitor;

    BSContainer::ForEachResult operator()(const ContainerObject* entry) const {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (entry) {
            unsigned int count = entry->uiCount;
            BGSInventoryItem& current = item;
            current.pObject = entry->pObject;
            if (current.spStackData)
                current.spStackData->uiCount = count < 1 ? 1 : count;
            result = visitor(item);
        }
        return result;
    }
};

// src: PC_PDB_2019 0x140b83f50
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    using namespace BSContainer;
    ForEachResult result = kContinue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        result = arFunc(pContainerObjectsA[i]);
        if (result != kContinue)
            i = uiNumContainerObjects;
    }
    return result;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject(const lambda_34c92a667274eb1602739241884cb969&);
}   // namespace f4m_140b83f50
