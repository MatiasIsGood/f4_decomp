// src/f4staging/f4blk_140680000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>

// @f4 0x140688a50
namespace f4m_140688a50 {

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern __declspec(thread) unsigned DAT_146a8c9c0;
void FUN_141b0f450(MemoryManager*, unsigned*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);
extern const char DAT_142cebc38[];
void FUN_1429367b0(const char*, int);

namespace std
{
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
} // namespace std
struct FloatVector : std::_Container_base0
{
    typedef const float* const_iterator;
    float* first;
    float* finish;
    float* limit;

    FloatVector() : first(0), finish(0), limit(0)
    {
    }
    ~FloatVector()
    {
        if (first)
        {
            _Orphan_all();
            float* storage = first;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            first = 0;
            finish = 0;
            limit = 0;
        }
    }
    const float* begin() const
    {
        return first;
    }
    const float* end() const
    {
        return finish;
    }
    size_t size() const
    {
        return finish - first;
    }
    float* data()
    {
        return first;
    }
    const float* data() const
    {
        return first;
    }
};
void FUN_140694cf0(FloatVector*, size_t);

struct FaceMemoryScope
{
    unsigned previous;
    FaceMemoryScope() : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = 77;
    }
    ~FaceMemoryScope()
    {
        DAT_146a8c9c0 = previous;
    }
};

struct FaceMatrix
{
    FloatVector data;
    unsigned rows, cols;

    FaceMatrix(unsigned r, unsigned c) : rows(r), cols(c)
    {
        FUN_140694cf0(&data, rows * cols);
    }
    // Q14: cols is zeroed first and both sizes are assigned in the body, kept for the bytes
    FaceMatrix(const FaceMatrix& other) : cols(0)
    {
        rows = other.rows;
        cols = other.cols;
        FaceMemoryScope scope;
        FUN_140694cf0(&data, rows * cols);
        if (data.size() && other.data.size())
            memcpy(data.data(), other.data.data(), sizeof(float) * (cols * rows));
    }

    FaceMatrix operator+(const FaceMatrix& rhs) const
    {
        const FaceMatrix& lhs = *this;
        if (lhs.rows != rhs.rows || lhs.cols != rhs.cols)
            FUN_1429367b0(DAT_142cebc38, 372);
        FaceMatrix sum(lhs.rows, lhs.cols);
        float* out = sum.data.data();
        const float* addend = rhs.data.data();
        for (FloatVector::const_iterator it = lhs.data.begin(); it != lhs.data.end(); ++it)
            *out++ = *it + *addend++;
        return sum;
    }
    FaceMatrix& operator=(const FaceMatrix& src)
    {
        if (this != &src)
        {
            rows = src.rows;
            cols = src.cols;
            FUN_140694cf0(&data, rows * cols);
            memcpy(data.data(), src.data.data(), sizeof(float) * (rows * cols));
        }
        return *this;
    }
    void SetSize(const FaceMatrix& source)
    {
        SetSize(source.rows, source.cols);
    }
    void SetSize(int r, int c)
    {
        rows = r;
        cols = c;
        FUN_140694cf0(&data, r * c);
    }
};
static_assert(sizeof(FloatVector) == 24 && sizeof(FaceMatrix) == 32, "matrix layout");
FaceMatrix operator*(float scale, const FaceMatrix& matrix)
{
    FaceMatrix result(matrix.rows, matrix.cols);
    const float* source = matrix.data.begin();
    float* dest = result.data.data();
    for (; source != matrix.data.end(); ++source)
        *dest++ = scale * *source;
    return result;
}
struct FaceCoordinates
{
    FaceMatrix matrices[2][2];
};
void FUN_140688a50(float weight, const FaceCoordinates& left, const FaceCoordinates& right,
                   FaceCoordinates& result, bool keepSecondGroup)
{
    for (ptrdiff_t group = 0; group < 2; ++group)
    {
        for (ptrdiff_t part = 0; part < 2; ++part)
        {
            if (!left.matrices[group][part].rows || !left.matrices[group][part].cols)
            {
                result.matrices[group][part].SetSize(0, 0);
                continue;
            }
            result.matrices[group][part].SetSize(left.matrices[group][part]);
            if (group == 1 && keepSecondGroup)
            {
                result.matrices[1][part] = left.matrices[1][part];
            }
            else
            {
                result.matrices[group][part] =
                    (1.0f - weight) * left.matrices[group][part] + weight * right.matrices[group][part];
            }
        }
    }
}
}   // namespace f4m_140688a50
