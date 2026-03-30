#include<iostream>
using namespace std;
/* Mesh */
#include"ToolMesh.h"
using namespace MeshLib;
/* viewer */
#include"viewerCore/viewer.h"
#include"viewerDraw/viewerDraw.h"
#include"preprocess/viewerPrepares.h"
#include"keyInter/Resize_multi_08.h"
#include"keyInter/Resize_divid_08.h"
#include"keyInter/FaceZThresholdInter.h"
#include"keyInter/ImplicitCurveInter.h"
#include"keyInter/ShowEdgeInter.h"
using namespace Viewer;
/* main  */
int main(int argc, char * argv[])
{
	if (argc < 2)
	{
		cout << "usage: basic_meshviewer <mesh-file.m>" << endl;
		return 1;
	}

	/* load mesh */
	CTMesh mesh;
	mesh.read_m(argv[1]);
	/* preprocess */
	PreOpers.addOper(new CPreNormalize<CTMesh>(&mesh));
	PreOpers.addOper(new CPreNormal<CTMesh>(&mesh));
	/* visualization */
	DrawOpers.addOper(new CDrawEdges<CTMesh>(&mesh,&mViewerParas));
	DrawOpers.addOper(new CDrawFaces<CTMesh>(&mesh,&mViewerParas));
	DrawOpers.addOper(new CDrawContour<CTMesh>(&mesh, &mViewerParas));
	DrawOpers.addOper(new CDrawImplicitIntersection<CTMesh>(&mesh, &mViewerParas));
	DrawOpers.addOper(new CDrawVertices<CTMesh>(&mesh,&mViewerParas));
	/* keyboard interaction */
	KeyBdInter.addKeyInter(new CKeyResizeMulti08<CTMesh>('*',&mesh));
	KeyBdInter.addKeyInter(new CKeyResizeDivid08<CTMesh>('/',&mesh));
	KeyBdInter.addKeyInter(new CAdjustFaceZThresholdInter('+', &mViewerParas, mViewerParas.faceZThresholdStep));
	KeyBdInter.addKeyInter(new CAdjustFaceZThresholdInter('=', &mViewerParas, mViewerParas.faceZThresholdStep));
	KeyBdInter.addKeyInter(new CAdjustFaceZThresholdInter('-', &mViewerParas, -mViewerParas.faceZThresholdStep));
	KeyBdInter.addKeyInter(new CToggleContourInter('c', &mViewerParas));
	KeyBdInter.addKeyInter(new CToggleImplicitCurveInter('i', &mViewerParas));
	KeyBdInter.addKeyInter(new CSwitchImplicitSurfaceInter('1', &mViewerParas, ImplicitParaboloid));
	KeyBdInter.addKeyInter(new CSwitchImplicitSurfaceInter('2', &mViewerParas, ImplicitEllipsoid));
	KeyBdInter.addKeyInter(new CAdjustImplicitSurfaceShiftInter('[', &mViewerParas, -mViewerParas.implicitSurfaceShiftStep));
	KeyBdInter.addKeyInter(new CAdjustImplicitSurfaceShiftInter(']', &mViewerParas, mViewerParas.implicitSurfaceShiftStep));
	KeyBdInter.addKeyInter(new CResetImplicitSurfaceShiftInter('0', &mViewerParas));
	KeyBdInter.addKeyInter(new CShowEdgeInter<CTMesh>('e',&mViewerParas));
	cout << "controls:" << endl;
	cout << "  + / = : increase contour level z0" << endl;
	cout << "  -     : decrease contour level z0" << endl;
	cout << "  c     : toggle contour z = z0" << endl;
	cout << "  i     : toggle implicit-surface intersection curve" << endl;
	cout << "  1     : use paraboloid x^2 + y^2 - z = 0" << endl;
	cout << "  2     : use quadric x^2 + y^2 + z^2 = 0.7" << endl;
	cout << "  [ / ] : move the implicit surface along z" << endl;
	cout << "  0     : reset implicit-surface z shift" << endl;
	cout << "  e     : toggle mesh edges" << endl;
	/* OpenGL */
	viewer(argc, argv, NULL);
}
