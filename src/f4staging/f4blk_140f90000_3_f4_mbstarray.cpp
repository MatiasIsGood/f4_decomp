// src/f4staging/f4blk_140f90000_3_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140f937c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f937c0 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString {
public:
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacityAndFlags;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool IsLocal() const { return (capacityAndFlags >> 31) != 0; }

    union {
        void* pData;
        uint8_t aLocal[N];
    };
};

template <class T, uint32_t N = 1>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    T* GetBuffer() {
        return IsLocal() ? reinterpret_cast<T*>(aLocal) : static_cast<T*>(pData);
    }

    struct iterator {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        T& operator*() const { return *ptr; }
        T* operator->() const { return ptr; }
    };

    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : GetBuffer()); }
    iterator end() { return iterator(empty() ? 0 : GetBuffer() + size); }

    void Clear() {
        if (IsLocal() || pData) {
            T* buf = GetBuffer();
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                buf[i].~T();
            }
            Deallocate();
            size = 0;
        }
    }

    ~BSTSmallArray() {
        Clear();
    }
};

struct SubgraphIdentifier {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

struct SubGraphData {
    SubGraphData();
    ~SubGraphData() {
    }

    uint64_t unk00;
    BSTSmallArray<uint64_t, 1> array0;
    BSTSmallArray<uint64_t, 1> array1;
    BSTSmallArray<BSFixedString, 1> otherPaths;
    uint32_t unk50;
    uint32_t unk54;
    BSFixedString name;
    uint64_t unk60;
    uint16_t unk68;
    uint8_t unk6a;
    uint8_t unk6b;
    uint32_t unk6c;
};

class BGSSaveGameBuffer {
protected:
    void ExpandBuffer(uint32_t newSize);

public:
    void SaveString(const char* str, uint32_t len);

    void SaveData(const void* src, uint32_t len) {
        if (len == 1) {
            uint8_t val = *static_cast<const uint8_t*>(src);
            uint32_t newSize = size + 1;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            data[size] = val;
            size = newSize;
        } else if (len == 4) {
            uint32_t val = *reinterpret_cast<const uint32_t*>(src);
            uint32_t newSize = size + 4;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            *reinterpret_cast<uint32_t*>(data + size) = val;
            size = newSize;
        } else {
            uint32_t newSize = size + len;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            memcpy_s(data + size, capacity - size, src, len);
            size = newSize;
        }
    }

    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

class BGSAnimationSubGraphDataSingleton {
public:
    bool RetrieveSubGraphData(uint32_t id, const SubgraphIdentifier& identifier, SubGraphData& out) const;
};

extern BGSAnimationSubGraphDataSingleton* DAT_1458ced70;

struct AnimationRootSource {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

struct AnimationRootData {
    uint64_t unk00;
    uint64_t unk08;
    SubgraphIdentifier identifier;
};

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct lambda_140f937c0 {
    BGSSaveGameBuffer** buffer;
    AnimationRootSource* source;

    ForEachResult operator()(const AnimationRootData* arRootData) const;
};

// src: PC_PDB_2019 0x140f937c0 (the save lambda without the role; sibling 0x140f939d0 also saves it)
ForEachResult lambda_140f937c0::operator()(const AnimationRootData* arRootData) const {
    SubGraphData dataToSave;
    DAT_1458ced70->RetrieveSubGraphData(source->formID, arRootData->identifier, dataToSave);

    (*buffer)->SaveString(dataToSave.name.QString(), 0);

    uint32_t numAnimationPaths = dataToSave.otherPaths.size;
    (*buffer)->SaveData(&numAnimationPaths, sizeof(numAnimationPaths));

    BSTSmallArray<BSFixedString, 1>::iterator it = dataToSave.otherPaths.begin();
    BSTSmallArray<BSFixedString, 1>::iterator end = dataToSave.otherPaths.end();
    for (; it != end; ++it) {
        (*buffer)->SaveString(it->QString(), 0);
    }

    (*buffer)->SaveData(&dataToSave.unk6a, sizeof(dataToSave.unk6a));

    return kContinue;
}
}   // namespace f4m_140f937c0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f939d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f939d0 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString {
public:
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacityAndFlags;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool IsLocal() const { return (capacityAndFlags >> 31) != 0; }

