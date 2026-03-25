#include "stdafx.h"
#include "CDexel_2D.h"
#include "CAMToolsQiPlugin.h"
#include <omp.h>

CDexel_2D::CDexel_2D()
{
	dexelTable = new TwoDArray();
}

CDexel_2D::~CDexel_2D()
{
	delete dexelTable;
}

void CDexel_2D::init_dexel_2d_table(int plane_style, int _min_id_h, int _max_id_h, int _min_id_v, int _max_id_v, double _interval)
{
	dexel_plane_ = plane_style;

	interval_ = _interval;
	min_id_h  = _min_id_h;
	min_id_v  = _min_id_v;
	max_id_h  = _max_id_h;
	max_id_v  = _max_id_v;

	int tempRows    = _max_id_h - _min_id_h + 1;
	int tempColumns = _max_id_v - _min_id_v + 1;

	//dexelTable = (TwoDArrayPtr)malloc(sizeof(TwoDArray));
	//dexelTable->rows = tempRows;
	//dexelTable->columns = tempColumns;
	//dexelTable->elements = (CDexel**)malloc(sizeof(CDexel*) * tempRows);
	//for (int i = 0; i < tempRows; ++i)
	//{
	//	dexelTable->elements[i] = (CDexel*)malloc(sizeof(CDexel) * tempColumns);
	//}

	dexelTable->rows = tempRows;
	dexelTable->columns = tempColumns;
	dexelTable->elements.resize(tempRows);
#pragma omp parallel for
	for (int i = 0; i < tempRows; ++i)
	{
		dexelTable->elements[i].resize(tempColumns);
	}

}

CDexel CDexel_2D::get_dexel(int _coord_id_h, int _coord_id_v)
{
	CDexel res;

	res = dexelTable->elements[_coord_id_h - min_id_h][_coord_id_v - min_id_v];

	return res;
}

void CDexel_2D::set_dexels(float* _boxAA_pt, float* _decel_info)
{
	int num_v = max_id_v - min_id_v + 1;
	int num_h = max_id_h - min_id_h + 1;

#pragma omp parallel for
	for (int i = 0; i < num_h; i++)
	{
		for (int j = 0; j < num_v; j++)
		{
			int id = num_v * i + j;

			CDexel oneDex;
			int fir = dexel_plane_ % 3;//_boxAA_pt

			if (_decel_info[id * 4 + 0] < INFINITY && _decel_info[id * 4 + 1] < INFINITY)
			{
				oneDex.init_dexel_value(min_id_h + i, min_id_v + j);
				oneDex.set_if_exist(true);
				oneDex.add_dexel_value(_boxAA_pt[fir] + _decel_info[id * 4 + 0], _boxAA_pt[fir] + _decel_info[id * 4 + 1]);
			}

			if (_decel_info[id * 4 + 2] < INFINITY && _decel_info[id * 4 + 3] < INFINITY)
			{
				oneDex.add_dexel_value(_boxAA_pt[fir] + _decel_info[id * 4 + 2], _boxAA_pt[fir] + _decel_info[id * 4 + 3]);
			}

			set_dexel(min_id_h + i, min_id_v + j, oneDex);
		}
	}

}

void CDexel_2D::set_dexels(cuda::GOneDexel* _dexels, int _raw, int _col, CGeoVector3D _dir)
{
	for (int i = 0; i < _raw * _col; i++)
	{
		if (_dexels[i].if_intersect == true)
		{
			float startPt[3] = { _dexels[i].startPt[0], _dexels[i].startPt[1], _dexels[i].startPt[2] };

			int id = 2 - dexel_plane_;

			CDexel _dex;
			_dex.init_dexel_value(min_id_h + _dexels[i].raw_id, min_id_v + _dexels[i].col_id, startPt[id] + _dexels[i].interPt[0], startPt[id] + _dexels[i].interPt[1]);

			set_dexel( min_id_h + _dexels[i].raw_id, min_id_v + _dexels[i].col_id, _dex);
		}
	}
}

void CDexel_2D::set_dexel(int _coord_id_h, int _coord_id_v, CDexel& _dex)
{
	//dexelTable->elements[_coord_id_h - min_id_h][_coord_id_v - min_id_v] = _dex;
	(dexelTable->elements[_coord_id_h - min_id_h][_coord_id_v - min_id_v]).copy_dexel(_dex);
}

int  CDexel_2D::get_exist_dexels_number()
{
	int res_num = 0;

	for (int i = 0; i < dexelTable->rows; i++)
	{
		for (int j = 0; j < dexelTable->columns; j++)
		{
			if ((dexelTable->elements[i][j]).get_if_exist())
			{
				res_num++;
			}
		}
	}

	return res_num;
}

