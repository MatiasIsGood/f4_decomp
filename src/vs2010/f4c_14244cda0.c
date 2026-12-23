struct encoding;
typedef struct encoding ENCODING;

// tokens of the prolog tokenizer (xmltok.h)
enum
{
    XML_TOK_PROLOG_S = 15,
    XML_TOK_OR = 21,
    XML_TOK_CLOSE_PAREN = 24,
    XML_TOK_CLOSE_PAREN_QUESTION = 35,
    XML_TOK_CLOSE_PAREN_ASTERISK = 36,
    XML_TOK_CLOSE_PAREN_PLUS = 37,
    XML_TOK_COMMA = 38
};

// roles reported to the parser (xmlrole.h)
enum
{
    XML_ROLE_ELEMENT_NONE = 39,
    XML_ROLE_GROUP_CLOSE = 45,
    XML_ROLE_GROUP_CLOSE_REP = 46,
    XML_ROLE_GROUP_CLOSE_OPT = 47,
    XML_ROLE_GROUP_CLOSE_PLUS = 48,
    XML_ROLE_GROUP_CHOICE = 49,
    XML_ROLE_GROUP_SEQUENCE = 50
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

int declClose(PROLOG_STATE* state, int tok, const char* ptr, const char* end, const ENCODING* enc);
int FUN_14244d110(PROLOG_STATE* state, int tok, const char* ptr, const char* end, const ENCODING* enc);
int FUN_14244c9e0(PROLOG_STATE* state, int tok);   // expat "common": the token is not allowed here

// FUN_14244d110 is the expat state "element6"
// src: expat 2.1.0 xmlrole.c
int element7(PROLOG_STATE* state, int tok, const char* ptr, const char* end, const ENCODING* enc)
{
    switch (tok) {
    case XML_TOK_PROLOG_S:
        return XML_ROLE_ELEMENT_NONE;
    case XML_TOK_CLOSE_PAREN:
        state->level -= 1;
        if (state->level == 0) {
            state->handler = declClose;
            state->role_none = XML_ROLE_ELEMENT_NONE;
        }
        return XML_ROLE_GROUP_CLOSE;
    case XML_TOK_CLOSE_PAREN_ASTERISK:
        state->level -= 1;
        if (state->level == 0) {
            state->handler = declClose;
            state->role_none = XML_ROLE_ELEMENT_NONE;
        }
        return XML_ROLE_GROUP_CLOSE_REP;
    case XML_TOK_CLOSE_PAREN_QUESTION:
        state->level -= 1;
        if (state->level == 0) {
            state->handler = declClose;
            state->role_none = XML_ROLE_ELEMENT_NONE;
        }
        return XML_ROLE_GROUP_CLOSE_OPT;
    case XML_TOK_CLOSE_PAREN_PLUS:
        state->level -= 1;
        if (state->level == 0) {
            state->handler = declClose;
            state->role_none = XML_ROLE_ELEMENT_NONE;
        }
        return XML_ROLE_GROUP_CLOSE_PLUS;
    case XML_TOK_COMMA:
        state->handler = FUN_14244d110;
        return XML_ROLE_GROUP_SEQUENCE;
    case XML_TOK_OR:
        state->handler = FUN_14244d110;
        return XML_ROLE_GROUP_CHOICE;
    }
    return FUN_14244c9e0(state, tok);
}
