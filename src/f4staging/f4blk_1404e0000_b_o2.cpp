// src/f4staging/f4blk_1404e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdio.h>
#include <stdint.h>

// @f4 0x1404eb6a0
namespace f4m_1404eb6a0 {
struct Object;
struct Localm228;

struct Object
{
	unsigned char u0;
};

struct Localm228
{
	char pad00[0x200];
	unsigned int u200;
	unsigned char u204;
	char pad205[0x3];
	unsigned __int64 u208;
	unsigned __int64 u210;
	char pad218[0x8];
};

unsigned __int64 FUN_140152eb0();
extern "C" void* __cdecl memset(void*, int, size_t);
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);
unsigned char FUN_1404ed390(void*);

unsigned char FUN_1404eb6a0(Object* apThis)
{
	Localm228 kLocalm228;
	if (apThis)
	{
	if (apThis->u0)
	{
	unsigned __int64 r0 = FUN_140152eb0();
	if (!r0)
	{
	kLocalm228.u200 = (unsigned int)r0;
	kLocalm228.u208 = r0;
	kLocalm228.u204 = (unsigned char)r0;
	kLocalm228.u210 = r0;
	memset(&kLocalm228, 0, 0x200);
	strcpy_s((char*)&kLocalm228, 0x200, (const char*)apThis);
	unsigned char r3 = FUN_1404ed390(&kLocalm228);
	return !(unsigned char)r3;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1404eb6a0

// @f4 0x1404eb730
namespace f4m_1404eb730 {
class ScriptCompileData;
class BSString;

extern const char DAT_142c4bb83[];
extern const char DAT_142c980f0[];
extern void* DAT_1458e0ae0;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void* DAT_142c17a68;

int FUN_14006e490(BSString* result, const char* format, ...);
void FUN_141262e90(void* consoleLog, const char* text);
void FUN_141b0f450(void* pool, unsigned int* initState);
void FUN_141b0f2e0(void* pool, void* block, bool aligned);

class BSString
{
public:
    char* data;
    unsigned int length;
};

class ScriptCompileData
{
public:
    const char* input;
    unsigned int uiInputOffset;
    unsigned int eCompilerIndex;
    BSString cScriptName;
    unsigned int eLastError;
    bool bIsPartialScript;
    unsigned int uiLastLineNumber;
    char* pOutput;
    unsigned int uiOutputOffset;
    uint8_t header[20];
    uint8_t listVariables[16];
    uint8_t listRefObjects[16];
    void* pCurrentScript;
    uint8_t listLines[16];
};

class ScriptCompiler
{
public:
    static void ScriptError(ScriptCompileData* apCompileData, const char* text, ...);
};

// src: PC_PDB_2019 0x1404eb730
void ScriptCompiler::ScriptError(ScriptCompileData* apCompileData, const char* text, ...)
{
    char cErrorMessage[0x110];

    ((int (__cdecl*)(char*, const char*, ...))DAT_142c17a68)(cErrorMessage, text, (va_list)((uint8_t*)&text + 8));

    BSString result;
    result.data = nullptr;
    result.length = 0;

    const char* scriptName = apCompileData->cScriptName.data;
    const char* name = scriptName ? scriptName : DAT_142c4bb83;
    FUN_14006e490(&result, DAT_142c980f0, name, apCompileData->uiLastLineNumber, cErrorMessage);

    if (apCompileData->eCompilerIndex == 1)
        FUN_141262e90(DAT_1458e0ae0, cErrorMessage);

    char* data = result.data;
    if (data) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, data, false);
    }
}
}   // namespace f4m_1404eb730

// @f4 0x1404eb800
namespace f4m_1404eb800 {
struct RecordDescriptor;

extern RecordDescriptor DAT_143706dc0[];
extern RecordDescriptor DAT_1436f6dd0[];

RecordDescriptor* FUN_1404eb800(int32_t recordId)
{
    if (recordId >= 0x100 && recordId <= 0x308)
        return reinterpret_cast<RecordDescriptor*>(reinterpret_cast<char*>(DAT_143706dc0) + static_cast<int64_t>(recordId - 0x100) * 0x50);
    if (recordId >= 0x1000 && recordId <= 0x1331)
        return reinterpret_cast<RecordDescriptor*>(reinterpret_cast<char*>(DAT_1436f6dd0) + static_cast<int64_t>(recordId - 0x1000) * 0x50);
    return 0;
}
}   // namespace f4m_1404eb800

// @f4 0x1404eb860
namespace f4m_1404eb860 {
struct ListItem {
    int32_t id;
    char pad_04[0x40c];
    int32_t kind;
};

struct ListNode {
    ListItem* item;
    ListNode* next;
};

struct SourceInfo {
    char pad_00[0x2c];
    int32_t field_2c;
    uint8_t field_30;
    uint8_t field_31;
    uint8_t field_32;
};

struct TargetInfo {
    void* head;
    char pad_08[0x18];
    int32_t field_20;
    uint8_t field_24;
    char pad_25[3];
    int32_t field_28;
    char pad_2c[0xc];
    int32_t field_38;
    char pad_3c[8];
    int32_t field_44;
    int32_t field_48;
    uint8_t field_4c;
    uint8_t field_4d;
    char pad_4e[0x2a];
    ListNode list;
};

struct Context;

extern char DAT_142c98118;
uint32_t FUN_1404ec590(Context* context, TargetInfo* target);
bool FUN_1404ecc00(Context* context, TargetInfo* target);
void FUN_1404eb730(TargetInfo* target, const void* text);
bool FUN_1404eb9d0(Context* context, SourceInfo* source, TargetInfo* target, ListItem* item);
bool FUN_1404e78f0(TargetInfo* target);
void FUN_1404e1820(SourceInfo* source, TargetInfo* target);

bool FUN_1404eb860(Context* context, SourceInfo* source, TargetInfo* target)
{
    if (!source || !target)
        return false;
    source->field_32 = 0;
    target->field_4c = source->field_30;
    target->field_4d = source->field_31;
    target->field_48 = source->field_2c;
    if (target->head) {
        while (FUN_1404ec590(context, target) != 0xffff) {
        }
        if (target->field_20 > 0)
            return false;
        target->field_28 = 0;
        if (!target->field_24) {
            ListNode* node = &target->list;
            if (!node || (!node->next && !node->item)) {
                FUN_1404eb730(target, &DAT_142c98118);
                return false;
            }
            int32_t kind = node->item->kind;
            if (kind == 0xffff)
                return false;
            if (kind != 0x1d) {
                FUN_1404eb730(target, &DAT_142c98118);
                return false;
            }
            if (!FUN_1404ecc00(context, target))
                return false;
        }
    }
    ListNode* node = &target->list;
    if (node) {
        do {
            if (!node->next && !node->item)
                break;
            ListItem* item = node->item;
            target->field_28 = item->id;
            if (!FUN_1404eb9d0(context, source, target, item))
                return false;
            node = node->next;
        } while (node);
    }
    target->field_44 = target->field_38;
    if (!FUN_1404e78f0(target))
        return false;
    FUN_1404e1820(source, target);
    source->field_32 = 1;
    return true;
}
}   // namespace f4m_1404eb860
