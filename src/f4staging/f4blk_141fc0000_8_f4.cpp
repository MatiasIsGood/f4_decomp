// src/f4staging/f4blk_141fc0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141fc8170
namespace f4m_141fc8170 {
class hkBool
{
public:
	hkBool(bool b) { m_bool = static_cast<char>(b); }

	char m_bool;
};

template <typename FT>
class hkaMatrix
{
public:
	hkaMatrix(int numRows, int numColumns);
	hkaMatrix(const hkaMatrix& other);
	~hkaMatrix();
	hkaMatrix operator-(const hkaMatrix& other) const;

	FT* m_data;
	int m_size;
	int m_capacityAndFlags;
	int m_numRows;
	int m_numColumns;
};

template <typename FT>
class hkaSparseLSQMatrix
{
public:
	hkaMatrix<FT> operator*(const hkaMatrix<FT>& x) const;
	void Multiply(hkaMatrix<FT>& result, const hkaMatrix<FT>& x, hkaMatrix<FT>& temp) const;
	void MultiplyAdd(hkaMatrix<FT>& result, const hkaMatrix<FT>& x, hkaMatrix<FT>& temp) const;
};

int FUN_141fc7a40(const hkaMatrix<float>& matrix);
int FUN_141fc7a50(const hkaSparseLSQMatrix<float>& matrix);

template <typename FT>
class hkaCGSolver
{
public:
	static hkBool SolveOneColumn(const hkaSparseLSQMatrix<FT>& A, hkaMatrix<FT>& x, const hkaMatrix<FT>& b, int maxIterations, FT tolerance);

private:
	static FT InnerProduct(const hkaMatrix<FT>& a, const hkaMatrix<FT>& b);
	static void ScaleAdd(hkaMatrix<FT>& x, const FT& a, const hkaMatrix<FT>& y);
	static void ScaleAdd(hkaMatrix<FT>& result, const hkaMatrix<FT>& x, const FT& a, const hkaMatrix<FT>& y);
	static void CopyNegative(hkaMatrix<FT>& result, const hkaMatrix<FT>& x);
	static void Negate(hkaMatrix<FT>& x);
};

// src: PC_PDB_2019 0x141fc8170
template <>
hkBool hkaCGSolver<float>::SolveOneColumn(const hkaSparseLSQMatrix<float>& A, hkaMatrix<float>& x, const hkaMatrix<float>& b, int maxIterations, float tolerance)
{
	const int n = FUN_141fc7a40(x);
	hkaMatrix<float> r = b - A * x;
	hkaMatrix<float> d(r);
	hkaMatrix<float> q(n, 1);
	hkaMatrix<float> temp(FUN_141fc7a50(A), 1);

	float deltaNew = InnerProduct(r, r);
	const float epsilon = tolerance * tolerance;

	for (int i = 0; i < maxIterations;)
	{
		if (!(deltaNew >= epsilon))
		{
			return true;
		}
		A.Multiply(q, d, temp);
		const float dq = InnerProduct(d, q);
		ScaleAdd(x, deltaNew / dq, d);
		i++;
		if ((i % 50) == 0)
		{
			CopyNegative(r, b);
			A.MultiplyAdd(r, x, temp);
			Negate(r);
		}
		else
		{
			ScaleAdd(r, -(deltaNew / dq), q);
		}
		float deltaOld = deltaNew;
		deltaNew = InnerProduct(r, r);
		ScaleAdd(d, r, deltaNew / deltaOld, d);
	}
	return false;
}
}   // namespace f4m_141fc8170
