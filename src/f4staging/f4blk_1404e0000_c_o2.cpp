// src/f4staging/f4blk_1404e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <ctype.h>
#include "BSSimpleList.h"

// @f4 0x1404eca70
namespace f4m_1404eca70 {
struct SCRIPT_LINE {
    unsigned lineNumber;
    char line[512];
    unsigned size, offset;
    char output[512];
    unsigned outputSize;
    int expression;
    unsigned refObjectIndex;
    int scriptError;
};
class ScriptCompileData {
public:
    const char* input;
    unsigned inputOffset;
};
class ScriptCompiler {
public:
    static void ScriptError(ScriptCompileData* apCompileData, const char* apFormat, ...);
protected:
    static int GetNextLine(ScriptCompileData* apCompileData, SCRIPT_LINE* pScriptLine);
};

// src: PC_PDB_2019 0x1404eca70
int ScriptCompiler::GetNextLine(ScriptCompileData* apCompileData, SCRIPT_LINE* pScriptLine)
{
    const char* pInput = apCompileData->input + apCompileData->inputOffset;
    int iLength = 0;
    bool bEmpty = true;
    for (;;) {
        char c = pInput[iLength++];

        switch (c) {
        case '\0':
        case '\n':
            break;
        case ';':
            while (c != '\0' && c != '\n')
                c = pInput[iLength++];
        case '\r':
            if (c != '\0' && pInput[iLength] == '\n')
                ++iLength;
            break;
        default:
            if (pScriptLine->size + 1 >= 512) {
                ScriptError(apCompileData, "Max script line length (%d characters) exceeded.", 512);
                pScriptLine->scriptError = 16;
                return 0;
            }
            if (isalnum((unsigned char)c) || c == '"')
                bEmpty = false;
            else if (bEmpty)
                continue;
            pScriptLine->line[pScriptLine->size++] = c;
            continue;
        }
        if (!bEmpty) {
            while (pScriptLine->size && (pScriptLine->line[pScriptLine->size - 1] == ' ' || pScriptLine->line[pScriptLine->size - 1] == '\t'))
                pScriptLine->line[--pScriptLine->size] = '\0';
            if (pScriptLine->size) {
                pScriptLine->line[pScriptLine->size] = '\0';
                return iLength;
            }
        } else if (c == '\0')
            return 0;
        ++pScriptLine->lineNumber;
        pScriptLine->size = 0;
        memset(pScriptLine->line, 0, sizeof(pScriptLine->line));
    }
}
}   // namespace f4m_1404eca70

