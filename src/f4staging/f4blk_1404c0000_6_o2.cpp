// src/f4staging/f4blk_1404c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404c6150
namespace f4m_1404c6150 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404c6150(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404c6150

// @f4 0x1404c61a0
namespace f4m_1404c61a0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1404c61a0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404c61a0

// @f4 0x1404c61f0
namespace f4m_1404c61f0 {
// Script function descriptor.  src: PC_PDB_2019 0x1404c61f0
struct FUNCTION_DATA {
	unsigned short iFunction;
	unsigned char unk02[6];
	// PDB: void*[16B] pParam at +8; this function reads the first dword.
	unsigned int pParam[4];
};

class FOScriptFunctions {
public:
	// True when parameter aiParam is a TESForm-typed slot.
	// src: PC_PDB_2019 0x1404c61f0
	static bool GetParamIsTESForm(FUNCTION_DATA const& arFuncData, unsigned int aiParam);
};

// Accepted parameter type values: 0-3, 9, 10.
bool FOScriptFunctions::GetParamIsTESForm(FUNCTION_DATA const& arFuncData, unsigned int aiParam)
{
	bool bIsForm = false;
	if (aiParam == 1) {
		switch (arFuncData.pParam[0]) {
		case 0:
		case 1:
		case 2:
		case 3:
		case 9:
		case 10:
			bIsForm = true;
			break;
		}
	}
	return bIsForm;
}
}   // namespace f4m_1404c61f0

// @f4 0x1404c6210
namespace f4m_1404c6210 {
struct QueryOwner;
struct QueryArea;
struct QueryResult;

// Iterator over the cells a query touches.
struct CellIterator
{
    uint8_t iteratorData[0x70];
};

bool FUN_1404e37d0(QueryOwner* owner, void* request, void* filter, QueryArea* area, void* first, void* second, void* third,
                   int* column, int* row);
void FUN_14072a7d0(CellIterator* iterator, QueryArea* area);
bool FUN_1404c62b0(CellIterator* iterator, int64_t column, int64_t row, QueryResult* result);

// Resolves the cell the request starts in, then runs the query from there; false if the start cannot be found.
bool FUN_1404c6210(QueryOwner* owner, void* request, QueryArea* area, void* first, void* second, void* third, QueryResult* result,
                   void* filter)
{
    int column = 0;
    int row = 0;
    if (!FUN_1404e37d0(owner, request, filter, area, first, second, third, &column, &row))
        return false;

    CellIterator iterator;
    FUN_14072a7d0(&iterator, area);
    return FUN_1404c62b0(&iterator, column, row, result);
}
}   // namespace f4m_1404c6210

// @f4 0x1404c6880
namespace f4m_1404c6880 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404c6880(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404c6880

// @f4 0x1404c6900
namespace f4m_1404c6900 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404c6900(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404c6900

// @f4 0x1404c6980
namespace f4m_1404c6980 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404c6980(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404c6980

// @f4 0x1404c6a10
namespace f4m_1404c6a10 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1404c6a10(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404c6a10

// @f4 0x1404c6a30
namespace f4m_1404c6a30 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1404c6a30(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404c6a30

// @f4 0x1404c6a80
namespace f4m_1404c6a80 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1404c6a80(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404c6a80

// @f4 0x1404c6ad0
namespace f4m_1404c6ad0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404c6ad0(ManagedObject* const& object)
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
}   // namespace f4m_1404c6ad0

// @f4 0x1404c6b30
namespace f4m_1404c6b30 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1404c6b30(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404c6b30

// @f4 0x1404c6b80
namespace f4m_1404c6b80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404c6b80(ManagedObject* const& object)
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
}   // namespace f4m_1404c6b80

// @f4 0x1404c6d20
namespace f4m_1404c6d20 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404c6d20(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404c6d20

// @f4 0x1404c6d70
namespace f4m_1404c6d70 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1404c6d70(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404c6d70

// @f4 0x1404c6e70
namespace f4m_1404c6e70 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool FUN_140d878e0();               // whether the actor's corpse has been eaten
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasBeenEaten, condition function)
bool Cmd_HasBeenEaten_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef->AsActor()) {
        if (params.m_actionRef) {
            Actor* actor = params.m_actionRef->AsActor();
            if (actor && actor->FUN_140d878e0())
                result = 1.0f;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Actor has been eaten >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c6e70

// @f4 0x1404c6f10
namespace f4m_1404c6f10 {
// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESObjectBOOK (only the flags are used here)
class TESObjectBOOK : public TESForm {
public:
    bool HasBeenRead() const { return (m_bookFlags & 8) != 0; }

    uint8_t pad20[0x170 - 0x20];
    uint8_t m_bookFlags;                // 170 (bit 3: read)
};

// stand-in: TESObjectREFR (only the base object is used here)
class TESObjectREFR : public TESForm {
public:
    uint8_t pad20[0xe0 - 0x20];
    TESForm* m_baseObject;              // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasBeenRead, condition function)
bool Cmd_HasBeenRead_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        TESForm* base = params.m_actionRef->m_baseObject;
        if (base->m_formType == 0x1e)
            result = ((TESObjectBOOK*)base)->HasBeenRead() ? 1.0f : 0.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Book has been read >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c6f10

// @f4 0x1404c6fa0
namespace f4m_1404c6fa0 {
// The debug-output enable flag at .tls offset 0x830.  src: data in the executable
extern "C" { extern __declspec(thread) uint8_t DAT_146a8c830; }

// The debug log.  src: reasoned name
extern "C" void* DAT_1458e0ae0;

// The formatted debug print.  src: traced callee
extern "C" void FUN_141262e90(void* log, const char* format, ...);

// Logs the weapon-health percentage when debug output is enabled.  src: reasoned name
bool FUN_1404c6fa0(void* a1, void* a2, void* a3, float* a4)
{
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GetWeaponHealthPerc >> %0.2f", *a4);

    return true;
}
}   // namespace f4m_1404c6fa0

// @f4 0x1404c6ff0
namespace f4m_1404c6ff0 {
// stand-in: MapMarkerData (the map marker of a reference)
class MapMarkerData {
public:
    bool FUN_1400dea40();               // whether the marker is visible
    bool FUN_1400dea70();               // whether the marker can be travelled to
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    MapMarkerData* FUN_14047fcc0();     // the reference's map marker data
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetMapMarkerVisible, condition function)
bool Cmd_GetMapMarkerVisible_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        MapMarkerData* marker = params.m_actionRef->FUN_14047fcc0();
        if (marker && marker->FUN_1400dea40()) {
            result = 1.0f;
            if (marker->FUN_1400dea70())
                result = 2.0f;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("marker state = %.0f", result);
    return true;
}
}   // namespace f4m_1404c6ff0
