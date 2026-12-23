#include <stddef.h>

struct HeapManager;
extern HeapManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(HeapManager *, unsigned *);
void *FUN_141b0efd0(HeapManager *, size_t, unsigned, bool);

enum SampleHeap { sampleHeap };
inline void *operator new[](size_t size, SampleHeap) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}
typedef float Sample;
struct SampleSource {
  char metadata[16];
  unsigned count;
};
struct SampleParameters;
extern SampleSource *DAT_145b0d738;
extern Sample *DAT_145b0d710, *DAT_145b0d718;
extern const SampleParameters DAT_142e09e50, DAT_142e09e70, DAT_142e09e90;
unsigned FUN_141af1340(SampleSource *);
void FUN_141afdc60(const SampleParameters *, unsigned, Sample *);
struct ScratchSamples {
  Sample *data;
};
void FUN_141b0ecc0(ScratchSamples *, size_t, unsigned);
void FUN_141b0ed40(ScratchSamples *);

void FUN_141afc260() {
  unsigned count = DAT_145b0d738->count;
  DAT_145b0d710 = new (sampleHeap) Sample[count];
  DAT_145b0d718 = new (sampleHeap) Sample[count * 2];
  FUN_141afdc60(&DAT_142e09e50, FUN_141af1340(DAT_145b0d738), DAT_145b0d710);
  ScratchSamples scratch;
  FUN_141b0ecc0(&scratch, sizeof(Sample) * count, 8);
  Sample *values = scratch.data;
  FUN_141afdc60(&DAT_142e09e70, FUN_141af1340(DAT_145b0d738), scratch.data);
  for (unsigned i = 0; i < count; ++i)
    DAT_145b0d718[2 * i] = values[i];
  FUN_141afdc60(&DAT_142e09e90, FUN_141af1340(DAT_145b0d738), values);
  for (unsigned i = 0; i < count; ++i)
    DAT_145b0d718[2 * i + 1] = values[i];
  FUN_141b0ed40(&scratch);
}
