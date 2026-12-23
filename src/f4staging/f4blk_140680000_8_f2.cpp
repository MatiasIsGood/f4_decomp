// src/f4staging/f4blk_140680000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <new>

// @f4 0x1406882d0
namespace f4m_1406882d0 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char *);
}

// std::vector<float> stand-in: _Vector_val holds the pointers, the vector adds the growth members.
struct FloatVectorVal : std::_Container_base0 {
    float *_Myfirst, *_Mylast, *_Myend;
};

struct FloatVector : FloatVectorVal {
    void FUN_140694cf0(size_t newSize);  // resize
    void FUN_1406946f0(size_t count);    // _Reallocate

    size_t size() const { return _Mylast - _Myfirst; }
    size_t capacity() const { return _Myend - _Myfirst; }
    size_t max_size() const { return size_t(-1) / sizeof(float); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }

    void clear() {
        _Orphan_all();
        _Mylast = _Myfirst;
    }
    size_t _Grow_to(size_t count) const {
        size_t newCapacity = capacity();
        newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
        if (newCapacity < count)
            newCapacity = count;
        return newCapacity;
    }
    void _Reserve(size_t count) {
        if (_Unused_capacity() < count) {
            if (max_size() - size() < count)
                std::_Xlength_error("vector<T> too long");
            FUN_1406946f0(_Grow_to(size() + count));
        }
    }
    void push_back(float &&value) {
        if (&value < _Mylast && _Myfirst <= &value) {
            size_t index = &value - _Myfirst;
            if (_Mylast == _Myend)
                _Reserve(1);
            new (_Mylast) float(_Myfirst[index]);
            ++_Mylast;
        } else {
            if (_Mylast == _Myend)
                _Reserve(1);
            new (_Mylast) float(value);
            ++_Mylast;
        }
    }
};

template <class T>
class FR2MatrixVTC {
public:
    float lengthSqr() const;
    void resize(int r, int c) {
        rows = r;
        cols = c;
        data.FUN_140694cf0(r * c);
    }
    FR2MatrixVTC &operator=(const FR2MatrixVTC &source) {
        if (this != &source) {
            unsigned newRows = source.rows;
            rows = newRows;
            unsigned newCols = source.cols;
            cols = newCols;
            data.FUN_140694cf0(newCols * newRows);
            memcpy(data._Myfirst, source.data._Myfirst, sizeof(T) * (cols * rows));
        }
        return *this;
    }
    FloatVector data;
    unsigned rows;
    unsigned cols;
};

namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x1406882d0
void MergeFaceGenCoord(const FR2MatrixVTC<float> (&arCopyFromCoord1)[2][2], const FR2MatrixVTC<float> (&arCopyFromCoord2)[2][2], FR2MatrixVTC<float> (&arCopyToCoord)[2][2], bool abNoTextureMerge, float afClampVal)
{
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            const FR2MatrixVTC<float>& a = arCopyFromCoord1[i][j];
            unsigned rows = a.rows;
            unsigned cols = a.cols;
            if (rows == 0)
                cols = 0;
            else if (cols == 0)
                rows = 0;
            FR2MatrixVTC<float>& to = arCopyToCoord[i][j];
            to.resize(rows, cols);
            if (rows == 0 || cols == 0)
                continue;
            if (i == 1 && abNoTextureMerge) {
                to = a;
                if (afClampVal > 0.0f) {
                    float length = sqrtf(arCopyToCoord[i][j].lengthSqr() / (float)rows);
                    if (length > afClampVal) {
                        for (float *p = to.data._Myfirst, *last = to.data._Mylast; p != last; ++p)
                            *p = (afClampVal / length) * *p;
                    }
                }
            } else {
                to.data.clear();
                for (unsigned k = 0; k < rows * cols; ++k)
                    to.data.push_back(a.data._Myfirst[k] + arCopyFromCoord2[i][j].data._Myfirst[k]);
                if (afClampVal > 0.0f) {
                    float length = sqrtf(arCopyToCoord[i][j].lengthSqr() / (float)rows);
                    if (length > afClampVal) {
                        for (float *p = arCopyToCoord[i][j].data._Myfirst, *last = arCopyToCoord[i][j].data._Mylast; p != last; ++p)
                            *p = (afClampVal / length) * *p;
                    }
                }
            }
        }
    }
}
}
}   // namespace f4m_1406882d0
