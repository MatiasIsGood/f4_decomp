// src/f4staging/f4blk_141fc0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "havok_base.h"

// @f4 0x141fc7090
namespace f4m_141fc7090 {
void FUN_141fc0a70(unsigned __int64, unsigned __int64, float);

unsigned __int64 FUN_141fc7090(unsigned __int64 auiArg0, float afArg1, unsigned __int64 auiArg2)
{
	FUN_141fc0a70(auiArg2, auiArg0, afArg1);
	return auiArg0;
}
}   // namespace f4m_141fc7090

// @f4 0x141fc70c0
namespace f4m_141fc70c0 {
void FUN_141fc0ad0(unsigned __int64, unsigned __int64, float);

unsigned __int64 FUN_141fc70c0(unsigned __int64 auiArg0, float afArg1, unsigned __int64 auiArg2)
{
	FUN_141fc0ad0(auiArg2, auiArg0, afArg1);
	return auiArg0;
}
}   // namespace f4m_141fc70c0

// @f4 0x141fc7110
namespace f4m_141fc7110 {
typedef __m128 Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void* AllocateBufferWithSize(int& bytes);
    Element* FUN_141fc7110(int& count);
};

// src: New Vegas Havok buffer allocation reference.
Element* Allocator::FUN_141fc7110(int& count)
{
    const int stride = sizeof(Element);
    int bytes = count * stride;
    void* buffer = AllocateBufferWithSize(bytes);
    count = bytes / stride;
    return static_cast<Element*>(buffer);
}
}   // namespace f4m_141fc7110

// @f4 0x141fc71c0
namespace f4m_141fc71c0 {
// The heap every buffer's block comes from.
class Allocator;

extern Allocator DAT_14382a4d0;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap_141fc71c0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray_141fc71c0 {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap_141fc71c0& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray_141fc71c0* FUN_141fc71c0(ItemArray_141fc71c0* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray_141fc71c0::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray_141fc71c0::Allocate(*reinterpret_cast<BufferHeap_141fc71c0*>(&DAT_14382a4d0), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray_141fc71c0::kNotOwned);
    return array;
}
}   // namespace f4m_141fc71c0

// @f4 0x141fc7330
namespace f4m_141fc7330 {
// Names and layouts of the Havok container types.  // src: PDB 1.10.155

class hkBool
{
public:
	unsigned char m_bool;
};

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* ptr, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* ptr, int numBytes);
	virtual void* bufRealloc(void* ptr, int oldNumBytes, int& reqNumBytesInOut);
	virtual void getMemoryStatistics(void* usage);
	virtual int getAllocatedSize(const void* obj, int numBytes);

	// Allocates room for reqNumInOut objects of the given type; the allocator
	// may round the byte count up, and the number of objects that fit becomes
	// the new value of reqNumInOut.
	template <typename TYPE>
	TYPE* _bufAlloc(int& reqNumInOut)
	{
		const int SIZE_ELEM = sizeof(TYPE);
		int elemCount = reqNumInOut * SIZE_ELEM;
		void* buffer = bufAlloc(elemCount);
		reqNumInOut = elemCount / SIZE_ELEM;
		return static_cast<TYPE*>(buffer);
	}
};

// hkContainerHeapAllocator::s_alloc, the heap allocator every hkArray of this
// kind allocates from; its first quad word is the allocator vtable.
extern hkMemoryAllocator DAT_14382a4d0;

class hkArray
{
public:
	enum { DONT_DEALLOCATE_FLAG = (int)0x80000000 };

	hkBool* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// hkArray<hkBool, hkContainerHeapAllocator>::hkArray  // src: PDB 1.10.155
//
// Builds an array of n elements, each initialized from the value the caller
// supplies, out of the heap allocator; the allocator may hand back fewer
// elements than asked for, and that number becomes the capacity.
hkArray* FUN_141fc7330(hkArray* array, int n, const hkBool* value)
{
	array->m_data = NULL;
	array->m_size = 0;
	array->m_capacityAndFlags = hkArray::DONT_DEALLOCATE_FLAG;

	hkMemoryAllocator& allocator = DAT_14382a4d0;
	const int size = n;
	hkBool* data = n ? allocator._bufAlloc<hkBool>(n) : NULL;
	array->m_data = data;
	array->m_size = size;
	array->m_capacityAndFlags = n ? n : hkArray::DONT_DEALLOCATE_FLAG;

	for (int i = 0; i < size; ++i)
	{
		data[i] = *value;
	}
	return array;
}
}   // namespace f4m_141fc7330

