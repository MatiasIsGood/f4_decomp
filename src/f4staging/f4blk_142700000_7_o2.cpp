// src/f4staging/f4blk_142700000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142707040
namespace f4m_142707040 {

// src: REASONED 0x142707040
//
// Names the VM stack states of the scripting engine.

const char* FUN_142707040(int iState)
{
	const char* pcName = "<invalid stack state>";
	switch (iState)
	{
	case 0:
		pcName = "Running";
		break;
	case 1:
		pcName = "Finished";
		break;
	case 2:
		pcName = "Waiting on memory";
		break;
	case 3:
		pcName = "Waiting on latent function";
		break;
	case 4:
		pcName = "Waiting on other stack for call";
		break;
	case 5:
		pcName = "Waiting on other stack for return";
		break;
	case 6:
		pcName = "Waiting on other stack for return - no pop";
		break;
	case 7:
		pcName = "Retry return - no pop";
		break;
	case 8:
		pcName = "Retry call";
		break;
	}
	return pcName;
}

}   // namespace f4m_142707040

// @f4 0x142707100
namespace f4m_142707100 {
// Returns the display name of a freeze state.
const char* FUN_142707100(int state)
{
	const char* result = "<invalid freeze state>";
	switch (state) {
	case 0: result = "Unfrozen"; break;
	case 1: result = "Freezing"; break;
	case 2: result = "Frozen"; break;
	}
	return result;
}
}   // namespace f4m_142707100

// @f4 0x142707140
namespace f4m_142707140 {
extern unsigned __int64 DAT_1438bd5a8;
extern unsigned __int64 DAT_1438bd5b0;
extern unsigned __int64 DAT_1438bd5a0;
extern unsigned __int64 DAT_1438bd598;

unsigned __int64 FUN_142707140(unsigned int auiArg0)
{
	unsigned __int64 uResult = DAT_1438bd5b0;
	switch (auiArg0)
	{
	case 0:
		uResult = DAT_1438bd598;
		break;
	case 1:
		uResult = DAT_1438bd5a0;
		break;
	case 2:
		uResult = DAT_1438bd5a8;
		break;
	}
	return uResult;
}
}   // namespace f4m_142707140

// @f4 0x142707860
namespace f4m_142707860 {
extern "C" {
    uint64_t FUN_1426ec110(void* param);
}

bool FUN_142707860(void* self, void* param) {
    uint64_t result = FUN_1426ec110(param);
    return result == *(uint64_t*)self;
}
}   // namespace f4m_142707860

// @f4 0x142707970
namespace f4m_142707970 {
void FUN_142707c20(void* apThis);

void* FUN_142707970(void* apThis)
{
	FUN_142707c20(apThis);
	return apThis;
}
}   // namespace f4m_142707970

// @f4 0x142707b90
namespace f4m_142707b90 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_142707b90(Arg* b, Arg* c, Arg* d);
};

void FUN_142707ec0(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_142707b90(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_142707ec0(this, d, &scratch);
    return this;
}
}   // namespace f4m_142707b90

// @f4 0x142707d30
namespace f4m_142707d30 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_141b41e60(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void FUN_142707d30(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            FUN_141b14580(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_142707d30

// @f4 0x142707dd0
namespace f4m_142707dd0 {
extern char DAT_142d8dce0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_142707dd0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_142707dd0

// @f4 0x142707e70
namespace f4m_142707e70 {
extern "C" {
    uint64_t FUN_1426ec110(void* param);
}

bool FUN_142707e70(void* self, void* param) {
    uint64_t result = FUN_1426ec110(param);
    return result == *(uint64_t*)self;
}
}   // namespace f4m_142707e70
