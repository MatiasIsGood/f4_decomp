// src/f4staging/f4blk_1411e0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1411ece80
namespace f4m_1411ece80 {
class BGSSaveGameBuffer
{
public:
    // Appends one byte, growing the buffer when it is full.  src: reasoned name
    void WriteByte(uint8_t a_value)
    {
        const uint32_t newPosition = position + 1;
        if (newPosition > capacity) {
            ExpandBuffer(newPosition);
        }
        buffer[position] = a_value;
        position = newPosition;
    }

    uint64_t unk00;
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t position;

protected:
    void ExpandBuffer(uint32_t a_size);   // src: PC_PDB_2019 0x140d0a110
};

// The pathing request the policy holds.  src: reasoned name (PC_PDB_2019 has BSPathingStream::Trait<BSTSmartPointer<BSPathingRequest>>)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    void IncRef() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& a_rhs) : ptr(a_rhs.ptr)
    {
        if (ptr) {
            ptr->IncRef();
        }
    }
    ~BSTSmartPointer()
    {
        T* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    T* ptr;
};

// src: RTTI
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual bool Unk0C(const BSTSmartPointer<BSPathingRequest>& a_request);   // writes a pathing request
};

namespace BSPathingStream
{
    // src: PC_PDB_2019 (BSPathingStream::Trait<T>::Write)
    template <class T>
    struct Trait;

    template <>
    struct Trait<BSTSmartPointer<BSPathingRequest> >
    {
        static bool Write(BSPathingStreamWrite& a_stream, const BSTSmartPointer<BSPathingRequest>& a_value)
        {
            return a_stream.Unk0C(a_value);
        }
    };
}

// src: RTTI
class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    explicit PathingStreamSaveGame(BGSSaveGameBuffer* a_buffer);   // src: PC_PDB_2019 0x140f3fe10
    virtual ~PathingStreamSaveGame();                               // src: PC_PDB_2019 0x140f3fe30

    BGSSaveGameBuffer* buffer;
};

class CombatPathingSearchPolicyStandard
{
public:
    void SaveGame(BGSSaveGameBuffer* a_buffer) const;

    uint64_t unk00;
    BSTSmartPointer<BSPathingRequest> object;
    bool unk10;
    bool unk11;
    bool unk12;
    bool unk13;
    bool unk14;
};

// src: PC_PDB_2019 0x1411ece80
void CombatPathingSearchPolicyStandard::SaveGame(BGSSaveGameBuffer* a_buffer) const
{
    PathingStreamSaveGame stream(a_buffer);
    BSTSmartPointer<BSPathingRequest> saved(object);
    BSPathingStream::Trait<BSTSmartPointer<BSPathingRequest> >::Write(stream, saved);
    a_buffer->WriteByte(unk10);
    a_buffer->WriteByte(unk11);
    a_buffer->WriteByte(unk12);
    a_buffer->WriteByte(unk13);
    a_buffer->WriteByte(unk14);
}
}   // namespace f4m_1411ece80
