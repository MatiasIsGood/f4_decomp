// src/f4staging/f4blk_1426a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdexcept>

// @f4 0x1426a1070
namespace f4m_1426a1070 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_14263ebe0(void* output, const char* bytes, unsigned int count);
size_t FUN_1426a2370(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_1426a1070(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_1426a2370(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_14263ebe0(output, &value, 1);
    }
}
}   // namespace f4m_1426a1070

// @f4 0x1426a1120
namespace f4m_1426a1120 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_1425949a0(void* output, const char* bytes, unsigned int count);
size_t FUN_1426a24f0(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_1426a1120(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_1426a24f0(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_1425949a0(output, &value, 1);
    }
}
}   // namespace f4m_1426a1120

// @f4 0x1426a11d0
namespace f4m_1426a11d0 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_1425fa760(void* output, const char* bytes, unsigned int count);
size_t FUN_1426a2670(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_1426a11d0(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_1426a2670(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_1425fa760(output, &value, 1);
    }
}
}   // namespace f4m_1426a11d0

// @f4 0x1426a1280
namespace f4m_1426a1280 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_1426acc20(void* output, const char* bytes, unsigned int count);
size_t FUN_1426a27f0(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_1426a1280(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_1426a27f0(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_1426acc20(output, &value, 1);
    }
}
}   // namespace f4m_1426a1280

