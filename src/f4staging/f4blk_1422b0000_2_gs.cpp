// src/f4staging/f4blk_1422b0000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422b23a0
namespace f4m_1422b23a0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID, class SizePolicy>
struct ArrayDH {
    T* Data;
    size_t Size;
    size_t Capacity;
    void* pHeap;

    T& operator[](size_t i) { return Data[i]; }
};

namespace GFx {
namespace AS3 {

template <class T>
struct VectorBase {
    struct CompareValuePtr {
        uint64_t unk00;
        uint64_t unk08;
        bool operator()(const T* a, const T* b) const;
    };
};

}  // namespace AS3
}  // namespace GFx

namespace Alg {

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x1422b23a0
bool QuickSortSlicedSafe_1422b23a0(
    ArrayDH<const long*, 2, ArrayDefaultPolicy>& arr,
    size_t start,
    size_t end,
    GFx::AS3::VectorBase<long>::CompareValuePtr less) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return true;
    }

    intptr_t stack[80];
    intptr_t* top = stack;
    intptr_t base = static_cast<intptr_t>(start);
    intptr_t limit = static_cast<intptr_t>(end);

    for (;;) {
        intptr_t len = limit - base;
        intptr_t i;
        intptr_t j;
        intptr_t pivot;

        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i])) {
                Swap(arr[j], arr[i]);
            }
            if (less(arr[base], arr[i])) {
                Swap(arr[base], arr[i]);
            }
            if (less(arr[j], arr[base])) {
                Swap(arr[j], arr[base]);
            }

            for (;;) {
                do {
                    i++;
                    if (i >= limit) {
                        return false;
                    }
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                    if (j < 0) {
                        return false;
                    }
                } while (less(arr[base], arr[j]));

                if (i > j) {
                    break;
                }

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) {
                        break;
                    }
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
    return true;
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace f4m_1422b23a0

// @f4 0x1422b2660
namespace f4m_1422b2660 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID, class SizePolicy>
struct ArrayDH {
    T* Data;
    size_t Size;
    size_t Capacity;
    void* pHeap;

    T& operator[](size_t i) { return Data[i]; }
};

namespace GFx {
namespace AS3 {

template <class T>
struct VectorBase {
    struct CompareValuePtr {
        uint64_t unk00;
        uint64_t unk08;
        bool operator()(const T* a, const T* b) const;
    };
};

}  // namespace AS3
}  // namespace GFx

namespace Alg {

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x1422b2660
bool QuickSortSlicedSafe_1422b2660(
    ArrayDH<const unsigned long*, 2, ArrayDefaultPolicy>& arr,
    size_t start,
    size_t end,
    GFx::AS3::VectorBase<unsigned long>::CompareValuePtr less) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return true;
    }

    intptr_t stack[80];
    intptr_t* top = stack;
    intptr_t base = static_cast<intptr_t>(start);
    intptr_t limit = static_cast<intptr_t>(end);

    for (;;) {
        intptr_t len = limit - base;
        intptr_t i;
        intptr_t j;
        intptr_t pivot;

        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i])) {
                Swap(arr[j], arr[i]);
            }
            if (less(arr[base], arr[i])) {
                Swap(arr[base], arr[i]);
            }
            if (less(arr[j], arr[base])) {
                Swap(arr[j], arr[base]);
            }

            for (;;) {
                do {
                    i++;
                    if (i >= limit) {
                        return false;
                    }
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                    if (j < 0) {
                        return false;
                    }
                } while (less(arr[base], arr[j]));

                if (i > j) {
                    break;
                }

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) {
                        break;
                    }
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
    return true;
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace f4m_1422b2660

// @f4 0x1422b2920
namespace f4m_1422b2920 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID, class SizePolicy>
struct ArrayDH {
    T* Data;
    size_t Size;
    size_t Capacity;
    void* pHeap;

    T& operator[](size_t i) { return Data[i]; }
};

namespace GFx {
namespace AS3 {

template <class T>
struct VectorBase {
    struct CompareValuePtr {
        uint64_t unk00;
        uint64_t unk08;
        bool operator()(const T* a, const T* b) const;
    };
};

}  // namespace AS3
}  // namespace GFx

