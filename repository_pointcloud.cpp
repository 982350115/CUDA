#include "stdafx.h"
#include "repository_pointcloud.h"
#include "defines_icon.h"
#include "defines_vtk.h"
#include "command_concrete.h"
#include "CStringTranslator.h"
#include "CAMToolsQiPlugin.h"
#include "BufferData.h"
#include "CGAL_Delaunay.h"
#include "CGeoMesh.h"
#include "CDelaunayMesh.h"

repository_pointcloud::repository_pointcloud() 
{
	name_ = "点云";
	type_name_ = "cloud";
	icon_string_ = PATH_POINT_CLOUD_ICON;

	std::shared_ptr<command_point_cloud> c = std::make_shared<command_point_cloud>();
	set_command(c);

	color_min.R = 1.0;          color_min.G = 1.0;          color_min.B = 1.0;
	color_max_overCut.R = 1.0;  color_max_overCut.G = 0.0;  color_max_overCut.B = 0.0;
	color_max_underCut.R = 0.0; color_max_underCut.G = 0.0; color_max_underCut.B = 1.0;

	BufferData::get_instance()->RegisterObserver(this);
}

repository_pointcloud::~repository_pointcloud()
{
	HideSelected();
	HideCloud();
}

void repository_pointcloud::set_points(std::vector<CGeoPoint3D>& _pts)
{
	pts_cloud.clear();

	pts_cloud = _pts;
}

int  repository_pointcloud::number()
{
	return pts_cloud.size();
}

void repository_pointcloud::clear()
{
	pts_cloud.clear();
}

void repository_pointcloud::save_xyz_file(const QString& _filePath)
{
	QFile file(_filePath);

	if (file.open(QIODevice::ReadWrite | QIODevice::Text))
	{
		QTextStream stream(&file);
		stream.seek(file.size());

		QString line_x;
		QString line_y;
		QString line_z;

		int num = pts_cloud.size();
		for (int i = 0; i < num; i++)
		{
			line_x = QString("%1").arg(pts_cloud.at(i).xCoord(), 0, 'f', 9);
			line_y = QString("%1").arg(pts_cloud.at(i).yCoord(), 0, 'f', 9);
			line_z = QString("%1").arg(pts_cloud.at(i).zCoord(), 0, 'f', 9);

			if (!std::isnan(pts_cloud.at(i).xCoord()) && !std::isnan(pts_cloud.at(i).yCoord()) && !std::isnan(pts_cloud.at(i).zCoord()))
			{
				stream << line_x << " " << line_y << " " << line_z << "\n";
			}
		}

		file.close();
	}
}

void repository_pointcloud::read_xyz_file(const QString& _filePath)
{
	QRegularExpression Separator("\t| |,|;");

	pts_cloud.clear();

	QFile file(_filePath);
	int linenum = 0;

	if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
	{
		qDebug() << "Can't open the file!";
		return;
	}

	int num_line = 0;
	while (!file.atEnd())
	{
		// 处理一行代码，在F改变、G指令改变的时候，另起一个String
		bool go_on = false;
		QByteArray line		= file.readLine();
		QString    line_str = line;
		QStringList strList = line_str.split(Separator, Qt::SkipEmptyParts);

		num_line = strList.count();

		// 对G代码分类
		if (num_line > 0 && num_line > 2)
		{
			double one_num[3];

			for (int i = 0; i < 3; i++)
			{
				one_num[i] = strList[i].toDouble();
			}

			CGeoPoint3D one_pt(one_num[0], one_num[1], one_num[2]);

			pts_cloud.push_back(one_pt);
		}
		else
		{
			QMessageBox::information(NULL, "Warning", "Points' number error!");
			return;
		}

		linenum++;
	}

	if (pts_cloud.size() > 0)
	{
		vtkRBG _rgb;
		_rgb.R = 0.0;
		_rgb.G = 1.0;
		_rgb.B = 0.0;

		RenderCloud(_rgb);
	}
	
}