// @f4 0x141fc73f0
namespace f4m_141fc73f0 {
// The outcome of a library operation.  src: Havok SDK naming
struct hkResult {
    hkResult() {}

    int m_enum;
};

// The allocator the arrays use.
extern void* DAT_14382a4d0;

// Makes room for at least numElem elements of sizeElem bytes in the given array.
hkResult FUN_1414d7140(void* allocator, void* array, int numElem, int sizeElem);

// A growable array of floats.  src: Havok SDK naming (hkArray)
class FloatArray {
public:
    FloatArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }

    void reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            int capacity2 = 2 * capacity;
            int newSize = (n < capacity2) ? capacity2 : n;
            FUN_1414d7140(&DAT_14382a4d0, this, newSize, sizeof(float));
        }
    }

    void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }

    float& operator[](int i) { return m_data[i]; }
    const float& operator[](int i) const { return m_data[i]; }

    float* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// A matrix of floats with any number of rows and columns.
class FloatMatrix {
public:
    FloatMatrix(const FloatMatrix& other);

    int FUN_141fc7fa0();

    FloatArray m_elements;
    int m_rows;
    int m_columns;
};

FloatMatrix::FloatMatrix(const FloatMatrix& other) : m_rows(other.m_rows), m_columns(other.m_columns)
{
    m_elements.setSize(FUN_141fc7fa0());
    for (int i = 0; i < m_rows * m_columns; ++i) {
        m_elements[i] = other.m_elements[i];
    }
}
}   // namespace f4m_141fc73f0

// @f4 0x141fc74b0
namespace f4m_141fc74b0 {
// A width x height grid of 4-byte values stored in a Havok array: the constructor sizes the array to
// width * height (reserving through hkArrayUtil::_reserve with the container allocator). Real class name unknown.
// src: Havok (hkArray<T, hkContainerHeapAllocator>).

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArray<T>)
template <class T>
class hkArray141fc74b0
{
public:
    hkArray141fc74b0() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void setSize(int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            FUN_1414d7140(DAT_14382a4d0, this, newCapacity, sizeof(T));
        }
        m_size = n;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

class Grid141fc74b0
{
public:
    Grid141fc74b0(int width, int height);

    hkArray141fc74b0<float> m_values;   // 00
    int m_width;                        // 10
    int m_height;                       // 14
};

Grid141fc74b0::Grid141fc74b0(int width, int height) : m_width(width), m_height(height)
{
    m_values.setSize(width * height);
}
}   // namespace f4m_141fc74b0

// @f4 0x141fc7530
namespace f4m_141fc7530 {
// hkaMatrix<float>::hkaMatrix(int m, int n, float val)
// src: PC_PDB_2019 0x141fc7530 (Havok/Animation/Internal/Compression/Spline/hkaNURBS.cpp); hkArray as in the Havok SDK.

class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000, CAPACITY_MASK = 0x3fffffff };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n)
        {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            FUN_1414d7140(alloc, this, newCapacity, sizeof(T));
        }
        m_size = n;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int n) { this->_setSize(Allocator::get(), n); }
};

// src: PC_PDB_2019 (hkaMatrix<T>)
template <class T>
class hkaMatrix
{
public:
    hkaMatrix(int m, int n, T val);

    hkArray<T, hkContainerHeapAllocator> m_data;   // 00
    int m_m;                                       // 10
    int m_n;                                       // 14
};

// src: PC_PDB_2019 0x141fc7530
template <class T>
hkaMatrix<T>::hkaMatrix(int m, int n, T val) : m_m(m), m_n(n)
{
    int size = m * n;
    m_data.setSize(size);
    for (int i = 0; i < size; ++i)
        m_data[i] = val;
}

template hkaMatrix<float>::hkaMatrix(int m, int n, float val);
}   // namespace f4m_141fc7530

// @f4 0x141fc7610
namespace f4m_141fc7610 {
enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct hkArrayVoid_141fc7610
{
    hkArrayVoid_141fc7610() throw() : data(0), size(0), capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void* data;
    int size;
    int capacityAndFlags;
};

struct Holder_141fc7610
{
    Holder_141fc7610(int a, int b) throw();
    hkArrayVoid_141fc7610 arr0;
    hkArrayVoid_141fc7610 arr1;
    hkArrayVoid_141fc7610 arr2;
    int x;
    int y;
};

Holder_141fc7610::Holder_141fc7610(int a, int b) throw() : x(a), y(b) {}
}   // namespace f4m_141fc7610

