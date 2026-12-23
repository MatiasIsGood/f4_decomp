// src/f4staging/f4blk_142440000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14244d110
namespace f4m_14244d110 {
struct encoding;
typedef struct encoding ENCODING;

// tokens of the prolog tokenizer (xmltok.h)
enum
{
    XML_TOK_PROLOG_S = 15,
    XML_TOK_NAME = 18,
    XML_TOK_OPEN_PAREN = 23,
    XML_TOK_NAME_QUESTION = 30,
    XML_TOK_NAME_ASTERISK = 31,
    XML_TOK_NAME_PLUS = 32,
    XML_TOK_PREFIXED_NAME = 41
};

// roles reported to the parser (xmlrole.h)
enum
{
    XML_ROLE_ELEMENT_NONE = 39,
    XML_ROLE_GROUP_OPEN = 44,
    XML_ROLE_CONTENT_ELEMENT = 51,
    XML_ROLE_CONTENT_ELEMENT_REP = 52,
    XML_ROLE_CONTENT_ELEMENT_OPT = 53,
    XML_ROLE_CONTENT_ELEMENT_PLUS = 54
};

typedef struct prolog_state
{
    int (*handler)(struct prolog_state* state, int tok, const char* ptr, const char* end, const ENCODING* enc);
    unsigned level;
    int role_none;
    unsigned includeLevel;
    int documentEntity;
    int inEntityValue;
} PROLOG_STATE;

int FUN_14244cda0(PROLOG_STATE* state, int tok, const char* ptr, const char* end, const ENCODING* enc);
int FUN_14244c9e0(PROLOG_STATE* state, int tok);   // expat "common": the token is not allowed here

// FUN_14244cda0 is the expat state "element7"
// src: expat 2.1.0 xmlrole.c
int element6(PROLOG_STATE* state, int tok, const char* ptr, const char* end, const ENCODING* enc)
{
    switch (tok) {
    case XML_TOK_PROLOG_S:
        return XML_ROLE_ELEMENT_NONE;
    case XML_TOK_OPEN_PAREN:
        state->level += 1;
        return XML_ROLE_GROUP_OPEN;
    case XML_TOK_NAME:
    case XML_TOK_PREFIXED_NAME:
        state->handler = FUN_14244cda0;
        return XML_ROLE_CONTENT_ELEMENT;
    case XML_TOK_NAME_QUESTION:
        state->handler = FUN_14244cda0;
        return XML_ROLE_CONTENT_ELEMENT_OPT;
    case XML_TOK_NAME_ASTERISK:
        state->handler = FUN_14244cda0;
        return XML_ROLE_CONTENT_ELEMENT_REP;
    case XML_TOK_NAME_PLUS:
        state->handler = FUN_14244cda0;
        return XML_ROLE_CONTENT_ELEMENT_PLUS;
    }
    return FUN_14244c9e0(state, tok);
}
}   // namespace f4m_14244d110

// @f4 0x14244d4f0
namespace f4m_14244d4f0 {
extern const char DAT_143029c34[];  // "PCDATA"

extern "C" void FUN_14244cda0();  // src: reasoned - fallback query handler
extern "C" void FUN_14244d3e0();  // src: reasoned - handler for found data
extern "C" void FUN_14244d110();  // src: reasoned - handler for mode query
extern "C" __int64 FUN_14244c9e0(__int64 a1, int a2);

struct QueryResultHandler {
    void (*handler)();  // +0x00
    int subMode;        // +0x08
};

typedef unsigned int(__fastcall *DataLookupFn)(void *context, __int64 keyBase, __int64 data, const char *name);

struct QueryContext {
    char reserved0[0x38];  // +0x00
    DataLookupFn lookup;   // +0x38
    char reserved1[0x48];  // +0x40
    int keyOffset;         // +0x88
};

__int64 FUN_14244d4f0(__int64 a1, int a2, __int64 a3, __int64 a4, QueryContext *a5)
{
    QueryResultHandler *out = (QueryResultHandler *)a1;
    switch (a2) {
    case 15:
        return 39;
    case 20:
        if (a5->lookup(a5, a3 + a5->keyOffset, a4, DAT_143029c34) == 0)
            break;
        out->handler = FUN_14244d3e0;
        return 43;
    case 23:
        out->subMode = 2;
        out->handler = FUN_14244d110;
        return 44;
    case 18:
    case 41:
        out->handler = FUN_14244cda0;
        return 51;
    case 30:
        out->handler = FUN_14244cda0;
        return 53;
    case 31:
        out->handler = FUN_14244cda0;
        return 52;
    case 32:
        out->handler = FUN_14244cda0;
        return 54;
    default:
        break;
    }
    return FUN_14244c9e0(a1, a2);
}
}   // namespace f4m_14244d4f0

