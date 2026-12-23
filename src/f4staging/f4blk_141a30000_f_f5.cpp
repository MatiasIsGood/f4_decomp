// src/f4staging/f4blk_141a30000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <ctype.h>

// @f4 0x141a3f1d0
namespace f4m_141a3f1d0 {
namespace hkbInternal {
struct lua_State;
void *lua_newuserdata(lua_State *, size_t);

namespace hks {
enum RegexOpcode {
  Any = 256,
  CharClass = 277,
  Balanced,
  End,
  Start,
  Greedy,
  GreedyPlus,
  Minimal,
  Optional,
  BackReference,
  OpenCapture,
  CloseCapture
};
struct Bitmap256 {
  unsigned words[8];
};
struct State {
  int op, value;
  union {
    const Bitmap256 *bitmap;
    int *delimiters;
  };
  State *out0, *out1;
  int num_captures;
};
struct rg_state : State {};
struct PendingLinks {
  State **first, **second;
};

extern const char DAT_142df46b8[20];
extern const short DAT_142df4a20[20];
extern const Bitmap256 DAT_142df4a48;
extern const Bitmap256 *const DAT_142df4ec0[20];
State *create_repeat(lua_State *, State **, State *, State *, int, State *);

// @f4-second-body 0x141a3fad0
static State *FUN_141a3fad0(lua_State *s, State **cursor, int op, int value,
                            State *limit) {
  State *state = (*cursor)++;
  state->op = op;
  state->bitmap = 0;
  state->out0 = 0;
  state->out1 = 0;
  state->value = value;
  return state;
}
// @f4-second-body 0x141a3fb90
static int FUN_141a3fb90(State *state, int capture) {
  int opened = 0, closed = 0;
  for (; state; state = state->out0) {
    if (state->op == OpenCapture && state->value == capture)
      opened = 1;
    if (state->op == CloseCapture && state->value == capture) {
      closed = 1;
      break;
    }
  }
  return opened & closed;
}
// @f4-second-body 0x141a3fb00
static int FUN_141a3fb00(char code) {
  for (int i = 0; i < 20; ++i)
    if (code == DAT_142df46b8[i])
      return DAT_142df4a20[i];
  return code;
}
// @f4-second-body 0x141a3fbe0
static void FUN_141a3fbe0(PendingLinks *links, State *state, State **first,
                          State **second) {
  if (links->first)
    *links->first = state;
  if (links->second)
    *links->second = state;
  links->first = first;
  links->second = second;
}
// @f4-second-body 0x141a3f9a0
static void FUN_141a3f9a0(Bitmap256 *bitmap) {
  memset(bitmap, 0, sizeof(*bitmap));
}
// @f4-second-body 0x141a3fa00
static void FUN_141a3fa00(Bitmap256 *bitmap, int code) {
  int word = int(size_t(code) / 32);
  bitmap->words[word] |= 1u << (code & 31);
}
void FUN_141a3fa30(Bitmap256 *bitmap, int first, int last);
// @f4-second-body 0x141a3f9c0
static void FUN_141a3f9c0(Bitmap256 *dst, const Bitmap256 *src) {
  for (int i = 0; i < 8; ++i)
    dst->words[i] |= src->words[i];
}
void FUN_141a3fa60(Bitmap256 *dst, const Bitmap256 *src);
static inline char current(const char *p, const char *end) {
  if (p <= end)
    return *p;
  return 0;
}
static inline bool followedBy(const char *p, const char *end, char ch) {
  if (p >= end)
    return false;
  return p[1] == ch;
}

// src: PC_PDB_2019 0x141a3f1d0
rg_state *parse_pattern(lua_State *s, const char *p, size_t len, int plain,
                        char *buffer) {
  State *captures[10];
  PendingLinks links;
  links.second = 0;
  int count = 0, open = 0;
  const char *end = p + len;
  size_t bytes = len * sizeof(State) + 168;
  char *storage = buffer;
  if (!storage || bytes > 2088)
    storage = static_cast<char *>(lua_newuserdata(s, bytes));
  State *limit = reinterpret_cast<State *>(storage + bytes);
  buffer = storage;
  State **cursor = reinterpret_cast<State **>(&buffer);
  rg_state *start =
      static_cast<rg_state *>(FUN_141a3fad0(s, cursor, Start, 0, limit));
  if (!plain && current(p, end) == '^') {
    start->value = 1;
    ++p;
  }
  State *last = start;
  links.first = &start->out0;
  size_t depth = 0;
  int repeatable = 0;
  while (p < end) {
    unsigned char ch = plain ? 'x' : current(p, end);
    switch (ch) {
    case '%': {
      if (++p >= end)
        return 0;
      if (isdigit(*p)) {
        int capture = *p - '0';
        if (!FUN_141a3fb90(start, capture))
          return 0;
        last = FUN_141a3fad0(s, cursor, BackReference, capture, limit);
      } else {
        int code = FUN_141a3fb00(*p);
        if (code > Any) {
          last = FUN_141a3fad0(s, cursor, CharClass, 0, limit);
          last->bitmap = DAT_142df4ec0[code - 257];
        } else if (code == 'b') {
          if (++p == end)
            return 0;
          last = FUN_141a3fad0(s, cursor, Balanced, 0, limit);
          int *pair = reinterpret_cast<int *>(buffer);
          buffer += sizeof(int) * 2;
          last->delimiters = pair;
          last->delimiters[0] = current(p, end);
          ++p;
          last->delimiters[1] = current(p, end);
        } else {
          // An escaped ordinary character uses the literal transition.
          goto literal;
        }
      }
      FUN_141a3fbe0(&links, last, &last->out0, 0);
      ++p;
      repeatable = 1;
      break;
    }
    case '(':
      last = FUN_141a3fad0(s, cursor, OpenCapture, ++count, limit);
      FUN_141a3fbe0(&links, last, &last->out0, 0);
      if (followedBy(p, end, ')')) {
        p += 2;
      } else {
        ++open;
        captures[depth++] = last;
        ++p;
      }
      repeatable = 0;
      break;
    case ')':
      if (!depth)
        return 0;
      --open;
      last = FUN_141a3fad0(s, cursor, CloseCapture, captures[--depth]->value,
                           limit);
      FUN_141a3fbe0(&links, last, &last->out0, 0);
      ++p;
      repeatable = 0;
      break;
    case '.':
      last = FUN_141a3fad0(s, cursor, Any, 0, limit);
      FUN_141a3fbe0(&links, last, &last->out0, 0);
      ++p;
      repeatable = 1;
      break;
    case '[': {
      int first = -1;
      int range = 0;
      last = FUN_141a3fad0(s, cursor, CharClass, 0, limit);
      FUN_141a3fbe0(&links, last, &last->out0, 0);
      Bitmap256 *set = reinterpret_cast<Bitmap256 *>(buffer);
      buffer += sizeof(Bitmap256);
      last->bitmap = set;
      FUN_141a3f9a0(set);
      ++p;
      if (current(p, end) == '^') {
        last->value = 1;
        ++p;
      }
      do {
        switch (current(p, end)) {
        case '-':
          if (first != -1) {
            range = 1;
            break;
          }
          // A leading hyphen is a literal in the class.
          goto member;
        case '%': {
          if (++p >= end)
            return 0;
          int code = FUN_141a3fb00(*p++);
          if (code < Any) {
            if (range == 1) {
              FUN_141a3fa30(set, first, code);
              range = 0;
              first = -1;
            } else if (current(p, end) == '-') {
              first = code;
            } else {
              FUN_141a3fa00(set, code);
            }
          } else {
            if (range == 1)
              return 0;
            if (code == Any)
              FUN_141a3f9c0(set, &DAT_142df4a48);
            else
              FUN_141a3f9c0(set, DAT_142df4ec0[code - 257]);
          }
          continue;
        }
        default:
        member:
          if (range == 1) {
            FUN_141a3fa30(set, first, current(p, end));
            range = 0;
            first = -1;
          } else if (followedBy(p, end, '-')) {
            first = *p;
          } else {
            FUN_141a3fa00(set, current(p, end));
          }
          break;
        }
        ++p;
      } while (p < end && *p != ']');
      if (range == 1) {
        FUN_141a3fa00(set, first);
        FUN_141a3fa00(set, '-');
      }
      if (p >= end)
        return 0;
      if (last->value)
        FUN_141a3fa60(set, set);
      ++p;
      repeatable = 1;
      break;
    }
    case '*':
    case '-': {
      // A quantifier without an atom matches itself.
      if (!repeatable)
        goto literal;
      State *repeat = create_repeat(s, cursor, start, last,
                                    ch == '*' ? Greedy : Minimal, limit);
      links.first = &repeat->out0;
      links.second = 0;
      repeat->out1 = last;
      last->out0 = repeat;
      last = repeat;
      int count = 0, open = 0;
      ++p;
      repeatable = 0;
      break;
    }
    case '+': {
      // A plus without an atom matches itself.
      if (!repeatable)
        goto literal;
      State *repeat = FUN_141a3fad0(s, cursor, GreedyPlus, 0, limit);
      repeat->out1 = last;
      FUN_141a3fbe0(&links, repeat, &repeat->out0, 0);
      last = repeat;
      ++p;
      repeatable = 0;
      break;
    }
    case '?': {
      // A question mark without an atom matches itself.
      if (!repeatable)
        goto literal;
      State *repeat = create_repeat(s, cursor, start, last, Optional, limit);
      links.first = &last->out0;
      links.second = &repeat->out1;
      repeat->out0 = last;
      last = repeat;
      ++p;
      repeatable = 0;
      break;
    }
    case '$':
      if (p + 1 == end) {
        start->value |= 2;
        ++p;
        repeatable = 0;
        break;
      }
      // Only a trailing dollar sign anchors the pattern.
    default:
    literal:
      last = FUN_141a3fad0(s, cursor, static_cast<unsigned char>(*p), 0, limit);
      FUN_141a3fbe0(&links, last, &last->out0, 0);
      ++p;
      repeatable = 1;
      break;
    }
  }
  if (open)
    return 0;
  FUN_141a3fbe0(&links, FUN_141a3fad0(s, cursor, End, 0, limit), 0, 0);
  start->num_captures = count;
  return start;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3f1d0

// @f4 0x141a3fc10
namespace f4m_141a3fc10 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
// A node of a compiled string pattern (40 bytes).
struct State
{
    int type;
    int arg;
    void* data;
    State* next;
    State* alt;
    void* extra;
};

// hkbInternal::hks::findPrevious (0x141a3fb40): the state whose next is current
static State* FUN_141a3fb40(State* start, State* current)
{
    State* p = start;
    while (p->next != current)
        p = p->next;
    return p;
}

// hkbInternal::hks::findRPrevious (0x141a3fb70): the state whose alternative is current, if any
static State* FUN_141a3fb70(State* start, State* current)
{
    State* p = start;
    while (p && p->alt != current)
        p = p->next;
    return p;
}

// hkbInternal::hks::rg_new_state (0x141a3fad0)
static State* FUN_141a3fad0(lua_State* s, State** fsp, int type, int arg, State* end_fsp)
{
    State* state = *fsp;
    *fsp = state + 1;
    state->type = type;
    state->data = 0;
    state->next = 0;
    state->alt = 0;
    state->arg = arg;
    return state;
}

// src: PC_PDB_2019 0x141a3fc10
State* create_repeat(lua_State* s, State** fsp, State* start, State* current, int type, State* end_fsp)
{
    State* previous = FUN_141a3fb40(start, current);
    State* rprevious = FUN_141a3fb70(start, current);
    State* repeat = FUN_141a3fad0(s, fsp, type, 0, end_fsp);
    previous->next = repeat;
    if (rprevious)
        rprevious->alt = repeat;
    return repeat;
}
}
}
}   // namespace f4m_141a3fc10

// @f4 0x141a3fc80
namespace f4m_141a3fc80 {
namespace hkbInternal {
namespace hks {
enum state_type {
  Any = 256,
  CharClass = 277,
  Balanced,
  End,
  Greedy = 281,
  GreedyPlus,
  Minimal,
  Optional,
  BackReference,
  OpenCapture,
  CloseCapture
};
struct rg_state {
  state_type op;
  int value;
  unsigned *r;
  rg_state *out0, *out1;
};
struct RegexCapture {
  int startp, endp;
};
struct match_stack {
  size_t index;
  rg_state *repeat;
};
// @f4-second-body 0x141a3fab0
static int FUN_141a3fab0(const unsigned *m, int c) {
  int word = static_cast<int>(size_t(c) / 32);
  return (m[word] >> (c & 31)) & 1;
}

// src: PC_PDB_2019 0x141a3fc80
int match(rg_state *start, const char *p, size_t index, size_t len,
          RegexCapture *c) {
  match_stack ms[100];
  int depth = 0;
  int retryMinimal = 0;
  size_t anchored = unsigned(start->value) & 2u;
  rg_state *item = start->out0;
  state_type op = item->op;
  for (;;) {
    int failed = 0;
    switch (op) {
    case End:
      if (anchored && op == End && index != len)
        break;
      for (int i = depth; i != 0;)
        ms[--i].repeat->value = 0;
      return int(index);
    case Balanced: {
      int nesting = 1;
      char open = static_cast<char>(item->r[0]),
          close = static_cast<char>(item->r[1]);
      if (static_cast<unsigned char>(p[index]) != open)
        break;
      while (++index < len) {
        if (p[index] == close) {
          if (nesting == 1) {
            nesting = 0;
            break;
          }
          --nesting;
        } else if (p[index] == open)
          ++nesting;
      }
      failed = nesting;
      goto consume; // Advance past the closing delimiter only on success.
    }
    case Greedy:
    case GreedyPlus:
      if (item->value)
        ++item->value;
      else {
        item->value = 1;
        ms[depth].repeat = item;
        ms[depth++].index = index;
      }
      item = item->out1;
      op = item->op;
      continue;
    case Minimal:
      if (item->value) {
        ms[depth - 1].index = index;
        retryMinimal = false;
        item = item->out0;
        op = item->op;
        continue;
      }
      item->value = 1;
      // Fall through to save the alternative on the first visit.
    case Optional:
      ms[depth].repeat = item;
      ms[depth++].index = index;
      item = item->out0;
      op = item->op;
      continue;
    case BackReference: {
      RegexCapture &capture = c[ptrdiff_t(item->value) - 1];
      size_t length = capture.endp - capture.startp;
      if (index + length > len || memcmp(p + capture.startp, p + index, length))
        break;
      index += length;
      item = item->out0;
      op = item->op;
      continue;
    }
    case OpenCapture: {
      RegexCapture &capture = c[ptrdiff_t(item->value) - 1];
      capture.startp = int(index);
      capture.endp = -1;
      item = item->out0;
      op = item->op;
      continue;
    }
    case CloseCapture:
      c[item->value - 1].endp = int(index);
      item = item->out0;
      op = item->op;
      continue;
    case CharClass:
      failed = !FUN_141a3fab0(item->r, static_cast<unsigned char>(p[index]));
      goto consume; // A class match shares the literal advance.
    case Any:
      goto consume; // A wildcard only needs the end check.
    default:
      failed = static_cast<unsigned char>(p[index]) != op;
    consume:
      if (!failed && index != len) {
        ++index;
        item = item->out0;
        op = item->op;
        continue;
      }
    }
    for (;;) {
      if (depth == 0)
        return -1;
      match_stack &state = ms[depth - 1];
      rg_state *saved = state.repeat;
      if (saved->op == Greedy || saved->op == GreedyPlus) {
        index = state.index + saved->value - 1;
        rg_state *next = saved->out0;
        op = next->op;
        if (saved->value == 1) {
          saved->value = 0;
          --depth;
        } else
          --saved->value;
        item = next;
        break;
      }
      if (saved->op == Minimal) {
        if (retryMinimal) {
          retryMinimal = false;
          saved->value = 0;
          --depth;
          continue;
        }
        item = saved->out1;
        op = item->op;
        index = state.index;
        retryMinimal = true;
      } else {
        item = saved->out1;
        op = item->op;
        index = state.index;
        --depth;
      }
      break;
    }
  }
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3fc80
