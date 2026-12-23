#include "f4_common.h"
#include <new>
#include <vector>

struct HttpTextView {
  const char *text;
  size_t length;
  HttpTextView(const char *start, size_t count) : text(start), length(count) {}
  HttpTextView(const HttpTextView &other)
      : text(other.text), length(other.length) {}
  void trim() {
    while (length && *text == ' ') {
      ++text;
      --length;
    }
    ptrdiff_t last = length - 1;
    while (last >= 0 && text[last] == ' ')
      --last;
    length = last + 1;
  }
};
struct HttpHeaderView {
  HttpTextView name, value;
  HttpHeaderView(const HttpTextView &n, const HttpTextView &v)
      : name(n), value(v) {}
};
typedef std::vector<HttpHeaderView> Headers;
extern void FUN_1426836e0(Headers *, size_t);
extern void FUN_142683780(Headers *, size_t);
namespace std {
template <> inline void vector<HttpHeaderView>::_Reallocate(size_t count) {
  FUN_1426836e0(this, count);
}
template <> inline void vector<HttpHeaderView>::_Reserve(size_t count) {
  FUN_142683780(this, count);
}
} // namespace std
struct DynArray_1426824e0 {
  Headers dynamic;
  size_t count;
  unsigned char storage[32 * sizeof(HttpHeaderView)];
  HttpHeaderView *fixed() {
    return reinterpret_cast<HttpHeaderView *>(storage);
  }
  HttpHeaderView *begin() { return dynamic.empty() ? fixed() : dynamic.data(); }
  HttpHeaderView *end() {
    return !dynamic.empty() ? dynamic.data() + count : fixed() + count;
  }
  void MigrateToDynamic(size_t);
  void reserve(size_t requested) {
    if (requested > (!dynamic.empty() ? dynamic.capacity() : 32))
      dynamic.reserve(requested);
  }
  void clear() {
    if (!dynamic.empty())
      dynamic.clear();
    count = 0;
  }
  void append(const HttpHeaderView &header) {
    if (!dynamic.empty()) {
      dynamic.push_back(header);
      count = dynamic.size();
    } else {
      size_t newCount = count + 1;
      if (newCount > 32) {
        MigrateToDynamic(newCount);
        dynamic.push_back(header);
        count = dynamic.size();
      } else {
        new (fixed() + (newCount - 1)) HttpHeaderView(header);
        ++count;
      }
    }
  }
};
struct HttpResponse {
  char responseState[0x230];
  DynArray_1426824e0 headers;
  void fallback(const char *);
};
extern size_t FUN_14259b830(const char *, signed char);
extern const char *FindSignedCharacter_14259b880(const char *, signed char);
extern const char *FUN_14259b8b0(const char *, const char *);
extern const char DAT_142c6d3b8[];
extern void FUN_142682f20(HttpResponse *, const char *);
extern void FUN_142680c80(HttpHeaderView *, HttpHeaderView *, ptrdiff_t);

inline void HttpResponse::fallback(const char *text) {
  headers.clear();
  FUN_142682f20(this, text);
}
void FUN_142683020(HttpResponse *response, const char *text) {
  if (!text)
    return;
  size_t required = FUN_14259b830(text, '\n') + 1;
  DynArray_1426824e0 &headers = response->headers;
  headers.reserve(required);
  const char *cursor = text;
  while (cursor) {
    HttpTextView rawName(cursor, 0);
    if (!*cursor ||
        (cursor[0] == DAT_142c6d3b8[0] && cursor[1] == DAT_142c6d3b8[1]))
      break;
    const char *value = FindSignedCharacter_14259b880(cursor, ':');
    // The delimiter may be null. Only subtract pointers after validating it.
    rawName.length = reinterpret_cast<uintptr_t>(value) -
                     reinterpret_cast<uintptr_t>(cursor);
    if (!value || !rawName.length) {
      response->fallback(text);
      return;
    }
    size_t nameLength = value - rawName.text;
    ++value;
    cursor = FUN_14259b8b0(value, DAT_142c6d3b8);
    if (!cursor) {
      response->fallback(text);
      return;
    }
    size_t valueLength = cursor - value;
    cursor += 2;
    HttpTextView field(value, valueLength);
    HttpTextView key(rawName.text, nameLength);
    key.trim();
    field.trim();
    headers.append(HttpHeaderView(key, field));
  }
  HttpHeaderView *last = headers.end(), *first = headers.begin();
  FUN_142680c80(first, last, last - first);
}
