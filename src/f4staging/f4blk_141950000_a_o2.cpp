// src/f4staging/f4blk_141950000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x14195a260
namespace f4m_14195a260 {
struct hkMemoryAllocator_14195a260 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint8_t DAT_14382a4d0[];
void __fastcall FUN_1414d7200(void* alloc, void* arr, int32_t elemSize);
}

struct Triangle_14195a260 {
    Triangle_14195a260* m_next;
    uint8_t pad08[0x20];
    uintptr_t m_links[3];
    uint8_t pad40[0x10];
    int32_t m_part;
    uint32_t pad54;
    int32_t m_mat;

    __forceinline Triangle_14195a260* GetLinkedTriangle(int32_t idx) const {
        return reinterpret_cast<Triangle_14195a260*>(m_links[idx] & ~3ull);
    }
    __forceinline int32_t GetIndex(int32_t idx) const {
        return static_cast<int32_t>(m_links[idx] & 3);
    }
    __forceinline int32_t GetMaterial() const {
        return m_mat;
    }
    __forceinline int32_t GetPart() const {
        return m_part;
    }
    __forceinline void SetPart(int32_t p) {
        m_part = p;
    }
};

struct Edge_14195a260 {
    Triangle_14195a260* m_triangle;
    int32_t m_index;

    __forceinline Edge_14195a260() {}
    __forceinline Edge_14195a260(Triangle_14195a260* t, int32_t i) : m_triangle(t), m_index(i) {}

    __forceinline Edge_14195a260 link() const {
        Triangle_14195a260* lt = m_triangle->GetLinkedTriangle(m_index);
        int32_t idx = m_triangle->GetIndex(m_index);
        return Edge_14195a260(lt, idx);
    }

    __forceinline bool isMaterialBoundary() const {
        Triangle_14195a260* lt = m_triangle->GetLinkedTriangle(m_index);
        return lt != 0 && m_triangle->GetMaterial() != lt->GetMaterial();
    }

    __forceinline Edge_14195a260 next() const {
        return Edge_14195a260(m_triangle, (0x09 >> (m_index * 2)) & 3);
    }

    __forceinline Edge_14195a260 prev() const {
        return Edge_14195a260(m_triangle, (0x12 >> (m_index * 2)) & 3);
    }
};

struct EdgeArray_14195a260 {
    Edge_14195a260* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline EdgeArray_14195a260()
        : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000u)) {}

    __forceinline ~EdgeArray_14195a260() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_14195a260*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Edge_14195a260)));
        }
    }

    __forceinline void pushBack(const Edge_14195a260& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            FUN_1414d7200(DAT_14382a4d0, this, static_cast<int32_t>(sizeof(Edge_14195a260)));
        }
        new (&m_data[m_size]) Edge_14195a260(e);
        ++m_size;
    }
};

struct Mesh_14195a260 {
    uint8_t pad00[0x30];
    Triangle_14195a260* m_triangles;

    int32_t floodFill();
};

// Flood-fills connected mesh triangle components separated by open or material boundaries.
// src: PC_PDB_2019 0x14195a260
int32_t Mesh_14195a260::floodFill() {
    int32_t numParts = 0;
    for (Triangle_14195a260* t = m_triangles; t; t = t->m_next) {
        t->SetPart(-1);
    }
    EdgeArray_14195a260 stack;
    for (Triangle_14195a260* t = m_triangles; t; t = t->m_next) {
        if (t->GetPart() == -1) {
            stack.m_size = 0;
            stack.pushBack(Edge_14195a260(t, 0));
            stack.pushBack(Edge_14195a260(t, 1));
            stack.pushBack(Edge_14195a260(t, 2));
            t->SetPart(numParts++);
            do {
                Edge_14195a260 e = stack.m_data[stack.m_size - 1];
                Edge_14195a260 l = e.link();
                --stack.m_size;
                if (l.m_triangle && l.m_triangle->GetPart() == -1 && !e.isMaterialBoundary()) {
                    l.m_triangle->SetPart(numParts - 1);
                    stack.pushBack(l.next());
                    stack.pushBack(l.prev());
                }
            } while (stack.m_size != 0);
        }
    }
    return numParts;
}
}   // namespace f4m_14195a260