void repository_pointcloud::RenderCloud(vtkRBG _rgb)
{
	HideCloud();
	pointCloud_actor = vtkSmartPointer<vtkActor>::New();

	int num = pts_cloud.size();

	if (num > 0)
	{
		vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
		vtkSmartPointer<vtkCellArray> conn = vtkSmartPointer<vtkCellArray>::New();

		vtkIdType idtype;

		for (int i = 0; i < num; i++)
		{
			CGeoPoint3D one_pt = pts_cloud.at(i);

			idtype = points->InsertNextPoint(one_pt.xCoord(), one_pt.yCoord(), one_pt.zCoord());
			conn->InsertNextCell(1, &idtype);
		}

		polydata = vtkSmartPointer<vtkPolyData>::New();
		polydata->SetPoints(points);
		polydata->SetVerts(conn);

		vtkSmartPointer<vtkDataSetMapper> mapper = vtkSmartPointer<vtkDataSetMapper>::New();
		//mapper->SetInputData(polydata);

		// 使用vtkVertexGlyphFilter将每个点变成一个小球体  
		vtkSmartPointer<vtkVertexGlyphFilter> vertexFilter = vtkSmartPointer<vtkVertexGlyphFilter>::New();
		vertexFilter->SetInputData(polydata);
		vertexFilter->Update(); // 更新 vertexFilter  
		mapper->SetInputConnection(vertexFilter->GetOutputPort());
		mapper->SetScalarModeToUsePointData(); // 使用点数据中的颜色信息

		pointCloud_actor->SetMapper(mapper);
		pointCloud_actor->GetProperty()->SetPointSize(2);
		pointCloud_actor->GetProperty()->SetColor(_rgb.R, _rgb.G, _rgb.B);

		CAMToolsQiPlugin::renderer_ptr_->AddActor(pointCloud_actor);
		CAMToolsQiPlugin::renderer_ptr_->Render();
	}
}

void repository_pointcloud::HideCloud()
{
	if (pointCloud_actor != nullptr)
	{
		CAMToolsQiPlugin::renderer_ptr_->RemoveActor(pointCloud_actor);
	}
}

void repository_pointcloud::delaunayTriangulate()
{
	CGAL_Delaunay delaunay_tool;

	mesh_stl = delaunay_tool.stl_construction(pts_cloud);

	vtkRBG _white; _white.R = 255; _white.G = 255; _white.B = 255;
	RenderMesh(_white);

	mesh_stl.output_stl_file();

	//CDelaunayMesh midMesh;
	//midMesh.input_stl_file();
	//CRobotMatrix m;
	//m.SetRobotMatrix(-50, 60, 0.0, 180, 0, 0);
	//CDelaunayMesh newMesh = midMesh.transform(m);
	//newMesh.output_stl_file();
}

void repository_pointcloud::RenderMesh(vtkRBG _rgb)
{
	HideMesh();

	mesh_actor = mesh_stl.render(_rgb);

	CAMToolsQiPlugin::renderer_ptr_->AddActor(mesh_actor);
	CAMToolsQiPlugin::renderer_ptr_->Render();
}

void repository_pointcloud::RenderMesh(std::vector<vtkRBG> _rgbSets)
{
	HideMesh();

	mesh_actor = mesh_stl.render(_rgbSets);

	CAMToolsQiPlugin::renderer_ptr_->AddActor(mesh_actor);
	CAMToolsQiPlugin::renderer_ptr_->Render();
}

void repository_pointcloud::HideMesh()
{
	if (mesh_actor != nullptr)
	{
		CAMToolsQiPlugin::renderer_ptr_->RemoveActor(mesh_actor);
	}
}

void repository_pointcloud::transPointCloud(CRobotMatrix _M)
{
	int num = pts_cloud.size();
	for (int i = 0; i < num; i++)
	{
		CGeoPoint3D p = pts_cloud.at(i);
		pts_cloud[i] = _M* p;
	}

	QString _filePath = "ssasfaf.txt";
	save_xyz_file(_filePath);
}

void repository_pointcloud::InputMesh(Mesh& _trangle_mesh)
{
	if_mesh_inputed = true;

	max_error_underCut = 0.0;
	max_error_overCut = 0.0;
	pts_result.clear();

	std::vector<tmd::Vec3d> vertices;
	std::vector<std::array<int, 3>> connectivity;

	int num_pt = _trangle_mesh.vertices.size();
	int num_an = _trangle_mesh.indices.size();

	if (num_pt != 0 && num_an != 0)
	{
		for (int i = 0; i < num_pt; i++)
		{
			tmd::Vec3d onePt(_trangle_mesh.vertices.at(i).x(), _trangle_mesh.vertices.at(i).y(), _trangle_mesh.vertices.at(i).z());
			vertices.push_back(onePt);
		}

		for (int j = 0; j < num_an; j++)
		{
			std::array<int, 3> index{ _trangle_mesh.indices.at(j)[0], _trangle_mesh.indices.at(j)[1], _trangle_mesh.indices.at(j)[2] };
			connectivity.push_back(index);
		}

		// 初始化TriangleMeshDistance
		mesh_to_calcu.construct(vertices, connectivity);
	}

}

