#pragma once
#include "camtoolsqilib_global.h"

class CAMTOOLSQILIB_EXPORT CMathInverse
{
private:
	int m, n, ka;
	double** a, ** u, ** v, ** aa, eps;
	double* s, * e, * w, fg[2], cs[2];
public:
	CMathInverse(int mm, int nn);
	~CMathInverse(void);
	bool uav(void);
	void ppp(void);
	void sss(void);
	// 求广义逆
	bool a_ginv(void);
	void inputData(double* ind);
	void outputData(double* outd);
};
