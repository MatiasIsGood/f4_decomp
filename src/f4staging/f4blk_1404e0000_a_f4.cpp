// src/f4staging/f4blk_1404e0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x1404eaed0
namespace f4m_1404eaed0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);

struct BSString {
    char *text;
    unsigned short length, capacity;

    BSString() : text(0), length(0), capacity(0) {}
    ~BSString() {
        char *p = text;
        if (p) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
    }
};

class TESForm {
public:
    virtual ~TESForm();
};

struct TESDescription {
    void FUN_14014faf0(BSString &, const TESForm *) const;
};

class BGSMessage : public TESForm {
public:
    unsigned char formData[0x28];
    TESDescription description;
};

class ScriptCompileData;
struct SCRIPT_PARAMETER {
    const char *name;
};

struct SCRIPT_LINE {
    unsigned lineNumber;
    char line[512];
    unsigned size, offset;
    char output[512];
    unsigned outputSize;
};

struct ScriptToken {
    char text[512];
    unsigned reference;
    char kind;
    int opcode;
    unsigned variable;
    void *form;

    ScriptToken() {
        reference = 0;
        variable = 0;
        opcode = 0;
        kind = 0;
        form = 0;
        memset(text, 0, sizeof(text));
    }
};

extern int FUN_1404ed510(ScriptCompileData *, ScriptToken *, const char *, unsigned &, bool, bool);
extern void FUN_1404eb730(ScriptCompileData *, const char *, ...);
extern bool FUN_1404e7620(ScriptCompileData *, ScriptToken *, bool, bool);
extern bool FUN_1404c5cc0(char *);

struct DiagnosticName {
    char text[512];

    explicit DiagnosticName(const char *name) {
        char *dst = text;
        const char *src = name;
        while (*src && static_cast<unsigned>(src - name) < sizeof(text) - 1) {
            *dst++ = *src == '%' ? '0' : *src;
            ++src;
        }
        *dst = 0;
    }
};

struct ScriptCompiler {
    static bool MessageBoxCompile(unsigned short, const SCRIPT_PARAMETER *apParameters, SCRIPT_LINE *apScriptLine,
                                  ScriptCompileData *apCompileData, bool abIsMessageBox, bool abStringOnly);
};