void repository_pointcloud::CompareMesh()
{
	// 查询TriangleMeshDistance
	int num_ptCloud = pts_cloud.size();
	for (int k = 0; k < num_ptCloud; k++)
	{
		CGeoPoint3D thisPt = pts_cloud.at(k);
		tmd::Result result = mesh_to_calcu.signed_distance({ thisPt.xCoord(), thisPt.yCoord(), thisPt.zCoord() });

		//tmd::Vec3d  nearest_p = result.nearest_point;
		//CGeoPoint3D thatPt(nearest_p[0], nearest_p[1], nearest_p[2]);

		//double max_dis = thatPt.DistanceFromPoint(thisPt);
		//pts_result.push_back(max_dis);

		//if (abs(max_dis) > abs(max_error_overCut))
		//{
		//	max_error_overCut = result.distance;
		//}

		pts_result.push_back(result.distance);

		if (result.distance > 0.0 || result.distance == 0)
		{
			//num_underCut++;
			if (result.distance > max_error_underCut)
			{
				max_error_underCut = result.distance;
			}
		}
		else
		{
			//num_overCut++;
			if (abs(result.distance) > abs(max_error_overCut))
			{
				max_error_overCut = result.distance;
			}
		}
	}

	RenderError();

	delaunayTriangulate();
	RenderMesh(pts_color);

	// 打印结果
	//std::cout << "有符号距离： " << result.distance << std::endl;
	//std::cout << "最近实体： " << result.nearest_entity << std::endl;
	//std::cout << "最近三角形索引： " << result.triangle_id << std::endl;
	//std::cout << "最近点： " << result.nearest_point << std::endl;
	//std::cout << "最近点的重心坐标： " << result.barycentric << std::endl;
}

void repository_pointcloud::ComparePoint(CGeoPoint3D& _pt)
{
	tmd::Result result = calcuSignedDistance(_pt.xCoord(), _pt.yCoord(), _pt.zCoord());
	selected_pt_error = result.distance;
	RenderSelectedPointAndError();
}

tmd::Result repository_pointcloud::calcuSignedDistance(double _x, double _y, double _z)
{
	tmd::Result result = mesh_to_calcu.signed_distance({ _x, _y, _z });
	return result;
}

tmd::Result repository_pointcloud::calcuUnsignedDistance(double _x, double _y, double _z)
{
	tmd::Result result = mesh_to_calcu.unsigned_distance({ _x, _y, _z });
	return result;
}