// @f4 0x1426a1330
namespace f4m_1426a1330 {
extern void FUN_142626b60(void* self, size_t newCap);
extern void FUN_142626cf0(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                FUN_142626b60(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int FUN_14269fb20(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
extern void FUN_1426afbe0(void* self, size_t newCap);

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 10, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 10) {
                    FUN_1426afbe0(this, newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 10, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 10, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(FUN_14269fb20(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace f4m_1426a1330

// @f4 0x1426a1500
namespace f4m_1426a1500 {
extern void FUN_142626b60(void* self, size_t newCap);
extern void FUN_142626cf0(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                FUN_142626b60(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int FUN_14269fb20(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
struct _1426afcd0_Holder {
    void ReserveAndCopy(size_t newCap);
};

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 16, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 16) {
                    reinterpret_cast<_1426afcd0_Holder*>(this)->ReserveAndCopy(newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 16, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 16, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(FUN_14269fb20(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace f4m_1426a1500

// @f4 0x1426a16d0
namespace f4m_1426a16d0 {
extern void FUN_142626b60(void* self, size_t newCap);
extern void FUN_142626cf0(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                FUN_142626b60(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int FUN_14269fb20(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
struct _1426afdc0_Holder {
    void ReserveAndCopy(size_t newCap);
};

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 20, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 20) {
                    reinterpret_cast<_1426afdc0_Holder*>(this)->ReserveAndCopy(newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 20, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 20, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(FUN_14269fb20(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace f4m_1426a16d0

// @f4 0x1426a18a0
namespace f4m_1426a18a0 {
extern void FUN_142626b60(void* self, size_t newCap);
extern void FUN_142626cf0(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                FUN_142626b60(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int FUN_14269fb20(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
struct _1426afeb0_Holder {
    void ReserveAndCopy(size_t newCap);
};

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 25, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 25) {
                    reinterpret_cast<_1426afeb0_Holder*>(this)->ReserveAndCopy(newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 25, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 25, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(FUN_14269fb20(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace f4m_1426a18a0

// @f4 0x1426a1a70
namespace f4m_1426a1a70 {
struct StringView {
  const char *text;
  size_t length;
};
struct ResponseValue {
  unsigned type;
  char metadata[20];
  StringView string;
  char children[32];
};
struct ArrayElements {
  size_t count;
  ResponseValue *items;
  ResponseValue *begin() const { return items; }
  ResponseValue *end() const { return items + count; }
};
struct ResponseNode {
  char header[48];
  ArrayElements elements;
};
int FUN_14269fb20(const ResponseNode *, const char *, const ResponseNode **,
                  unsigned);

struct TenResponseStrings {
  StringView *first, *last, *limit;
  size_t count;
  StringView fixed[10];
  void FUN_142630670(size_t capacity);
  void FUN_142630710(size_t additional);
  void FUN_1426b0080(size_t needed);

  void reserve(size_t size) {
    if (size > (first != last ? size_t(limit - first) : 10) &&
        size_t(limit - first) < size) {
      if (size > size_t(-1) / sizeof(StringView))
        std::_Xlength_error("vector<T> too long");
      FUN_142630670(size);
    }
  }
  void appendDynamic(const StringView &value) {
    if (&value < last && first <= &value) {
      const size_t index = &value - first;
      if (last == limit)
        FUN_142630710(1);
      const StringView &existing = first[index];
      new (last) StringView(existing);
    } else {
      if (last == limit)
        FUN_142630710(1);
      new (last) StringView(value);
    }
    ++last;
    count = last - first;
  }
  void push(const StringView &value) {
    if (first != last) {
      appendDynamic(value);
    } else {
      const size_t next = count + 1;
      if (next > 10) {
        FUN_1426b0080(next);
        appendDynamic(value);
      } else {
        new (fixed + (next - 1)) StringView(value);
        ++count;
      }
    }
  }
};
int FUN_1426a1a70(const ResponseNode *root, const char *key,
                  TenResponseStrings *output) {
  if (output->first != output->last)
    output->last = output->first;
  output->count = 0;
  const ResponseNode *array;
  int result = FUN_14269fb20(root, key, &array, 2);
  if (result == 0) {
    ResponseValue *item = array->elements.begin();
    output->reserve(array->elements.count);
    for (; item != array->elements.end(); ++item) {
      if (item->type != 3)
        return 26;
      StringView value = item->string;
      output->push(value);
    }
  }
  return result;
}
}   // namespace f4m_1426a1a70

// @f4 0x1426a1c90
namespace f4m_1426a1c90 {
struct Base_FUN_1426a9130
{
    Base_FUN_1426a9130();
    ~Base_FUN_1426a9130();
    char data[0x68];
};

struct MemberBase_1426a1c90
{
    MemberBase_1426a1c90() : a(0), b(0), c(0) {}
    ~MemberBase_1426a1c90();
    unsigned long long a, b, c;
};

struct Member_1426a1c90 : MemberBase_1426a1c90
{
    Member_1426a1c90(const Member_1426a1c90& o) : d(0) { FUN_1426aae80(o); }
    void FUN_1426aae80(const Member_1426a1c90& o);
    unsigned long long d;
};

struct Elem_1426a1c90 : Base_FUN_1426a9130
{
    Elem_1426a1c90(const Elem_1426a1c90& src) : m68(src.m68) {}
    Member_1426a1c90 m68;
};

Elem_1426a1c90* FUN_1426a1c90(void* where, const Elem_1426a1c90& src)
{
    return new (where) Elem_1426a1c90(src);
}
}   // namespace f4m_1426a1c90

// @f4 0x1426a1d00
namespace f4m_1426a1d00 {
class Obj_FUN_1426a98b0
{
public:
    Obj_FUN_1426a98b0(const Obj_FUN_1426a98b0& other);
    char data[8];
};

Obj_FUN_1426a98b0* FUN_1426a1d00(void* where, const Obj_FUN_1426a98b0& src)
{
    return ::new (where) Obj_FUN_1426a98b0(src);
}
}   // namespace f4m_1426a1d00

// @f4 0x1426a1d30
namespace f4m_1426a1d30 {
namespace FUN_1426a9840
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_1426a9840::Entitlement* FUN_1426a1d30(void* ptr, const FUN_1426a9840::Entitlement& value)
{
    return ::new (ptr) FUN_1426a9840::Entitlement(value);
}
}   // namespace f4m_1426a1d30

// @f4 0x1426a1d60
namespace f4m_1426a1d60 {
// Move-constructs an entry in place (placement new) and returns it.
// src: reasoned names (ConstructEntry_1426a1d60, Entry_1426a1d60, Moved_1426a1d60); the string move constructors are from the shared map.
struct FixedString_1426a9130 { __int64 data[0x68 / 8]; FixedString_1426a9130(FixedString_1426a9130&& other); ~FixedString_1426a9130(); };
struct FixedString_1426a8e00 { __int64 text; FixedString_1426a8e00(FixedString_1426a8e00&& other); ~FixedString_1426a8e00(); };
// A string type that moves through its base's move constructor.
template <class Base> struct Moved_1426a1d60 : Base {
  Moved_1426a1d60(Moved_1426a1d60&& other) : Base(static_cast<Base&&>(other)) {} };
template <class T> inline T&& move_1426a1d60(T& v) { return static_cast<T&&>(v); }
struct Entry_1426a1d60 {
  Moved_1426a1d60<FixedString_1426a9130> name;
  int value;
  Moved_1426a1d60<FixedString_1426a8e00> text;
  Entry_1426a1d60(Entry_1426a1d60&& other) : name(move_1426a1d60(other.name)), value(other.value), text(move_1426a1d60(other.text)) {}
};
Entry_1426a1d60* ConstructEntry_1426a1d60(void* where, Entry_1426a1d60& value)
{
  return ::new (where) Entry_1426a1d60(move_1426a1d60(value));
}
}   // namespace f4m_1426a1d60

// @f4 0x1426a1dc0
namespace f4m_1426a1dc0 {
namespace FUN_14268f600
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_14268f600::Entitlement* FUN_1426a1dc0(void* ptr, const FUN_14268f600::Entitlement& value)
{
    return ::new (ptr) FUN_14268f600::Entitlement(value);
}
}   // namespace f4m_1426a1dc0

// @f4 0x1426a1df0
namespace f4m_1426a1df0 {
// A bnet fixed-buffer string; its move constructor is FUN_1426a90a0.
struct FixedString_1426a1df0;

FixedString_1426a1df0* FUN_1426a90a0(FixedString_1426a1df0* a_this, FixedString_1426a1df0& a_source);

struct FixedString_1426a1df0 {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString_1426a1df0(FixedString_1426a1df0&& a_source) { FUN_1426a90a0(this, a_source); }
};

// Move-constructs a string into the memory at a_memory; returns it, or null when a_memory is null.
FixedString_1426a1df0* FUN_1426a1df0(void* a_memory, FixedString_1426a1df0&& a_source)
{
    return new (a_memory) FixedString_1426a1df0(static_cast<FixedString_1426a1df0&&>(a_source));
}
}   // namespace f4m_1426a1df0

// @f4 0x1426a1e30
namespace f4m_1426a1e30 {
namespace FUN_1426a9a50
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_1426a9a50::Entitlement* FUN_1426a1e30(void* ptr, const FUN_1426a9a50::Entitlement& value)
{
    return ::new (ptr) FUN_1426a9a50::Entitlement(value);
}
}   // namespace f4m_1426a1e30

// @f4 0x1426a1e60
namespace f4m_1426a1e60 {
namespace FUN_1426a9c30
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_1426a9c30::Entitlement* FUN_1426a1e60(void* ptr, const FUN_1426a9c30::Entitlement& value)
{
    return ::new (ptr) FUN_1426a9c30::Entitlement(value);
}
}   // namespace f4m_1426a1e60

// @f4 0x1426a1e90
namespace f4m_1426a1e90 {
namespace FUN_1426aa010
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_1426aa010::Entitlement* FUN_1426a1e90(void* ptr, const FUN_1426aa010::Entitlement& value)
{
    return ::new (ptr) FUN_1426aa010::Entitlement(value);
}
}   // namespace f4m_1426a1e90

// @f4 0x1426a1ec0
namespace f4m_1426a1ec0 {
namespace FUN_1426aa150
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_1426aa150::Entitlement* FUN_1426a1ec0(void* ptr, const FUN_1426aa150::Entitlement& value)
{
    return ::new (ptr) FUN_1426aa150::Entitlement(value);
}
}   // namespace f4m_1426a1ec0

// @f4 0x1426a1ef0
namespace f4m_1426a1ef0 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426a1ef0

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_142594590(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_1426a1ef0(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = FUN_14259b7f0(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                FUN_142594590(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_142594590(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_142594590(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_142594590(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_1426a1ef0
