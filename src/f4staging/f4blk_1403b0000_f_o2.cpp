// src/f4staging/f4blk_1403b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>

// @f4 0x1403bf430
namespace f4m_1403bf430 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1403bf440();

void FUN_1403bf430(void)
{
    FUN_1403bf440();
    return;
}
}   // namespace f4m_1403bf430

// @f4 0x1403bf440
namespace f4m_1403bf440 {
struct ReportForm;
struct ReportFormMethods {
  void *baseMethods[58];
  const char *(*editorID)(ReportForm *);
};
struct ReportForm {
  ReportFormMethods *methods;
  char formHeader[12];
  unsigned formID;
  const char *name() { return methods->editorID(this); }
};
struct CellCoordinates {
  int x, y;
};
struct ReportCell : ReportForm {
  char cellHeader[0x40 - 0x18];
  unsigned char flags;
  char cellData[0x50 - 0x41];
  CellCoordinates *coords;
  char cellState[0xc8 - 0x58];
  ReportForm *world;
  bool interior() const { return (flags & 1) != 0; }
  ReportForm *worldspace() const { return interior() ? 0 : world; }
  int gridX() const { return !interior() && coords ? coords->x : 0; }
  int gridY() const { return !interior() && coords ? coords->y : 0; }
};
struct SceneReport {
  unsigned geometry, triangles, passes, lights;
  unsigned __int64 total;
  char timing[8];
  ReportCell *cell;
  float x, y, z;
  char cameraState[12];
  float orientation[3][3];
};
struct ReportFile;
struct ReportFileMethods {
  void (*destroy)(ReportFile *, unsigned);
  void *streamMethods[5];
  size_t (*write)(ReportFile *, const void *, size_t);
  void (*configure)(ReportFile *, unsigned, unsigned);
  void *ioMethod;
  void (*seek)(ReportFile *, int, int);
};
struct ReportFile {
  ReportFileMethods *methods;
  size_t position;
  void writeBytes(const char *data, size_t bytes) {
    position += methods->write(this, data, bytes);
  }
};
struct ReportHeap;
extern ReportHeap DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern ReportCell *DAT_1459d6de8;
extern unsigned DAT_142e0f0b0;
extern float DAT_1436e9afc;
extern void FUN_141b56bd0(const char *);
extern void FUN_141b474c0(const char *);
extern void FUN_141b0f450(ReportHeap *, unsigned *);
extern void *FUN_141b0efd0(ReportHeap *, size_t, unsigned, bool);
extern ReportFile *FUN_141b54c50(void *, const char *, unsigned, unsigned,
                                 bool);
extern void FUN_141b906a0(const float (*)[3], float &, float &, float &);
extern int FormatTextBuffer(char *, size_t, const char *, ...);

static inline ReportFile *openReport(const char *path, unsigned mode) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  void *memory = FUN_141b0efd0(&DAT_1438cc980, 0x1b0, 0, false);
  return memory ? FUN_141b54c50(memory, path, mode, 0x2800, false) : 0;
}

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  void restore() const { DAT_146a8c9c0 = previous; }
};
void FUN_1403bf440(SceneReport *report) {
  MemoryContext context(103);
  if (!report) {
    DAT_1459d6de8 = 0;
  } else {
    FUN_141b56bd0("RTF");
    char path[260], line[260];
    if (report->cell->interior())
      FormatTextBuffer(path, sizeof(path), "%sINT-%s.txt", ".\\RTF\\",
                       report->cell->name());
    else {
      ReportForm *world = report->cell->worldspace();
      int y = report->cell->gridY();
      int x = report->cell->gridX();
      FormatTextBuffer(path, sizeof(path), "%sEXT-%s-(%i, %i).txt", ".\\RTF\\",
                       world->name(), x, y);
    }
    ReportFile *file;
    if (DAT_1459d6de8 != report->cell) {
      FUN_141b474c0(path);
      file = openReport(path, 1);
      file->methods->seek(file, 0, 0);
      file->methods->configure(file, 0, DAT_142e0f0b0);
      FormatTextBuffer(line, sizeof(line),
                       "cell ID\tcamera pos\tcamera rot\tgeom count\ttri "
                       "count\tnew pass count\tactive lights\r\n");
      file->writeBytes(line, (unsigned)strlen(line));
      DAT_1459d6de8 = report->cell;
    } else {
      file = openReport(path, 2);
      file->methods->seek(file, 0, 0);
    }
    float rx, ry, rz;
    FUN_141b906a0(report->orientation, rx, ry, rz);
    FormatTextBuffer(line, sizeof(line),
                     "(%08X)\t(%.2f, %.2f, %.2f)\t(%.2f, %.2f, "
                     "%.2f)\t%I64u\t%u\t%u\t%u\t%u\r\n",
                     report->cell->formID, report->x, report->y, report->z,
                     rx * DAT_1436e9afc, ry * DAT_1436e9afc, rz * DAT_1436e9afc,
                     report->total, report->geometry, report->triangles,
                     report->passes, report->lights);
    file->writeBytes(line, (unsigned)strlen(line));
    file->methods->destroy(file, 1);
  }
  context.restore();
}
}   // namespace f4m_1403bf440