void repository_pointcloud::RenderError()
{
	pts_color.clear();
	polydata->DeleteCells();

	// 将点云数据转换为VTK的点数据
	vtkSmartPointer<vtkUnsignedCharArray> colorsArray = vtkSmartPointer<vtkUnsignedCharArray>::New();
	colorsArray->SetNumberOfComponents(3); // RGB values
	colorsArray->SetName("Colors");
	colorsArray->SetNumberOfTuples(pts_cloud.size()); // 设置颜色数组的大小与点云大小一致  
	vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
	vtkSmartPointer<vtkCellArray> vertices = vtkSmartPointer<vtkCellArray>::New();
	for (size_t i = 0; i < pts_cloud.size(); ++i) {
		vtkIdType pid[1];
		pid[0] = points->InsertNextPoint(pts_cloud.at(i).xCoord(), pts_cloud.at(i).yCoord(), pts_cloud.at(i).zCoord());
		vertices->InsertNextCell(1, pid);
		vtkRBG thisColor = interpolateColor(pts_result.at(i));
		pts_color.push_back(thisColor);
		unsigned char color[3] = { (unsigned char)(thisColor.R*255), (unsigned char)(thisColor.G * 255), (unsigned char)(thisColor.B * 255) };
		//unsigned char color1[3] = { 0, 255, 0};
		//colorsArray->InsertNextTypedTuple(color1);
		colorsArray->InsertTypedTuple(i, color);
	}

	// 创建VTK的点数据对象
	//vtkSmartPointer<vtkPolyData> polydata = vtkSmartPointer<vtkPolyData>::New();
	polydata->SetPoints(points);
	polydata->SetVerts(vertices);
	//polydata->GetPointData()->SetScalars(colorsArray);//通过GetPointData起作用
	//polydata->GetCellData()->SetScalars(colorsArray);
	
	polydata->GetPointData()->AddArray(colorsArray); // 将颜色数据设置为点数据的颜色属性

	// 设置点数据数组的活动状态，以便在渲染时使用  
	polydata->GetPointData()->SetActiveScalars("Colors");

	polydata->Modified();

	//// 创建VTK的点数据mapper
	//vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
	//mapper->SetInputData(polydata);
	//mapper->SetScalarModeToUsePointData(); // 使用点数据中的颜色信息  

	//// 使用vtkVertexGlyphFilter将每个点变成一个小球体  
	//vtkSmartPointer<vtkVertexGlyphFilter> vertexFilter = vtkSmartPointer<vtkVertexGlyphFilter>::New();
	//vertexFilter->SetInputData(polydata);
	//vertexFilter->Update(); // 更新 vertexFilter  
	//mapper->SetInputConnection(vertexFilter->GetOutputPort());

	//// 创建VTK的actor
	//pointCloud_actor->SetMapper(mapper);
	//pointCloud_actor->GetProperty()->SetPointSize(3);
	//mapper->Update();

	//// 将actor添加到renderer中
	//CAMToolsQiPlugin::renderer_ptr_->AddActor(pointCloud_actor);
	CAMToolsQiPlugin::renderer_ptr_->Render();
	ShowResult();
}

void repository_pointcloud::RenderSelectedPointAndError()
{
	if (selectedPt_actor != nullptr || selectedPt_text_actor != nullptr)
	{
		HideSelected();
	}

	selectedPt_text_actor = vtkSmartPointer<vtkBillboardTextActor3D>::New();
	selectedPt_actor	  = vtkSmartPointer<vtkActor>::New();

	vtkSmartPointer<vtkSphereSource> sphereSource = vtkSmartPointer<vtkSphereSource>::New();//定义局部球对象
	sphereSource->SetCenter(selected_pt.xCoord(), selected_pt.yCoord(), selected_pt.zCoord());//设置球的中心
	sphereSource->SetRadius(1.0);//设置球的半径
	sphereSource->SetThetaResolution(10);//设置球表面精度，值越大球的光滑程度越高
	vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();//定义局部PolydataMapper对象
	mapper->SetInputConnection(sphereSource->GetOutputPort());

	selectedPt_actor->SetMapper(mapper);
	selectedPt_actor->GetProperty()->SetColor(1, 1, 1);//设置球的颜色,这里可以为每个点赋不同的颜色或者是随机颜色
	//selectedPt_actor->GetProperty()->SetRepresentationToWireframe();//以线框的方式显示

	selectedPt_text_actor->SetPosition(selected_pt.xCoord(), selected_pt.yCoord(), selected_pt.zCoord() + 5.0);
	selectedPt_text_actor->GetTextProperty()->SetColor(0.0, 0.0, 0.0);
	selectedPt_text_actor->GetTextProperty()->SetFontSize(30);
	selectedPt_text_actor->SetInput(std::to_string(selected_pt_error).c_str());

	CAMToolsQiPlugin::renderer_ptr_->AddActor(selectedPt_actor);
	CAMToolsQiPlugin::renderer_ptr_->AddActor(selectedPt_text_actor);
}

void repository_pointcloud::RemoveRenderSelectedPointAndError()
{
	if (selectedPt_actor != nullptr || selectedPt_text_actor != nullptr)
	{
		HideSelected();
	}
}

void repository_pointcloud::HideSelected()
{
	if (selectedPt_text_actor != nullptr)
	{
		CAMToolsQiPlugin::renderer_ptr_->RemoveActor(selectedPt_text_actor);
		selectedPt_text_actor = nullptr;
	}

	if (selectedPt_actor != nullptr)
	{
		CAMToolsQiPlugin::renderer_ptr_->RemoveActor(selectedPt_actor);
		selectedPt_actor = nullptr;
	}
}

void repository_pointcloud::ShowResult()
{
	QMessageBox::information(NULL, "Result:", "过切Max：" + QString::number(max_error_overCut, 'f', 3) + "\n"  "欠切Max：" + QString::number(max_error_underCut, 'f', 3));
}