namespace Alg {

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x1422b2920
bool QuickSortSlicedSafe_1422b2920(
    ArrayDH<const double*, 2, ArrayDefaultPolicy>& arr,
    size_t start,
    size_t end,
    GFx::AS3::VectorBase<double>::CompareValuePtr less) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return true;
    }

    intptr_t stack[80];
    intptr_t* top = stack;
    intptr_t base = static_cast<intptr_t>(start);
    intptr_t limit = static_cast<intptr_t>(end);

    for (;;) {
        intptr_t len = limit - base;
        intptr_t i;
        intptr_t j;
        intptr_t pivot;

        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i])) {
                Swap(arr[j], arr[i]);
            }
            if (less(arr[base], arr[i])) {
                Swap(arr[base], arr[i]);
            }
            if (less(arr[j], arr[base])) {
                Swap(arr[j], arr[base]);
            }

            for (;;) {
                do {
                    i++;
                    if (i >= limit) {
                        return false;
                    }
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                    if (j < 0) {
                        return false;
                    }
                } while (less(arr[base], arr[j]));

                if (i > j) {
                    break;
                }

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) {
                        break;
                    }
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
    return true;
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace f4m_1422b2920

// @f4 0x1422b2be0
namespace f4m_1422b2be0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

namespace GFx { struct ASStringNode; }
template <class T> class Ptr { public: T* pObject; };

template <class T, int SID, class SizePolicy>
struct ArrayDH {
    T* Data;
    size_t Size;
    size_t Capacity;
    void* pHeap;

    T& operator[](size_t i) { return Data[i]; }
};

namespace GFx {
namespace AS3 {

template <class T>
struct VectorBase {
    struct CompareValuePtr {
        uint64_t unk00;
        uint64_t unk08;
        bool operator()(const T* a, const T* b) const;
    };
};

}  // namespace AS3
}  // namespace GFx

namespace Alg {

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x1422b2be0
bool QuickSortSlicedSafe_1422b2be0(
    ArrayDH<const Ptr<GFx::ASStringNode>*, 2, ArrayDefaultPolicy>& arr,
    size_t start,
    size_t end,
    GFx::AS3::VectorBase<Ptr<GFx::ASStringNode>>::CompareValuePtr less) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return true;
    }

    intptr_t stack[80];
    intptr_t* top = stack;
    intptr_t base = static_cast<intptr_t>(start);
    intptr_t limit = static_cast<intptr_t>(end);

    for (;;) {
        intptr_t len = limit - base;
        intptr_t i;
        intptr_t j;
        intptr_t pivot;

        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i])) {
                Swap(arr[j], arr[i]);
            }
            if (less(arr[base], arr[i])) {
                Swap(arr[base], arr[i]);
            }
            if (less(arr[j], arr[base])) {
                Swap(arr[j], arr[base]);
            }

            for (;;) {
                do {
                    i++;
                    if (i >= limit) {
                        return false;
                    }
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                    if (j < 0) {
                        return false;
                    }
                } while (less(arr[base], arr[j]));

                if (i > j) {
                    break;
                }

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) {
                        break;
                    }
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
    return true;
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace f4m_1422b2be0

// @f4 0x1422b2ea0
namespace f4m_1422b2ea0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID, class SizePolicy>
struct ArrayDH {
    T* Data;
    size_t Size;
    size_t Capacity;
    void* pHeap;

    T& operator[](size_t i) { return Data[i]; }
};

namespace GFx {
namespace AS3 {

class VM;
class Value;

namespace Impl {
int CompareFunct(VM& vm, const Value& funct, const Value& a, const Value& b);
}

template <class T>
struct VectorBase {
    struct CompareValuePtr {
        VM* Vm;
        const Value* Funct;
        bool operator()(const Value* a, const Value* b) const {
            return Impl::CompareFunct(*Vm, *Funct, *a, *b) < 0;
        }
    };
};

}  // namespace AS3
}  // namespace GFx

namespace Alg {

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x1422b2ea0
bool QuickSortSlicedSafe_1422b2ea0(
    ArrayDH<const GFx::AS3::Value*, 2, ArrayDefaultPolicy>& arr,
    size_t start,
    size_t end,
    GFx::AS3::VectorBase<GFx::AS3::Value>::CompareValuePtr less) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return true;
    }

    intptr_t stack[80];
    intptr_t* top = stack;
    intptr_t base = static_cast<intptr_t>(start);
    intptr_t limit = static_cast<intptr_t>(end);

    for (;;) {
        intptr_t len = limit - base;
        intptr_t i;
        intptr_t j;
        intptr_t pivot;

        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i])) {
                Swap(arr[j], arr[i]);
            }
            if (less(arr[base], arr[i])) {
                Swap(arr[base], arr[i]);
            }
            if (less(arr[j], arr[base])) {
                Swap(arr[j], arr[base]);
            }

            for (;;) {
                do {
                    i++;
                    if (i >= limit) {
                        return false;
                    }
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                    if (j < 0) {
                        return false;
                    }
                } while (less(arr[base], arr[j]));

                if (i > j) {
                    break;
                }

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) {
                        break;
                    }
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
    return true;
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace f4m_1422b2ea0