// src: PC_PDB_2019 0x1404eaed0
bool ScriptCompiler::MessageBoxCompile(unsigned short, const SCRIPT_PARAMETER *apParameters, SCRIPT_LINE *apScriptLine,
                                       ScriptCompileData *apCompileData, bool abIsMessageBox, bool abStringOnly) {
    apScriptLine->offset = 0;
    *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = 1;
    apScriptLine->outputSize += 2;
    ScriptToken message;
    BGSMessage *form = 0;
    int size = 0;
    if (abStringOnly) {
        size = FUN_1404ed510(apCompileData, &message, apScriptLine->line, apScriptLine->offset, false, false);
        if (!size) {
            FUN_1404eb730(apCompileData, "No message text.");
            return false;
        }
        *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = static_cast<unsigned short>(size);
        apScriptLine->outputSize += 2;
        memcpy(&apScriptLine->output[apScriptLine->outputSize], &message, size);
        apScriptLine->outputSize += size;
    } else {
        ScriptToken word;
        size = FUN_1404ed510(apCompileData, &word, apScriptLine->line, apScriptLine->offset, false, false);
        if (!size) {
            FUN_1404eb730(apCompileData, "Missing parameter %s.\r\nCompiled script not saved!", apParameters->name);
            return false;
        }
        if (word.reference > 0 || word.kind) {
            FUN_1404eb730(apCompileData, "Parameter %s may not be a variable.\r\nCompiled script not saved!", apParameters->name);
            return false;
        }
        if (!FUN_1404e7620(apCompileData, &word, false, false) || word.reference == 0) {
            FUN_1404eb730(apCompileData, "Item '%s' not found for parameter %s.\r\nCompiled script not saved!",
                          DiagnosticName(word.text).text, apParameters->name);
            return false;
        }
        form = dynamic_cast<BGSMessage *>(static_cast<TESForm *>(word.form));
        if (word.variable == 0 && form == 0) {
            FUN_1404eb730(apCompileData, "Invalid message '%s' for parameter %s.\r\nCompiled script not saved!",
                          DiagnosticName(word.text).text, apParameters->name);
            return false;
        }
        apScriptLine->output[apScriptLine->outputSize] = 'r';
        apScriptLine->outputSize++;
        *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = static_cast<unsigned short>(word.reference);
        apScriptLine->outputSize += 2;
    }

    BSString description;
    const char *text;
    if (abStringOnly) {
        text = message.text;
    } else if (form) {
        form->description.FUN_14014faf0(description, 0);
        text = description.text ? description.text : "";
    } else {
        text = 0;
    }
    int count = 0;
    while (text && *text) {
        if (*text == '%') {
            if (text[1] == '%')
                text++;
            else
                count++;
        }
        text++;
    }
    if (count >= 10) {
        FUN_1404eb730(apCompileData, "Max variables of %d exceeded.", 10);
        return false;
    }
    *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = static_cast<unsigned short>(count);
    apScriptLine->outputSize += 2;
    for (int i = 0; i < count; i++) {
        ScriptToken word;
        size = FUN_1404ed510(apCompileData, &word, apScriptLine->line, apScriptLine->offset, true, false);
        if (!size) {
            FUN_1404eb730(apCompileData, "Too few variables in MessageBox parameters; expected %d, found %d.", count, i);
            return false;
        }
        if (!word.kind) {
            FUN_1404eb730(apCompileData, "Unknown variable '%s' in MessageBox parameters.", DiagnosticName(word.text).text);
            return false;
        }
        if (word.reference > 0) {
            if (word.kind == 'G') {
                apScriptLine->output[apScriptLine->outputSize] = word.kind;
                apScriptLine->outputSize++;
            } else {
                apScriptLine->output[apScriptLine->outputSize] = 'r';
                apScriptLine->outputSize++;
            }
            *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = static_cast<unsigned short>(word.reference);
            apScriptLine->outputSize += 2;
        }
        if (word.kind != 'G') {
            if (word.variable > 0) {
                apScriptLine->output[apScriptLine->outputSize] = word.kind;
                apScriptLine->outputSize++;
                *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = static_cast<unsigned short>(word.variable);
                apScriptLine->outputSize += 2;
            } else {
                FUN_1404eb730(apCompileData, "Unknown compiler error in MessageBoxCompile.  Failed to parse variable '%s'.",
                              DiagnosticName(word.text).text);
                return false;
            }
        }
    }
    if (!abStringOnly) {
        if (abIsMessageBox) {
            ScriptToken words[10];
            int buttons = 0;
            do {
                size = FUN_1404ed510(apCompileData, &words[buttons], apScriptLine->line, apScriptLine->offset, false, false);
                if (size > 0)
                    buttons++;
            } while (size > 0 && buttons < 10);
            *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = static_cast<unsigned short>(buttons);
            apScriptLine->outputSize += 2;
            for (int j = 0; j < buttons; j++) {
                *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = 1;
                apScriptLine->outputSize += 2;
                size = static_cast<int>(strlen(words[j].text));
                *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = static_cast<unsigned short>(size);
                apScriptLine->outputSize += 2;
                memcpy(&apScriptLine->output[apScriptLine->outputSize], &words[j], size);
                apScriptLine->outputSize += size;
            }
        } else {
            int duration = 0;
            ScriptToken word;
            size = FUN_1404ed510(apCompileData, &word, apScriptLine->line, apScriptLine->offset, false, false);
            if (size > 0) {
                if (!FUN_1404c5cc0(word.text)) {
                    FUN_1404eb730(apCompileData, "Message time must be an integer.\r\nCompiled script not saved!");
                    return false;
                }
                duration = atol(word.text);
            }
            *reinterpret_cast<int *>(&apScriptLine->output[apScriptLine->outputSize]) = duration;
            apScriptLine->outputSize += 4;
        }
    }
    return true;
}
}   // namespace f4m_1404eaed0
