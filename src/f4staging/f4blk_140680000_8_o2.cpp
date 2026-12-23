// src/f4staging/f4blk_140680000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <vector>
#include <stddef.h>
#include <new>

// @f4 0x140688050
namespace f4m_140688050 {
extern "C" void FUN_140694cf0(void* self, uint32_t count);
extern "C" void* FUN_142936d38(void* dest, int value, size_t size);

struct Cls_140688050 {
    void* unk00;
    uint8_t unk08[0x10];
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20[0x18];
    uint32_t unk38;
    uint32_t unk3c;
    void* unk40;
    uint8_t unk48[0x10];
    uint32_t unk58;
    uint32_t unk5c;
};

extern "C" void FUN_140688050(Cls_140688050* self)
{
    self->unk18 = 0x32;
    self->unk1c = 1;
    FUN_140694cf0(self, 0x32);
    Cls_140688050* p20 = reinterpret_cast<Cls_140688050*>(reinterpret_cast<uint8_t*>(self) + 0x20);
    p20->unk18 = 0x1e;
    p20->unk1c = 1;
    FUN_140694cf0(p20, 0x1e);
    self->unk58 = 0x32;
    self->unk5c = 1;
    FUN_140694cf0(&self->unk40, 0x32);
    uint32_t r8d = self->unk1c * self->unk18;
    FUN_142936d38(self->unk00, 0, static_cast<size_t>(r8d) << 2);
    uint32_t r8d2 = self->unk5c * self->unk58;
    FUN_142936d38(self->unk40, 0, static_cast<size_t>(r8d2) << 2);
}
}   // namespace f4m_140688050

// @f4 0x1406880f0
namespace f4m_1406880f0 {
// src: PC_PDB_2019 0x1406880f0
template <class T> class FR2MatrixVTC
{
public:
    T* m_pData;
    char pad08[0x10];
    unsigned int m_uiRows; // +0x18
    unsigned int m_uiCols; // +0x1c
    bool operator==(const FR2MatrixVTC& other) const
    {
        if (other.m_uiRows != m_uiRows || other.m_uiCols != m_uiCols)
            return false;
        if (!m_uiRows || !m_uiCols)
            return true;
        return memcmp(m_pData, other.m_pData, (unsigned __int64)m_uiCols * m_uiRows * sizeof(T)) == 0;
    }
};

namespace BSFaceGenUtils
{
    bool CoordsEqual(const FR2MatrixVTC<float> (*a)[2][2], const FR2MatrixVTC<float> (*b)[2][2]);
}

bool BSFaceGenUtils::CoordsEqual(const FR2MatrixVTC<float> (*a)[2][2], const FR2MatrixVTC<float> (*b)[2][2])
{
    bool bEqual = true;
    if (a != b)
    {
        for (int i = 0; bEqual && i < 2; i++)
        {
            for (int j = 0; bEqual && j < 2; j++)
                bEqual = (*a)[i][j] == (*b)[i][j];
        }
    }
    return bEqual;
}
}   // namespace f4m_1406880f0

// @f4 0x1406881b0
namespace f4m_1406881b0 {
template <class T> class FR2MatrixVTC {
public:
    unsigned int Rows() const { return nrows; }
    unsigned int Columns() const { return ncols; }

    void SetSize(int rows, int columns)
    {
        nrows = rows;
        ncols = columns;
        data.resize(rows * columns);
    }

    FR2MatrixVTC& operator=(const FR2MatrixVTC& other)
    {
        if (this != &other) {
            const unsigned int rows = other.nrows;
            nrows = rows;
            const unsigned int columns = other.ncols;
            ncols = columns;
            unsigned int count = columns;
            count *= rows;
            data.resize(count);
            const unsigned int destinationColumns = ncols;
            memcpy(data.data(), other.data.data(), static_cast<size_t>(destinationColumns * nrows) * sizeof(T));
        }
        return *this;
    }

private:
    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;
};

namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x1406881b0
void CopyFaceGenCoord(const FR2MatrixVTC<float> (&source)[2][2], FR2MatrixVTC<float> (&destination)[2][2],
                      bool sourceMode, bool destinationMode)
{
    for (int group = 0; group < 2; ++group) {
        for (int component = 0; component < 2; ++component) {
            const FR2MatrixVTC<float>& from = source[group][component];
            FR2MatrixVTC<float>& to = destination[group][component];
            if (from.Rows() && from.Columns()) {
                to.SetSize(static_cast<int>(from.Rows()), static_cast<int>(from.Columns()));
                if ((sourceMode && group == 0) || (destinationMode && group == 1) || sourceMode == destinationMode) {
                    to = from;
                }
            } else {
                to.SetSize(0, 0);
            }
        }
    }
}
}
}   // namespace f4m_1406881b0

// @f4 0x1406886e0
namespace f4m_1406886e0 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char *);
}

struct FloatVector : std::_Container_base0 {
    float *begin, *end, *limit;
    void FUN_140694cf0(size_t count);
    void FUN_1406946f0(size_t capacity);

    void clear() {
        _Orphan_all();
        end = begin;
    }
    size_t growthCapacity(size_t needed) const {
        size_t capacity = limit - begin;
        capacity = size_t(-1) / sizeof(float) - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
        if (capacity < needed)
            capacity = needed;
        return capacity;
    }
    void grow(size_t count) {
        if (size_t(limit - end) < count) {
            size_t size = end - begin;
            if (size_t(-1) / sizeof(float) - size < count)
                std::_Xlength_error("vector<T> too long");
            FUN_1406946f0(growthCapacity(size + count));
        }
    }
    bool contains(const float *element) const { return element < end && begin <= element; }
    void push_back(float &&value) {
        if (contains(&value)) {
            size_t index = &value - begin;
            if (end == limit)
                grow(1);
            new (end) float(begin[index]);
        } else {
            if (end == limit)
                grow(1);
            new (end) float(value);
        }
        ++end;
    }
};

struct FaceMatrix {
    FloatVector data;
    unsigned rows, cols;

    void resize(int r, int c) {
        rows = r;
        cols = c;
        data.FUN_140694cf0(r * c);
    }
    FaceMatrix &operator=(const FaceMatrix &source) {
        if (this != &source) {
            rows = source.rows;
            cols = source.cols;
            data.FUN_140694cf0(cols * rows);
            memcpy(data.begin, source.data.begin, sizeof(float) * (cols * rows));
        }
        return *this;
    }
};
struct FaceCoordinates {
    FaceMatrix matrices[2][2];
};

// src: REASONED from the adjacent facial matrix blend and the per-element subtraction.
void FUN_1406886e0(const FaceCoordinates &left, const FaceCoordinates &right,
                   FaceCoordinates &result, bool keepSecondGroup) {
    for (ptrdiff_t group = 0; group < 2; ++group) {
        for (ptrdiff_t part = 0; part < 2; ++part) {
            const FaceMatrix &a = left.matrices[group][part];
            FaceMatrix &out = result.matrices[group][part];
            int rows = a.rows, cols = a.cols;
            if (!rows)
                cols = 0;
            else if (!cols)
                rows = 0;
            out.resize(rows, cols);
            if (!rows || !cols)
                continue;
            if (group == 1 && keepSecondGroup) {
                result.matrices[1][part] = left.matrices[1][part];
            } else {
                out.data.clear();
                for (unsigned i = 0; i < unsigned(rows * cols); ++i)
                    out.data.push_back(right.matrices[group][part].data.begin[i] - a.data.begin[i]);
            }
        }
    }
}
}   // namespace f4m_1406886e0
