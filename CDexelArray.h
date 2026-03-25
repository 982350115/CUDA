#pragma once

class CDexelArray
{
public:
	CDexelArray();
	~CDexelArray();

public:
	float*  dexel_in_out;
	int     pixel_num;
	int		pixel_x;
	int		pixel_y;
	int		pixel_z;
	int     min_x;
	int     min_y;
	int     min_z;
	float   dexel_error;
};

typedef std::shared_ptr<CDexelArray> PTR_DexelArray;