// @f4 0x141fc7650
namespace f4m_141fc7650 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141fc7650(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141fc7650

// @f4 0x141fc76c0
namespace f4m_141fc76c0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141fc76c0(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141fc76c0

// @f4 0x141fc7720
namespace f4m_141fc7720 {
// Reference: FNV hkpconvexpiecestreamdataclass.cpp and matched local task-0826 array helper. This target has three dword arrays and no base/vtable finalization.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,int);};extern Allocator DAT_14382a4d0;
template<class T>struct Array {T* data;int count,capacity;void Clear(Allocator& allocator){count=0;if((capacity&0x80000000)==0)allocator.ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
struct Object {Array<int> first,second,third;void FUN_141fc7720();};
void Object::FUN_141fc7720(){third.Clear(DAT_14382a4d0);second.Clear(DAT_14382a4d0);first.Clear(DAT_14382a4d0);}
}   // namespace f4m_141fc7720

// @f4 0x141fc7800
namespace f4m_141fc7800 {
struct FloatMatrix
{
    float* elements;
    int32_t size;
    uint32_t capacityAndFlags;
    int32_t rows;
    int32_t columns;

    int32_t FUN_141fc7a40() const;
    int32_t FUN_141fc83a0() const;
    void FUN_141fc7530(int32_t rowCount, int32_t columnCount, float fill);
    void FUN_141fc76c0();
};

struct MatrixSolver
{
    int32_t FUN_141fc7a50() const;
    void FUN_141fc7b40(FloatMatrix* solution, const FloatMatrix* values, FloatMatrix* scratch);
    FloatMatrix* FUN_141fc7800(FloatMatrix* solution, const FloatMatrix* values);
};

FloatMatrix* MatrixSolver::FUN_141fc7800(FloatMatrix* solution, const FloatMatrix* values)
{
    solution->FUN_141fc7530(values->FUN_141fc7a40(), values->FUN_141fc83a0(), 0.0f);

    FloatMatrix scratch;
    scratch.FUN_141fc7530(FUN_141fc7a50(), values->FUN_141fc83a0(), 0.0f);
    FUN_141fc7b40(solution, values, &scratch);
    scratch.FUN_141fc76c0();
    return solution;
}
}   // namespace f4m_141fc7800

// @f4 0x141fc78a0
namespace f4m_141fc78a0 {
void FUN_141fc73f0(void*, void*, void*);
void FUN_141fc7940(void*, void*);

void* FUN_141fc78a0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141fc73f0(apArg2, apArg1, apArg3);
    FUN_141fc7940(apArg2, apArg3);
    return apArg2;
}
}   // namespace f4m_141fc78a0

// @f4 0x141fc78e0
namespace f4m_141fc78e0 {
struct Object_141fc78e0
{
    uint32_t* FUN_141fc78e0(int32_t index) const;

    uint32_t* items; // 0x00
};

// The address of the item at the index.
uint32_t* Object_141fc78e0::FUN_141fc78e0(int32_t index) const
{
    return &items[index];
}
}   // namespace f4m_141fc78e0

// @f4 0x141fc78f0
namespace f4m_141fc78f0 {
struct Matrix_141fc78f0 {
    float* data;
    char unused8[0xC];
    int stride;
};

// Returns the address of element (row, column) of the matrix's float storage.
float* FUN_141fc78f0(const Matrix_141fc78f0* matrix, int row, int column)
{
    return matrix->data + (matrix->stride * row + column);
}
}   // namespace f4m_141fc78f0

// @f4 0x141fc7910
namespace f4m_141fc7910 {
// Returns float `index` of the array the object points to.
float FUN_141fc7910(float* const* array, int index)
{
    return (*array)[index];
}
}   // namespace f4m_141fc7910

// @f4 0x141fc7920
namespace f4m_141fc7920 {
struct Matrix_141fc7920 {
    float* data;
    char unused8[0xC];
    int stride;
};

// Returns element (row, column) of the matrix's float storage (64-bit index arithmetic).
float FUN_141fc7920(const Matrix_141fc7920* matrix, int row, int column)
{
    return matrix->data[static_cast<int64_t>(matrix->stride) * row + column];
}
}   // namespace f4m_141fc7920

// @f4 0x141fc7940
namespace f4m_141fc7940 {
struct FloatMatrix {
    FloatMatrix& FUN_141fc7940(FloatMatrix other);

    float* data;
    uint64_t unk08;
    int32_t rows;
    int32_t columns;
};

// Subtracts the other matrix element by element.
FloatMatrix& FloatMatrix::FUN_141fc7940(FloatMatrix other) {
    for (int32_t i = 0; i < rows * columns; ++i) {
        data[i] -= other.data[i];
    }
    return *this;
}
}   // namespace f4m_141fc7940

// @f4 0x141fc7990
namespace f4m_141fc7990 {
void FUN_141fc0830(void* object, float first, float second, float third, float fourth);

// Calls FUN_141fc0830 with all four values 0.
void FUN_141fc7990(void* object)
{
    FUN_141fc0830(object, 0.0f, 0.0f, 0.0f, 0.0f);
}
}   // namespace f4m_141fc7990

// @f4 0x141fc79b0
namespace f4m_141fc79b0 {
float* FUN_141fc78e0(void*, int);
float FUN_141fc7910(void*, int);
int FUN_141fc7fa0(void*);  // MultiplyDwordFieldsAt14And10 (src: f4decomp symbol map)

void FUN_141fc79b0(void* object, void* entry)
{
    int value;
    float* node;
    int count;
    float amount;

    value = FUN_141fc7fa0(object);
    count = 0;
    if (0 < value)
    {
        do
        {
            node = FUN_141fc78e0(object, count);
            amount = FUN_141fc7910(entry, count);
            count = count + 1;
            *node = -amount;
        } while (count < value);
    }
}
}   // namespace f4m_141fc79b0

// @f4 0x141fc7a40
namespace f4m_141fc7a40 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int FUN_141fc7a40(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace f4m_141fc7a40

// @f4 0x141fc7a50
namespace f4m_141fc7a50 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int FUN_141fc7a50(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_141fc7a50

// @f4 0x141fc7a60
namespace f4m_141fc7a60 {
uint32_t MultiplyDwordFieldsAt14And10(const uint32_t* fields);

template <typename T>
class hkaMatrix
{
public:
    T operator()(int index) const;

    hkArray<T, hkContainerHeapAllocator> m_data;
    int m_m;
    int m_n;
};

template <typename T>
class hkaCGSolver
{
    static T InnerProduct(const hkaMatrix<T>& a, const hkaMatrix<T>& b);
};

// src: PC_PDB_2019 0x141fc7a60
// Sums the element-wise products of two matrices of the same shape.
template <>
float hkaCGSolver<float>::InnerProduct(const hkaMatrix<float>& a, const hkaMatrix<float>& b)
{
    int count = (int)MultiplyDwordFieldsAt14And10((const uint32_t*)&a);
    float sum = 0.0f;
    for (int index = 0; index < count; ++index)
    {
        sum += a(index) * b(index);
    }
    return sum;
}
}   // namespace f4m_141fc7a60

// @f4 0x141fc7ae0
namespace f4m_141fc7ae0 {
struct SparseMatrix;
struct FloatMatrix;

void FUN_141fc7f10(FloatMatrix* matrix, const float& value);
void FUN_141fc7b40(const SparseMatrix* coefficients, FloatMatrix* result,
                  const FloatMatrix* input, FloatMatrix* intermediate);

void FUN_141fc7ae0(const SparseMatrix* coefficients, FloatMatrix* result,
                  const FloatMatrix* input, FloatMatrix* intermediate)
{
    {
        const float zero = 0.0f;
        FUN_141fc7f10(result, zero);
    }
    return FUN_141fc7b40(coefficients, result, input, intermediate);
}
}   // namespace f4m_141fc7ae0

// @f4 0x141fc7b40
namespace f4m_141fc7b40 {
struct hkaMatrix
{
};

struct SparseMatrix
{
    float* val;
    int m_valSize;
    uint8_t padc[0x4];
    int* row;
    int m_rowSize;
    uint8_t pad1c[0x4];
    int* col;

    void FUN_141fc7b40(hkaMatrix& b, const hkaMatrix& x, hkaMatrix& scratch) const;
};

float* FUN_141fc78f0(hkaMatrix*, int, int);
float FUN_141fc7920(const hkaMatrix*, int, int);
void FUN_141fc7f10(hkaMatrix*, const float&);
int FUN_141fc83a0(const hkaMatrix*);

void SparseMatrix::FUN_141fc7b40(hkaMatrix& b, const hkaMatrix& x, hkaMatrix& scratch) const
{
    FUN_141fc7f10(&scratch, 0.0f);
    int i = 0;
    int w = FUN_141fc83a0(&b);
    if (w > 0) {
        int n = m_valSize;
        do {
            int j = 0;
            if (n > 0) {
                do {
                    float* pb = FUN_141fc78f0(&scratch, row[j], i);
                    float xv = FUN_141fc7920(&x, col[j], i);
                    *pb += xv * val[j];
                    j++;
                    n = m_valSize;
                } while (j < n);
            }
            i++;
            w = FUN_141fc83a0(&b);
        } while (i < w);
    }
    i = 0;
    w = FUN_141fc83a0(&b);
    if (w > 0) {
        int n = m_valSize;
        do {
            int j = 0;
            if (n > 0) {
                do {
                    float* pb = FUN_141fc78f0(&b, col[j], i);
                    float* px = FUN_141fc78f0(&scratch, row[j], i);
                    *pb += val[j] * *px;
                    j++;
                    n = m_valSize;
                } while (j < n);
            }
            i++;
            w = FUN_141fc83a0(&b);
        } while (i < w);
    }
}
}   // namespace f4m_141fc7b40

// @f4 0x141fc7c90
namespace f4m_141fc7c90 {
unsigned int MultiplyDwordFieldsAt14And10(const unsigned int* fields);

float* FUN_141fc78e0(void* self, uint32_t index);

void FUN_141fc7c90(void* self)
{
    int count = (int)MultiplyDwordFieldsAt14And10((const unsigned int*)self);
    for (int i = 0; i < count; ++i)
    {
        float* src = FUN_141fc78e0(self, i);
        float* dst = FUN_141fc78e0(self, i);
        *dst = -*src;
    }
}
}   // namespace f4m_141fc7c90

// @f4 0x141fc7d10
namespace f4m_141fc7d10 {
struct FloatMatrix
{
    float* data;
    uint64_t unk08;
    int32_t rows;
    int32_t columns;

    int32_t FUN_141fc7fa0() const;
    float& FUN_141fc78e0(int32_t index);
    float FUN_141fc7910(int32_t index) const;

    void FUN_141fc7d10(const float& scale, const FloatMatrix& other);
};

// Adds other * scale to every element.
void FloatMatrix::FUN_141fc7d10(const float& scale, const FloatMatrix& other)
{
    int32_t count = FUN_141fc7fa0();
    for (int32_t i = 0; i < count; ++i)
    {
        float& element = FUN_141fc78e0(i);
        element += other.FUN_141fc7910(i) * scale;
    }
}
}   // namespace f4m_141fc7d10

// @f4 0x141fc7d90
namespace f4m_141fc7d90 {
__int64 FUN_141fc78e0(__int64, int);
float FUN_141fc7910(__int64, int);
int FUN_141fc7fa0(__int64);
static __forceinline void Help_1(float& v1063, float& v1062, __int64& v1012, float& v1071, __int64& v1061, unsigned int& v1060, unsigned int& v1027, float& v1077)
{
    v1063 = (float)(v1062 * (float)*(float*)((char*)(v1012)));
    v1071 = (float)FUN_141fc7910((__int64)(v1061), (int)((int)(v1060)));
    v1027 = (unsigned int)(v1027 + (unsigned int)1);
    v1077 = (float)(v1063 + v1071);
}

void FUN_141fc7d90(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    unsigned int v1018;
    unsigned int v1027;
    unsigned int v1028;
    unsigned int v1029;
    __int64 v1030;
    __int64 v1035;
    unsigned int v1044;
    __int64 v1045;
    __int64 v1046;
    float v1054;
    unsigned int v1060;
    __int64 v1061;
    float v1062;
    float v1063;
    float v1071;
    float v1077;
    v1009 = (__int64)((__int64)(a0));
    v1010 = (__int64)((__int64)(a1));
    v1011 = (__int64)((__int64)(a3));
    v1012 = (__int64)((__int64)(a2));
    v1018 = (int)FUN_141fc7fa0((__int64)(v1010));
    v1013 = (__int64)((__int64)(a1));
    
    v1027 = (unsigned int)((unsigned int)0);
    v1028 = (unsigned int)(v1018);
    if ((int)(v1018) > (int)0) {
        do {
            v1029 = (unsigned int)(v1027);
            v1030 = (__int64)(v1009);
            v1035 = (__int64)FUN_141fc78e0((__int64)(v1030), (int)((int)(v1029)));
            v1044 = (unsigned int)(v1027);
            v1045 = (__int64)(v1011);
            v1046 = (__int64)(v1035);
            v1054 = (float)FUN_141fc7910((__int64)(v1045), (int)((int)(v1044)));
            v1060 = (unsigned int)(v1027);
            v1061 = (__int64)(v1013);
            v1062 = (float)(v1054);
            Help_1(v1063, v1062, v1012, v1071, v1061, v1060, v1027, v1077);
            *(float*)((char*)(v1046)) = (float)(v1077);
        } while ((int)(v1027) < (int)(v1028));
    }
    return;
}
}   // namespace f4m_141fc7d90

// @f4 0x141fc7f10
namespace f4m_141fc7f10 {
// Fixed-size float matrix in the NURBS solver; every element is set to one value.
// src: PDB 1.10.155
template <typename T>
class hkaMatrix
{
public:
    T* m_data;  // 0x00 elements
    int m_size; // 0x08
    int m_capacity; // 0x0c
    int m_n;    // 0x10
    int m_m;    // 0x14

    void SetAll(const T* v); // src: PDB 1.10.155
};

// hkaMatrix<float>::SetAll  // src: PDB 1.10.155
template <>
void hkaMatrix<float>::SetAll(const float* v)
{
    int count = this->m_m * this->m_n;
    for (__int64 i = 0; i < count; i++)
        this->m_data[i] = *v;
}

template class hkaMatrix<float>;
}   // namespace f4m_141fc7f10

// @f4 0x141fc7fa0
namespace f4m_141fc7fa0 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t MultiplyDwordFieldsAt14And10(const uint32_t* fields) {
    return fields[5] * fields[4];
}
}   // namespace f4m_141fc7fa0

// @f4 0x141fc7fb0
namespace f4m_141fc7fb0 {
// src: PC_PDB_2019 0x141fc7fb0
// src: fnv_decomp (src/gamebryo2.2/corelibs/niconsolerenderer/nid3dshaderprogramcreatorhlsl.cpp, SolveMatrixColumns; names and structure only)
// ref: Ghidra decompile of the Havok 2014 prebuilt hkaNURBS (release)


template <typename T>
class hkaMatrix
{
public:
    hkaMatrix(int m, int n) throw();
    ~hkaMatrix() throw();
    T& operator()(int i, int j) throw();
    T operator()(int i, int j) const throw();
    T& operator()(int i) throw();
    int FUN_141fc7a40() const throw();
    int Width() const throw();

    char m_data[16];
    int m_m;
    int m_n;
};

template <typename T>
class hkaSparseLSQMatrix
{
public:
    char val[16];
    char row[16];
    char col[16];
    int m_m;
    int m_n;
};

template <typename T>
class hkaCGSolver
{
public:
    static hkBool Solve(const hkaSparseLSQMatrix<T>& A, hkaMatrix<T>& X, const hkaMatrix<T>& B, int maxiter, T tol) throw();

private:
    static hkBool SolveOneColumn(const hkaSparseLSQMatrix<T>& A, hkaMatrix<T>& x, const hkaMatrix<T>& b, int maxiter, T tol) throw();
};

template <>
hkBool hkaCGSolver<float>::Solve(const hkaSparseLSQMatrix<float>& A, hkaMatrix<float>& X, const hkaMatrix<float>& B, int maxiter, float tol)
{
    hkaMatrix<float> x(X.FUN_141fc7a40(), 1);
    hkaMatrix<float> b(B.FUN_141fc7a40(), 1);
    for (int col = 0; col < X.Width(); col++)
    {
        int row;
        for (row = 0; row < X.FUN_141fc7a40(); row++)
        {
            x(row) = X(row, col);
            float fValue = B(row, col);
            b(row) = fValue;
        }
        if (!SolveOneColumn(A, x, b, maxiter, tol))
            return hkBool(false);
        for (row = 0; row < X.FUN_141fc7a40(); row++)
            X(row, col) = x(row);
    }
    return hkBool(true);
}
}   // namespace f4m_141fc7fb0