int  CDexel_2D::get_exist_segments_number()
{
	int res_num = 0;

	for (int i = 0; i < dexelTable->rows; i++)
	{
		for (int j = 0; j < dexelTable->columns; j++)
		{
			res_num = res_num + (dexelTable->elements[i][j]).get_number();
		}
	}

	return res_num;
}

std::vector<CGeoSegment> CDexel_2D::get_dexel_segments(int _coord_id_h, int _coord_id_v)
{
	std::vector<CGeoSegment> res_segs;

	CDexel oneDexel = dexelTable->elements[_coord_id_h - min_id_h][_coord_id_v - min_id_v];

	double h_ = (double)_coord_id_h * interval_;
	double v_ = (double)_coord_id_v * interval_;

	int num_segs_in_dexel = oneDexel.get_number();
	for (int i = 0; i < num_segs_in_dexel; i++)
	{
		CDexel_Segment oneseg = oneDexel.get_segment(i);
		double min_d_ = oneseg.get_min_val();
		double max_d_ = oneseg.get_max_val();

		CGeoPoint3D p0;
		CGeoPoint3D p1;
		switch (dexel_plane_)
		{
		case 2:
			p0.SetCoord(h_, v_, min_d_);
			p1.SetCoord(h_, v_, max_d_);
			break;
		case 0:
			p0.SetCoord(min_d_, h_, v_);
			p1.SetCoord(max_d_, h_, v_);
			break;
		case 1:
			p0.SetCoord(v_, min_d_, h_);
			p1.SetCoord(v_, max_d_, h_);
			break;
		default:
			break;
		}

		CGeoSegment res_seg(p0, p1);
		res_segs.push_back(res_seg);
	}

	return res_segs;
}

std::vector<CGeoSegment> CDexel_2D::get_dexel_segments()
{
	std::vector<CGeoSegment> res_segs;

	for (int i = 0; i < dexelTable->rows; i++)
	{
		for (int j = 0; j < dexelTable->columns; j++)
		{
			std::vector<CGeoSegment> segs_in_sexel = get_dexel_segments_inner(i, j);

			int num_segs_in_sexel = segs_in_sexel.size();

			for (int k = 0; k < num_segs_in_sexel; k++)
			{
				res_segs.push_back(segs_in_sexel[k]);
			}
		}
	}

	return res_segs;
}

void CDexel_2D::get_dexel_segments(std::vector<CGeoSegment>& _inOutVal)
{
	for (int i = 0; i < dexelTable->rows; i++)
	{
		for (int j = 0; j < dexelTable->columns; j++)
		{
			std::vector<CGeoSegment> segs_in_sexel = get_dexel_segments_inner(i, j);

			int num_segs_in_sexel = segs_in_sexel.size();

			for (int k = 0; k < num_segs_in_sexel; k++)
			{
				_inOutVal.push_back(segs_in_sexel[k]);
			}
		}
	}
}

bool CDexel_2D::get_intersecting_segment(int seg1_min, int seg1_max, int seg2_min, int seg2_max, int& seg_min, int& seg_max)
{
	bool res_if = true;

	if (seg1_min > seg2_max || seg2_min > seg1_max)
	{
		res_if = false;
	} 
	else if (seg1_min <= seg2_min && seg1_max <= seg2_max && seg2_min <= seg1_max)
	{
		seg_min = seg2_min;
		seg_max = seg1_max;
	}
	else if (seg2_min <= seg1_min && seg2_max <= seg1_max && seg1_min <= seg2_max)
	{
		seg_min = seg1_min;
		seg_max = seg2_max;
	}
	else if (seg2_min <= seg1_min && seg1_max <= seg2_max)
	{
		seg_min = seg1_min;
		seg_max = seg1_max;
	}
	else if (seg1_min <= seg2_min && seg2_max <= seg1_max)
	{
		seg_min = seg2_min;
		seg_max = seg2_max;
	}
	else
		res_if = false;

	return res_if;
}

