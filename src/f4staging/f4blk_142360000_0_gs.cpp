// src/f4staging/f4blk_142360000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142360430
namespace f4m_142360430 {
namespace Scaleform {
namespace Render {

template <class T>
class Matrix3x4 {
public:
    Matrix3x4(const Matrix3x4& other) { memcpy(M, other.M, sizeof(M)); }

    Matrix3x4& operator=(const Matrix3x4& other)
    {
        memcpy(M, other.M, sizeof(M));
        return *this;
    }

    void MultiplyMatrix(const Matrix3x4& left, const Matrix3x4& right);

    void Append(const Matrix3x4& next)
    {
        MultiplyMatrix(next, Matrix3x4(*this));
    }

private:
    T M[3][4];
};

template <class T>
class Matrix4x4 {
public:
    Matrix4x4() {}
    Matrix4x4(const Matrix4x4& other) { *this = other; }

    Matrix4x4& operator=(const Matrix4x4& other)
    {
        for (unsigned row = 0; row < 4; ++row) {
            memcpy(&M[row][0], &other.M[row][0], sizeof(T));
            memcpy(&M[row][1], &other.M[row][1], sizeof(T));
            memcpy(&M[row][2], &other.M[row][2], sizeof(T));
            memcpy(&M[row][3], &other.M[row][3], sizeof(T));
        }
        return *this;
    }

    void MultiplyMatrix(const Matrix4x4& left, const Matrix3x4<T>& right);

    Matrix4x4 operator*(const Matrix3x4<T>& right) const
    {
        Matrix4x4 result;
        result.MultiplyMatrix(*this, right);
        return result;
    }

private:
    T M[4][4];
};

extern const Matrix4x4<float> DAT_1465819b0;

enum StateType {
    State_ViewMatrix3D = 5,
    State_ProjectionMatrix3D = 6
};

template <class Matrix>
struct MatrixStateData {
    uint64_t RefCountStorage[2];
    Matrix Value;
};

class State {
public:
    template <class Matrix>
    Matrix GetMatrix() const
    {
        return static_cast<const MatrixStateData<Matrix>*>(Data)->Value;
    }

private:
    const void* Interface;
    const void* Data;
};

class StateBag {
public:
    const State* GetState(StateType type) const;

private:
    uintptr_t CountOrInterface;
    uintptr_t StateStorage;
};

struct NodeData {
    uint64_t RefCountStorage;
    uint16_t NodeType;
    uint16_t Flags;
    uint32_t MatrixPadding;
    Matrix3x4<float> Matrix;
    StateBag States;

    bool HasViewMatrix3D() const { return (Flags >> 11) & 1; }
    bool HasProjectionMatrix3D() const { return (Flags >> 12) & 1; }
};

namespace ContextImpl {

struct EntryPage;

struct Entry {
    const EntryPage* GetPage() const;
    const NodeData* GetDisplayData() const;
    unsigned GetIndex(const EntryPage* page) const;

    uint64_t EntryStorage[7];
};

struct SnapshotPage {
    uint64_t PageHeader[5];
    uintptr_t Entries[72];
};

struct EntryPage {
    uint64_t PageHeader[5];
    const SnapshotPage* Display;
    uint64_t PageMetadata;
    Entry Entries[72];
    const NodeData* GetDisplayData(unsigned index) const
    {
        return reinterpret_cast<const NodeData*>(Display->Entries[index] & ~uintptr_t(1));
    }
};

inline const EntryPage* Entry::GetPage() const
{
    return reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(0xfff));
}

inline unsigned Entry::GetIndex(const EntryPage* page) const
{
    return static_cast<unsigned>(this - page->Entries);
}

struct EntryRef {
    explicit EntryRef(const Entry* entry) : Page(entry->GetPage()), Index(entry->GetIndex(Page)) {}

    const NodeData* GetDisplayData() const { return Page->GetDisplayData(Index); }

    const EntryPage* Page;
    unsigned Index;
};

inline const NodeData* Entry::GetDisplayData() const
{
    return EntryRef(this).GetDisplayData();
}

}

class TreeCacheNode {
public:
    void CalcViewMatrix(Matrix3x4<float>* model, Matrix4x4<float>* viewProjection) const;

private:
    uint64_t CacheStorage[4];
    const ContextImpl::Entry* Entry;
    uint64_t CacheMetadata;
    const TreeCacheNode* Parent;
};

// src: PC_PDB_2019 0x142360430
void TreeCacheNode::CalcViewMatrix(Matrix3x4<float>* const model, Matrix4x4<float>* const viewProjection) const
{
    const NodeData* data = Entry ? Entry->GetDisplayData() : 0;
    const State* view = data && data->HasViewMatrix3D() ? data->States.GetState(State_ViewMatrix3D) : 0;
    const State* projection = data && data->HasProjectionMatrix3D() ? data->States.GetState(State_ProjectionMatrix3D) : 0;

    *model = data->Matrix;
    const TreeCacheNode* node = this;
    while (node->Parent) {
        node = node->Parent;
        model->Append(node->Entry->GetDisplayData()->Matrix);
        if (!view && node->Entry->GetDisplayData()->HasViewMatrix3D())
            view = node->Entry->GetDisplayData()->States.GetState(State_ViewMatrix3D);
        if (!projection && node->Entry->GetDisplayData()->HasProjectionMatrix3D())
            projection = node->Entry->GetDisplayData()->States.GetState(State_ProjectionMatrix3D);
    }

    if (view && projection)
        *viewProjection = projection->GetMatrix<Matrix4x4<float> >() * view->GetMatrix<Matrix3x4<float> >();
    else
        *viewProjection = DAT_1465819b0;
}

}
}
}   // namespace f4m_142360430