// @f4 0x1404ecc00
namespace f4m_1404ecc00 {
// The error text for a line that sits outside every begin/end block.
extern const char DAT_142c987f0[];

// One line of a console script being compiled.  src: PC_PDB_2019 (class name)
struct ScriptLine {
    uint32_t lineNumber;  // src: reasoned name
    uint32_t unk004;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    int32_t statement;  // src: reasoned name
};

// The state of one script compilation.  src: PC_PDB_2019 (class name)
class ScriptCompileData {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t errorLine;  // src: reasoned name
    uint32_t unk2c;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    BSSimpleList<ScriptLine*> lines;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class ScriptCompiler {
public:
    // src: PC_PDB_2019 0x1404eb730
    static void ScriptError(ScriptCompileData* data, const char* format, ...);

protected:
    bool VerifyBlocks(ScriptCompileData* data);
};

// Checks that every statement lies in a begin/end block and that blocks are neither nested nor unbalanced.
// src: PC_PDB_2019 0x1404ecc00
bool ScriptCompiler::VerifyBlocks(ScriptCompileData* data)
{
    bool inBlock = false;
    for (BSSimpleList<ScriptLine*>* node = &data->lines; node && (node->m_pkNext || node->m_item); node = node->m_pkNext) {
        ScriptLine* line = node->m_item;
        switch (line->statement) {
        case 0x10:
            if (inBlock) {
                data->errorLine = line->lineNumber;
                ScriptError(data, "Nested begin/end blocks are not allowed.");
                return false;
            }
            inBlock = true;
            break;
        case 0x11:
            if (!inBlock) {
                data->errorLine = line->lineNumber;
                ScriptError(data, "End without matching Begin.");
                return false;
            }
            inBlock = false;
            break;
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x1D:
        case 0x1F:
            break;
        default:
            if (!inBlock) {
                data->errorLine = line->lineNumber;
                ScriptError(data, DAT_142c987f0);
                return false;
            }
            break;
        }
    }
    return true;
}
}   // namespace f4m_1404ecc00

// @f4 0x1404ecd20
namespace f4m_1404ecd20 {
struct ScriptLine
{
    uint32_t number;
    uint8_t parsedText[0x40c];
    int32_t opcode;
};

struct ScriptLineNode
{
    ScriptLine* line;
    ScriptLineNode* next;
};

struct ScriptCompiler
{
    uint8_t compilerState[0x78];
    ScriptLineNode lines;
};

struct ScriptBlock;

void FUN_1404eb730(ScriptCompiler* compiler, const char* message, ...);

int32_t FUN_1404ecd20(ScriptBlock* block, ScriptCompiler* compiler, const uint32_t& beginLine)
{
    int32_t statementCount = 0;
    int32_t foundEnd = 0;
    for (ScriptLineNode* node = &compiler->lines;
         node && (node->next || node->line); node = node->next)
    {
        if (foundEnd)
            return statementCount;

        ScriptLine* line = node->line;
        if (line->number > beginLine)
        {
            switch (line->opcode)
            {
            case 0x10:
                FUN_1404eb730(compiler, "Nested begin/end blocks are not allowed.");
                return -1;
            case 0x11:
                foundEnd = 1;
                break;
            case 0x12:
            case 0x13:
            case 0x14:
                break;
            case 0xffff:
                FUN_1404eb730(compiler, "Begin without matching end starting on line %u.", beginLine);
                return -1;
            default:
                ++statementCount;
                break;
            }
        }
    }
    if (foundEnd)
        return statementCount;

    FUN_1404eb730(compiler, "Mismatched begin/end block starting on line %u.", beginLine);
    return -1;
}
}   // namespace f4m_1404ecd20

// @f4 0x1404ecdf0
namespace f4m_1404ecdf0 {
// One compiled script line: its number, then its first token's type at +0x410.
struct ScriptLine1404ecdf0 {
    uint32_t lineNumber;
    uint8_t pad04[0x40c];
    int32_t token;
};

// A node of the singly linked list of script lines.
struct ScriptLineNode1404ecdf0 {
    ScriptLine1404ecdf0* item;
    ScriptLineNode1404ecdf0* next;
};

// The script compiler; its list of lines is at +0x78.
struct ScriptCompiler1404ecdf0 {
    uint8_t pad00[0x78];
    ScriptLineNode1404ecdf0 lines;
};

extern const char DAT_142c988c8[];

void FUN_1404eb730(ScriptCompiler1404ecdf0* compiler, const char* format, ...);

// Counts the lines after the given one up to the else/elseif/endif that closes its block, skipping nested
// if blocks (at most 10 deep) and lines of types 0x12-0x14. Reports an error and returns -1 when the block
// is never closed, nests too deep or meets a mismatched if/else/endif.
int FUN_1404ecdf0(void* unused, ScriptCompiler1404ecdf0* compiler, const uint32_t* line)
{
    int count = 0;
    int depth = 0;
    int found = 0;
    for (ScriptLineNode1404ecdf0* node = &compiler->lines; node && (node->next || node->item) && !found; node = node->next) {
        ScriptLine1404ecdf0* current = node->item;
        if (current->lineNumber > *line) {
            switch (current->token) {
            case 0x12:
            case 0x13:
            case 0x14:
                break;
            case 0x16:
                ++depth;
                ++count;
                if (depth >= 10) {
                    FUN_1404eb730(compiler, "Max nesting of %d exceeded.", 10);
                    return -1;
                }
                break;
            case 0x17:
            case 0x18:
                if (depth == 0)
                    found = 1;
                else
                    ++count;
                break;
            case 0x19:
                if (depth == 0) {
                    found = 1;
                } else {
                    --depth;
                    ++count;
                }
                break;
            case 0xffff:
                FUN_1404eb730(compiler, "Mismatched if/else/endif.");
                return -1;
            default:
                ++count;
                break;
            }
        }
    }
    if (found)
        return count;
    FUN_1404eb730(compiler, DAT_142c988c8, *line);
    return -1;
}
}   // namespace f4m_1404ecdf0

// @f4 0x1404ecf00
namespace f4m_1404ecf00 {
struct ScriptCompiler;
struct ScriptParameter;
struct ScriptCompileData {
    const char* input;
    unsigned inputOffset;
    int compilerIndex;
    struct { char* data; unsigned short length, capacity; } scriptName;
    int lastError;
    bool partial;
    unsigned lastLine;
    char* output;
    unsigned outputOffset;
    unsigned variables, references, dataSize, lastID;
    bool questScript;
};

struct ScriptLine {
    unsigned lineNumber;
    char line[512];
    unsigned size, offset;
    char output[512];
    unsigned outputSize;
    int expression;
    unsigned refObjectIndex;
    int scriptError;