std::vector<CGeoSegment> CDexel_2D::get_dexel_segments_inner(int _id_h, int _id_v)
{
	std::vector<CGeoSegment> res_segs;

	CDexel oneDexel = dexelTable->elements[_id_h][_id_v];

	if (oneDexel.get_if_exist())
	{
		double h_ = (double)oneDexel.get_h_coord() * interval_;
		double v_ = (double)oneDexel.get_v_coord() * interval_;

		int num_segs_in_dexel = oneDexel.get_number();
		for (int i = 0; i < num_segs_in_dexel; i++)
		{
			CDexel_Segment oneseg = oneDexel.get_segment(i);

			if (oneseg.is_alive())
			{
				double min_d_ = oneseg.get_min_val();
				double max_d_ = oneseg.get_max_val();

				CGeoPoint3D p0;
				CGeoPoint3D p1;
				switch (dexel_plane_)
				{
				case 2:
					p0.SetCoord(h_, v_, min_d_);
					p1.SetCoord(h_, v_, max_d_);
					break;
				case 0:
					p0.SetCoord(min_d_, h_, v_);
					p1.SetCoord(max_d_, h_, v_);
					break;
				case 1:
					p0.SetCoord(v_, min_d_, h_);
					p1.SetCoord(v_, max_d_, h_);
					break;
				default:
					break;
				}

				CGeoSegment res_seg(p0, p1);
				res_segs.push_back(res_seg);
			}
		}
	}

	return res_segs;
}


void CDexel_2D::cutByAnotherDexel(CDexel_2D& _otherDexel)
{
	
	int w_h_min = this->get_min_h();
	int w_h_max = this->get_max_h();
	int w_v_min = this->get_min_v();
	int w_v_max = this->get_max_v();
	int t_h_min = _otherDexel.get_min_h();
	int t_h_max = _otherDexel.get_max_h();
	int t_v_min = _otherDexel.get_min_v();
	int t_v_max = _otherDexel.get_max_v();

	int h_min = 0;
	int h_max = 0;
	int v_min = 0;
	int v_max = 0;

	bool if_h_intersect = get_intersecting_segment(w_h_min, w_h_max, t_h_min, t_h_max, h_min, h_max);
	bool if_v_intersect = get_intersecting_segment(w_v_min, w_v_max, t_v_min, t_v_max, v_min, v_max);

	if (if_h_intersect && if_v_intersect)
	{
		#pragma omp parallel for
		for (int axis1Val = h_min; axis1Val < h_max + 1; axis1Val++) {
			for (int axis2Val = v_min; axis2Val < v_max + 1; axis2Val++) {
				CDexel otherSegs = _otherDexel.get_dexel(axis1Val, axis2Val);
				CDexel thisSegs = this->get_dexel(axis1Val, axis2Val);

				if (thisSegs.get_if_exist() && otherSegs.get_if_exist())
				{
					thisSegs.boolean_with_other_segment(otherSegs);
					this->set_dexel(axis1Val, axis2Val, thisSegs);
				}
			}
		}
	}
}

void CDexel_2D::cutByAnotherDexel(std::shared_ptr<CDexelObjectRaw> _otherDexel)
{
	int id_h = (dexel_plane_ + 1) % 3;
	int id_v = (dexel_plane_ + 2) % 3;

	int w_h_min = this->get_min_h();
	int w_h_max = this->get_max_h();
	int w_v_min = this->get_min_v();
	int w_v_max = this->get_max_v();
	int t_h_min = _otherDexel->startAA[id_h];
	int t_h_max = _otherDexel->startAA[id_h] + _otherDexel->pixel[id_h] - 1;
	int t_v_min = _otherDexel->startAA[id_v];
	int t_v_max = _otherDexel->startAA[id_v] + _otherDexel->pixel[id_v] - 1;

	int h_min = 0;
	int h_max = 0;
	int v_min = 0;
	int v_max = 0;

	bool if_h_intersect = get_intersecting_segment(w_h_min, w_h_max, t_h_min, t_h_max, h_min, h_max);
	bool if_v_intersect = get_intersecting_segment(w_v_min, w_v_max, t_v_min, t_v_max, v_min, v_max);

	if (if_h_intersect && if_v_intersect)
	{
//#pragma omp parallel
		//{
//#pragma omp single
			//{
#pragma omp parallel for
				for (int axis1Val = h_min; axis1Val < h_max + 1; axis1Val++) {
					for (int axis2Val = v_min; axis2Val < v_max + 1; axis2Val++) {
						//#pragma omp task
						//{
							CDexel thisSegs = this->get_dexel(axis1Val, axis2Val);
							if (thisSegs.get_if_exist())
							{
								thisSegs.boolean_with_other_segment(_otherDexel->getStartValue(dexel_plane_), _otherDexel->getDexelAddress(dexel_plane_, axis1Val, axis2Val));
								this->set_dexel(axis1Val, axis2Val, thisSegs);
							}
						//}
						
					}
				}
			//}
		//}
	}
}

