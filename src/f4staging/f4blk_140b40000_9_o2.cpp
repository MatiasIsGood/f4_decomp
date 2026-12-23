// src/f4staging/f4blk_140b40000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b49d10
namespace f4m_140b49d10 {
struct ImageHeader {
    unsigned int width;
    unsigned int height;
    int bitsPerPixel;
};

struct Image {
    ImageHeader* header;
    uint8_t field_08[16];
    uint8_t* pixels;
};

struct HeapManager;

extern int DAT_1438cce00;
extern HeapManager DAT_1438cc980;

void FUN_141b0f450(HeapManager* heap, int* initState);
void* FUN_141b0efd0(HeapManager* heap, size_t size, unsigned int alignment, bool flag);
void FUN_141b0f2e0(HeapManager* heap, void* memory, int alignment);
int FUN_140b48fd0(Image* image, uint8_t* source, int remaining, int elementSize, int columns, int rows, int param5, int param6);

static inline void* AllocMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

static inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Interlaced image: decode seven passes and scatter each into the full-size buffer.
int FUN_140b49d10(Image* image, uint8_t* source, int remaining, int elementSize, int param5, int param6, int interlaced)
{
    if (interlaced == 0)
        return FUN_140b48fd0(image, source, remaining, elementSize, image->header->width, image->header->height, param5, param6);

    size_t totalSize = image->header->height * image->header->width * elementSize;
    uint8_t* buffer = static_cast<uint8_t*>(AllocMemory(totalSize));

    for (int pass = 0; pass < 7; ++pass) {
        const int startColumn[7] = { 0, 4, 0, 2, 0, 1, 0 };
        const int startRow[7] = { 0, 0, 4, 0, 2, 0, 1 };
        const int columnStep[7] = { 8, 8, 4, 4, 2, 2, 1 };
        const int rowStep[7] = { 8, 8, 8, 4, 4, 2, 2 };

        int columns = (image->header->width - startColumn[pass] + columnStep[pass] - 1) / columnStep[pass];
        int rows = (image->header->height - startRow[pass] + rowStep[pass] - 1) / rowStep[pass];
        if (columns && rows) {
            unsigned int passSize = (((image->header->bitsPerPixel * columns * param5 + 7) >> 3) + 1) * rows;
            if (!FUN_140b48fd0(image, source, remaining, elementSize, columns, rows, param5, param6)) {
                FreeMemory(buffer);
                return 0;
            }

            for (int row = 0; row < rows; ++row) {
                for (int column = 0; column < columns; ++column) {
                    memcpy(
                        buffer + (row * rowStep[pass] + startRow[pass]) * image->header->width * elementSize + (column * columnStep[pass] + startColumn[pass]) * elementSize,
                        image->pixels + (row * columns + column) * elementSize,
                        elementSize);
                }
            }

            FreeMemory(image->pixels);
            source += passSize;
            remaining -= passSize;
        }
    }
    image->pixels = buffer;
    return 1;
}
}   // namespace f4m_140b49d10
