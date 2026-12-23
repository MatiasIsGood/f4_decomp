#include "f4_common.h"
#include <utility>

namespace bnet { namespace _impl { template<class T> class StdAllocator; } }
namespace std {
    template<class T, class Allocator> class vector {
    public:
        vector& operator=(vector&&);
        T* first;
        T* last;
        T* limit;
    };
}
extern void (*DAT_1465a34c0)(void*);
struct FixedText40;
void FUN_1425ab850(FixedText40*, const char*, size_t);

struct FixedText40 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t length;
    char local[40];
    ~FixedText40() {
        if (heap.first) DAT_1465a34c0(heap.first);
    }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    void operator=(FixedText40&& src) {
        Clear();
        if ((src.heap.limit - src.heap.first) != 0) {
            heap = std::move(src.heap);
            length = src.length;
        } else {
            FUN_1425ab850(this, src.local, src.length);
        }
        src.Clear();
    }
};
FixedText40 FUN_14264ad50();

struct InlineText {
    unsigned char prefix[8];
    size_t length;
    char local[1];
    void FUN_1425f3620(const char* text);
    void Assign(const char* text) {
        length = 0;
        local[0] = 0;
        FUN_1425f3620(text);
    }
};

struct TextState {
    unsigned char prefix[0x1a6e0];
    InlineText text;
    unsigned char remaining[0x2090 - sizeof(InlineText)];
    FixedText40 generatedGuid;
};

void FUN_1425fb360(TextState* state, const char* text) {
    state->generatedGuid = FUN_14264ad50();
    state->text.Assign(text);
}