void CDexel_2D::addAnotherDexel(CDexel_2D& _otherDexel)
{
	int w_h_min = this->get_min_h();
	int w_h_max = this->get_max_h();
	int w_v_min = this->get_min_v();
	int w_v_max = this->get_max_v();
	int t_h_min = _otherDexel.get_min_h();
	int t_h_max = _otherDexel.get_max_h();
	int t_v_min = _otherDexel.get_min_v();
	int t_v_max = _otherDexel.get_max_v();

	int h_min = 0;
	int h_max = 0;
	int v_min = 0;
	int v_max = 0;

	bool if_h_intersect = get_intersecting_segment(w_h_min, w_h_max, t_h_min, t_h_max, h_min, h_max);
	bool if_v_intersect = get_intersecting_segment(w_v_min, w_v_max, t_v_min, t_v_max, v_min, v_max);

	if (if_h_intersect && if_v_intersect)
	{
#pragma omp parallel for
		for (int axis1Val = h_min; axis1Val < h_max + 1; axis1Val++) {
			for (int axis2Val = v_min; axis2Val < v_max + 1; axis2Val++) {
				CDexel otherSegs = _otherDexel.get_dexel(axis1Val, axis2Val);
				CDexel thisSegs = this->get_dexel(axis1Val, axis2Val);

				if (thisSegs.get_if_exist() && otherSegs.get_if_exist())
				{
					thisSegs.boolean_with_other_segment_add(otherSegs);
					this->set_dexel(axis1Val, axis2Val, thisSegs);
				}
			}
		}
	}
}

//
//void CDexel_2D::render()
//{
//	hide();
//
//	int num_all_segs = get_exist_segments_number();
//
//	actor_ = vtkActor::New();
//
//	vtkSmartPointer<vtkPoints>			  all_points = vtkSmartPointer<vtkPoints>::New();
//	vtkSmartPointer<vtkCellArray>		  all_lines = vtkSmartPointer<vtkCellArray>::New();
//	vtkSmartPointer<vtkUnsignedCharArray> colors = vtkSmartPointer<vtkUnsignedCharArray>::New();
//	colors->SetNumberOfComponents(3);
//	unsigned char red[3] = { 255, 255, 255 };
//
//	//// step1:先把所有的放入点的集合中
//	//   必须先设置集合大小
//	all_points->SetNumberOfPoints(num_all_segs * 2);
//
//	int id_counter = 0;
//	for (int i = 0; i < dexelTable->rows; i++)
//	{
//		for (int j = 0; j < dexelTable->columns; j++)
//		{
//			std::vector<CGeoSegment> segs_in_sexel = get_dexel_segments_inner(i, j);
//
//			int num_segs_in_sexel = segs_in_sexel.size();
//
//			for (int k = 0; k < num_segs_in_sexel; k++)
//			{
//				CGeoPoint3D p0 = segs_in_sexel[k].getStartPt();
//				CGeoPoint3D p1 = segs_in_sexel[k].getEndPt();
//				all_points->SetPoint(id_counter, p0.xCoord(), p0.yCoord(), p0.zCoord()); // 将坐标存储进点类中
//				id_counter++;
//				all_points->SetPoint(id_counter, p1.xCoord(), p1.yCoord(), p1.zCoord());
//				id_counter++;
//			}
//		}
//	}
//
//
//	//// step2:再把line作为数据单元放到cell的集合中
//	all_lines->SetNumberOfCells(num_all_segs);
//	for (int i = 0; i < num_all_segs; i++)
//	{
//		vtkSmartPointer<vtkLine> line = vtkSmartPointer<vtkLine>::New();
//		line->GetPointIds()->SetId(0, 2*i);
//		line->GetPointIds()->SetId(1, 2*i+1);
//		all_lines->InsertNextCell(line);
//	}
//
//	//创建vtkPolyData
//	vtkSmartPointer<vtkPolyData> polydata = vtkSmartPointer<vtkPolyData>::New();
//	polydata->SetPoints(all_points);//指定数据集的几何结构
//	polydata->SetLines(all_lines);
//	colors->InsertNextTypedTuple(red);
//	//polydata->GetCellData()->SetScalars(colors);
//
//	vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//	mapper->SetInputData(polydata);
//
//	actor_->GetProperty()->SetColor(0, 0, 1);
//	actor_->GetProperty()->SetPointSize(5);
//	actor_->SetMapper(mapper);
//
//	CAMToolsQiPlugin::renderer_ptr_->AddActor(actor_);
//	CAMToolsQiPlugin::renderer_ptr_->GetRenderWindow()->Render();
//}
//
//void CDexel_2D::hide()
//{
//	CAMToolsQiPlugin::renderer_ptr_->RemoveActor(actor_);
//	CAMToolsQiPlugin::renderer_ptr_->GetRenderWindow()->Render();
//}
//
//void CDexel_2D::update()
//{
//
//}