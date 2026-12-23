#include <vector>
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
inline void operator delete(void *p) throw() {
  if (!p)
    return;
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), p, false);
}
struct CoordMatrix {
  std::vector<float> data;
  unsigned rows, cols;
  void resize(int count) {
    rows = count;
    cols = 1;
    data.resize(count);
  }
};
class BinaryFile {
public:
  virtual ~BinaryFile();
  virtual void open();
  virtual void close();
  virtual void seek();
  virtual void tell();
  virtual void length();
  virtual void flush();
  virtual void write();
  virtual bool read(void *, unsigned, unsigned);
};
// src: PC_PDB_2019 0x142931720
bool readCoordData(BinaryFile &bfile, unsigned &egmKey, unsigned &egtKey,
                   unsigned &numResiduals, unsigned &detailTexture,
                   CoordMatrix &coordGs, CoordMatrix &coordGa,
                   CoordMatrix &coordTs, CoordMatrix &coordTa) {
  unsigned numGs, numGa, numTs, numTa;
  if (!bfile.read(&egmKey, 4, 1))
    return false;
  if (!bfile.read(&egtKey, 4, 1))
    return false;
  if (!bfile.read(&numGs, 4, 1))
    return false;
  if (!bfile.read(&numGa, 4, 1))
    return false;
  if (!bfile.read(&numTs, 4, 1))
    return false;
  if (!bfile.read(&numTa, 4, 1))
    return false;
  if (!bfile.read(&numResiduals, 4, 1))
    return false;
  if (!bfile.read(&detailTexture, 4, 1))
    return false;
  coordGs.resize(numGs);
  coordGa.resize(numGa);
  coordTs.resize(numTs);
  coordTa.resize(numTa);
  std::vector<short> tmpVect;
  if (numGs) {
    tmpVect.resize(numGs);
    short *samples = tmpVect.data();
    if (!bfile.read(samples, 2, numGs))
      return false;
    for (unsigned i = 0; i < numGs; ++i) {
      float &entry = coordGs.data[(size_t)i * coordGs.cols];
      entry = static_cast<float>(samples[i] * 0.001);
    }
  }
  if (numGa) {
    tmpVect.resize(numGa);
    short *samples = tmpVect.data();
    if (!bfile.read(samples, 2, numGa))
      return false;
    for (unsigned i = 0; i < numGa; ++i) {
      float &entry = coordGa.data[(size_t)i * coordGa.cols];
      entry = static_cast<float>(samples[i] * 0.001);
    }
  }
  if (numTs) {
    tmpVect.resize(numTs);
    short *samples = tmpVect.data();
    if (!bfile.read(samples, 2, numTs))
      return false;
    for (unsigned i = 0; i < numTs; ++i) {
      float &entry = coordTs.data[(size_t)i * coordTs.cols];
      entry = static_cast<float>(samples[i] * 0.001);
    }
  }
  if (numTa) {
    tmpVect.resize(numTa);
    short *samples = tmpVect.data();
    if (!bfile.read(samples, 2, numTa))
      return false;
    for (unsigned i = 0; i < numTa; ++i) {
      float &entry = coordTa.data[(size_t)i * coordTa.cols];
      entry = static_cast<float>(samples[i] * 0.001);
    }
  }
  return true;
}
