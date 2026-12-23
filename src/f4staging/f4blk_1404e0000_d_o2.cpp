// src/f4staging/f4blk_1404e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include <string.h>
#include <ctype.h>

// @f4 0x1404ed390
namespace f4m_1404ed390 {
extern "C" __declspec(dllimport) int _stricmp(const char *string1, const char *string2);

// A word of the script being compiled.
struct SCRIPT_WORD
{
    char pText[0x200];              // 0x000, NUL-terminated word text
    unsigned int uiRefObjectIndex;  // 0x200
    char cVariableType;             // 0x204
    int eFunctionCode;              // 0x208, the SCRIPT_OUTPUT of the function
    unsigned int uiVariableID;      // 0x20C
    void *pForm;                    // 0x210
};

// One entry of a script-function table: the long and the short name of the function,
// its output code and the callbacks that run it.
struct SCRIPT_FUNCTION
{
    const char *pFunctionName;      // 0x00, long name
    const char *pShortName;         // 0x08, short name
    int eOutput;                    // 0x10
    const char *pHelpString;        // 0x18
    bool bReferenceFunction;        // 0x20
    unsigned __int16 sParamCount;   // 0x22
    void *pParameters;              // 0x28
    void *pExecuteFunction;         // 0x30
    void *pCompileFunction;         // 0x38
    void *pConditionFunction;       // 0x40
    bool bEditorFilter;             // 0x48
    bool bInvalidatesCellList;      // 0x49
};

// flow[], scriptFunctions[] and scriptConsole[] are contiguous tables of entries:
// each DAT_...d0 names a table, the DAT_...d8 symbols name the short-name cells the
// loops walk.
extern SCRIPT_FUNCTION DAT_1436f68d0[];
extern SCRIPT_FUNCTION DAT_1436f6dd0[];
extern SCRIPT_FUNCTION DAT_143706d70[];
extern SCRIPT_FUNCTION DAT_143706dc0[];
extern SCRIPT_FUNCTION DAT_143711090[];
extern const char *DAT_1436f6dd8[];
extern const char *DAT_143706d78[];
extern const char *DAT_143711098[];

// Looks the word up in the flow, script-function and console tables and stores its
// function code. Returns 1 when the word names a function, 0 otherwise.
char FUN_1404ed390(SCRIPT_WORD *apWord) // ScriptCompiler::GetFunction  // src: PDB 1.10.155
{
    int i = 0;
    int iConsole = 0;
    const char **pName;

    pName = &DAT_1436f68d0[0].pShortName;
    do
    {
        if (_stricmp(pName[-1], apWord->pText) == 0 || _stricmp(pName[0], apWord->pText) == 0)
        {
            apWord->cVariableType = 0x58;
            apWord->eFunctionCode = DAT_1436f68d0[i].eOutput;
            return 1;
        }
        pName += 10;
        ++i;
    } while ((__int64)pName < (__int64)DAT_1436f6dd8);

    i = 0;
    pName = &DAT_1436f6dd0[0].pShortName;
    do
    {
        if (_stricmp(apWord->pText, pName[-1]) == 0 || _stricmp(apWord->pText, pName[0]) == 0)
        {
            apWord->cVariableType = 0x58;
            apWord->eFunctionCode = DAT_1436f6dd0[i].eOutput;
            return 1;
        }
        pName += 10;
        ++i;
    } while ((__int64)pName < (__int64)DAT_143706d78);

    pName = &DAT_143706dc0[0].pShortName;
    do
    {
        if (_stricmp(apWord->pText, pName[-1]) == 0 || _stricmp(apWord->pText, pName[0]) == 0)
        {
            apWord->cVariableType = 0x58;
            apWord->eFunctionCode = DAT_143706dc0[iConsole].eOutput;
            return 1;
        }
        pName += 10;
        ++iConsole;
    } while ((__int64)pName < (__int64)DAT_143711098);
    return 0;
}
}   // namespace f4m_1404ed390

// @f4 0x1404ed510
namespace f4m_1404ed510 {
class TESForm;
class TESFile;
class TBO_InstanceData;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BSFixedString;
struct FORM;
struct FORM_GROUP;
enum ENUM_FORM_ID : unsigned char;
enum CHUNK_ID : unsigned;
template<class K, class V> class BSTHashMap;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* a_copy);
    virtual void CopyComponent(BaseFormComponent* a_copy, TESForm* a_owner);
};
class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* a_file);
    virtual bool LoadPartial(TESFile* a_file);
    virtual bool LoadEdit(TESFile* a_file);
    virtual TESForm* CreateDuplicateForm(bool a_createEditorID, BSTHashMap<TESForm*, TESForm*>* a_copyMap);
    virtual bool AddChange(uint32_t a_changeFlags);
    virtual void RemoveChange(uint32_t a_changeFlags);
    virtual bool FindInFileFast(TESFile* a_file);
    virtual bool CheckSaveGame(BGSSaveFormBuffer* a_saveGameBuffer) const;
    virtual void SaveGame(BGSSaveFormBuffer* a_saveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* a_loadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer* a_loadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* a_loadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer* a_loadGameBuffer);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* a_dest, uint32_t a_size) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData* a_data) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool a_val);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool a_deleted);
    virtual void SetAltered(bool a_altered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile* a_file);
    virtual void SavePreviewTransform(CHUNK_ID);
    virtual void LoadPreviewTransform(TESFile* a_file);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual uint32_t GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& a_subTag) const;
    virtual void Copy(TESForm* a_copy);
    virtual bool BelongsInGroup(FORM* a_groupFORM, bool a_allowParentGroups, bool a_currentOnly);
    virtual void CreateGroupData(FORM* a_outGroupFORM, FORM_GROUP* a_parentGroup);
    virtual uint32_t GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;
};
class TESQuest : public TESForm {};