    ScriptLine() : lineNumber(0), size(0), offset(0), outputSize(0), scriptError(0) {
        memset(line, 0, sizeof(line));
        memset(output, 0, sizeof(output));
    }
};

typedef bool (*CompileFunction)(unsigned short, const ScriptParameter*, ScriptLine*, ScriptCompileData*);

struct ScriptFunction {
    const char* name;
    const char* shortName;
    int opcode;
    const char* help;
    bool referenceFunction;
    unsigned short paramCount;
    const ScriptParameter* parameters;
    void* execute;
    CompileFunction compile;
    void* condition;
    bool editorFilter, invalidatesCellList;
};

struct ScriptToken {
    char text[512];
    unsigned reference;
    char kind;
    int opcode;
    unsigned variable;
    void* form;

    ScriptToken() {
        reference = 0;
        opcode = 0;
        kind = 0;
        variable = 0;
        form = 0;
        memset(text, 0, sizeof(text));
    }
};

extern ScriptFunction DAT_143706dc0[], DAT_1436f6dd0[];
extern int FUN_1404ed510(ScriptCompileData*, ScriptToken*, const char*, unsigned*, bool, bool);
extern bool FUN_1404e7620(ScriptCompileData*, ScriptToken*, bool, bool);
extern void FUN_1404eb730(ScriptCompileData*, const char*, ...);

struct DiagnosticName {
    char text[512];

    explicit DiagnosticName(const char* name) {
        char* dst = text;
        const char* src = name;
        while (*src && static_cast<unsigned>(src - name) < sizeof(text) - 1) {
            *dst++ = *src == '%' ? '0' : *src;
            ++src;
        }
        *dst = 0;
    }
};

unsigned FUN_1404ecf00(ScriptCompiler*, ScriptCompileData* data, const ScriptLine* line,
                       const char* input, char* output) {
    size_t length = strlen(input);
    unsigned written = 0;
    for (unsigned offset = 0; offset < length; ++offset) {
        if (isalpha(static_cast<unsigned char>(input[offset])) || input[offset] == '"') {
            ScriptToken token;
            if (!FUN_1404ed510(data, &token, input, &offset, true, true))
                return 0;
            if (token.reference) {
                if (token.kind == 'G')
                    output[written++] = token.kind;
                else
                    output[written++] = 'r';
                *reinterpret_cast<unsigned short*>(output + written) = static_cast<unsigned short>(token.reference);
                written += 2;
            }
            if (token.variable > 0) {
                output[written++] = token.kind;
                *reinterpret_cast<unsigned short*>(output + written) = static_cast<unsigned short>(token.variable);
                written += 2;
            } else if (token.kind == 'X') {
                output[written++] = token.kind;
                *reinterpret_cast<unsigned short*>(output + written) = static_cast<unsigned short>(token.opcode);
                written += 2;
                ScriptFunction* function = 0;
                if (token.opcode >= 0x100 && token.opcode < 0x309)
                    function = &DAT_143706dc0[token.opcode - 0x100];
                else if (token.opcode >= 0x1000 && token.opcode < 0x1332)
                    function = &DAT_1436f6dd0[token.opcode - 0x1000];
                if (!function) {
                    FUN_1404eb730(data, "Syntax Error.  Undefined function '%s'.", DiagnosticName(token.text).text);
                    return 0;
                }
                if (function->referenceFunction && data->questScript && !token.reference) {
                    FUN_1404eb730(data, "Reference function '%s' requires explicit reference in quest script.", DiagnosticName(token.text).text);
                    return 0;
                }
                if (function->parameters) {
                    const ScriptParameter* parameters = function->parameters;
                    CompileFunction compile = function->compile;
                    unsigned short paramCount = function->paramCount;
                    ScriptLine arguments;
                    strcpy_s(arguments.line, sizeof(arguments.line), input + offset);
                    arguments.outputSize = 0;
                    arguments.lineNumber = line->lineNumber;
                    if (!compile(paramCount, parameters, &arguments, data))
                        return 0;
                    unsigned size = arguments.outputSize;
                    *reinterpret_cast<unsigned short*>(output + written) = static_cast<unsigned short>(size);
                    written += 2;
                    memcpy(output + written, arguments.output, size);
                    written += size;
                    offset += arguments.offset;
                } else {
                    *reinterpret_cast<unsigned short*>(output + written) = 0;
                    written += 2;
                }
            } else if (token.kind != 'G') {
                if (token.reference || !FUN_1404e7620(data, &token, false, false)) {
                    FUN_1404eb730(data, "Syntax Error.  Unknown command '%s'.", DiagnosticName(token.text).text);
                    return 0;
                }
                output[written++] = 'Z';
                *reinterpret_cast<unsigned short*>(output + written) = static_cast<unsigned short>(token.reference);
                written += 2;
            }
        }
        if (offset < length)
            output[written++] = input[offset];
    }
    output[written + 1] = 0;
    return written;
}
}   // namespace f4m_1404ecf00
