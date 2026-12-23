// src/f4staging/f4blk_1422f0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422fe4d0
namespace f4m_1422fe4d0 {
// src: PC_PDB_2019 0x1422fe4d0
// Releases the four static-buffer arrays the text layout builder owns.

class MemoryHeap
{
public:
    virtual void Vtbl00(void);
    virtual void Vtbl08(void);
    virtual void Vtbl10(void);
    virtual void Vtbl18(void);
    virtual void Vtbl20(void);
    virtual void Vtbl28(void);
    virtual void Vtbl30(void);
    virtual void Vtbl38(void);
    virtual void Vtbl40(void);
    virtual void Vtbl48(void);
    virtual void Vtbl50(void);
    virtual void Vtbl58(void);
    virtual void Free(void* apBlock);
};

extern MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
namespace Render
{
namespace TextLayout
{
    template <typename T, int N>
    class ArrayStaticBuffPOD
    {
    public:
        ArrayStaticBuffPOD() : m_pAllocator(0), m_uiSize(0), m_pUnused(0), m_pData(m_buffer) {}
        ~ArrayStaticBuffPOD()
        {
            if (m_pData != m_buffer)
                DAT_146577eb0->Free(m_pData);
            m_pData = m_buffer;
            m_uiSize = 0;
        }
    private:
        void* m_pAllocator;
        unsigned __int64 m_uiSize;
        void* m_pUnused;
        T m_buffer[N];
        T* m_pData;
    };

    class Builder
    {
    public:
        ~Builder();
    private:
        char m_param[0x40];
        char m_bounds[0x10];
        char m_clipBox[0x10];
        ArrayStaticBuffPOD<unsigned char, 1024> Data;
        ArrayStaticBuffPOD<void*, 32> Fonts;
        ArrayStaticBuffPOD<void*, 32> Images;
        ArrayStaticBuffPOD<void*, 32> RefCntData;
        void* m_pLastFont;
        float m_fLastScale;
    };
}
}
}

Scaleform::Render::TextLayout::Builder::~Builder()
{
}
}   // namespace f4m_1422fe4d0