struct ScriptToken {
    char text[512];
    unsigned referenceIndex;
    char kind;

    // Replace percent signs before including a token in an error message.
    void diagnosticText(char (&buffer)[512]) const {
        char* dst = buffer;
        const char* src = text;
        while (*src && static_cast<unsigned>(src - text) < sizeof(buffer) - 1) {
            *dst++ = *src == '%' ? '0' : *src;
            ++src;
        }
        *dst = 0;
    }
};

struct ScriptCompileData;
struct ScriptReference {
    char editorID[0x10];
    TESForm* form;
};
extern bool FUN_1404e74a0(ScriptCompileData*, ScriptToken*);
extern bool FUN_1404e7620(ScriptCompileData*, ScriptToken*, bool, bool);
extern ScriptReference* FUN_1404e78a0(ScriptCompileData*, unsigned);
extern bool FUN_1404ed390(ScriptToken*);
extern void FUN_1404eb730(ScriptCompileData*, const char*, ...);
extern const char DAT_142c98270[], DAT_142c98298[], DAT_142c982d0[], DAT_142c98300[];
extern const char DAT_142c98318[], DAT_142c98340[], DAT_142c983a8[];

int FUN_1404ed510(ScriptCompileData* context, ScriptToken* token, char* input,
                  unsigned& offset, bool allowReference, bool allowBase) {
    while (input[offset] == ' ' || input[offset] == '\t' || input[offset] == ',')
        ++offset;
    int length = 0;
    if (input[offset] == '"') {
        int quotes = 0;
        for (int i = static_cast<int>(offset); input[i]; ++i)
            if (input[i] == '"')
                ++quotes;
        if (quotes < 2 || (quotes & 1)) {
            FUN_1404eb730(context, DAT_142c98270);
            return 0;
        }
        char* open = strchr(input + offset, '"');
        *open = ' ';
        char* close = strchr(input + offset, '"');
        *close = 0;
        strcpy_s(token->text, sizeof(token->text), open + 1);
        length = static_cast<int>(strlen(token->text));
        *open = '"';
        *close = '"';
        offset += length + 2;
        // A dot after a quoted name starts a qualified reference.
        if (input[offset] == '.') {
            if (!allowReference) {
                FUN_1404eb730(context, DAT_142c98298);
                return 0;
            }
            if (token->referenceIndex > 0) {
                FUN_1404eb730(context, DAT_142c982d0);
                return 0;
            }
            ++offset;
            if (!FUN_1404e7620(context, token, false, allowBase)) {
                char display[512];
                token->diagnosticText(display);
                FUN_1404eb730(context, DAT_142c98300, display);
                return 0;
            }
            return FUN_1404ed510(context, token, input, offset, true, allowBase);
        }
        token->text[length] = 0;
    }

    if (length == 0) {
        while (isalnum(static_cast<unsigned char>(input[offset])) ||
               input[offset] == '-' || input[offset] == '.' || input[offset] == '_') {
            token->text[length++] = input[offset++];
            if (token->text[length - 1] == '.') {
                if (isalpha(static_cast<unsigned char>(token->text[0]))) {
                    if (!allowReference) {
                        FUN_1404eb730(context, DAT_142c98298);
                        return 0;
                    }
                    if (token->referenceIndex != 0) {
                        FUN_1404eb730(context, DAT_142c982d0);
                        return 0;
                    }
                    token->text[length - 1] = 0;
                    if (!FUN_1404e7620(context, token, false, allowBase)) {
                        char display[512];
                        token->diagnosticText(display);
                        FUN_1404eb730(context, DAT_142c98300, display);
                        return 0;
                    }
                    return FUN_1404ed510(context, token, input, offset, true, allowBase);
                }
                if (isdigit(static_cast<unsigned char>(token->text[0])) && allowReference &&
                    token->referenceIndex == 0 && !isdigit(static_cast<unsigned char>(input[offset]))) {
                    token->text[length - 1] = 0;
                    if (FUN_1404e7620(context, token, false, allowBase))
                        return FUN_1404ed510(context, token, input, offset, true, allowBase);
                    token->text[length - 1] = '.';
                }
            }
            token->text[length] = 0;
        }
    }

    if (allowReference) {
        if (token->referenceIndex > 0) {
            if (!FUN_1404e74a0(context, token) && !FUN_1404ed390(token)) {
                char display[512];
                token->diagnosticText(display);
                FUN_1404eb730(context, DAT_142c98318, display);
                return 0;
            }
            ScriptReference* ref = FUN_1404e78a0(context, token->referenceIndex);
            TESObjectREFR* object = dynamic_cast<TESObjectREFR*>(ref->form);
            TESQuest* quest = dynamic_cast<TESQuest*>(ref->form);
            if (!object && !quest && !allowBase) {
                if (ref->form)
                    FUN_1404eb730(context, DAT_142c98340, ref->form->GetFormEditorID());
                return 0;
            }
            if (quest && token->kind == 'X') {
                FUN_1404eb730(context, DAT_142c983a8);
                return 0;
            }
        }
        if (token->kind == 0 && !FUN_1404e74a0(context, token))
            FUN_1404ed390(token);
    }
    return length;
}
}   // namespace f4m_1404ed510

