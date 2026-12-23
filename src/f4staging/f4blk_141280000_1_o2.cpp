// src/f4staging/f4blk_141280000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1412810c0
namespace f4m_1412810c0 {
extern unsigned char DAT_145adbcd0[];
extern void* DAT_145adbc50;
void* FUN_1412826c0(void*, void*);

void FUN_1412810c0(void* apArg1)
{
    if (DAT_145adbc50 == 0)
    {
        DAT_145adbc50 = FUN_1412826c0(DAT_145adbcd0, apArg1);
    }
}
}   // namespace f4m_1412810c0

// @f4 0x1412810f0
namespace f4m_1412810f0 {
extern unsigned char DAT_145adbc60[];
extern void* DAT_145adbc48;
void* FUN_141282770(void*, void*);

void FUN_1412810f0(void* apArg1)
{
    if (DAT_145adbc48 == 0)
    {
        DAT_145adbc48 = FUN_141282770(DAT_145adbc60, apArg1);
    }
}
}   // namespace f4m_1412810f0

// @f4 0x141281120
namespace f4m_141281120 {
extern unsigned char DAT_145adbd40[];
extern void* DAT_145adbc58;
void* FUN_141282820(void*, void*);

void FUN_141281120(void* apArg1)
{
    if (DAT_145adbc58 == 0)
    {
        DAT_145adbc58 = FUN_141282820(DAT_145adbd40, apArg1);
    }
}
}   // namespace f4m_141281120

// @f4 0x141281150
namespace f4m_141281150 {
extern unsigned char DAT_145adbcd0[];
extern void* DAT_145adbc50;
void* FUN_1412826c0(void*, void*);

void FUN_141281150(void* apArg1)
{
    if (DAT_145adbc50 == 0)
    {
        DAT_145adbc50 = FUN_1412826c0(DAT_145adbcd0, apArg1);
    }
}
}   // namespace f4m_141281150

// @f4 0x141281180
namespace f4m_141281180 {
extern unsigned char DAT_145adbc60[];
extern void* DAT_145adbc48;
void* FUN_141282770(void*, void*);

void FUN_141281180(void* apArg1)
{
    if (DAT_145adbc48 == 0)
    {
        DAT_145adbc48 = FUN_141282770(DAT_145adbc60, apArg1);
    }
}
}   // namespace f4m_141281180

// @f4 0x1412811b0
namespace f4m_1412811b0 {
extern unsigned char DAT_145adbd40[];
extern void* DAT_145adbc58;
void* FUN_141282820(void*, void*);

void FUN_1412811b0(void* apArg1)
{
    if (DAT_145adbc58 == 0)
    {
        DAT_145adbc58 = FUN_141282820(DAT_145adbd40, apArg1);
    }
}
}   // namespace f4m_1412811b0