// @f4 0x14195a550
namespace f4m_14195a550 {
struct hkMemoryAllocator_14195a550 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint8_t DAT_14382a4d0[];
void __fastcall FUN_1414d7200(void* alloc, void* arr, int32_t elemSize);
}

struct Triangle_14195a550 {
    Triangle_14195a550* m_next;
    uint8_t pad08[0x20];
    uintptr_t m_links[3];
    uint8_t pad40[0x10];
    int32_t m_part;
    uint32_t pad54;
    int32_t m_mat;

    __forceinline Triangle_14195a550* GetLinkedTriangle(int32_t idx) const {
        return reinterpret_cast<Triangle_14195a550*>(m_links[idx] & ~3ull);
    }
    __forceinline int32_t GetIndex(int32_t idx) const {
        return static_cast<int32_t>(m_links[idx] & 3);
    }
    __forceinline int32_t GetMaterial() const {
        return m_mat;
    }
    __forceinline int32_t GetPart() const {
        return m_part;
    }
    __forceinline void SetPart(int32_t p) {
        m_part = p;
    }
};

struct Edge_14195a550 {
    Triangle_14195a550* m_triangle;
    int32_t m_index;

    __forceinline Edge_14195a550() {}
    __forceinline Edge_14195a550(Triangle_14195a550* t, int32_t i) : m_triangle(t), m_index(i) {}

    __forceinline Edge_14195a550 link() const {
        Triangle_14195a550* lt = m_triangle->GetLinkedTriangle(m_index);
        int32_t idx = m_triangle->GetIndex(m_index);
        return Edge_14195a550(lt, idx);
    }

    __forceinline bool isMaterialBoundary() const {
        Triangle_14195a550* lt = m_triangle->GetLinkedTriangle(m_index);
        return lt != 0 && m_triangle->GetMaterial() != lt->GetMaterial();
    }

    __forceinline Edge_14195a550 next() const {
        return Edge_14195a550(m_triangle, (0x09 >> (m_index * 2)) & 3);
    }

    __forceinline Edge_14195a550 prev() const {
        return Edge_14195a550(m_triangle, (0x12 >> (m_index * 2)) & 3);
    }
};

struct EdgeArray_14195a550 {
    Edge_14195a550* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline EdgeArray_14195a550()
        : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000u)) {}

    __forceinline ~EdgeArray_14195a550() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_14195a550*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Edge_14195a550)));
        }
    }

    __forceinline void pushBack(const Edge_14195a550& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            FUN_1414d7200(DAT_14382a4d0, this, static_cast<int32_t>(sizeof(Edge_14195a550)));
        }
        new (&m_data[m_size]) Edge_14195a550(e);
        ++m_size;
    }
};

struct Mesh_14195a550 {
    uint8_t pad00[0x30];
    Triangle_14195a550* m_triangles;

    int32_t floodFill();
};

// Flood-fills connected mesh triangle components separated by open edges.
// src: PC_PDB_2019 0x14195a550
int32_t Mesh_14195a550::floodFill() {
    int32_t numParts = 0;
    for (Triangle_14195a550* t = m_triangles; t; t = t->m_next) {
        t->SetPart(-1);
    }
    EdgeArray_14195a550 stack;
    for (Triangle_14195a550* t = m_triangles; t; t = t->m_next) {
        if (t->GetPart() == -1) {
            stack.m_size = 0;
            stack.pushBack(Edge_14195a550(t, 0));
            stack.pushBack(Edge_14195a550(t, 1));
            stack.pushBack(Edge_14195a550(t, 2));
            t->SetPart(numParts++);
            do {
                Edge_14195a550 e = stack.m_data[stack.m_size - 1];
                Edge_14195a550 l = e.link();
                --stack.m_size;
                if (l.m_triangle && l.m_triangle->GetPart() == -1) {
                    l.m_triangle->SetPart(numParts - 1);
                    stack.pushBack(l.next());
                    stack.pushBack(l.prev());
                }
            } while (stack.m_size != 0);
        }
    }
    return numParts;
}
}   // namespace f4m_14195a550