// @f4 0x14244dc80
namespace f4m_14244dc80 {
// An 8-byte value passed through unchanged.
struct Extra_14244dc80
{
    void* value;
};

int FUN_14244dbd0(void** handler, int code, void* a, void* b, Extra_14244dc80 c);

// Installs the default handler, answers code 12 directly and forwards everything else to it.
int FUN_14244dc80(void** handler, int code, void* a, void* b, Extra_14244dc80 c)
{
    *handler = (void*)FUN_14244dbd0;
    if (code == 12)
    {
        return 0x39;
    }
    return FUN_14244dbd0(handler, code, a, b, c);
}
}   // namespace f4m_14244dc80

// @f4 0x14244dcc0
namespace f4m_14244dcc0 {
// The routine being installed. It reads its first argument as the object it was installed into and
// compares its second with a small constant, and it reads one more argument from the stack than the
// four passed in registers, so it takes at least five; the two in between are never read, so only
// their presence is claimed here. Nothing in the executable calls it: it is reached only through the
// address stored below, which is why its signature matters to this file only as a type.
void FUN_14244dc80(void* self, unsigned long code, void* third, void* fourth, void* fifth);

typedef void (*Entry)(void* self, unsigned long code, void* third, void* fourth, void* fifth);

// What this is called on: the routine to call back, eight bytes this leaves alone, and one more
// address, which this drops.
struct Block
{
    Entry entry;        // +0x00  the routine to call back
    uint8_t gap_08[8];  // +0x08  neither read nor written here
    void* slot;         // +0x10  an address, cleared
};

// FUN_14244dcc0  // src: unknown
//
// Gives a block its callback and drops the address it was holding. The block arrives as the only
// argument and nothing comes back: the installed address and the cleared qword are the whole effect,
// and the eight bytes between them keep whatever they had.

void FUN_14244dcc0(Block* block)
{
    block->entry = FUN_14244dc80;
    memset(&block->slot, 0, sizeof(block->slot));
}
}   // namespace f4m_14244dcc0

// @f4 0x14244de50
namespace f4m_14244de50 {
extern "C" {
extern const char DAT_143029bb8[];  // "DOCTYPE"
void FUN_14244de20();
void FUN_14244c9d0();
int FUN_14244c9e0(__int64* out, int code);
}

// Parser state: a dispatch table entry at +0x38 and a token count at +0x88.
struct DocTypeParser
{
    char reserved[0x38];
    int (__fastcall* isDocType)(DocTypeParser*, __int64, __int64, const char*);
    char gap[0x88 - 0x40];
    int tokenCount;
};

int FUN_14244de50(__int64* out, int code, __int64 a3, __int64 a4, __int64 a5)
{
    switch (code)
    {
    case 14:
    case 15:
        return 0;
    case 11:
        return 55;
    case 13:
        return 56;
    case 16:
    {
        DocTypeParser* parser = (DocTypeParser*)a5;
        if (parser->isDocType(parser, a3 + 2 * parser->tokenCount, a4, DAT_143029bb8) != 0)
        {
            *out = (__int64)&FUN_14244de20;
            return 3;
        }
        break;
    }
    case 29:
        *out = (__int64)&FUN_14244c9d0;
        return 2;
    default:
        break;
    }
    return FUN_14244c9e0(out, code);
}
}   // namespace f4m_14244de50

// @f4 0x14244df70
namespace f4m_14244df70 {
typedef struct FactoryObject {
  void *dispatch;
} FactoryObject;

typedef struct FactoryContext {
  char pad000[0x38];
  int (*compare)(void *, void *, void *, const char *);
  char pad040[0x48];
  int field088;
} FactoryContext;

extern "C" void FUN_14244de50(void);
extern "C" void FUN_14244c9d0(void);
extern "C" char DAT_14244de20[];
extern "C" int FUN_14244c9e0(void *object, int reason);

int create_node(void *object, int reason, void *cursor, void *value,
                FactoryContext *context)
{
   FactoryObject *factory = (FactoryObject *)object;

   switch (reason) {
   case 0xf:
      factory->dispatch = FUN_14244de50;
      return 0;

   case 0xe:
      return 0;

   case 0xc:
      factory->dispatch = FUN_14244de50;
      return 1;

   case 0xb:
      factory->dispatch = FUN_14244de50;
      return 0x37;

   case 0xd:
      factory->dispatch = FUN_14244de50;
      return 0x38;

   case 0x10:
      if (context->compare(context,
            (char *)cursor + context->field088 * 2, value, "DOCTYPE")) {
         factory->dispatch = DAT_14244de20;
         return 3;
      }
      break;

   case 0x1d:
      factory->dispatch = FUN_14244c9d0;
      return 2;

   default:
      break;
   }

   return FUN_14244c9e0(object, (unsigned int)reason);
}
}   // namespace f4m_14244df70
