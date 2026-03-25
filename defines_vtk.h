#pragma once

// VTK
#include <vtkActor.h>
#include <vtkArcSource.h>
#include <vtkArrowSource.h>
#include <vtkAppendPolyData.h>
#include <vtkAlgorithmOutput.h>
#include <vtkAxesActor.h>
#include <vtkBillboardTextActor3D.h>
#include <vtkCamera.h>
#include <vtkCellData.h>
#include <vtkCellPicker.h>
#include <vtkCleanPolyData.h>
#include <vtkCylinderSource.h>
#include <vtkDataSetMapper.h>
#include <vtkDelaunay3D.h>
#include <vtkDoubleArray.h>
#include <vtkElevationFilter.h>
#include <vtkExtractEdges.h>
#include <vtkFloatArray.h>
#include <vtkGenericDataObjectReader.h>
#include <vtkGlyph3D.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include <vtkLine.h>
#include <vtkLineSource.h>
#include <vtkLookupTable.h>
#include <vtkLODActor.h>
#include <vtkMatrix4x4.h>
#include <vtkNamedColors.h>
#include <vtkOrientationMarkerWidget.h>
#include <vtkPointData.h>
#include <vtkPointPicker.h>
#include <vtkPolyDataNormals.h>
#include <vtkPolygon.h>
#include <vtkPolyLine.h>
#include <vtkPropPicker.h>
#include <vtkPolyData.h>
#include <vtkPolyDataMapper.h>
#include <vtkProperty.h>
#include <vtkSmartPointer.h>
#include <vtkSTLReader.h>
#include <vtkStructuredGrid.h>
#include <vtkTriangle.h>
#include <vtkTriangleStrip.h>
#include <vtkPlaneSource.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkScalarBarActor.h>
#include <vtkSphereSource.h>
#include <vtkTextProperty.h>
#include <vtkUnstructuredGrid.h>
#include <vtkVertexGlyphFilter.h>
#include <vtkVRMLImporter.h>
#include <vtkWin32RenderWindowInteractor.h>
#include <vtkWin32OpenGLRenderWindow.h>


typedef vtkSmartPointer<vtkActor> vtkActor_ptr;
typedef vtkSmartPointer<vtkAxesActor> vtkAxesActor_ptr;
typedef vtkSmartPointer<vtkTransform> vtkTrans_ptr;

struct vtkRBG
{
	double R;
	double B;
	double G;
};