    union {
        void* pData;
        uint8_t aLocal[N];
    };
};

template <class T, uint32_t N = 1>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    T* GetBuffer() {
        return IsLocal() ? reinterpret_cast<T*>(aLocal) : static_cast<T*>(pData);
    }

    struct iterator {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        T& operator*() const { return *ptr; }
        T* operator->() const { return ptr; }
    };

    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : GetBuffer()); }
    iterator end() { return iterator(empty() ? 0 : GetBuffer() + size); }

    void Clear() {
        if (IsLocal() || pData) {
            T* buf = GetBuffer();
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                buf[i].~T();
            }
            Deallocate();
            size = 0;
        }
    }

    ~BSTSmallArray() {
        Clear();
    }
};

struct SubgraphIdentifier {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

struct SubGraphData {
    SubGraphData();
    ~SubGraphData() {
    }

    uint64_t unk00;
    BSTSmallArray<uint64_t, 1> array0;
    BSTSmallArray<uint64_t, 1> array1;
    BSTSmallArray<BSFixedString, 1> otherPaths;
    uint32_t unk50;
    uint32_t unk54;
    BSFixedString name;
    uint64_t unk60;
    uint16_t unk68;
    uint8_t unk6a;
    uint8_t unk6b;
    uint32_t unk6c;
};

class BGSSaveGameBuffer {
protected:
    void ExpandBuffer(uint32_t newSize);

public:
    void SaveString(const char* str, uint32_t len);

    void SaveData(const void* src, uint32_t len) {
        if (len == 1) {
            uint8_t val = *static_cast<const uint8_t*>(src);
            uint32_t newSize = size + 1;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            data[size] = val;
            size = newSize;
        } else if (len == 4) {
            uint32_t val = *reinterpret_cast<const uint32_t*>(src);
            uint32_t newSize = size + 4;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            *reinterpret_cast<uint32_t*>(data + size) = val;
            size = newSize;
        } else {
            uint32_t newSize = size + len;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            memcpy_s(data + size, capacity - size, src, len);
            size = newSize;
        }
    }

    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

class BGSAnimationSubGraphDataSingleton {
public:
    bool RetrieveSubGraphData(uint32_t id, const SubgraphIdentifier& identifier, SubGraphData& out) const;
};

extern BGSAnimationSubGraphDataSingleton* DAT_1458ced70;

struct AnimationRootSource {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

struct AnimationRootData {
    uint64_t unk00;
    uint64_t unk08;
    SubgraphIdentifier identifier;
};

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct lambda_d31be99fbe2e481d5d3d6764fbbcd177 {
    BGSSaveGameBuffer** buffer;
    AnimationRootSource* source;

    ForEachResult operator()(const AnimationRootData* arRootData) const;
};

// src: PC_PDB_2019 0x140f939d0
ForEachResult lambda_d31be99fbe2e481d5d3d6764fbbcd177::operator()(const AnimationRootData* arRootData) const {
    SubGraphData dataToSave;
    DAT_1458ced70->RetrieveSubGraphData(source->formID, arRootData->identifier, dataToSave);

    uint32_t role = dataToSave.unk50;
    (*buffer)->SaveData(&role, sizeof(role));
    (*buffer)->SaveString(dataToSave.name.QString(), 0);

    uint32_t numAnimationPaths = dataToSave.otherPaths.size;
    (*buffer)->SaveData(&numAnimationPaths, sizeof(numAnimationPaths));

    BSTSmallArray<BSFixedString, 1>::iterator it = dataToSave.otherPaths.begin();
    BSTSmallArray<BSFixedString, 1>::iterator end = dataToSave.otherPaths.end();
    for (; it != end; ++it) {
        (*buffer)->SaveString(it->QString(), 0);
    }

    (*buffer)->SaveData(&dataToSave.unk6a, sizeof(dataToSave.unk6a));

    return kContinue;
}
}   // namespace f4m_140f939d0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