// @f4 0x1404ed9b0
namespace f4m_1404ed9b0 {
// src: parser caller and the tab, space and comma delimiters.
void SkipArgumentSeparators(const char* text, uint32_t& position)
{
    for (;;) {
        switch (text[position]) {
        case '\t':
        case ' ':
        case ',':
            ++position;
            break;
        default:
            return;
        }
    }
}
}   // namespace f4m_1404ed9b0

// @f4 0x1404ed9f0
namespace f4m_1404ed9f0 {
// src: reasoned balanced-quote check
bool CheckQuotes(const char* base, int offset) {
    int quotes = 0;
    const char* p = base + (long long)offset;
    if (*(base + offset) == quotes) goto fail;
loop:
    if (*p == '"') ++quotes;
    ++p;
    if (*p != 0) goto loop;
    if (quotes < 2) goto fail;
    if ((quotes & 1) != 0) goto fail;
    return true;
fail:
    return false;
}
}   // namespace f4m_1404ed9f0

// @f4 0x1404eda30
namespace f4m_1404eda30 {
// Returns true when the parentheses from pos to the end of the
// null-terminated string form a balanced sequence.
bool AreParenthesesBalanced(const char* str, int pos) // src: reasoned (balances '(' and ')' from an index to end of string; parser helper near script argument parsing)
{
    int balance = 0;
    for (int i = pos; str[i]; ++i)
    {
        switch (str[i])
        {
        case '(':
            ++balance;
            break;
        case ')':
            --balance;
            break;
        }
    }
    if (balance == 0) return true;
    return false;
}
}   // namespace f4m_1404eda30

// @f4 0x1404eda80
namespace f4m_1404eda80 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1404eda80(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1404eda80

// @f4 0x1404edab0
namespace f4m_1404edab0 {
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
int FUN_1404edab0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1404edab0

// @f4 0x1404edb50
namespace f4m_1404edb50 {
// src: PC_PDB_2019 0x1404edb50
int axtoi(char* hexStg)
{
	int n = 0;
	int m = 0;
	int count;
	int intValue = 0;
	int digit[12];

	while (n < 8) {
		if (hexStg[n] == '\0')
			break;
		if (hexStg[n] > 0x29 && hexStg[n] < 0x40)
			digit[n] = hexStg[n] & 0x0f;
		else if (hexStg[n] >= 'a' && hexStg[n] <= 'f')
			digit[n] = (hexStg[n] & 0x0f) + 9;
		else if (hexStg[n] >= 'A' && hexStg[n] <= 'F')
			digit[n] = (hexStg[n] & 0x0f) + 9;
		else
			break;
		n++;
	}
	count = n;
	m = n - 1;
	n = 0;
	while (n < count) {
		intValue = intValue | (digit[n] << (m << 2));
		m--;
		n++;
	}
	return intValue;
}
}   // namespace f4m_1404edb50

// @f4 0x1404edc00
namespace f4m_1404edc00 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404edc00(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404edc00

// @f4 0x1404edc80
namespace f4m_1404edc80 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1404edc80(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1404edc80

// @f4 0x1404edd00
namespace f4m_1404edd00 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1404edd00(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1404edd00

// @f4 0x1404edd90
namespace f4m_1404edd90 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1404edd90(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404edd90

// @f4 0x1404eddb0
namespace f4m_1404eddb0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1404eddb0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404eddb0

// @f4 0x1404ede00
namespace f4m_1404ede00 {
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

bool FUN_1404ede00(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404ede00

// @f4 0x1404ede50
namespace f4m_1404ede50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404ede50(ManagedObject* const& object)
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
}   // namespace f4m_1404ede50

// @f4 0x1404edeb0
namespace f4m_1404edeb0 {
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

bool FUN_1404edeb0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404edeb0

// @f4 0x1404edf00
namespace f4m_1404edf00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404edf00(ManagedObject* const& object)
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
}   // namespace f4m_1404edf00
