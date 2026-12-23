// src/f4staging/f4blk_1426a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <stdint.h>

// @f4 0x1426af8c0
namespace f4m_1426af8c0 {
struct JsonObject;
struct EscapedStringView {
    const char *data;
    size_t size;
    EscapedStringView() : data(0), size(0) {}
};
template<unsigned N> struct UploadString {
    char *begin, *end, *heapEnd;
    size_t capacity;
    char local[N];
};
struct Upload {
    unsigned status;
    UploadString<40> startTime;
    unsigned __int64 size, bytesUploaded;
    UploadString<72> checksum;
    UploadString<256> filename;
    unsigned __int64 uploadId, numberOfParts, partSize;
    UploadString<16> contentId;
};
struct UploadError {
    size_t capacity, length;
    char text[1];
    void assign(const char *message);
};

extern int FUN_1426a0030(const JsonObject *, const char *, EscapedStringView *);
extern size_t FUN_14259b740(const char *);
extern int FUN_14259b790(const char *, const char *, size_t);
extern void FUN_1425fc510(UploadError *, const char *, size_t);
extern int FUN_14269f8a0(const JsonObject *, const char *, unsigned *);
extern int FUN_14269ff50(const JsonObject *, const char *, unsigned __int64 *);
extern int FUN_1426a0070(const JsonObject *, const char *, unsigned __int64 *);
extern void FUN_1426a1070(const EscapedStringView *, UploadString<40> *);
extern void FUN_1426a11d0(const EscapedStringView *, UploadString<72> *);
extern void FUN_1426a0e60(const EscapedStringView *, UploadString<256> *);
extern void FUN_14262b5d0(const EscapedStringView *, UploadString<16> *);
extern const char DAT_14306e1b8[], DAT_14306e208[], DAT_14306e260[],
    DAT_14306e2a8[], DAT_14306e2e8[], DAT_14306e328[], DAT_14306e370[];

inline void UploadError::assign(const char *message) {
    length = 0;
    text[0] = 0;
    FUN_1425fc510(this, message, FUN_14259b740(message));
}

void FUN_1426af8c0(const JsonObject *object, Upload *upload,
                   unsigned __int64 *result, UploadError *error) {
    *result = 0x2000000000005ULL;
    EscapedStringView type;
    if (FUN_1426a0030(object, "type", &type))
        return error->assign(DAT_14306e1b8);
    bool multipart = type.size == FUN_14259b740("multipart") &&
                     FUN_14259b790(type.data, "multipart", type.size) == 0;
    unsigned status;
    if (FUN_14269f8a0(object, "status", &status))
        return error->assign(DAT_14306e208);
    upload->status = status;
    EscapedStringView start;
    if (FUN_1426a0030(object, "start_dt_tm", &start))
        return error->assign(DAT_14306e260);
    FUN_1426a1070(&start, &upload->startTime);
    unsigned __int64 size;
    if (FUN_14269ff50(object, "size", &size))
        return error->assign(DAT_14306e2a8);
    upload->size = size;
    EscapedStringView checksum;
    FUN_1426a0030(object, "checksum", &checksum);
    FUN_1426a11d0(&checksum, &upload->checksum);
    EscapedStringView filename;
    if (FUN_1426a0030(object, "filename", &filename))
        return error->assign(DAT_14306e2e8);
    FUN_1426a0e60(&filename, &upload->filename);
    if (FUN_1426a0070(object, "upload_id", &upload->uploadId))
        return error->assign(DAT_14306e328);
    EscapedStringView content;
    if (FUN_1426a0030(object, "content_id", &content))
        return error->assign(DAT_14306e370);
    FUN_14262b5d0(&content, &upload->contentId);
    if (multipart) {
        unsigned __int64 bytesUploaded;
        FUN_1426a0070(object, "bytes_uploaded", &bytesUploaded);
        upload->bytesUploaded = bytesUploaded;
        unsigned __int64 numberOfParts;
        FUN_14269ff50(object, "number_of_parts", &numberOfParts);
        upload->numberOfParts = numberOfParts;
    }
    *result = 0;
}
}   // namespace f4m_1426af8c0

// @f4 0x1426afbe0
namespace f4m_1426afbe0 {
extern "C" void FUN_142626b60(void* self, size_t count);
extern "C" void FUN_142626cf0(void* self, size_t count);
extern "C" const char DAT_142c67f50[];
extern "C" void (*DAT_142c17850)(const char*);

// A vector that keeps up to ten elements inside the object.
struct SmallVector : std::vector<void*>
{
    size_t inlineSize;        // 0x18
    void* inlineData[10];     // 0x20

    __forceinline void MoveInlineToHeap(size_t count)
    {
        if ((size_t)(this->_Myend - this->_Myfirst) < count)
        {
            if (count > this->max_size())
            {
                std::_Xlength_error(DAT_142c67f50);
            }
            else
            {
                FUN_142626b60(this, count);
            }
        }

        for (size_t i = 0; i < inlineSize; ++i)
        {
            void** source = &inlineData[i];
            void** end = this->_Mylast;
            if (source < end && !(this->_Myfirst > source))
            {
                size_t index = source - this->_Myfirst;
                if (end == this->_Myend)
                    FUN_142626cf0(this, 1);
                void** dest = this->_Mylast;
                if (dest != 0)
                    *dest = this->_Myfirst[index];
            }
            else
            {
                if (end == this->_Myend)
                    FUN_142626cf0(this, 1);
                void** dest = this->_Mylast;
                if (dest != 0)
                    *dest = *source;
            }
            ++this->_Mylast;
        }
    }
};

// Moves the inline elements into the heap block.
extern "C" void FUN_1426afbe0(SmallVector* self, size_t count)
{
    self->MoveInlineToHeap(count);
}
}   // namespace f4m_1426afbe0

// @f4 0x1426afcd0
namespace f4m_1426afcd0 {
struct _1426afcd0_Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_142626b60(_1426afcd0_Holder* self, size_t n);
extern "C" void __fastcall FUN_142626cf0(_1426afcd0_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1426afcd0_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142626b60(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_142626cf0(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_142626cf0(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_1426afcd0

// @f4 0x1426afdc0
namespace f4m_1426afdc0 {
struct _1426afdc0_Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_142626b60(_1426afdc0_Holder* self, size_t n);
extern "C" void __fastcall FUN_142626cf0(_1426afdc0_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1426afdc0_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142626b60(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_142626cf0(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_142626cf0(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_1426afdc0

// @f4 0x1426afeb0
namespace f4m_1426afeb0 {
struct _1426afeb0_Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_142626b60(_1426afeb0_Holder* self, size_t n);
extern "C" void __fastcall FUN_142626cf0(_1426afeb0_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1426afeb0_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142626b60(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_142626cf0(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_142626cf0(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_1426afeb0

// @f4 0x1426affa0
namespace f4m_1426affa0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*DAT_1465a34c0)(void* ptr);


struct Elem_1426affa0 {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x88];
};

struct DynArray_1426affa0;
extern void FUN_142636650(DynArray_1426affa0* self, size_t count);
extern void FUN_142636ab0(DynArray_1426affa0* self, const Elem_1426affa0& val);

struct DynArray_1426affa0 {
    Elem_1426affa0* m_first;
    Elem_1426affa0* m_last;
    Elem_1426affa0* m_end;
    size_t m_inlineSize;
    Elem_1426affa0 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426affa0::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x199999999999999ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142636650(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_142636ab0(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            DAT_1465a34c0(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace f4m_1426affa0