vtkRBG repository_pointcloud::interpolateColor(double _err)
{
	vtkRBG res;
	double ratio = 0;

	if (_err < 0)
	{
		ratio = abs(_err) / abs(max_error_overCut);
		res.R = color_min.R + (color_max_overCut.R - color_min.R) * ratio;
		res.G = color_min.G + (color_max_overCut.G - color_min.G) * ratio;
		res.B = color_min.B + (color_max_overCut.B - color_min.B) * ratio;
	} 
	else
	{
		ratio = abs(_err) / abs(max_error_underCut);
		res.R = color_min.R + (color_max_underCut.R - color_min.R) * ratio;
		res.G = color_min.G + (color_max_underCut.G - color_min.G) * ratio;
		res.B = color_min.B + (color_max_underCut.B - color_min.B) * ratio;
	}

	return res;
}

void repository_pointcloud::Update(SubjectRaw& subject)
{
	selected_pt =  BufferData::get_instance()->get_selected_point();

	ComparePoint(selected_pt);
	RenderSelectedPointAndError();
}

//void repository_pointcloud::RenderErrorWithSTL()
//{
//	polydata->DeleteCells();
//	vtkSmartPointer<vtkNamedColors> color = vtkSmartPointer<vtkNamedColors>::New();
//
//	// 将点云数据转换为VTK的点数据
//	//vtkSmartPointer<vtkUnsignedCharArray> colorsArray = vtkSmartPointer<vtkUnsignedCharArray>::New();
//	//colorsArray->SetNumberOfComponents(3); // RGB values
//	//colorsArray->SetName("Colors");
//	//colorsArray->SetNumberOfTuples(pts_cloud.size()); // 设置颜色数组的大小与点云大小一致  
//	vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
//	vtkSmartPointer<vtkCellArray> vertices = vtkSmartPointer<vtkCellArray>::New();
//	for (size_t i = 0; i < pts_cloud.size(); ++i) {
//		vtkIdType pid[1];
//		pid[0] = points->InsertNextPoint(pts_cloud.at(i).xCoord(), pts_cloud.at(i).yCoord(), pts_cloud.at(i).zCoord());
//		vertices->InsertNextCell(1, pid);
//		//vtkRBG thisColor = interpolateColor(pts_result.at(i));
//		//unsigned char color[3] = { (unsigned char)(thisColor.R * 255), (unsigned char)(thisColor.G * 255), (unsigned char)(thisColor.B * 255) };
//		//colorsArray->InsertTypedTuple(i, color);
//	}
//	polydata->SetPoints(points);
//	polydata->SetVerts(vertices);
//
//	vtkSmartPointer<vtkDelaunay3D> delaunay3D = vtkSmartPointer<vtkDelaunay3D>::New();
//	delaunay3D->SetInputData(polydata);
//	delaunay3D->Update();
//
//	vtkSmartPointer<vtkDataSetMapper> delaunayMapper = vtkSmartPointer<vtkDataSetMapper>::New();
//	delaunayMapper->SetInputConnection(delaunay3D->GetOutputPort());
//
//	vtkSmartPointer<vtkActor> delaunayActor = vtkSmartPointer<vtkActor>::New();
//	delaunayActor->SetMapper(delaunayMapper);
//	delaunayActor->GetProperty()->SetColor(color->GetColor3d("banana").GetData());
//	delaunayActor->GetProperty()->EdgeVisibilityOn();
//
//
//	vtkSmartPointer<vtkVertexGlyphFilter> glyphFilter = vtkSmartPointer<vtkVertexGlyphFilter>::New();
//	glyphFilter->SetInputData(delaunay3D->GetOutput());
//
//	vtkSmartPointer<vtkPolyDataMapper> pointMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//	pointMapper->SetInputConnection(glyphFilter->GetOutputPort());
//
//	vtkSmartPointer<vtkActor> pointActor = vtkSmartPointer<vtkActor>::New();
//	pointActor->GetProperty()->SetColor(color->GetColor3d("Tomato").GetData());
//	pointActor->GetProperty()->SetPointSize(5);
//	pointActor->SetMapper(pointMapper);
//
//	CAMToolsQiPlugin::renderer_ptr_->AddActor(delaunayActor);
//	CAMToolsQiPlugin::renderer_ptr_->AddActor(pointActor);
//}