// @f4 0x1412811e0
namespace f4m_1412811e0 {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ExitPowerArmor::Event>*, BSTEventSink<ExitPowerArmor::Event>*>: tells whether two items are the same.
struct BSTEventSinkExitPowerArmor_EventEqualFunctor {
    bool operator()(const BSTEventSinkExitPowerArmor_Event* a, const BSTEventSinkExitPowerArmor_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkExitPowerArmor_EventPtrArray& array, BSTEventSinkExitPowerArmor_Event*& key, BSTEventSinkExitPowerArmor_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkExitPowerArmor_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1412811e0

// @f4 0x141281240
namespace f4m_141281240 {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkExitPowerArmor_EventPtrArray& array, BSTEventSinkExitPowerArmor_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkExitPowerArmor_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141281240

// @f4 0x1412812a0
namespace f4m_1412812a0 {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PreloadPowerArmor::Event>*, BSTEventSink<PreloadPowerArmor::Event>*>: tells whether two items are the same.
struct BSTEventSinkPreloadPowerArmor_EventEqualFunctor {
    bool operator()(const BSTEventSinkPreloadPowerArmor_Event* a, const BSTEventSinkPreloadPowerArmor_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPreloadPowerArmor_EventPtrArray& array, BSTEventSinkPreloadPowerArmor_Event*& key, BSTEventSinkPreloadPowerArmor_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPreloadPowerArmor_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1412812a0

// @f4 0x141281300
namespace f4m_141281300 {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPreloadPowerArmor_EventPtrArray& array, BSTEventSinkPreloadPowerArmor_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPreloadPowerArmor_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141281300

// @f4 0x141281360
namespace f4m_141281360 {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PowerArmorLightData>*, BSTEventSink<PowerArmorLightData>*>: tells whether two items are the same.
struct BSTEventSinkPowerArmorLightDataEqualFunctor {
    bool operator()(const BSTEventSinkPowerArmorLightData* a, const BSTEventSinkPowerArmorLightData* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPowerArmorLightDataPtrArray& array, BSTEventSinkPowerArmorLightData*& key, BSTEventSinkPowerArmorLightDataEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPowerArmorLightData**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141281360

// @f4 0x1412813c0
namespace f4m_1412813c0 {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPowerArmorLightDataPtrArray& array, BSTEventSinkPowerArmorLightData*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPowerArmorLightData**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1412813c0

// @f4 0x141281420
namespace f4m_141281420 {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RequestHUDModesEvent>*, BSTEventSink<RequestHUDModesEvent>*>: tells whether two items are the same.
struct BSTEventSinkRequestHUDModesEventEqualFunctor {
    bool operator()(const BSTEventSinkRequestHUDModesEvent* a, const BSTEventSinkRequestHUDModesEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRequestHUDModesEventPtrArray& array, BSTEventSinkRequestHUDModesEvent*& key, BSTEventSinkRequestHUDModesEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkRequestHUDModesEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141281420

// @f4 0x141281480
namespace f4m_141281480 {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRequestHUDModesEventPtrArray& array, BSTEventSinkRequestHUDModesEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRequestHUDModesEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141281480

// @f4 0x1412814e0
namespace f4m_1412814e0 {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventPipboyLightEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventPipboyLightEvent* a, const BSTEventSinkBSTValueRequestEventPipboyLightEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray& array, BSTEventSinkBSTValueRequestEventPipboyLightEvent*& key, BSTEventSinkBSTValueRequestEventPipboyLightEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventPipboyLightEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1412814e0

// @f4 0x141281540
namespace f4m_141281540 {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray& array, BSTEventSinkBSTValueRequestEventPipboyLightEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventPipboyLightEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141281540

// @f4 0x1412815a0
namespace f4m_1412815a0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a60e70;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a60e90;
Owner* FUN_140a28d70(Pool* pool, Part* part);
void FUN_141285b40(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_1412815a0(Item* item)
{
    if (!DAT_145a60e70)
        DAT_145a60e70 = FUN_140a28d70(&DAT_145a60e90, &DAT_1458cec18->part);
    FUN_141285b40(&DAT_145a60e70->part, item);
}
}   // namespace f4m_1412815a0

// @f4 0x1412815f0
namespace f4m_1412815f0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a66358;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a66500;
Owner* FUN_140ac2d50(Pool* pool, Part* part);
void FUN_141285e40(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_1412815f0(Item* item)
{
    if (!DAT_145a66358)
        DAT_145a66358 = FUN_140ac2d50(&DAT_145a66500, &DAT_1458cec18->part);
    FUN_141285e40(&DAT_145a66358->part, item);
}
}   // namespace f4m_1412815f0

// @f4 0x141281640
namespace f4m_141281640 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145adbc50;
extern Owner* DAT_1458cec18;
extern Pool DAT_145adbcd0;
Owner* FUN_1412826c0(Pool* pool, Part* part);
void FUN_141286140(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_141281640(Item* item)
{
    if (!DAT_145adbc50)
        DAT_145adbc50 = FUN_1412826c0(&DAT_145adbcd0, &DAT_1458cec18->part);
    FUN_141286140(&DAT_145adbc50->part, item);
}
}   // namespace f4m_141281640

// @f4 0x141281690
namespace f4m_141281690 {
struct Manager141281690 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source141281690 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager141281690* DAT_145adbc48;
extern Source141281690* DAT_1458cec18;
extern char DAT_145adbc60[];
Manager141281690* FUN_141282770(void* storage, void* source);
void FUN_141286440(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_141281690(void* item)
{
    Manager141281690* manager = DAT_145adbc48;
    if (manager == NULL)
    {
        manager = FUN_141282770(DAT_145adbc60, DAT_1458cec18->data);
        DAT_145adbc48 = manager;
    }
    FUN_141286440(manager->items, item);
}
}   // namespace f4m_141281690

// @f4 0x1412816e0
namespace f4m_1412816e0 {
struct Manager1412816e0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source1412816e0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager1412816e0* DAT_145a66000;
extern Source1412816e0* DAT_1458cec18;
extern char DAT_145a66010[];
Manager1412816e0* FUN_140aad4a0(void* storage, void* source);
void FUN_141286740(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_1412816e0(void* item)
{
    Manager1412816e0* manager = DAT_145a66000;
    if (manager == NULL)
    {
        manager = FUN_140aad4a0(DAT_145a66010, DAT_1458cec18->data);
        DAT_145a66000 = manager;
    }
    FUN_141286740(manager->items, item);
}
}   // namespace f4m_1412816e0

// @f4 0x141281730
namespace f4m_141281730 {
extern char* DAT_1458cec18;
extern char DAT_145a60f00[];
extern char* DAT_145a60e78;

char* FUN_140a28e20(char* a, char* b);
void FUN_141286a40(char* obj, void* arg);

// Lazily creates the shared object, then invokes the worker on its data section.
void FUN_141281730(void* arg)
{
    char* object = DAT_145a60e78;
    if (!object) {
        object = FUN_140a28e20(DAT_145a60f00, DAT_1458cec18 + 0x10);
        DAT_145a60e78 = object;
    }
    FUN_141286a40(object + 0x10, arg);
}
}   // namespace f4m_141281730

// @f4 0x141281780
namespace f4m_141281780 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a61240;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a61250;
Owner* FUN_140a32980(Pool* pool, Part* part);
void FUN_141286d40(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_141281780(Item* item)
{
    if (!DAT_145a61240)
        DAT_145a61240 = FUN_140a32980(&DAT_145a61250, &DAT_1458cec18->part);
    FUN_141286d40(&DAT_145a61240->part, item);
}
}   // namespace f4m_141281780

// @f4 0x1412817d0
namespace f4m_1412817d0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145adbc58;
extern Owner* DAT_1458cec18;
extern Pool DAT_145adbd40;
Owner* FUN_141282820(Pool* pool, Part* part);
void FUN_141287040(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_1412817d0(Item* item)
{
    if (!DAT_145adbc58)
        DAT_145adbc58 = FUN_141282820(&DAT_145adbd40, &DAT_1458cec18->part);
    FUN_141287040(&DAT_145adbc58->part, item);
}
}   // namespace f4m_1412817d0

// @f4 0x141281960
namespace f4m_141281960 {
// Looks up (once) the entry registered under the name held by DAT_1458cec18 and forwards the argument to its handler.

struct NameHolder
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	void* name;      // 10
};

struct EntryHandler
{
	void FUN_1412882f0(void* a_argument);
};

struct RegisteredEntry
{
	uint64_t unk00;        // 00
	uint64_t unk08;        // 08
	EntryHandler handler;  // 10
};

struct EntryRegistry
{
	RegisteredEntry* FUN_140a32a30(void* const* a_name);  // find by name
};

extern EntryRegistry DAT_145a612c0;
extern NameHolder* DAT_1458cec18;
extern RegisteredEntry* DAT_145a61248;  // cached entry

void FUN_141281960(void* a_argument)
{
	RegisteredEntry* entry = DAT_145a61248;
	if (!entry) {
		entry = DAT_145a612c0.FUN_140a32a30(&DAT_1458cec18->name);
		DAT_145a61248 = entry;
	}
	entry->handler.FUN_1412882f0(a_argument);
}
}   // namespace f4m_141281960

// @f4 0x141281a00
namespace f4m_141281a00 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* pData;
};

struct HUDModeType {
    BSFixedString ModeString;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return (T*)this->data; }
};

template <class T>
struct ArrayEqualFunctor {
    bool operator()(const T& a, const T& b) const { return a.ModeString.pData == b.ModeString.pData; }
};

typedef BSTArrayT<HUDModeType, BSTArrayHeapAllocator> ModeArray;
struct Iter { HUDModeType* p; };

// src: PC_PDB_2019 0x141281a00
int FUN_141281a00(ModeArray& arArray, const HUDModeType& arValue, const ArrayEqualFunctor<HUDModeType>& arFunctor)
{
    const unsigned int oldSize = arArray.size;
    Iter it = { arArray.size == 0 ? nullptr : arArray.GetData() };
    while (it.p != (arArray.size == 0 ? nullptr : arArray.GetData() + arArray.size))
    {
        if (arFunctor(*it.p, arValue))
        {
            HUDModeType* data = arArray.GetData();
            const unsigned int index = (unsigned int)(it.p - data);
            if (arArray.size == 1)
            {
                if (data)
                {
                    size_t n = arArray.size;
                    do {
                        data->~HUDModeType();
                        ++data;
                    } while (--n);
                    arArray.size = 0;
                }
            }
            else
            {
                data[index].~HUDModeType();
                arArray.MoveItems(arArray.data, index, index + 1, arArray.size - index - 1, sizeof(HUDModeType));
                --arArray.size;
            }
            it.p = arArray.size == 0 ? nullptr : arArray.GetData() + index;
        }
        else
        {
            ++it.p;
        }
    }
    return (int)(oldSize - arArray.size);
}
}   // namespace f4m_141281a00

// @f4 0x141281c30
namespace f4m_141281c30 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141281c30(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141281c30

// @f4 0x141281c50
namespace f4m_141281c50 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141281c50: construct the array allocator and base, then return it.
void* FUN_141281c50(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141281c50

// @f4 0x141281c70
namespace f4m_141281c70 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141281c70: construct the array allocator and base, then return it.
void* FUN_141281c70(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141281c70

// @f4 0x141281c90
namespace f4m_141281c90 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141281c90: construct the array allocator and base, then return it.
void* FUN_141281c90(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141281c90

// @f4 0x141281cb0
namespace f4m_141281cb0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141281cb0: construct the array allocator and base, then return it.
void* FUN_141281cb0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141281cb0

// @f4 0x141281cd0
namespace f4m_141281cd0 {
void FUN_141b10d00(void*);

void* FUN_141281cd0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_141281cd0

// @f4 0x141281f20
namespace f4m_141281f20 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141281F20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141281F20();
};

// Starts unlocked with empty lists.
LockedLists141281F20::LockedLists141281F20() : flag(false)
{
}
}   // namespace f4m_141281f20

// @f4 0x141281f90
namespace f4m_141281f90 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141281F90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141281F90();
};

// Starts unlocked with empty lists.
LockedLists141281F90::LockedLists141281F90() : flag(false)
{
}
}   // namespace f4m_141281f90
